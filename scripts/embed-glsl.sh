#!/bin/sh
# Convert a verbatim GLSL source file to adjacent C string literals.
set -eu
tmp=$(mktemp "$2.XXXXXX")
trap 'rm -f "$tmp"' EXIT INT TERM
sed -e 's/\\/\\\\/g' -e 's/"/\\"/g' -e 's/^/"/' -e 's/$/\\n"/' "$1" > "$tmp"
mv -f "$tmp" "$2"
trap - EXIT INT TERM
