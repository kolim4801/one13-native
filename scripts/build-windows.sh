#!/bin/sh
# Cross-compile Windows x86_64 release builds (Light + optional Full Offline All-Mods) on Linux using
# MinGW-w64 + static Lua 5.1.5 + static Expat + MinGW SDL2 + pure C11 installers/GUIs + NSIS.
# Usage: scripts/build-windows.sh [--version V] [--out DIR] [--langs "en de fr pl ru"] [--mods-dir DIR] [--hud-atlas ZIP] [--legion2-languages ZIP] [--reuse-engines]
set -eu
cd "$(dirname "$0")/.."

ver='' out=dist langs='en de fr pl ru' mods_dir='' hud_atlas='' hud_atlas_name='' reuse_engines=0
legion2_languages='' legion2_languages_name=''
while [ $# -gt 0 ]; do
  case "$1" in
    --version) ver=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --langs) langs=${2?}; shift 2 ;;
    --mods-dir) mods_dir=${2:?}; shift 2 ;;
    --hud-atlas) hud_atlas=${2:?}; shift 2 ;;
    --legion2-languages) legion2_languages=${2:?}; shift 2 ;;
    --reuse-engines) reuse_engines=1; shift ;;
    -h|--help) sed -n '2,4p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
case "$langs" in
  *[![:space:]]*) ;;
  *) echo "at least one language is required (--langs)" >&2; exit 2 ;;
esac
for ini in Ja2_Options.INI Skills_Settings.INI; do
  [ -f "installer/plus_ai/$ini" ] || { echo "missing installer/plus_ai/$ini" >&2; exit 1; }
