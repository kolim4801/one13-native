#!/bin/sh
# Release build: JA2 and UB with classic and Tactical AI Plus engines on x86_64 and aarch64,
# plus pure C11 setup wizard & CLIs, Light .tar.gz / .run, and optional Full Offline -all-mods.run.
# Usage: scripts/build-release.sh --version V [--arch x86_64|aarch64|both] [--out DIR] [--langs 'en de fr pl ru'] [--mods-dir DIR]
set -eu
cd "$(dirname "$0")/.."
ver='' arches='x86_64 aarch64' out=dist langs='en de fr pl ru' mods_dir=''
while [ $# -gt 0 ]; do
  case "$1" in
    --version) ver=${2:?}; shift 2 ;;
    --arch) case "$2" in both) arches='x86_64 aarch64' ;; x86_64|aarch64) arches=$2 ;; *) echo "bad --arch $2" >&2; exit 2 ;; esac; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --langs) langs=${2:?}; shift 2 ;;
    --mods-dir) mods_dir=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,4p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
[ -n "$ver" ] || { echo "usage: $0 --version V [--arch x86_64|aarch64|both] [--out DIR] [--langs 'en de fr pl ru'] [--mods-dir DIR]" >&2; exit 2; }
[ "$(uname -m)" = x86_64 ] || { echo "release builds run on an x86_64 Linux host" >&2; exit 2; }

for arch in $arches; do
  stage=build/release-stage-$arch
  rm -rf "$stage"; mkdir -p "$stage/bin"
  for l in $langs; do
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      set -- --lang "$l"
      case "$exe" in ja2-ub*) set -- "$@" --ub ;; esac
      case "$exe" in *-ai) set -- "$@" --plus-ai ;; esac
      suffix=${exe#ja2}
      if [ "$arch" = x86_64 ]; then
        scripts/build-linux.sh "$@" --prefix "$stage" --build-dir "build/release-x86_64-$l$suffix" -- -DJA2_STATIC_DEPS=ON
      else
        scripts/build-cross-aarch64.sh "$@" -- -DJA2_STATIC_DEPS=ON
        cp "build/cross/aarch64-$l$suffix/$exe" "$stage/bin/$exe-$l"
        aarch64-linux-gnu-strip "$stage/bin/$exe-$l"
      fi
    done
  done
  scripts/build-setup-gui.sh --arch "$arch" --version "$ver" --out "$stage/bin"
  for b in "$stage"/bin/*; do
    dynamic=$(readelf -d "$b") || exit 1
    extra=$(printf "%s\n" "$dynamic" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p' | grep -vE '^(libc\.so\.6|libm\.so\.6|ld-linux-(x86-64|aarch64)\.so\.[12]|libSDL2-2\.0\.so\.0)$' || true)
    [ -z "$extra" ] || { echo "$b needs unexpected shared libraries: $extra" >&2; exit 1; }
  done
  if [ -n "$mods_dir" ]; then
    scripts/package.sh --stage "$stage" --out "$out" --version "$ver" --arch "$arch" --langs "$langs" --mods-dir "$mods_dir"
    scripts/make-run.sh "$out/ja2-native-port-$ver-linux-$arch.tar.gz" --out "$out"
    scripts/make-run.sh "$out/ja2-native-port-$ver-linux-$arch-all-mods.tar" --out "$out"
    rm -f "$out/ja2-native-port-$ver-linux-$arch-all-mods.tar" "$out/ja2-native-port-$ver-linux-$arch-all-mods.tar.sha256"
  else
    scripts/package.sh --stage "$stage" --out "$out" --version "$ver" --arch "$arch" --langs "$langs"
    scripts/make-run.sh "$out/ja2-native-port-$ver-linux-$arch.tar.gz" --out "$out"
  fi
  cp "$stage/bin/ja2-setup-gui" "$out/ja2-setup-wizard-$ver-linux-$arch"
  chmod 755 "$out/ja2-setup-wizard-$ver-linux-$arch"
  (cd "$out" && sha256sum "ja2-setup-wizard-$ver-linux-$arch" >"ja2-setup-wizard-$ver-linux-$arch.sha256")
done
ls -lh "$out"
