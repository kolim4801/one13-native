#!/bin/sh
# Self-extracting installer: wraps a release tarball from scripts/package.sh into ja2-native-port-<ver>-linux-<arch>.run
# (the same layout as the 1.0.0 .run files on goodoldgames.dev: shell header + the unchanged tar.gz appended at
# PAYLOAD_LINE, payload SHA-256 checked before unpacking). Without arguments the .run starts the SDL2 setup wizard;
# with installer options (or --cli ...) it runs the command-line installer. No game data inside.
# Usage: scripts/make-run.sh dist/ja2-native-port-<ver>-linux-<arch>.tar.gz [--out DIR]
# Output: <out>/ja2-native-port-<ver>-linux-<arch>.run (+ .sha256). Exit 0 ok, 1 failed, 2 usage.
set -eu
tgz='' out=''
while [ $# -gt 0 ]; do
  case "$1" in
    --out) out=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,7p' "$0"; exit 0 ;;
    -*) echo "unknown option: $1" >&2; exit 2 ;;
    *) tgz=$1; shift ;;
  esac
done
[ -f "$tgz" ] || { echo "usage: $0 dist/ja2-native-port-<ver>-linux-<arch>.tar.gz [--out DIR]" >&2; exit 2; }
base=$(basename "$tgz" .tar.gz)
case "$base" in
  ja2-native-port-*-linux-x86_64) arch=x86_64 ;;
  ja2-native-port-*-linux-aarch64) arch=aarch64 ;;
  *) echo "not a release tarball name: $base.tar.gz" >&2; exit 2 ;;
esac
ver=${base#ja2-native-port-}; ver=${ver%-linux-$arch}
tar tzf "$tgz" "$base/install" >/dev/null 2>&1 || { echo "$tgz has no $base/install" >&2; exit 1; }
sha=$(sha256sum "$tgz" | cut -d' ' -f1)
[ -n "$out" ] || out=$(dirname "$tgz")
mkdir -p "$out"
run="$out/$base.run"
hdr=$(mktemp); trap 'rm -f "$hdr"' EXIT
cat >"$hdr" <<EOF
#!/bin/sh
# ============================================================================
# Jagged Alliance 2: Arulco Revisited — Native 64-Bit Port (v$ver)
# Interface-Only (Windows-Style GUI) Setup Wizard for Linux ($arch)
# Usage (Graphical Setup Wizard - Default):
#   chmod +x $base.run && ./$base.run
#   (or: sh $base.run)
# Usage (Headless / CLI Fallback):
#   sh $base.run --cli --original "/path/to/Jagged Alliance 2" --coop
# Requirements: libsdl2-2.0-0 (game and wizard), python3 >= 3.8 (installer), 7-Zip (the .7z mod archive),
#   innoextract (only for a GOG setup .exe). Debian/Ubuntu: sudo apt install libsdl2-2.0-0 python3 7zip innoextract
# ============================================================================
set -eu
ARCH="$arch"
VERSION="$ver"
EXPECTED_SHA256="$sha"
PAYLOAD_LINE=@PAYLOAD_LINE@
EOF
cat >>"$hdr" <<'EOF'

# 1. Architecture check
HOST_ARCH=$(uname -m 2>/dev/null || echo unknown)
case "$HOST_ARCH" in
  arm64) HOST_ARCH="aarch64" ;;
  amd64) HOST_ARCH="x86_64" ;;
esac
if [ "$HOST_ARCH" != "$ARCH" ] && [ "${JA2N_IGNORE_ARCH:-0}" != "1" ]; then
  printf "ERROR: This installer is for Linux %s, but your machine is %s.\n" "$ARCH" "$HOST_ARCH" >&2
  printf "Please download ja2-native-port-%s-linux-%s.run from https://goodoldgames.dev/page/jagged-alliance-2\n" "$VERSION" "$HOST_ARCH" >&2
  exit 1
fi

