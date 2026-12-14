#!/bin/sh
# M5: aarch64 cross-build on a non-arm64 Linux host — the second architecture gate without the Mac VM.
# Uses the Debian cross toolchain (aarch64-linux-gnu-gcc/g++, glibc sysroot in /usr/aarch64-linux-gnu) plus a
# LOCAL arm64 sysroot (build/cross/aarch64-sysroot) assembled from arm64 .debs for SDL2/expat/lua5.1 — nothing
# is installed system-wide: dpkg --add-architecture arm64 only registers the extra apt lists, packages are
# fetched with apt-get download and unpacked with dpkg -x into the build dir (gitignored).
# Non-root users (the CI runner) can prepare the sysroot too when the host already has arm64 apt lists:
# apt-get download and dpkg -x run in user space; only dpkg --add-architecture + apt-get update need root.
# CMakeLists adds -march=armv8-a -mtune=cortex-a35 for aarch64 (D-032, VIM1S baseline), so the binary matches
# the board ISA. Smoke test runs the binary under qemu-user (qemu-aarch64).
# Usage: scripts/build-cross-aarch64.sh [--lang en|de|fr|pl|ru] [--type Release|RelWithDebInfo|Debug]
#                                 [--ub] [--plus-ai] [--jobs N] [--build-dir DIR] [--prepare-deps-only] [--refresh-deps] [--no-run] [-- extra cmake args]
# Output: build/cross/aarch64-<lang>/ja2 (ELF AArch64). Exit 0 ok, 1 build failed, 2 usage, 3 missing dependencies.
# --ub and --plus-ai add -ub and -ai suffixes to the build directory and binary name.
set -eu
cd "$(dirname "$0")/.."
lang=en type=Release jobs='' bdir='' prepare_only=0 refresh=0 no_run=0 ub=OFF plus_ai=OFF
while [ $# -gt 0 ]; do
  case "$1" in
    --lang) lang=${2:?}; shift 2 ;;
    --ub) ub=ON; shift ;;
    --plus-ai) plus_ai=ON; shift ;;
    --type) type=${2:?}; shift 2 ;;
    --jobs) jobs=${2:?}; shift 2 ;;
    --build-dir) bdir=${2:?}; shift 2 ;;
    --prepare-deps-only) prepare_only=1; refresh=1; shift ;;
    --refresh-deps) refresh=1; shift ;;
    --no-run) no_run=1; shift ;;
    --) shift; break ;;
    -h|--help) sed -n '2,14p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
case "$lang" in
  en) define=ENGLISH ;; de) define=GERMAN ;; fr) define=FRENCH ;; pl) define=POLISH ;; ru) define=RUSSIAN ;;
  *) echo "unknown language: $lang (en de fr pl ru)" >&2; exit 2 ;;
esac

cross=aarch64-linux-gnu
sysroot=build/cross/aarch64-sysroot
debs=build/cross/debs
missing=''
for t in ${cross}-g++ ${cross}-gcc cmake ninja; do command -v "$t" >/dev/null 2>&1 || missing="$missing $t"; done
command -v pkg-config >/dev/null 2>&1 || missing="$missing pkg-config"
[ -n "$missing" ] && { echo "missing build dependencies:$missing" >&2; \
  echo "install with: sudo apt install g++-aarch64-linux-gnu cmake ninja-build pkg-config qemu-user" >&2; exit 3; }
have_qemu=0; command -v qemu-aarch64 >/dev/null 2>&1 && have_qemu=1

