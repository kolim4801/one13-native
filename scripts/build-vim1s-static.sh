#!/bin/sh
# P-9a: self-contained STATIC aarch64 build for the Khadas VIM1S board. The board runs the
# vim1s-console Buildroot OS (musl libc, no SDL2, no glibc) — a fully static ELF needs no
# dynamic loader, so the board libc is irrelevant and the M5 Debian sysroot toolchain works.
# SDL2: Debian's libSDL2.a would drag pulse/x11/wayland static closures in, so a MINIMAL static
# SDL2 2.32.4 (same version as the sysroot) is built from source: dummy video/audio drivers,
# dummy+virtual joystick, everything else OFF. lua5.1/expat come as .a from the M5 sysroot
# (CMAKE_FIND_LIBRARY_SUFFIXES=.a), libstdc++/libgcc/libc from the cross toolchain (-static).
# Output: build/vim1s/aarch64-<lang>/ja2 (unstripped) + build/vim1s/ja2.vim1s-<lang> (stripped
# deploy copy for board-cp push into the board RAM overlay — never write /dev/mtd* or mmcblk*boot*).
# Usage: scripts/build-vim1s-static.sh [--lang en|de|fr|pl|ru] [--type TYPE] [--jobs N]
#                                 [--profile] [--sdl-only] [--no-run] [-- extra cmake args]
# --profile enables allocation counting for JA2N_PROFILE=1, adds -profile to both output paths,
# and runs a data-free QEMU profiler smoke test when QEMU is available (unless --no-run).
# Default --lang pl = the H-8 language-gate binary used by tests/vfs-error.sh + tests/vim1s-smoke.sh.
# Needs the M5 sysroot first: scripts/build-cross-aarch64.sh --prepare-deps-only (as root).
set -eu
cd "$(dirname "$0")/.."
lang=pl type=Release jobs='' no_run=0 sdl_only=0 profile=0
while [ $# -gt 0 ]; do
  case "$1" in
    --lang) lang=${2:?}; shift 2 ;;
    --type) type=${2:?}; shift 2 ;;
    --jobs) jobs=${2:?}; shift 2 ;;
    --profile) profile=1; shift ;;
    --no-run) no_run=1; shift ;;
    --sdl-only) sdl_only=1; shift ;;
    --) shift; break ;;
    -h|--help) sed -n '2,16p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
case "$lang" in
  en) define=ENGLISH ;; de) define=GERMAN ;; fr) define=FRENCH ;; pl) define=POLISH ;; ru) define=RUSSIAN ;;
  *) echo "unknown language: $lang (en de fr pl ru)" >&2; exit 2 ;;
esac

cross=aarch64-linux-gnu
sysroot=build/cross/aarch64-sysroot
vdir=build/vim1s
sdlver=2.32.4
sdlsrc="$vdir/SDL2-$sdlver"
sdlbld="$vdir/sdl2-static-build"
sdlpfx="$vdir/sdl2-static"
missing=''
for t in ${cross}-g++ ${cross}-gcc ${cross}-strip cmake ninja curl; do
  command -v "$t" >/dev/null 2>&1 || missing="$missing $t"
done
command -v pkg-config >/dev/null 2>&1 || missing="$missing pkg-config"
[ -n "$missing" ] && { echo "missing build dependencies:$missing" >&2; \
  echo "install with: sudo apt install g++-aarch64-linux-gnu cmake ninja-build pkg-config qemu-user" >&2; exit 3; }
[ -e "$sysroot/.ja2n-sysroot-ok" ] || { echo "M5 sysroot missing: run scripts/build-cross-aarch64.sh --prepare-deps-only" >&2; exit 3; }
[ -n "$jobs" ] || jobs=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)

# ---- minimal static SDL2 2.32.4 (dummy drivers only; cross mode keeps host x86 headers out) ----
if [ ! -d "$sdlsrc" ]; then
  mkdir -p "$vdir"
  tarball="$vdir/SDL2-$sdlver.tar.gz"
  if [ ! -f "$tarball" ]; then
    echo "fetching SDL2 $sdlver source ..."
    curl -fL -o "$tarball" "https://github.com/libsdl-org/SDL/releases/download/release-$sdlver/SDL2-$sdlver.tar.gz" || exit 1
  fi
  tar -C "$vdir" -xzf "$tarball" || exit 1
