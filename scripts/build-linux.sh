#!/bin/sh
# Native build on a real Linux machine (x86_64 or aarch64): the one entry point for the installer, CI and humans
# (BACKLOG 0-4). Same CMake flags as scripts/vm-sync-build.sh. POSIX sh, no sudo: missing packages are printed.
# Usage: scripts/build-linux.sh [--lang en|de|fr|pl|ru] [--type Release|RelWithDebInfo|Debug] [--build-dir DIR]
#                               [--prefix DIR] [--jobs N] [--ub] [--plus-ai] [--no-strip] [--check-deps] [-- extra cmake args]
# Output: <build-dir>/<exe> and, with --prefix, <prefix>/bin/<exe>-<lang> (stripped unless --no-strip).
# Default build dir: build/<arch>-<lang> with -ub and/or -ai suffixes. Executable names use the same suffixes on ja2.
set -eu
cd "$(dirname "$0")/.."
lang=en type=Release bdir='' prefix='' jobs='' strip=1 check=0 ub=OFF plus_ai=OFF
while [ $# -gt 0 ]; do
  case "$1" in
    --lang) lang=${2:?}; shift 2 ;;
    --type) type=${2:?}; shift 2 ;;
    --build-dir) bdir=${2:?}; shift 2 ;;
    --prefix) prefix=${2:?}; shift 2 ;;
    --jobs) jobs=${2:?}; shift 2 ;;
    --ub) ub=ON; shift ;;
    --plus-ai) plus_ai=ON; shift ;;
    --no-strip) strip=0; shift ;;
    --check-deps) check=1; shift ;;
    --) shift; break ;;
    -h|--help) sed -n '2,7p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
case "$lang" in
  en) define=ENGLISH ;; de) define=GERMAN ;; fr) define=FRENCH ;; pl) define=POLISH ;; ru) define=RUSSIAN ;;
  *) echo "unknown language: $lang (en de fr pl ru)" >&2; exit 2 ;;
esac
arch=$(uname -m)
case "$arch" in x86_64|aarch64) ;; arm64) arch=aarch64 ;; *) echo "unsupported architecture: $arch (x86_64, aarch64)" >&2; exit 2 ;; esac
[ "$(uname -s)" = Linux ] || { echo "this script builds on Linux only" >&2; exit 2; }

# ---- dependencies (D-038: SDL2, expat, lua5.1 and a C++ compiler; nothing else) ----
missing=''
have() { command -v "$1" >/dev/null 2>&1; }
have cmake || missing="$missing cmake"
have pkg-config || have pkgconf || missing="$missing pkg-config"
if have ninja; then gen=Ninja; elif have make; then gen='Unix Makefiles'; else missing="$missing ninja"; fi
cxx=${CXX:-}
if [ -z "$cxx" ]; then for c in g++ clang++ c++; do have $c && { cxx=$c; break; }; done; fi
if [ -z "$cxx" ]; then missing="$missing g++"
else
  v=$("$cxx" -dumpversion 2>/dev/null | cut -d. -f1); case "$($cxx --version 2>/dev/null | head -1)" in *clang*) min=15 ;; *) min=12 ;; esac
  [ "${v:-0}" -ge $min ] 2>/dev/null || { echo "compiler $cxx version ${v:-?} is too old (need gcc >= 12 or clang >= 15)" >&2; missing="$missing g++"; }
fi
pc() { pkg-config --exists "$1" 2>/dev/null; }
pc sdl2 || missing="$missing sdl2"
pc expat || [ -e /usr/include/expat.h ] || missing="$missing expat"
[ -e /usr/include/lua5.1/lua.h ] || [ -e /usr/include/lua.h ] || pc lua5.1 || pc lua-5.1 || pc lua51 || missing="$missing lua5.1"
if [ -n "$missing" ]; then
  [ -r /etc/os-release ] && . /etc/os-release
  echo "missing build dependencies:$missing" >&2
  case " ${ID:-} ${ID_LIKE:-} " in
    *" debian "*|*" ubuntu "*) echo "install with: sudo apt install cmake ninja-build pkg-config g++ libsdl2-dev libexpat1-dev liblua5.1-0-dev" >&2 ;;
    *" fedora "*|*" rhel "*) echo "install with: sudo dnf install cmake ninja-build pkgconf-pkg-config gcc-c++ SDL2-devel expat-devel compat-lua-devel" >&2 ;;
    *" arch "*) echo "install with: sudo pacman -S --needed cmake ninja pkgconf gcc sdl2 expat lua51" >&2 ;;
    *" void "*) echo "install with: sudo xbps-install cmake ninja pkg-config gcc SDL2-devel expat-devel lua51-devel" >&2 ;;
    *" opensuse"*|*" suse "*) echo "install with: sudo zypper install cmake ninja pkg-config gcc-c++ SDL2-devel libexpat-devel lua51-devel" >&2 ;;
    *) echo "install the equivalents of: cmake ninja pkg-config g++ SDL2 (dev) expat (dev) lua 5.1 (dev)" >&2 ;;
  esac
  exit 3
fi
[ $check = 1 ] && { echo "dependencies ok ($arch, $cxx, $gen)"; exit 0; }

# ---- configure + build ----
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
exe="ja2$suffix"
[ -n "$bdir" ] || bdir="build/$arch-$lang$suffix"
[ -n "$jobs" ] || jobs=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)
launcher=''; have ccache && launcher='-DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache'
# shellcheck disable=SC2086
CXX=$cxx cmake -S . -B "$bdir" -G "$gen" -DCMAKE_BUILD_TYPE="$type" -DJA2_LANGUAGE="$define" $launcher "$@" -DJA2_UB="$ub" -DJA2_PLUS_AI="$plus_ai" || exit 1
cmake --build "$bdir" -j "$jobs" || exit 1
"$bdir/$exe" --version >/dev/null || { echo "built binary does not run: $bdir/$exe --version" >&2; exit 1; }
if [ -n "$prefix" ]; then
  mkdir -p "$prefix/bin"
  cp "$bdir/$exe" "$prefix/bin/$exe-$lang.new"
  [ $strip = 1 ] && { strip "$prefix/bin/$exe-$lang.new" 2>/dev/null || echo "warning: strip failed" >&2; }
  mv -f "$prefix/bin/$exe-$lang.new" "$prefix/bin/$exe-$lang"
  echo "installed $prefix/bin/$exe-$lang"
fi
echo "build ok: $bdir/$exe ($arch, $lang, $type)"
