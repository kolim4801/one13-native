#!/bin/sh
# Self-extracting Linux installer: wraps Light (.tar.gz -> -light.run) or Full Offline (.tar -> -all-mods.run) release packages into a .run file.
# Uses streaming tail | sha256sum and gzip -dc | tar xf - for Light (so BusyBox tar without -z works) or tail | tar for Full.
# Usage: scripts/make-run.sh dist/ja2-native-port-<ver>-linux-<arch>[ -all-mods].{tar.gz|tar} [--out DIR]
set -eu
tgz='' out=''
while [ $# -gt 0 ]; do
  case "$1" in
    --out) out=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,4p' "$0"; exit 0 ;;
    -*) echo "unknown option: $1" >&2; exit 2 ;;
    *) tgz=$1; shift ;;
  esac
done
[ -f "$tgz" ] || { echo "usage: $0 <tar.gz|tar> [--out DIR]" >&2; exit 2; }

tar_z=''
case "$tgz" in
  *.tar.gz) base=$(basename "$tgz" .tar.gz); tar_z='z' ;;
  *.tar) base=$(basename "$tgz" .tar); tar_z='' ;;
  *) echo "expected .tar.gz or .tar: $tgz" >&2; exit 2 ;;
esac
case "$base" in
  ja2-native-port-*-linux-x86_64-all-mods) arch=x86_64; ver=${base#ja2-native-port-}; ver=${ver%-linux-x86_64-all-mods} ;;
  ja2-native-port-*-linux-aarch64-all-mods) arch=aarch64; ver=${base#ja2-native-port-}; ver=${ver%-linux-aarch64-all-mods} ;;
  ja2-native-port-*-linux-x86_64) arch=x86_64; ver=${base#ja2-native-port-}; ver=${ver%-linux-x86_64} ;;
  ja2-native-port-*-linux-aarch64) arch=aarch64; ver=${base#ja2-native-port-}; ver=${ver%-linux-aarch64} ;;
  *) echo "not a release archive name: $(basename "$tgz")" >&2; exit 2 ;;
esac

if [ -n "$tar_z" ]; then
  gzip -dc "$tgz" | tar tf - "$base/install" >/dev/null 2>&1 || { echo "$tgz has no $base/install" >&2; exit 1; }
else
  tar tf "$tgz" "$base/install" >/dev/null 2>&1 || { echo "$tgz has no $base/install" >&2; exit 1; }
fi
sha=$(sha256sum "$tgz" | cut -d' ' -f1)
payload_bytes=$(wc -c <"$tgz" | tr -d ' ')
need_kb=$(( payload_bytes / 1024 + 262144 ))
[ "$tar_z" = '' ] || need_kb=$(( need_kb * 2 ))

[ -n "$out" ] || out=$(dirname "$tgz")
mkdir -p "$out"
if [ -n "$tar_z" ]; then
  out_name="$base-light.run"
else
  out_name="$base.run"
fi
run="$out/$out_name"
hdr=$(mktemp); trap 'rm -f "$hdr"' EXIT
cat >"$hdr" <<EOF
#!/bin/sh
# Jagged Alliance 2 Native Port v$ver ($arch) — Pure C11 Self-Extracting Installer
set -eu
ARCH="$arch"
VERSION="$ver"
PKG_SUBDIR="$base"
TAR_Z="$tar_z"
EXPECTED_SHA256="$sha"
NEED_KB=$need_kb
PAYLOAD_LINE=@PAYLOAD_LINE@
EOF
cat >>"$hdr" <<'EOF'

HOST_ARCH=$(uname -m 2>/dev/null || echo unknown)
case "$HOST_ARCH" in
  arm64) HOST_ARCH="aarch64" ;;
  amd64) HOST_ARCH="x86_64" ;;
esac
if [ "$HOST_ARCH" != "$ARCH" ] && [ "${JA2N_IGNORE_ARCH:-0}" != "1" ]; then
  printf "ERROR: This installer is for Linux %s, but your machine is %s.\n" "$ARCH" "$HOST_ARCH" >&2
  exit 1
fi

