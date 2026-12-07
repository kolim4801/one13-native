#!/usr/bin/env python3
"""Mechanical fix: GameInitEncyclopediaData_NEW() walks the pEncyclopediaSubFilter*Text[] arrays
looking for empty-string markers and runs past their end (it relies on whatever MSVC places next in
memory; on Linux it reads wild pointers and crashes). After the pEncyclopediaSubFilterQuestText[]
definition in every src/Utils/_*Text.cpp that defines all four arrays, append a JA2_NATIVE-only
table with their element counts (guiEncyclopediaSubFilterTextSize, declared in Utils/Text.h) so
the loop can stop at the real end. Idempotent. Usage: [--dry-run]"""
import glob, os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
MARK = b'guiEncyclopediaSubFilterTextSize'
BLOCK = (b'#ifdef JA2_NATIVE\n'
         b'// Modified 2026-10-30 by the JA2 Native Port contributors: element counts for GameInitEncyclopediaData_NEW().\n'
         b'UINT32 guiEncyclopediaSubFilterTextSize[4] = {\n'
         b'\tsizeof(pEncyclopediaSubFilterLocationText) / sizeof(STR16), sizeof(pEncyclopediaSubFilterCharText) / sizeof(STR16),\n'
         b'\tsizeof(pEncyclopediaSubFilterItemText) / sizeof(STR16), sizeof(pEncyclopediaSubFilterQuestText) / sizeof(STR16) };\n'
         b'#endif\n')
NAMES = [b'pEncyclopediaSubFilter%sText[]' % n for n in (b'Location', b'Char', b'Item', b'Quest')]
def main():
    dry = '--dry-run' in sys.argv
    changed = 0
    for p in sorted(glob.glob(os.path.join(ROOT, 'src', 'Utils', '_*Text.cpp'))):
        data = open(p, 'rb').read()
        if MARK in data or not all(n in data for n in NAMES):
            continue
        nl = b'\r\n' if b'\r\n' in data else b'\n'
        q = data.index(NAMES[3])
        end = data.index(b'};', q) + 2
        eol = data.index(b'\n', end) + 1
        new = data[:eol] + BLOCK.replace(b'\n', nl) + data[eol:]
        changed += 1
        print(('would patch ' if dry else 'patched ') + os.path.relpath(p, ROOT))
        if not dry:
            open(p, 'wb').write(new)
    print(f'{changed} file(s)')
if __name__ == '__main__':
    main()
