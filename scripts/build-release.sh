#!/bin/sh
# Release build: JA2 and UB with classic and Tactical AI Plus engines on x86_64 and aarch64,
# plus pure C11 setup wizard & CLIs, Light .tar.gz / .run, and optional Full Offline -all-mods.run.
# Usage: scripts/build-release.sh --version V [--arch x86_64|aarch64|both] [--out DIR] [--langs 'en de fr pl ru'] [--mods-dir DIR] [--hud-atlas ZIP] [--legion2-languages ZIP]
set -eu
cd "$(dirname "$0")/.."
ver='' arches='x86_64 aarch64' out=dist langs='en de fr pl ru' mods_dir='' hud_atlas='' legion2_languages=''
while [ $# -gt 0 ]; do
  case "$1" in
    --version) ver=${2:?}; shift 2 ;;
    --arch) case "$2" in both) arches='x86_64 aarch64' ;; x86_64|aarch64) arches=$2 ;; *) echo "bad --arch $2" >&2; exit 2 ;; esac; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --langs) langs=${2:?}; shift 2 ;;
    --mods-dir) mods_dir=${2:?}; shift 2 ;;
    --hud-atlas) hud_atlas=${2:?}; shift 2 ;;
    --legion2-languages) legion2_languages=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,4p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
[ -n "$ver" ] || { echo "usage: $0 --version V [--arch x86_64|aarch64|both] [--out DIR] [--langs 'en de fr pl ru'] [--mods-dir DIR] [--hud-atlas ZIP] [--legion2-languages ZIP]" >&2; exit 2; }
host=$(uname -m)
if [ "$host" != x86_64 ] && { [ "$host" != aarch64 ] || [ "$arches" != aarch64 ]; }; then
  echo "use an x86_64 Linux host for cross-builds or --arch aarch64 on an ARM64 Linux host" >&2
  exit 2
fi
[ -z "$hud_atlas" ] || sh scripts/check-hud-atlas.sh "$hud_atlas" >/dev/null
[ -z "$legion2_languages" ] || sh scripts/check-staged-mod.sh legion2-languages "$legion2_languages" >/dev/null

for arch in $arches; do
  stage=build/release-stage-$arch
  rm -rf "$stage"; mkdir -p "$stage/bin"
  for l in $langs; do
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      set -- --lang "$l"
      case "$exe" in ja2-ub*) set -- "$@" --ub ;; esac
      case "$exe" in *-ai) set -- "$@" --plus-ai ;; esac
      suffix=${exe#ja2}
      if [ "$arch" = "$host" ]; then
        scripts/build-linux.sh "$@" --prefix "$stage" --build-dir "build/release-$arch-$l$suffix" -- -DJA2_STATIC_DEPS=ON
      else
        scripts/build-cross-aarch64.sh "$@" -- -DJA2_STATIC_DEPS=ON
        cp "build/cross/aarch64-$l$suffix/$exe" "$stage/bin/$exe-$l"
        aarch64-linux-gnu-strip "$stage/bin/$exe-$l"
      fi
    done
  done
  editor_dir="build/release-$arch-aimnas-editor"
  if [ "$arch" = "$host" ]; then
    scripts/build-linux.sh --lang en --build-dir "$editor_dir" -- -DJA2_STATIC_DEPS=ON -DJA2_EDITOR=ON
    strip_cmd=strip
  else
    scripts/build-cross-aarch64.sh --lang en --build-dir "$editor_dir" -- -DJA2_STATIC_DEPS=ON -DJA2_EDITOR=ON
    strip_cmd=aarch64-linux-gnu-strip
  fi
  cp "$editor_dir/ja2" "$stage/bin/ja2-aimnas-editor"
  "$strip_cmd" "$stage/bin/ja2-aimnas-editor"
  scripts/build-setup-gui.sh --arch "$arch" --version "$ver" --out "$stage/bin"
  for b in "$stage"/bin/*; do
    dynamic=$(readelf -d "$b") || exit 1
    extra=$(printf "%s\n" "$dynamic" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p' | grep -vE '^(libc\.so\.6|libm\.so\.6|ld-linux-(x86-64|aarch64)\.so\.[12]|libSDL2-2\.0\.so\.0)$' || true)
    [ -z "$extra" ] || { echo "$b needs unexpected shared libraries: $extra" >&2; exit 1; }
  done
  set -- --stage "$stage" --out "$out" --version "$ver" --arch "$arch" --langs "$langs"
  [ -z "$hud_atlas" ] || set -- "$@" --hud-atlas "$hud_atlas"
  [ -z "$legion2_languages" ] || set -- "$@" --legion2-languages "$legion2_languages"
  [ -z "$mods_dir" ] || set -- "$@" --mods-dir "$mods_dir"
  scripts/package.sh "$@"
  scripts/make-run.sh "$out/ja2-native-port-$ver-linux-$arch.tar.gz" --out "$out"
  if [ -n "$mods_dir" ]; then
    scripts/make-run.sh "$out/ja2-native-port-$ver-linux-$arch-all-mods.tar" --out "$out"
    rm -f "$out/ja2-native-port-$ver-linux-$arch-all-mods.tar" "$out/ja2-native-port-$ver-linux-$arch-all-mods.tar.sha256"
  fi
  cp "$stage/bin/ja2-setup-gui" "$out/ja2-setup-wizard-$ver-linux-$arch"
  chmod 755 "$out/ja2-setup-wizard-$ver-linux-$arch"
  (cd "$out" && sha256sum "ja2-setup-wizard-$ver-linux-$arch" >"ja2-setup-wizard-$ver-linux-$arch.sha256")
done
ls -lh "$out"
