#!/usr/bin/env bash
# find-ptr-truncation.sh - list every place where a pointer is squeezed into a narrower integer
# (e.g. `(UINT32)ptr`). -fpermissive turns that C++ error into a warning and the normal build hides
# warnings with -w, so this re-runs each compile command with -fsyntax-only and without -w.
# Run inside a build VM: tools/find-ptr-truncation.sh <build-dir> [out-file]
# Output lines: <file>:<line>:<col>: <message>, sorted and de-duplicated.
set -euo pipefail
BUILD=${1:?usage: $0 <build-dir> [out-file]}
OUT=${2:-ptr-truncation.txt}
cd "$BUILD"
ninja -t commands ja2 | grep -E ' -c ' | grep -E "\.(cpp|cc)'?( |$)" \
  | sed -e 's/ -w / /g' -e 's/ -o [^ ]*\.o / -fsyntax-only /' > /tmp/ptrtrunc.cmds
JOBS=$(nproc)
: > /tmp/ptrtrunc.raw
# each command line goes in as "$1" (sources with spaces are single-quoted by ninja, so no {} splicing)
xargs -P "$JOBS" -d '\n' -n 1 bash -c 'eval "$1" 2>&1 | grep -E "loses precision|to pointer from integer of different size|pointer to integer of different size" >> /tmp/ptrtrunc.raw || true' _ < /tmp/ptrtrunc.cmds
sed -E 's/ \[-fpermissive\]//' /tmp/ptrtrunc.raw | sort -u > "$OUT"
echo "$(wc -l < "$OUT") sites -> $OUT"
