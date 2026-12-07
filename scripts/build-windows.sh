#!/bin/sh
# Cross-compile Windows x86_64 release builds (v1.0.2+) on Linux using MinGW-w64 POSIX-threads GCC
# (x86_64-w64-mingw32-g++-posix) + static Lua 5.1.5 + static Expat + official MinGW SDL2 + NSIS.
# Outputs: ja2-native-port-<ver>-win64.zip and ja2-native-port-<ver>-win64-setup.exe (+ .sha256).
# Usage: scripts/build-windows.sh [--version V] [--out DIR] [--langs "en de fr pl ru"]
set -eu
cd "$(dirname "$0")/.."

ver='' out=dist langs='en de fr pl ru'
while [ $# -gt 0 ]; do
  case "$1" in
    --version) ver=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --langs) langs=${2?}; shift 2 ;;
    -h|--help) sed -n '2,5p' "$0"; exit 0 ;;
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
[ -n "$ver" ] || ver=$(git describe --always --dirty 2>/dev/null || echo 1.4.0)
case "$out" in /*) ;; *) out="$PWD/$out" ;; esac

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

# Toolchain file for clean MinGW cross-build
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
    cmake -S . -B "$bdir" -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE="$tc" \
      -DCMAKE_BUILD_TYPE=Release \
      -DJA2_LANGUAGE="$def" -DJA2_STATIC_DEPS=ON -DJA2_UB="$ub" -DJA2_PLUS_AI="$plus_ai" \
      -DJA2_LUA51_INCLUDE_DIR="$LUA_INC" -DJA2_LUA51_LIBRARY="$LUA_LIB" \
      -DJA2_EXPAT_INCLUDE_DIRS="$EXPAT_INC" -DJA2_EXPAT_LIBRARIES="$EXPAT_LIB" \
      -DJA2_SDL2_INCLUDE_DIRS="$SDL2_INC/SDL2" -DJA2_SDL2_LIBRARIES="$SDL2_IMPLIB" "$@"
    cmake --build "$bdir" -j "$jobs"
    cp -f "$bdir/$exe.exe" "$stage/bin/$exe-$l.exe"
    "$STRIP_WIN" "$stage/bin/$exe-$l.exe"
  done
done

# Cross-compile graphical setup wizard (pure C++17 + SDL2 + Win32)
"$CXX_WIN" -O2 -std=c++17 -DJA2N_VERSION="\"$ver\"" \
  -I"$SDL2_INC/SDL2" installer/ja2_online_setup_gui.cpp \
  "$SDL2_IMPLIB" -lwinmm -limm32 -lole32 -luuid -lversion -lsetupapi -lgdi32 -luser32 -lkernel32 -lshell32 \
  -static -static-libstdc++ -static-libgcc \
  -o "$stage/bin/ja2-setup-gui.exe"
"$STRIP_WIN" "$stage/bin/ja2-setup-gui.exe"
"$CXX_WIN" -O2 -std=c++17 -DJA2N_VERSION="\"$ver\"" \
  -I"$SDL2_INC/SDL2" installer/ja2_campaign_selector_gui.cpp \
  "$SDL2_IMPLIB" -lwinmm -limm32 -lole32 -luuid -lversion -lsetupapi -lgdi32 -luser32 -lkernel32 -lshell32 \
  -static -static-libstdc++ -static-libgcc \
  -o "$stage/bin/ja2-campaign-gui.exe"
"$STRIP_WIN" "$stage/bin/ja2-campaign-gui.exe"
cp -f "$SDL2_DLL" "$stage/bin/SDL2.dll"

# Gate: verify zero MinGW runtime DLLs are dynamically imported (only Windows system DLLs + SDL2.dll)
for exe in "$stage"/bin/*.exe; do
  imports=$("$OBJDUMP_WIN" -p "$exe")
  bad=$(printf '%s\n' "$imports" | sed -n 's/.*DLL Name: //p' | grep -viE '^(KERNEL32|USER32|GDI32|WINMM|ADVAPI32|SHELL32|ole32|OLEAUT32|IMM32|SETUPAPI|VERSION|msvcrt|api-ms-win-.*|SDL2)\.dll$' || true)
  [ -z "$bad" ] || { echo "$exe imports unexpected DLLs: $bad" >&2; exit 1; }
  echo "Verified DLL imports clean: $(basename "$exe")"
done

# Stage installer manifests, presets, custom I.M.P. portraits, docs & third-party licenses
mkdir -p "$stage/installer" "$stage/manifests" "$stage/docs/third-party" "$stage/src/ext/VFS" "$stage/src/ext/libpng" "$stage/src/ext/libsmacker" "$stage/src/ext/zlib" "$stage/src/ext/VFS/ext/7z/doc"
cp -r installer/manifests installer/preset installer/custom_imp_faces installer/plus_ai installer/win64 "$stage/installer/"
cp -f installer/ja2n-campaign "$stage/installer/"
cp -f installer/gamecontrollerdb.txt "$stage/installer/"
cp -r installer/lib "$stage/installer/"
find "$stage/installer/lib" \( -name __pycache__ -o -name '*.pyc' \) -prune -exec rm -rf {} +
mkdir -p "$stage/tools"
cp -f tools/unified-item-pool.py tools/ub-sector-audit.py \
  tools/metavira-to-113.py tools/aimnas-bigmap-complete.py "$stage/tools/"
cp -r manifests/lang "$stage/manifests/"
cp -f README.md CHANGELOG.md LICENSE LICENSES.md LEGAL.md "$stage/"
cp -f docs/user-guide.md "$stage/docs/"
cp -f docs/third-party/* "$stage/docs/third-party/"
cp -f src/ext/VFS/COPYING "$stage/src/ext/VFS/"
cp -f src/ext/libpng/LICENSE "$stage/src/ext/libpng/"
cp -f src/ext/libsmacker/COPYING "$stage/src/ext/libsmacker/"
cp -f src/ext/zlib/README "$stage/src/ext/zlib/"
cp -f src/ext/VFS/ext/7z/doc/lzma.txt "$stage/src/ext/VFS/ext/7z/doc/"
printf "%s win64\n" "$ver" > "$stage/VERSION"

cat >"$stage/SETUP-WINDOWS.txt" <<EOF
Jagged Alliance 2: Arulco Revisited — Windows 64-Bit Port (v$ver)
==================================================================

1. Double-click bin\\ja2-setup-gui.exe (or run the Setup Wizard from the installer).
2. Point the Setup Wizard at your GOG installer (setup_jagged_alliance_2_classic_*.exe)
   or your existing Jagged Alliance 2 folder, and optionally SCI-7609-AR.7z.
3. Click Install, then click Finish to play!
EOF

mkdir -p "$out"
name="ja2-native-port-$ver-win64"

# Build portable .zip
(
  zip_tmp=$(mktemp "$out/.$name.zip.XXXXXX")
  trap 'rm -f "$zip_tmp"' EXIT
  trap 'exit 1' HUP INT TERM
  cd "$PWD/build"
  rm -rf "$name"
  cp -a release-stage-win64 "$name"
  zip -qr - "$name" >"$zip_tmp"
  rm -rf "$name"
  unzip -tqq "$zip_tmp"
  chmod 644 "$zip_tmp"
  mv -f "$zip_tmp" "$out/$name.zip"
)
(cd "$out" && sha256sum "$name.zip" > "$name.zip.sha256")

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
makensis -V2 -DJA2N_VERSION="$ver" -DJA2N_STAGE="$stage" -DJA2N_OUT_EXE="$out/$name-setup.exe" installer/win64/ja2-installer.nsi
(cd "$out" && sha256sum "$name-setup.exe" > "$name-setup.exe.sha256")

ls -lh "$out/$name.zip" "$out/$name-setup.exe"