fi
if [ ! -e "$sdlpfx/lib/libSDL2.a" ]; then
  # PKG_CONFIG_LIBDIR=/nonexistent: hermetic configure — SDL2's cmake probes optional deps via
  # the HOST pkg-config (no FIND_ROOT enforcement there) and would otherwise pick up x86_64
  # libs (e.g. samplerate) into the arm64 archive's deps.
  env -u PKG_CONFIG_PATH PKG_CONFIG_LIBDIR=/nonexistent cmake -S "$sdlsrc" -B "$sdlbld" -G Ninja \
    -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=aarch64 \
    -DCMAKE_C_COMPILER=${cross}-gcc -DCMAKE_CXX_COMPILER=${cross}-g++ \
    -DCMAKE_FIND_ROOT_PATH=/usr/aarch64-linux-gnu \
    -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=ONLY \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PWD/$sdlpfx" \
    -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF \
    -DSDL_VIDEO=ON -DSDL_VIDEO_DRIVER_DUMMY=ON -DSDL_X11=OFF -DSDL_WAYLAND=OFF -DSDL_KMSDRM=OFF \
    -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_EGL=OFF -DSDL_VULKAN=OFF -DSDL_VIVANTE=OFF \
    -DSDL_AUDIO=ON -DSDL_AUDIO_DRIVER_DUMMY=ON -DSDL_ALSA=OFF -DSDL_PULSEAUDIO=OFF -DSDL_JACK=OFF \
    -DSDL_PIPEWIRE=OFF -DSDL_OSS=OFF -DSDL_SNDIO=OFF -DSDL_ARTS=OFF -DSDL_NAS=OFF -DSDL_ESD=OFF \
    -DSDL_JOYSTICK=ON -DSDL_HIDAPI=OFF -DSDL_HIDAPI_JOYSTICK=OFF -DSDL_LIBUSB=OFF -DSDL_VIRTUAL_JOYSTICK=ON \
    -DSDL_HAPTIC=OFF -DSDL_SENSOR=OFF -DSDL_DBUS=OFF -DSDL_UDEV=OFF -DSDL_IBUS=OFF -DSDL_FCITX=OFF \
    -DSDL_LIBSAMPLERATE=OFF -DSDL_POWER=OFF -DSDL_LOCALE=OFF -DSDL_RPATH=OFF || exit 1
  cmake --build "$sdlbld" -j "$jobs" || exit 1
  cmake --install "$sdlbld" || exit 1
fi
[ -e "$sdlpfx/lib/libSDL2.a" ] || { echo "FAIL static SDL2 missing: $sdlpfx/lib/libSDL2.a" >&2; exit 1; }
[ -e "$sdlpfx/lib/libSDL2.so" ] && { echo "FAIL unexpected shared SDL2 in $sdlpfx" >&2; exit 1; }
if grep -q samplerate "$sdlpfx/lib/pkgconfig/sdl2.pc" 2>/dev/null; then
  echo "FAIL sdl2.pc still references samplerate — delete $sdlbld $sdlpfx and rebuild (hermetic pkg-config)" >&2; exit 1
fi
if [ "$sdl_only" = 1 ]; then echo "sdl-only ok: $sdlpfx/lib/libSDL2.a"; exit 0; fi

# ---- game: fully static link. SDL2 resolves from the prefix via pkg-config (only .a there),
# expat/lua5.1 are forced to the M5 sysroot .a via CMAKE_FIND_LIBRARY_SUFFIXES=.a. Libs that
# static archives need at the END of the link line go via CMAKE_CXX_STANDARD_LIBRARIES.
bdir="$vdir/aarch64-$lang"
deploy="$vdir/ja2.vim1s-$lang"
cxx_flags="-isystem $PWD/$sysroot/usr/include/aarch64-linux-gnu -DJA2N_NO_MALLOC_COUNT"
if [ "$profile" = 1 ]; then
  bdir="$bdir-profile"
  deploy="$deploy-profile"
  # FindEXPAT adds its include path as -I. Expose the dependency headers without letting
  # the two M5 sysroot include directories shadow the cross toolchain's glibc headers.
  profile_inc="$PWD/$vdir/profile-includes"
  sysinc="$PWD/$sysroot/usr/include"
  mkdir -p "$profile_inc"
  ln -sfn "$sysinc/expat.h" "$sysinc/expat_external.h" "$profile_inc/"
  ln -sfn "$sysinc/aarch64-linux-gnu/lua5.1-deb-multiarch.h" "$profile_inc/"
  cxx_flags="-I\"$profile_inc\""
  set -- "-DEXPAT_INCLUDE_DIR:PATH=$profile_inc" "$@"
