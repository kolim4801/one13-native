#!/bin/sh
# Builds all 4 pure C11 installer & campaign launcher binaries (ja2n-install, ja2n-campaign,
# ja2-setup-gui, ja2-campaign-gui) with ZERO C++ runtime / Python / 7-Zip dependencies.
# Usage: scripts/build-installer-c.sh --target linux-x86_64|linux-aarch64|win64|macos-arm64 --out DIR [--version V] [--cc CC] [--sdl2-inc DIR] [--sdl2-lib VAL] [--sysroot DIR]
set -eu
cd "$(dirname "$0")/.."

target='' ver='1.7.4' out='' cc='' sdl2_inc='' sdl2_lib='' sysroot=''
while [ $# -gt 0 ]; do
  case "$1" in
    --target) target=${2:?}; shift 2 ;;
    --version) ver=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --cc) cc=${2:?}; shift 2 ;;
    --sdl2-inc) sdl2_inc=${2:?}; shift 2 ;;
    --sdl2-lib) sdl2_lib=${2:?}; shift 2 ;;
    --sysroot) sysroot=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,4p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done

case "$target" in
  x86_64) target=linux-x86_64 ;;
  aarch64) target=linux-aarch64 ;;
  linux-x86_64|linux-aarch64|win64|macos-arm64) ;;
  *) echo "usage: $0 --target linux-x86_64|linux-aarch64|win64|macos-arm64 --out DIR" >&2; exit 2 ;;
esac
[ -n "$out" ] || { echo "missing --out DIR" >&2; exit 2; }
mkdir -p "$out"
sh scripts/embed-glsl.sh Shaders/xbr/xbr-lv2-noblend.glsl "$out/xbr-lv2-noblend.inc"

COMMON_MOD="installer/c/ja2c_iov.c installer/c/ja2c_hash.c installer/c/ja2c_fs.c installer/c/ja2c_dir.c installer/c/ja2c_proc.c installer/c/ja2c_json.c installer/c/ja2c_ini.c installer/c/ja2c_inflate.c installer/c/ja2c_zip.c installer/c/ja2c_slf.c installer/c/ja2c_http.c installer/c/ja2c_mod.c installer/c/ja2c_mod_inst.c"
INST_CORE="$COMMON_MOD installer/c/ja2c_detect.c installer/c/ja2c_verify.c installer/c/ja2c_copy.c installer/c/ja2c_imp_ub.c installer/c/ja2c_shortcuts.c installer/c/ja2c_install.c"
CAMP_CORE="$COMMON_MOD installer/c/ja2c_campaign_resolution.c installer/c/ja2c_campaign_prefs.c installer/c/ja2c_campaign_vfs.c installer/c/ja2c_campaign.c"
CAMP_GUI_CORE="$INST_CORE installer/c/ja2c_campaign_resolution.c installer/c/ja2c_campaign_prefs.c installer/c/ja2c_campaign_vfs.c installer/c/ja2c_campaign.c"

CFLAGS="-std=c11 -O2 -Wall -Wextra -Werror -Iinstaller/c"
GUI_EXTRA=''
MATH_L=''
STRIP_BIN='strip'
EXE=''

case "$target" in
  linux-x86_64|linux-aarch64)
    MATH_L='-lm'
    expat_lib=''
    if [ "$target" = linux-aarch64 ] && { [ "$(uname -sm)" != 'Linux aarch64' ] || [ -n "$sysroot" ]; }; then
      [ -n "$cc" ] || cc=aarch64-linux-gnu-gcc
      STRIP_BIN=aarch64-linux-gnu-strip
      [ -n "$sysroot" ] || sysroot="$PWD/build/cross/aarch64-sysroot"
      [ -e "$sysroot/.ja2n-sysroot-ok" ] || sh scripts/build-cross-aarch64.sh --prepare-deps-only
      expat_lib="$sysroot/usr/lib/aarch64-linux-gnu/libexpat.a"
      CFLAGS="$CFLAGS -idirafter $sysroot/usr/include"
      if [ -n "$sdl2_inc" ]; then SDL_C="-I$sdl2_inc"; else SDL_C="-isystem $sysroot/usr/include/aarch64-linux-gnu -isystem $sysroot/usr/include/SDL2"; fi
      if [ -n "$sdl2_lib" ]; then SDL_L="$sdl2_lib"; else SDL_L="-L$sysroot/usr/lib/aarch64-linux-gnu -Wl,-rpath-link,$sysroot/usr/lib/aarch64-linux-gnu:$sysroot/usr/lib/aarch64-linux-gnu/pulseaudio -lSDL2"; fi
    else
      [ -n "$cc" ] || cc=${CC:-gcc}
      if [ -n "$sdl2_inc" ]; then SDL_C="-I$sdl2_inc"; else SDL_C=$(pkg-config --cflags sdl2); fi
      if [ -n "$sdl2_lib" ]; then SDL_L="$sdl2_lib"; else SDL_L=$(pkg-config --libs sdl2); fi
    fi
    ;;
  win64)
    [ -n "$cc" ] || cc=x86_64-w64-mingw32-gcc-posix
    STRIP_BIN=x86_64-w64-mingw32-strip
    EXE='.exe'
    deps=${JA2N_WIN64_DEPS:-${TMPDIR:-/tmp}/ja2-win64-deps}
    expat_lib="$deps/expat-install/lib/libexpat.a"
    CFLAGS="$CFLAGS -DXML_STATIC -I$deps/expat-install/include"
    sroot="$deps/sdl2-unpack/SDL2-2.30.11/x86_64-w64-mingw32"
    [ -n "$sdl2_inc" ] || sdl2_inc="$sroot/include/SDL2"
    [ -n "$sdl2_lib" ] || sdl2_lib="$sroot/lib/libSDL2.dll.a"
    SDL_C="-I$sdl2_inc"
    SDL_L="$sdl2_lib -lwinmm -limm32 -lole32 -luuid -lversion -lsetupapi -lgdi32 -luser32 -lkernel32 -lshell32"
    [ ! -f "$sroot/bin/SDL2.dll" ] || cp -f "$sroot/bin/SDL2.dll" "$out/SDL2.dll"
    ;;
  macos-arm64)
    if [ -z "$cc" ]; then
      for n in 16 15 14 13 12; do
        if command -v "gcc-$n" >/dev/null 2>&1; then cc=$(command -v "gcc-$n"); break; fi
      done
    fi
    [ -n "$cc" ] || { echo "Homebrew GNU gcc not found for macOS pure C11 build" >&2; exit 3; }
    case "$("$cc" --version 2>/dev/null | head -n 1)" in
      *clang*) echo "refusing Apple Clang ($cc): GNU GCC is required" >&2; exit 1 ;;
    esac
    expat_prefix=$(brew --prefix expat)
    expat_lib="$expat_prefix/lib/libexpat.a"
    CFLAGS="$CFLAGS -I$expat_prefix/include"
    GUI_EXTRA="-DSDL_MAIN_HANDLED"
    [ -n "$sdl2_inc" ] || sdl2_inc="$(pkg-config --variable=includedir sdl2)/SDL2"
    [ -n "$sdl2_lib" ] || sdl2_lib="$(pkg-config --variable=libdir sdl2)/libSDL2.dylib"
    SDL_C="-I$sdl2_inc"
    SDL_L="$sdl2_lib"
    ;;