# 2. Tools the self-extractor itself needs (the installer checks python3, 7-Zip and innoextract on its own)
for t in tail tar gzip mktemp; do
  command -v "$t" >/dev/null 2>&1 || { printf "ERROR: '%s' is required to unpack this installer.\n" "$t" >&2; exit 3; }
done

# 3. Extract embedded tar.gz payload
WORK_DIR=$(mktemp -d "${TMPDIR:-/tmp}/ja2-installer.XXXXXX")
cleanup() { rm -rf "$WORK_DIR"; }
trap cleanup EXIT
trap 'exit 130' INT TERM
LC_ALL=C tail -n +"$PAYLOAD_LINE" "$0" > "$WORK_DIR/payload.tar.gz"
if command -v sha256sum >/dev/null 2>&1; then
  ACTUAL_SHA=$(sha256sum "$WORK_DIR/payload.tar.gz" | awk '{print $1}')
elif command -v shasum >/dev/null 2>&1; then
  ACTUAL_SHA=$(shasum -a 256 "$WORK_DIR/payload.tar.gz" | awk '{print $1}')
else
  printf "Note: no sha256sum/shasum found; payload checksum not verified.\n" >&2
  ACTUAL_SHA="$EXPECTED_SHA256"
fi
if [ "$ACTUAL_SHA" != "$EXPECTED_SHA256" ]; then
  printf "ERROR: Payload SHA-256 mismatch (expected %s, got %s). The download is damaged.\n" "$EXPECTED_SHA256" "$ACTUAL_SHA" >&2
  exit 1
fi
tar xzf "$WORK_DIR/payload.tar.gz" -C "$WORK_DIR"
rm -f "$WORK_DIR/payload.tar.gz"
PKG_DIR="$WORK_DIR/ja2-native-port-${VERSION}-linux-${ARCH}"

# 4. CLI: --cli / -- or any installer option -> ./install (not exec'd, so the temporary folder is removed afterwards)
if [ "${1:-}" = "--cli" ] || [ "${1:-}" = "--" ]; then
  shift
  rc=0; "$PKG_DIR/install" "$@" || rc=$?
  exit "$rc"
elif [ $# -gt 0 ] && [ "${1:-}" != "--gui" ]; then
  rc=0; "$PKG_DIR/install" "$@" || rc=$?
  exit "$rc"
fi

# 5. Graphical setup wizard
if [ -z "${DISPLAY:-}" ] && [ -z "${WAYLAND_DISPLAY:-}" ]; then
  printf "No graphical display found. Run the command-line installer instead:\n" >&2
  printf "  sh %s --cli --original \"/path/to/Jagged Alliance 2\" --mod /path/to/SCI-7609-AR.7z\n" "$0" >&2
  exit 1
fi
if [ -x "$PKG_DIR/bin/ja2-setup-gui" ]; then
  export JA2_PKG_DIR="$PKG_DIR"
  if "$PKG_DIR/bin/ja2-setup-gui"; then
    exit 0
  fi
fi

printf "Note: Could not open SDL2 window (no active X11/Wayland display or libsdl2-2.0-0 missing).\n" >&2
printf "Install libsdl2-2.0-0 (e.g. sudo apt install libsdl2-2.0-0 python3 innoextract 7zip) and re-run,\n" >&2
printf "or use the command-line installer: sh %s --cli --help\n" "$0" >&2
exit 1
EOF
n=$(($(wc -l <"$hdr") + 1))
sed "s/@PAYLOAD_LINE@/$n/" "$hdr" >"$run.part"
[ "$(wc -l <"$run.part")" -eq $((n - 1)) ] || { echo "header line count changed" >&2; exit 1; }
cat "$tgz" >>"$run.part"
chmod 755 "$run.part"
mv -f "$run.part" "$run"
# self-check: the appended payload is byte-identical to the tarball
tail -n +"$n" "$run" | cmp -s - "$tgz" || { echo "payload check failed for $run" >&2; exit 1; }
(cd "$out" && sha256sum "$base.run" >"$base.run.sha256")
echo "$run (payload line $n, tarball sha256 $sha)"