for t in tail tar mktemp; do
  command -v "$t" >/dev/null 2>&1 || { printf "ERROR: '%s' is required to unpack this installer.\n" "$t" >&2; exit 3; }
done
if [ -n "$TAR_Z" ]; then
  command -v gzip >/dev/null 2>&1 || { printf "ERROR: 'gzip' is required to unpack this installer.\n" >&2; exit 3; }
fi

TMP_BASE=${TMPDIR:-/tmp}
avail_kb=$(df -Pk "$TMP_BASE" 2>/dev/null | awk 'NR==2{print $4}')
if [ -n "$avail_kb" ] && [ "$avail_kb" -lt "$NEED_KB" ]; then
  TMP_BASE="${XDG_CACHE_HOME:-$HOME/.cache}/ja2-setup-tmp"
  mkdir -p "$TMP_BASE"
fi
WORK_DIR=$(mktemp -d "$TMP_BASE/ja2-installer.XXXXXX")
cleanup() { rm -rf "$WORK_DIR"; }
trap cleanup EXIT
trap 'exit 130' INT TERM

if command -v sha256sum >/dev/null 2>&1; then
  ACTUAL_SHA=$(LC_ALL=C tail -n +"$PAYLOAD_LINE" "$0" | sha256sum | awk '{print $1}')
elif command -v shasum >/dev/null 2>&1; then
  ACTUAL_SHA=$(LC_ALL=C tail -n +"$PAYLOAD_LINE" "$0" | shasum -a 256 | awk '{print $1}')
else
  printf "Note: no sha256sum/shasum found; payload checksum not verified.\n" >&2
  ACTUAL_SHA="$EXPECTED_SHA256"
fi
if [ "$ACTUAL_SHA" != "$EXPECTED_SHA256" ]; then
  printf "ERROR: Payload SHA-256 mismatch (expected %s, got %s). The download is damaged.\n" "$EXPECTED_SHA256" "$ACTUAL_SHA" >&2
  exit 1
fi

if [ -n "$TAR_Z" ]; then
  LC_ALL=C tail -n +"$PAYLOAD_LINE" "$0" | gzip -dc | tar xf - -C "$WORK_DIR"
else
  LC_ALL=C tail -n +"$PAYLOAD_LINE" "$0" | tar xf - -C "$WORK_DIR"
fi
PKG_DIR="$WORK_DIR/$PKG_SUBDIR"
export JA2_PKG_DIR="$PKG_DIR"

if [ "${1:-}" = "--cli" ] || [ "${1:-}" = "--" ]; then
  shift
  rc=0; "$PKG_DIR/install" "$@" || rc=$?
  exit "$rc"
elif [ $# -gt 0 ] && [ "${1:-}" != "--gui" ]; then
  rc=0; "$PKG_DIR/install" "$@" || rc=$?
  exit "$rc"
fi

if [ -z "${DISPLAY:-}" ] && [ -z "${WAYLAND_DISPLAY:-}" ]; then
  printf "No graphical display found. Run headless instead:\n  sh %s --cli --original \"/path/to/Jagged Alliance 2\"\n" "$0" >&2
  exit 1
fi
if [ -x "$PKG_DIR/bin/ja2-setup-gui" ]; then
  if "$PKG_DIR/bin/ja2-setup-gui"; then
    exit 0
  fi
fi

printf "Note: Could not open SDL2 window (ensure libsdl2-2.0-0 is installed) or run CLI:\n  sh %s --cli --help\n" "$0" >&2
exit 1
EOF

n=$(($(wc -l <"$hdr") + 1))
sed "s/@PAYLOAD_LINE@/$n/" "$hdr" >"$run.part"
[ "$(wc -l <"$run.part")" -eq $((n - 1)) ] || { echo "header line count changed" >&2; exit 1; }
cat "$tgz" >>"$run.part"
chmod 755 "$run.part"
mv -f "$run.part" "$run"
tail -n +"$n" "$run" | cmp -s - "$tgz" || { echo "payload check failed for $run" >&2; exit 1; }
(cd "$out" && sha256sum "$out_name" >"$out_name.sha256")
echo "$run (payload line $n, sha256 $sha)"
