#!/bin/sh
# Resolve an explicitly staged release payload using its installer catalog entry.
set -eu
cd "$(dirname "$0")/.."
component=${1:?usage: scripts/check-staged-mod.sh COMPONENT ARCHIVE}
archive=${2:?usage: scripts/check-staged-mod.sh COMPONENT ARCHIVE}
pin=$(awk -F '"' -v component="$component" '
  $2 == "id" { selected = $4 == component }
  selected && $2 == "archive" { name = $4 }
  selected && $2 == "size" { size = $3; gsub(/[^0-9]/, "", size) }
  selected && $2 == "sha256" { digest = $4 }
  END { print name, size, digest }
' installer/manifests/components.json)
IFS=' ' read -r name size digest <<EOF
$pin
EOF
case "$name" in
  ""|*[!A-Za-z0-9._-]*|.*) echo "Invalid archive name for $component in installer catalog" >&2; exit 1 ;;
esac
case "$digest" in
  *[!0-9a-f]*) echo "Invalid SHA-256 for $component in installer catalog" >&2; exit 1 ;;
esac
if [ "${#digest}" != 64 ] || [ -z "$size" ]; then
  echo "Missing archive pin for $component in installer catalog" >&2
  exit 1
fi
if [ ! -f "$archive" ] || [ "$(wc -c < "$archive" | tr -d '[:space:]')" != "$size" ]; then
  echo "Missing or size-mismatched $component archive: $archive" >&2
  exit 1
fi
if command -v sha256sum >/dev/null 2>&1; then
  actual=$(sha256sum < "$archive")
else
  actual=$(shasum -a 256 < "$archive")
fi
if [ "${actual%% *}" != "$digest" ]; then
  echo "SHA-256 mismatch for $component archive: $archive" >&2
  exit 1
fi
printf '%s\n' "$name"
