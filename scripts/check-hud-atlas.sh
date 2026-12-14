#!/bin/sh
# Validate the explicitly supplied release payload against the installer catalog.
set -eu
cd "$(dirname "$0")/.."
atlas=${1:?usage: scripts/check-hud-atlas.sh ATLAS.zip}
pin=$(awk -F '"' '
  $2 == "id" { atlas = $4 == "hud-scenery" }
  atlas && $2 == "archive" { name = $4 }
  atlas && $2 == "size" { size = $3; gsub(/[^0-9]/, "", size) }
  atlas && $2 == "sha256" { digest = $4 }
  END { print name, size, digest }
' installer/manifests/components.json)
IFS=' ' read -r name size digest <<EOF
$pin
EOF
case "$name" in
  ""|*[!A-Za-z0-9._-]*|.*) echo "Invalid HUD atlas archive name in installer catalog" >&2; exit 1 ;;
esac
if [ "${#digest}" != 64 ] || [ -z "$size" ] || [ ! -f "$atlas" ] ||
   [ "$(wc -c < "$atlas" | tr -d '[:space:]')" != "$size" ]; then
  echo "Missing or size-mismatched HUD atlas: $atlas" >&2
  exit 1
fi
if command -v sha256sum >/dev/null 2>&1; then
  actual=$(sha256sum < "$atlas")
else
  actual=$(shasum -a 256 < "$atlas")
fi
if [ "${actual%% *}" != "$digest" ]; then
  echo "SHA-256 mismatch for HUD atlas: $atlas" >&2
  exit 1
fi
printf '%s\n' "$name"
