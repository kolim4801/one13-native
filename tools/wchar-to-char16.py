#!/usr/bin/env python3
"""Mechanical: replace the token `wchar_t` with `CHAR16` on listed lines (game-text buffers, D-003).
Usage: tools/wchar-to-char16.py "path:line[,line...]" ...   (paths relative to src/)
Only exact listed lines change; CRLF preserved; refuses if a listed line has no wchar_t."""
import re, sys
for spec in sys.argv[1:]:
    path, lines = spec.rsplit(':', 1)
    p = 'src/' + path
    data = open(p, 'rb').read().split(b'\n')
    n = 0
    for ln in map(int, lines.split(',')):
        old = data[ln - 1]
        new = re.sub(rb'\bwchar_t\b', b'CHAR16', old)
        if new == old:
            sys.exit(f'{p}:{ln}: no wchar_t')
        data[ln - 1] = new; n += 1
    open(p, 'wb').write(b'\n'.join(data))
    print(f'{p}: {n} lines')
