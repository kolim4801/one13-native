#!/usr/bin/env python3
"""B-D17: `sizeof(x->p8BPPPalette) * 256` is sizeof(pointer) * 256. On Win32 a pointer is 4 bytes, the same as
SGPPaletteEntry, so the original copied exactly 1024 bytes; on 64-bit it copies 2048 bytes and overruns the
1024-byte palette (heap corruption on hiring, ASan memcpy overflow). Rewrite to sizeof(*x->p8BPPPalette).
Mechanical; preserves CRLF; adds the Modified header once. Usage: tools/fix-sizeof-palette-ptr.py [src-root]"""
import re, sys, pathlib
root = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else 'src')
pat = re.compile(r'sizeof\s*\(\s*((?:this|pSoldier|pCorpse|pNewSoldier)->p8BPPPalette)\s*\)')
hdr = '// Modified 2026-10-30 by the JA2 Native Port contributors: palette copies use sizeof(*p8BPPPalette), not sizeof(pointer) (64-bit heap overrun, B-D17).'
for p in sorted(root.rglob('*.cpp')):
    s = open(p, encoding='latin-1', newline='').read()
    n, c = pat.subn(r'sizeof( *\1 )', s)
    if not c: continue
    nl = '\r\n' if '\r\n' in s else '\n'
    if hdr not in n: n = hdr + nl + n
    open(p, 'w', encoding='latin-1', newline='').write(n)
    print(f'{p}: {c}')
