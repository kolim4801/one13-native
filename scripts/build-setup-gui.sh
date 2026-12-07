#!/bin/sh
# Builds the SDL2 setup wizard (installer/ja2_online_setup_gui.cpp) as bin/ja2-setup-gui for the release packages.
# libstdc++/libgcc are linked statically, so the wizard needs only glibc and libSDL2-2.0.so.0 on the target.
# Usage: scripts/build-setup-gui.sh --arch x86_64|aarch64 --version V --out DIR
#   aarch64 cross-builds with aarch64-linux-gnu-g++ against build/cross/aarch64-sysroot (scripts/build-cross-aarch64.sh
#   --prepare-deps-only creates it). Exit 0 ok, 1 failed, 2 usage.
set -eu
cd "$(dirname "$0")/.."
arch='' ver='' out=''
while [ $# -gt 0 ]; do
  case "$1" in
    --arch) arch=${2:?}; shift 2 ;;
    --version) ver=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,6p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
[ -n "$arch" ] && [ -n "$ver" ] && [ -n "$out" ] || { echo "usage: $0 --arch x86_64|aarch64 --version V --out DIR" >&2; exit 2; }
mkdir -p "$out"
set -- -O2 -std=c++17 -pthread "-DJA2N_VERSION=\"$ver\""
case "$arch" in
  x86_64)
    pkg-config --exists sdl2
    sdl_inc=$(pkg-config --variable=includedir sdl2)
    sdl_lib=$(pkg-config --variable=libdir sdl2)
    g++ "$@" -D_REENTRANT -I"$sdl_inc/SDL2" installer/ja2_online_setup_gui.cpp -L"$sdl_lib" -lSDL2 -static-libstdc++ -static-libgcc \
      -o "$out/ja2-setup-gui"
    g++ "$@" -D_REENTRANT -I"$sdl_inc/SDL2" installer/ja2_campaign_selector_gui.cpp -L"$sdl_lib" -lSDL2 -static-libstdc++ -static-libgcc \
      -o "$out/ja2-campaign-gui" ;;
  aarch64)
    s=$PWD/build/cross/aarch64-sysroot
    [ -e "$s/.ja2n-sysroot-ok" ] || { echo "no arm64 sysroot: run sudo scripts/build-cross-aarch64.sh --prepare-deps-only" >&2; exit 1; }
    # SDL2 by file path, not -L<sysroot>: the sysroot's libm.so linker script names absolute /lib paths
    aarch64-linux-gnu-g++ "$@" -march=armv8-a -mtune=cortex-a35 -isystem "$s/usr/include" -isystem "$s/usr/include/aarch64-linux-gnu" \
      -D_REENTRANT -I"$s/usr/include/SDL2" installer/ja2_online_setup_gui.cpp \
      -Wl,-rpath-link,"$s/usr/lib/aarch64-linux-gnu" -Wl,-rpath-link,"$s/usr/lib/aarch64-linux-gnu/pulseaudio" \
      -Wl,-rpath-link,"$s/lib/aarch64-linux-gnu" "$s/usr/lib/aarch64-linux-gnu/libSDL2.so" -static-libstdc++ -static-libgcc -o "$out/ja2-setup-gui"
    aarch64-linux-gnu-g++ "$@" -march=armv8-a -mtune=cortex-a35 -isystem "$s/usr/include" -isystem "$s/usr/include/aarch64-linux-gnu" \
      -D_REENTRANT -I"$s/usr/include/SDL2" installer/ja2_campaign_selector_gui.cpp \
      -Wl,-rpath-link,"$s/usr/lib/aarch64-linux-gnu" -Wl,-rpath-link,"$s/usr/lib/aarch64-linux-gnu/pulseaudio" \
      -Wl,-rpath-link,"$s/lib/aarch64-linux-gnu" "$s/usr/lib/aarch64-linux-gnu/libSDL2.so" -static-libstdc++ -static-libgcc -o "$out/ja2-campaign-gui" ;;
  *) echo "unsupported arch: $arch" >&2; exit 2 ;;
esac
strip "$out/ja2-setup-gui" 2>/dev/null || aarch64-linux-gnu-strip "$out/ja2-setup-gui" 2>/dev/null || true
strip "$out/ja2-campaign-gui" 2>/dev/null || aarch64-linux-gnu-strip "$out/ja2-campaign-gui" 2>/dev/null || true
echo "built $out/ja2-setup-gui ($arch, v$ver)"