esac
[ -n "$expat_lib" ] || expat_lib=$("$cc" -print-file-name=libexpat.a)
[ -f "$expat_lib" ] || { echo "Missing static Expat for $target" >&2; exit 1; }

# shellcheck disable=SC2086
"$cc" $CFLAGS "-DJA2N_VERSION=\"$ver\"" $INST_CORE installer/c/ja2n_install_cli.c "$expat_lib" $MATH_L -o "$out/ja2n-install$EXE"
# shellcheck disable=SC2086
"$cc" $CFLAGS "-DJA2N_VERSION=\"$ver\"" $CAMP_CORE installer/c/ja2n_campaign_cli.c "$expat_lib" $MATH_L -o "$out/ja2n-campaign$EXE"
# shellcheck disable=SC2086
"$cc" $CFLAGS "-DJA2N_VERSION=\"$ver\"" $GUI_EXTRA $SDL_C $INST_CORE installer/c/ja2c_ui.c installer/c/ja2_setup_gui.c $SDL_L "$expat_lib" $MATH_L -o "$out/ja2-setup-gui$EXE"
# shellcheck disable=SC2086
"$cc" $CFLAGS "-DJA2N_VERSION=\"$ver\"" $GUI_EXTRA $SDL_C $CAMP_GUI_CORE installer/c/ja2c_ui.c -Isrc/platform -I"$out" installer/c/ja2_campaign_gui.c src/platform/xbr_gl.c $SDL_L "$expat_lib" $MATH_L -o "$out/ja2-campaign-gui$EXE"

rm -f "$out/xbr-lv2-noblend.inc"
for name in ja2n-install ja2n-campaign ja2-setup-gui ja2-campaign-gui; do
  b="$out/$name$EXE"
  case "$target" in
    macos-arm64)
      strip -S "$b" 2>/dev/null || true
      libs=$(otool -L "$b")
      if printf '%s\n' "$libs" | grep -qiE 'libstdc\+\+|libc\+\+|libgcc'; then
        echo "$b links unexpected C++ runtime" >&2
        exit 1
      fi
      ;;
    win64)
      "$STRIP_BIN" "$b"
      imports=$(x86_64-w64-mingw32-objdump -p "$b")
      bad=$(printf '%s\n' "$imports" | sed -n 's/.*DLL Name: //p' | grep -viE '^(KERNEL32|USER32|GDI32|WINMM|ADVAPI32|SHELL32|ole32|OLEAUT32|IMM32|SETUPAPI|VERSION|msvcrt|api-ms-win-.*|SDL2)\.dll$' || true)
      [ -z "$bad" ] || { echo "$b imports unexpected DLLs: $bad" >&2; exit 1; }
      ;;
    linux-*)
      "$STRIP_BIN" "$b"
      dynamic=$(readelf -d "$b")
      extra=$(printf '%s\n' "$dynamic" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p' | grep -vE '^(libc\.so\.6|libm\.so\.6|ld-linux-(x86-64|aarch64)\.so\.[12]|libSDL2-2\.0\.so\.0)$' || true)
      [ -z "$extra" ] || { echo "$b needs unexpected shared libraries: $extra" >&2; exit 1; }
      ;;
  esac
done

echo "Built pure C11 installer binaries for $target in $out"
