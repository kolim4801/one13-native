#!/usr/bin/env python3
"""Mechanical change for D-003: turn wide literals L"..." / L'...' into u"..." / u'...' (char16_t)
in src/ (excluding src/ext and src/platform). Uses a small C++ lexer so text inside strings,
char literals and comments is never touched. Bytes, encoding and line endings are preserved.
Usage: python3 tools/convert-wide-literals.py [--dry-run] [files...]"""
import os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
SRC = os.path.join(ROOT, 'src')
IDENT = set(b'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_')
def convert(data):
    out = bytearray(data); i = 0; n = len(data); count = 0
    while i < n:
        c = data[i]
        if c == 0x2F and i + 1 < n and data[i+1] == 0x2F:      # // comment (with \ line continuation)
            while i < n and data[i] != 0x0A:
                if data[i] == 0x5C and i + 1 < n and data[i+1] in (0x0A, 0x0D): i += 1
                i += 1
            continue
        if c == 0x2F and i + 1 < n and data[i+1] == 0x2A:      # /* comment */
            j = data.find(b'*/', i + 2); i = n if j < 0 else j + 2; continue
        if c in (0x22, 0x27):                                   # " or '
            if c == 0x22 and i > 0 and data[i-1] == 0x52 and (i < 2 or data[i-2] not in IDENT or data[i-2] in b'uUL8'):
                # raw string R"delim( ... )delim"
                k = data.find(b'(', i); delim = data[i+1:k]; end = data.find(b')' + delim + b'"', k)
                i = n if end < 0 else end + len(delim) + 2; continue
            if i > 0 and data[i-1] == 0x4C and (i < 2 or data[i-2] not in IDENT):
                out[i-1] = 0x75; count += 1                       # L -> u
            j = i + 1
            while j < n and data[j] != c:
                if data[j] == 0x5C: j += 1
                elif data[j] == 0x0A: break                       # unterminated (e.g. in #error) - stop
                j += 1
            i = j + 1; continue
        if c == 0x23:                                           # preprocessor: skip #include <...>
            j = i + 1
            while j < n and data[j] in b' \t': j += 1
            if data[j:j+7] == b'include':
                while i < n and data[i] != 0x0A: i += 1
                continue
        i += 1
    return bytes(out), count
def main():
    dry = '--dry-run' in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not files:
        for dp, dn, fn in os.walk(SRC):
            rel = os.path.relpath(dp, SRC).split(os.sep)[0]
            if rel in ('ext', 'platform'): dn[:] = []; continue
            files += [os.path.join(dp, f) for f in fn if f.lower().endswith(('.cpp', '.c', '.h', '.hpp', '.inl'))]
    total = 0; nf = 0
    for p in files:
        data = open(p, 'rb').read(); new, c = convert(data)
        if c:
            total += c; nf += 1
            if not dry: open(p, 'wb').write(new)
    print(f'{total} literals in {nf} files{" (dry run)" if dry else ""}')
main()