fi
# -DCMAKE_FIND_LIBRARY_SUFFIXES=.a arrives as an UNINITIALIZED cache entry that the platform
# init shadows with a normal variable — force it AFTER project() instead, so find_library and
# FindPkgConfig's imported-lib resolution really pick the .a archives (SDL2 prefix + sysroot).
cat > "$vdir/static-suffixes.cmake" <<'EOF'
set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
EOF
# pkgcfg_lib_SDL2_SDL2: FindPkgConfig re-resolves the .pc's -lSDL2 token via find_library,
# and under FIND_ROOT_PATH_MODE_LIBRARY=ONLY with the M5 sysroot as the only root that finds
# the DEBIAN sysroot libSDL2.a (wayland/x11 objects -> undefined wl_proxy_* under -static)
# instead of our minimal dummy-only prefix archive. Pre-seeding the cache entry makes
# FindPkgConfig skip find_library and link the prefix .a directly.
PKG_CONFIG_LIBDIR="$PWD/$sdlpfx/lib/pkgconfig" \
cmake -S . -B "$bdir" -G Ninja \
  -Dpkgcfg_lib_SDL2_SDL2:FILEPATH="$PWD/$sdlpfx/lib/libSDL2.a" \
  -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=aarch64 \
  -DCMAKE_C_COMPILER=${cross}-gcc -DCMAKE_CXX_COMPILER=${cross}-g++ \
  -DCMAKE_C_FLAGS="$cxx_flags" -DCMAKE_CXX_FLAGS="$cxx_flags" \
  -DCMAKE_FIND_ROOT_PATH="$PWD/$sysroot" \
  -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
  -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=ONLY \
  -DCMAKE_PROJECT_INCLUDE="$PWD/$vdir/static-suffixes.cmake" \
  -DCMAKE_FIND_LIBRARY_SUFFIXES=.a \
  -DCMAKE_BUILD_TYPE="$type" -DJA2_LANGUAGE="$define" \
  -DJA2_VIM1S_PROFILE="$profile" \
  -DCMAKE_EXE_LINKER_FLAGS="-static" \
  -DCMAKE_CXX_STANDARD_LIBRARIES="-lm -lpthread -ldl" "$@" || exit 1
cmake --build "$bdir" -j "$jobs" || exit 1

# ---- verify: AArch64 ELF, no INTERP (fully static), qemu-user smoke, stripped deploy copy ----
machine=$(readelf -h "$bdir/ja2" | sed -n 's/.*Machine:[[:space:]]*//p')
[ "$machine" = "AArch64" ] || { echo "FAIL not an AArch64 binary (Machine: $machine)" >&2; exit 1; }
if readelf -l "$bdir/ja2" | grep -q INTERP; then
  echo "FAIL $bdir/ja2 has an INTERP segment — not statically linked" >&2; exit 1
fi
if [ "$no_run" != 1 ] && command -v qemu-aarch64 >/dev/null 2>&1; then
  qemu-aarch64 "$bdir/ja2" --version >/dev/null || { echo "FAIL qemu-aarch64 smoke: ja2 --version" >&2; exit 1; }
  echo "qemu smoke ok (static: no -L sysroot needed): ja2 --version"
  if [ "$profile" = 1 ]; then
    cmake --build "$bdir" --target ja2_profile_smoke -j "$jobs"
    qemu-aarch64 "$bdir/ja2_profile_smoke"
  fi
fi
${cross}-strip -o "$deploy" "$bdir/ja2"
echo "vim1s static build ok: $bdir/ja2 ($(du -h "$bdir/ja2" | cut -f1))," \
     "deploy copy: $deploy ($(du -h "$deploy" | cut -f1))"