done
[ -f installer/gamecontrollerdb.txt ] || { echo "missing installer/gamecontrollerdb.txt" >&2; exit 1; }
[ -n "$ver" ] || ver=$(git describe --always --dirty 2>/dev/null || echo 1.6.2)
case "$out" in /*) ;; *) out="$PWD/$out" ;; esac
[ -z "$mods_dir" ] || case "$mods_dir" in /*) ;; *) mods_dir="$PWD/$mods_dir" ;; esac
if [ -n "$hud_atlas" ]; then
  case "$hud_atlas" in /*) ;; *) hud_atlas="$PWD/$hud_atlas" ;; esac
  hud_atlas_name=$(sh scripts/check-hud-atlas.sh "$hud_atlas")
fi
if [ -n "$legion2_languages" ]; then
  case "$legion2_languages" in /*) ;; *) legion2_languages="$PWD/$legion2_languages" ;; esac
  legion2_languages_name=$(sh scripts/check-staged-mod.sh legion2-languages "$legion2_languages")
fi

CC_WIN=x86_64-w64-mingw32-gcc-posix
CXX_WIN=x86_64-w64-mingw32-g++-posix
STRIP_WIN=x86_64-w64-mingw32-strip
OBJDUMP_WIN=x86_64-w64-mingw32-objdump
AR_WIN=x86_64-w64-mingw32-ar
RANLIB_WIN=x86_64-w64-mingw32-ranlib

for tool in "$CC_WIN" "$CXX_WIN" "$STRIP_WIN" "$OBJDUMP_WIN" cmake ninja makensis zip unzip curl tar; do
  command -v "$tool" >/dev/null 2>&1 || { echo "missing tool: $tool" >&2; exit 3; }
done

deps=${JA2N_WIN64_DEPS:-${TMPDIR:-/tmp}/ja2-win64-deps}
mkdir -p "$deps"

# 1. Static Lua 5.1.5 for win64
if [ ! -f "$deps/lua-5.1.5/src/liblua5.1.a" ]; then
  echo "Cross-building static Lua 5.1.5 for win64..."
  [ -f "$deps/lua-5.1.5.tar.gz" ] || curl -fL -sS "https://www.lua.org/ftp/lua-5.1.5.tar.gz" -o "$deps/lua-5.1.5.tar.gz"
  rm -rf "$deps/lua-5.1.5"
  tar xzf "$deps/lua-5.1.5.tar.gz" -C "$deps"
  make -C "$deps/lua-5.1.5/src" liblua.a CC="$CC_WIN" AR="$AR_WIN rcu" RANLIB="$RANLIB_WIN" MYCFLAGS="-O2" -j"$(nproc)"
  cp -f "$deps/lua-5.1.5/src/liblua.a" "$deps/lua-5.1.5/src/liblua5.1.a"
fi
LUA_INC="$deps/lua-5.1.5/src"
LUA_LIB="$deps/lua-5.1.5/src/liblua5.1.a"

# 2. Static Expat for win64
EXPAT_VER=2.6.4
if [ ! -f "$deps/expat-install/lib/libexpat.a" ]; then
  echo "Cross-building static Expat $EXPAT_VER for win64..."
  [ -f "$deps/expat-$EXPAT_VER.tar.gz" ] || curl -fL -sS "https://github.com/libexpat/libexpat/releases/download/R_2_6_4/expat-$EXPAT_VER.tar.gz" -o "$deps/expat-$EXPAT_VER.tar.gz"
  rm -rf "$deps/expat-$EXPAT_VER" "$deps/expat-build" "$deps/expat-install"
  tar xzf "$deps/expat-$EXPAT_VER.tar.gz" -C "$deps"
  cmake -S "$deps/expat-$EXPAT_VER" -B "$deps/expat-build" -G Ninja \
    -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=AMD64 \
    -DCMAKE_C_COMPILER="$CC_WIN" -DCMAKE_CXX_COMPILER="$CXX_WIN" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$deps/expat-install" \
    -DEXPAT_SHARED_LIBS=OFF -DEXPAT_BUILD_EXAMPLES=OFF -DEXPAT_BUILD_TESTS=OFF -DEXPAT_BUILD_TOOLS=OFF \
    -DEXPAT_BUILD_DOCS=OFF -DEXPAT_BUILD_PKGCONFIG=OFF -DCMAKE_C_FLAGS="-DXML_STATIC"
  cmake --build "$deps/expat-build" -j"$(nproc)"
  cmake --install "$deps/expat-build"
fi
EXPAT_INC="$deps/expat-install/include"
EXPAT_LIB="$deps/expat-install/lib/libexpat.a"

# 3. Official MinGW SDL2 2.30.11 x86_64
SDL2_VER=2.30.11
if [ ! -f "$deps/sdl2-unpack/SDL2-$SDL2_VER/x86_64-w64-mingw32/bin/SDL2.dll" ]; then
  echo "Fetching official MinGW SDL2-$SDL2_VER..."
  [ -f "$deps/SDL2-devel-$SDL2_VER-mingw.tar.gz" ] || curl -fL -sS "https://github.com/libsdl-org/SDL/releases/download/release-$SDL2_VER/SDL2-devel-$SDL2_VER-mingw.tar.gz" -o "$deps/SDL2-devel-$SDL2_VER-mingw.tar.gz"
  rm -rf "$deps/sdl2-unpack" && mkdir -p "$deps/sdl2-unpack"
  tar xzf "$deps/SDL2-devel-$SDL2_VER-mingw.tar.gz" -C "$deps/sdl2-unpack"
fi
SDL2_ROOT="$deps/sdl2-unpack/SDL2-$SDL2_VER/x86_64-w64-mingw32"
SDL2_INC="$SDL2_ROOT/include"
SDL2_IMPLIB="$SDL2_ROOT/lib/libSDL2.dll.a"
SDL2_DLL="$SDL2_ROOT/bin/SDL2.dll"

tc="$deps/mingw-win64-toolchain.cmake"
cat >"$tc" <<EOF
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64)
set(CMAKE_C_COMPILER $CC_WIN)
set(CMAKE_CXX_COMPILER $CXX_WIN)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)
set(CMAKE_FIND_ROOT_PATH $SDL2_ROOT $deps/expat-install)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
EOF

stage="$PWD/build/release-stage-win64"
build_win64_engine() (
  bdir=$1 exe=$2 output=$3 def=$4 ub=$5 plus_ai=$6 editor=$7
  shift 7
  cmake -S . -B "$bdir" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$tc" \
    -DCMAKE_BUILD_TYPE=Release \
    -DJA2_LANGUAGE="$def" -DJA2_STATIC_DEPS=ON -DJA2_UB="$ub" -DJA2_PLUS_AI="$plus_ai" -DJA2_EDITOR="$editor" \
    -DJA2_LUA51_INCLUDE_DIR="$LUA_INC" -DJA2_LUA51_LIBRARY="$LUA_LIB" \
    -DJA2_EXPAT_INCLUDE_DIRS="$EXPAT_INC" -DJA2_EXPAT_LIBRARIES="$EXPAT_LIB" \
    -DJA2_SDL2_INCLUDE_DIRS="$SDL2_INC/SDL2" -DJA2_SDL2_LIBRARIES="$SDL2_IMPLIB" "$@"
  cmake --build "$bdir" -j "$jobs"
  cp -f "$bdir/$exe.exe" "$stage/bin/$output.exe"
  "$STRIP_WIN" "$stage/bin/$output.exe"
)

if [ "$reuse_engines" = 1 ]; then
  mkdir -p "$stage/bin"
  for l in $langs; do
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      [ -f "$stage/bin/$exe-$l.exe" ] || { echo "missing prebuilt engine $stage/bin/$exe-$l.exe for --reuse-engines" >&2; exit 1; }
    done
  done
  [ -f "$stage/bin/ja2-aimnas-editor.exe" ] || { echo "missing prebuilt AIMNAS editor for --reuse-engines" >&2; exit 1; }
  echo "Reusing prebuilt Windows engine binaries in $stage/bin"
else
  rm -rf "$stage" && mkdir -p "$stage/bin"
  jobs=$(nproc 2>/dev/null || echo 8)
  set --
  if command -v ccache >/dev/null 2>&1; then
    set -- -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
  else
    set -- -DCMAKE_C_COMPILER_LAUNCHER= -DCMAKE_CXX_COMPILER_LAUNCHER=
  fi

  for l in $langs; do
    case "$l" in
      en) def=ENGLISH ;; de) def=GERMAN ;; fr) def=FRENCH ;; pl) def=POLISH ;; ru) def=RUSSIAN ;;
      *) echo "bad lang: $l" >&2; exit 2 ;;
    esac
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      ub=OFF plus_ai=OFF
      case "$exe" in ja2-ub*) ub=ON ;; esac
      case "$exe" in *-ai) plus_ai=ON ;; esac
      bdir="${JA2N_WIN64_BUILD_ROOT:-${TMPDIR:-/tmp}}/ja2-win64-build-$l${exe#ja2}"
      build_win64_engine "$bdir" "$exe" "$exe-$l" "$def" "$ub" "$plus_ai" OFF "$@"
    done
  done
  bdir="${JA2N_WIN64_BUILD_ROOT:-${TMPDIR:-/tmp}}/ja2-win64-build-aimnas-editor"
  build_win64_engine "$bdir" ja2 ja2-aimnas-editor ENGLISH OFF OFF ON "$@"
fi

# Cross-compile pure C11 installer CLIs and GUIs
sh scripts/build-installer-c.sh --target win64 --version "$ver" --out "$stage/bin" \
  --cc "$CC_WIN" --sdl2-inc "$SDL2_INC/SDL2" --sdl2-lib "$SDL2_IMPLIB"
cp -f "$SDL2_DLL" "$stage/bin/SDL2.dll"

# Gate all staged .exe files
for exe in "$stage"/bin/*.exe; do
  imports=$("$OBJDUMP_WIN" -p "$exe")
  bad=$(printf '%s\n' "$imports" | sed -n 's/.*DLL Name: //p' | grep -viE '^(KERNEL32|USER32|GDI32|WINMM|ADVAPI32|SHELL32|ole32|OLEAUT32|IMM32|SETUPAPI|VERSION|msvcrt|api-ms-win-.*|SDL2)\.dll$' || true)
  [ -z "$bad" ] || { echo "$exe imports unexpected DLLs: $bad" >&2; exit 1; }
  echo "Verified DLL imports clean: $(basename "$exe")"
done

mkdir -p "$stage/installer" "$stage/manifests" "$stage/docs/third-party" "$stage/src/ext/VFS" "$stage/src/ext/libpng" "$stage/src/ext/libsmacker" "$stage/src/ext/libbinkdec" "$stage/src/ext/zlib" "$stage/src/ext/VFS/ext/7z/doc"
cp -r installer/manifests installer/preset installer/custom_imp_faces installer/plus_ai installer/win64 "$stage/installer/"
cp -f installer/gamecontrollerdb.txt "$stage/installer/"
mkdir -p "$stage/tools"
cp -f tools/unified-item-pool.py tools/ub-sector-audit.py \
  tools/metavira-to-113.py tools/aimnas-bigmap-complete.py "$stage/tools/"
cp -r manifests/lang "$stage/manifests/"
cp -f README.md CREDITS.md CHANGELOG.md LICENSE LICENSES.md LEGAL.md "$stage/"
mkdir -p "$stage/Shaders/xbr"
cp -f Shaders/xbr/xbr-lv2-noblend.glsl "$stage/Shaders/xbr/"
cp -f docs/user-guide.md "$stage/docs/"
cp -f docs/third-party/* "$stage/docs/third-party/"
cp -f src/ext/VFS/COPYING "$stage/src/ext/VFS/"
cp -f src/ext/libpng/LICENSE "$stage/src/ext/libpng/"
cp -f src/ext/libsmacker/COPYING "$stage/src/ext/libsmacker/"
cp -f src/ext/libbinkdec/COPYING "$stage/src/ext/libbinkdec/"
cp -f src/ext/zlib/README "$stage/src/ext/zlib/"
cp -f src/ext/VFS/ext/7z/doc/lzma.txt "$stage/src/ext/VFS/ext/7z/doc/"
printf "%s win64\n" "$ver" > "$stage/VERSION"

cat >"$stage/SETUP-WINDOWS.txt" <<EOF
Jagged Alliance 2: Arulco Revisited — Windows 64-Bit Port (v$ver)
==================================================================

1. Double-click bin\\ja2-setup-gui.exe (or Install-JA2.bat in the Full Offline pack).
2. Point the Setup Wizard at your Jagged Alliance 2 folder or GOG installer (.exe).
3. Click Install, then Finish & Launch to play all 27 campaigns!
   Full mod and engine credits are in CREDITS.md.
EOF

mkdir -p "$out"
name="ja2-native-port-$ver-win64"

# Light portable .zip
(
  zip_tmp=$(mktemp "$out/.$name.zip.XXXXXX")
  trap 'rm -f "$zip_tmp"' EXIT
  trap 'exit 1' HUP INT TERM
  cd "$PWD/build"
  rm -rf "$name"
  cp -a release-stage-win64 "$name"
  if [ -n "$hud_atlas" ]; then
    mkdir -p "$name/mods"
    cp "$hud_atlas" "$name/mods/$hud_atlas_name"
  fi
  if [ -n "$legion2_languages" ]; then
    mkdir -p "$name/mods"
    cp "$legion2_languages" "$name/mods/$legion2_languages_name"
  fi
  zip -qr - "$name" >"$zip_tmp"
  rm -rf "$name"
  unzip -tqq "$zip_tmp"
  chmod 644 "$zip_tmp"
  mv -f "$zip_tmp" "$out/$name.zip"
)
(cd "$out" && sha256sum "$name.zip" > "$name.zip.sha256")

# Optional Full Offline All-Mods ZIP64 (store-only -0 so 4.23 GiB verified mods pack fast)
if [ -n "$mods_dir" ]; then
  full_name="$name-all-mods"
  (
    zip_tmp=$(mktemp "$out/.$full_name.zip.XXXXXX")
    trap 'rm -f "$zip_tmp"' EXIT
    trap 'exit 1' HUP INT TERM
    cd "$PWD/build"
    rm -rf "$full_name"
    cp -al release-stage-win64 "$full_name" 2>/dev/null || cp -a release-stage-win64 "$full_name"
    mkdir -p "$full_name/mods"
    if [ -n "$hud_atlas" ]; then
      cp "$hud_atlas" "$full_name/mods/$hud_atlas_name"
    fi
    if [ -n "$legion2_languages" ]; then
      cp "$legion2_languages" "$full_name/mods/$legion2_languages_name"
    fi
    python3 - "$PWD/../installer/manifests/components.json" "$mods_dir" "$full_name/mods" <<'PY'
import hashlib, json, os, shutil, sys
comp_file, src_dir, dst_dir = sys.argv[1:4]
doc = json.load(open(comp_file, encoding='utf-8'))
def sha256_file(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for chunk in iter(lambda: f.read(4 * 1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()
for c in doc.get('components', []):
    arc = c.get('download_archive') or c.get('archive')
    if not arc:
        continue
    if c.get('id') in ('hud-scenery', 'legion2-languages') and os.path.isfile(os.path.join(dst_dir, arc)):
        continue
    src = os.path.join(src_dir, arc)
    sz = c.get('download_size') or c.get('size') or 0
    sha = (c.get('download_sha256') or c.get('sha256') or '').lower()
    if not os.path.isfile(src) or (sz and os.path.getsize(src) != sz):
        sys.exit('missing or size-mismatched mod archive: %s' % src)
    if sha and sha256_file(src) != sha:
        sys.exit('sha256-mismatched mod archive: %s' % src)
    dst = os.path.join(dst_dir, arc)
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)
PY
    printf '@echo off\r\nsetlocal\r\nset "JA2_PKG_DIR=%%~dp0"\r\n"%%~dp0bin\\ja2-setup-gui.exe" %%*\r\n' >"$full_name/Install-JA2.bat"
    zip -0 -qr - "$full_name" >"$zip_tmp"
    rm -rf "$full_name"
    chmod 644 "$zip_tmp"
    mv -f "$zip_tmp" "$out/$full_name.zip"
  )
  (cd "$out" && sha256sum "$full_name.zip" > "$full_name.zip.sha256")
fi

# Build NSIS Setup Wizard .exe
(
  cd "$stage"
  files=$(find tools -type f)
  dirs=$(find tools -depth -type d)
  {
    printf '%s\n' "$files" | sed '/^$/d; s/\$/$$/g; s|/|\\|g; s|^|  Delete "$INSTDIR\\|; s|$|"|'
    printf '%s\n' "$dirs" | sed 's/\$/$$/g; s|/|\\|g; s|^|  RMDir "$INSTDIR\\|; s|$|"|'
  } > tools-uninstall.nsh
)
set -- -V2 -DJA2N_VERSION="$ver" -DJA2N_STAGE="$stage" -DJA2N_OUT_EXE="$out/$name-setup.exe"
if [ -n "$hud_atlas" ]; then
  set -- "$@" -DJA2N_HUD_ATLAS="$hud_atlas" -DJA2N_HUD_ATLAS_NAME="$hud_atlas_name"
fi
if [ -n "$legion2_languages" ]; then
  set -- "$@" -DJA2N_LEGION2_LANGUAGES="$legion2_languages" -DJA2N_LEGION2_LANGUAGES_NAME="$legion2_languages_name"
fi
makensis "$@" installer/win64/ja2-installer.nsi
(cd "$out" && sha256sum "$name-setup.exe" > "$name-setup.exe.sha256")

ls -lh "$out/$name"*
