#!/usr/bin/env python3
"""Mechanical: `RefToXIterator name = <rvalue>;` (a non-const reference bound to a temporary, an MSVC
extension that extends the temporary's lifetime) becomes `auto name = <rvalue>;` on listed lines.
Same behaviour: the reference only ever named that temporary.
Usage: tools/rvalue-ref-decl-to-auto.py path:line ...   (paths relative to src/)"""
import re, sys
PAT = re.compile(rb'^(\s*)(?:RefTo\w*Iterator|[\w:]+<[\w:*\s]+>::(?:const_)?iterator\s*&)\s+(\w+\s*=)')
for spec in sys.argv[1:]:
    path, ln = spec.rsplit(':', 1); ln = int(ln); p = 'src/' + path
    data = open(p, 'rb').read().split(b'\n')
    new, n = PAT.subn(rb'\1auto \2', data[ln - 1])
    if n != 1: sys.exit(f'{p}:{ln}: pattern not found')
    data[ln - 1] = new
    open(p, 'wb').write(b'\n'.join(data)); print(f'{p}:{ln}')
