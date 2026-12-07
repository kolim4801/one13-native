#!/usr/bin/env python3
"""Mechanical change for D-003: game-text std::wstring -> std::u16string (CHAR16 is char16_t on
Linux) in the files given on the command line. Bytes and line endings are otherwise preserved.
Usage: python3 tools/wstring-to-u16string.py <files...>"""
import re, sys
total = 0
for p in sys.argv[1:]:
    s = open(p, 'rb').read()
    s2, a = re.subn(rb'\bstd::wstring\b', b'std::u16string', s)
    s2, b = re.subn(rb'(?<![\w:"])wstring\b(?!")', b'std::u16string', s2)
    if a + b: open(p, 'wb').write(s2); total += a + b; print(p, a + b)
print(total, 'replacements')
