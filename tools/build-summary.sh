#!/usr/bin/env bash
# Summarize a build log: failed objects and error lines per module. Usage: tools/build-summary.sh [log]
log="${1:-vm/logs/build-arm64.log}"
echo "failed objects per module:"; grep '^FAILED: ' "$log" | grep -oE 'ja2_[A-Za-z]+\.dir|bfVFS|ja2_png|ja2_zlib|7z\.dir|ja2_platform' | sort | uniq -c
echo "error lines per module (by file of error):"; grep -E ': (fatal )?error:' "$log" | sed -E 's#^.*/ja2/##; s#^(src/[^/:]*)[/:].*#\1#' | sort | uniq -c | sort -rn
echo "total error lines: $(grep -cE ': (fatal )?error:' "$log")  failed objects: $(grep -c '^FAILED: ' "$log")"