# ---- local arm64 sysroot from .debs (one-time; --refresh-deps / --prepare-deps-only to redo) ----
if [ "$refresh" = 1 ] || [ ! -e "$sysroot/.ja2n-sysroot-ok" ]; then
  if [ "$(id -u)" = 0 ]; then
    # Register arm64 package lists only — no arm64 package is ever installed on the host.
    [ "$(dpkg --print-foreign-architectures 2>/dev/null | grep -cx arm64)" = 1 ] || dpkg --add-architecture arm64
    apt-get update >/dev/null || exit 1
  else
    # CI path (self-hosted runner user): lists must already exist — root keeps them fresh; a cache
    # hit skips this entirely (the sysroot comes from the workflow's actions/cache artifact).
    [ "$(dpkg --print-foreign-architectures 2>/dev/null | grep -cx arm64)" = 1 ] \
      && ls /var/lib/apt/lists/*arm64*Packages* >/dev/null 2>&1 \
      || { echo "sysroot preparation needs root once (dpkg --add-architecture arm64 + apt-get update): rerun as root" >&2; exit 3; }
    echo "non-root prepare: reusing the host's arm64 apt lists (no apt-get update)" >&2
  fi
  mkdir -p "$debs"
  # Full dependency closure of the three link deps + the arm64 runtime libs qemu needs (libstdc++ for the C++ game).
  ( cd "$debs"
    apt-cache depends --recurse --no-recommends --no-suggests --no-conflicts --no-breaks --no-replaces --no-enhances \
      libsdl2-dev:arm64 liblua5.1-0-dev:arm64 libexpat1-dev:arm64 libstdc++6:arm64 libgcc-s1:arm64 \
      | grep -E '^[a-zA-Z0-9]' | sort -u >pkgs.txt
    skipped=0
    while read -r p; do
      apt-get download "$p" >/dev/null 2>&1 || { skipped=$((skipped + 1)); echo "  skipped (virtual/absent): $p" >&2; }
    done <pkgs.txt
    echo "debs: $(ls *.deb 2>/dev/null | wc -l) downloaded, $skipped skipped" >&2 )
  rm -rf "$sysroot"; mkdir -p "$sysroot"
  for d in "$debs"/*.deb; do dpkg -x "$d" "$sysroot"; done
  touch "$sysroot/.ja2n-sysroot-ok"
  echo "sysroot ready: $sysroot ($(du -sh "$sysroot" | cut -f1))"
fi
[ "$prepare_only" = 1 ] && { echo "prepare done"; exit 0; }

# ---- configure + build (same flags as scripts/build-linux.sh, plus the cross toolchain settings) ----
# pkg-config resolves sdl2 (and friends) from the arm64 sysroot only; find_path/find_library (expat, lua5.1)
# search CMAKE_FIND_ROOT_PATH = sysroot; programs (cmake, ninja, pkg-config) stay on the host (MODE_PROGRAM=NEVER).
# Debian's SDL2/SDL_config.h includes <SDL2/_real_SDL_config.h> from the multiarch triplet include dir, which a
# cross gcc does not search by default (native builds get it via /usr/include/<triplet>) — hence the -isystem.
[ -n "$jobs" ] || jobs=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)
# Consume variant definitions in order so the last one sets CMake and the output name.
remaining=$#
while [ "$remaining" -gt 0 ]; do
  arg=$1
  shift
  remaining=$((remaining - 1))
  if [ "$arg" = -D ] && [ "$remaining" -gt 0 ]; then
    case "$1" in
      JA2_UB=*|JA2_UB:*=*|JA2_PLUS_AI=*|JA2_PLUS_AI:*=*)
        arg="-D$1"
        shift
        remaining=$((remaining - 1))
        ;;
    esac
  fi
  if [ "$arg" = -U ] && [ "$remaining" -gt 0 ]; then
    case "$1" in
      JA2_UB|JA2_PLUS_AI)
        arg="-U$1"
        shift
        remaining=$((remaining - 1))
        ;;
    esac
  fi
  case "$arg" in
    -UJA2_UB) ub=OFF ;;
    -UJA2_PLUS_AI) plus_ai=OFF ;;
    -DJA2_UB=*|-DJA2_UB:*=*|-DJA2_PLUS_AI=*|-DJA2_PLUS_AI:*=*)
      case "${arg#*=}" in
        [Oo][Nn]|1|[Tt][Rr][Uu][Ee]|[Yy][Ee][Ss]|[Yy]) value=ON ;;
        [Oo][Ff][Ff]|0|[Ff][Aa][Ll][Ss][Ee]|[Nn][Oo]|[Nn]|''|[Ii][Gg][Nn][Oo][Rr][Ee]|[Nn][Oo][Tt][Ff][Oo][Uu][Nn][Dd]|*-[Nn][Oo][Tt][Ff][Oo][Uu][Nn][Dd]) value=OFF ;;
        *) echo "invalid variant option: $arg" >&2; exit 2 ;;
      esac
      case "$arg" in -DJA2_UB[=:]*) ub=$value ;; *) plus_ai=$value ;; esac
      ;;
    *) set -- "$@" "$arg" ;;
  esac
done
suffix=''
[ "$ub" = OFF ] || suffix=-ub
[ "$plus_ai" = OFF ] || suffix="$suffix-ai"
[ -n "$bdir" ] || bdir="build/cross/aarch64-$lang$suffix"
bin_name="ja2$suffix"
if command -v ccache >/dev/null 2>&1; then
  set -- -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache "$@"
else
  set -- -DCMAKE_C_COMPILER_LAUNCHER= -DCMAKE_CXX_COMPILER_LAUNCHER= "$@"
fi
# Debian's arm64 libSDL2 NEEDs libpulse.so.0 whose pa_* internals live in the private
# libpulsecommon-17.0.so under .../aarch64-linux-gnu/pulseaudio/ — ld's transitive-closure check
# (--no-allow-shlib-undefined) needs -rpath-link to find it; qemu needs the dir on LD_LIBRARY_PATH.
pulse_priv="$PWD/$sysroot/usr/lib/aarch64-linux-gnu/pulseaudio"
mkdir -p "$bdir"
cross_options="$(cd "$bdir" && pwd)/ja2-cross-options.cmake"
cat >"$cross_options" <<'EOF'
list(GET CMAKE_FIND_ROOT_PATH 0 ja2_sysroot)
add_compile_options("SHELL:-isystem \"${ja2_sysroot}/usr/include/aarch64-linux-gnu\"")
set(ja2_pulse_dir "${ja2_sysroot}/usr/lib/aarch64-linux-gnu/pulseaudio")
if(IS_DIRECTORY "${ja2_pulse_dir}")
  add_link_options("SHELL:-Xlinker -rpath-link -Xlinker \"${ja2_pulse_dir}\"")
endif()
EOF
PKG_CONFIG_SYSROOT_DIR="$PWD/$sysroot" \
PKG_CONFIG_LIBDIR="$PWD/$sysroot/usr/lib/aarch64-linux-gnu/pkgconfig:$PWD/$sysroot/usr/share/pkgconfig:$PWD/$sysroot/usr/lib/pkgconfig" \
cmake -S . -B "$bdir" -G Ninja \
  -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=aarch64 \
  -DCMAKE_C_COMPILER=${cross}-gcc -DCMAKE_CXX_COMPILER=${cross}-g++ \
  -DCMAKE_C_FLAGS= -DCMAKE_CXX_FLAGS= -DCMAKE_EXE_LINKER_FLAGS= \
  -DCMAKE_PROJECT_ja2native_INCLUDE="$cross_options" \
  -DCMAKE_FIND_ROOT_PATH="$PWD/$sysroot" \
  -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
  -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=ONLY \
  -DCMAKE_BUILD_TYPE="$type" -DJA2_LANGUAGE="$define" "$@" \
  -DJA2_UB="$ub" -DJA2_PLUS_AI="$plus_ai" || exit 1
cmake --build "$bdir" -j "$jobs" || exit 1

# ---- verify: ELF AArch64 + qemu-user smoke test (build-linux.sh equivalent: ./ja2 --version) ----
machine=$(readelf -h "$bdir/$bin_name" | sed -n 's/.*Machine:[[:space:]]*//p')
[ "$machine" = "AArch64" ] || { echo "not an AArch64 binary (Machine: $machine)" >&2; exit 1; }
if [ "$no_run" != 1 ] && [ "$have_qemu" = 1 ]; then
  LD_LIBRARY_PATH="$PWD/$sysroot/usr/lib/aarch64-linux-gnu:$PWD/$sysroot/usr/lib:$PWD/$sysroot/lib/aarch64-linux-gnu:$pulse_priv:/usr/aarch64-linux-gnu/lib" \
    qemu-aarch64 -L "$sysroot" -L /usr/aarch64-linux-gnu "$bdir/$bin_name" --version >/dev/null \
    || { echo "binary does not run under qemu-aarch64: $bdir/$bin_name --version" >&2; exit 1; }
  echo "qemu smoke ok: $bin_name --version (aarch64 under qemu-user)"
fi
echo "cross build ok: $bdir/$bin_name (aarch64, $lang, $type)"
