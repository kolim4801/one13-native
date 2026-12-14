#!/bin/sh
# Convert a verbatim GLSL source file to adjacent C string literals.
set -eu
sed -e 's/\\/\\\\/g' -e 's/"/\\"/g' -e 's/^/"/' -e 's/$/\\n"/' "$1" > "$2.tmp"
mv "$2.tmp" "$2"
