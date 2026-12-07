#!/usr/bin/env python3
"""Mechanical change for D-016/D-017: wrap every MSVC x86 `__asm { ... }` block that is not inside
a comment in
    #if defined(_WIN32) && !defined(_WIN64)
    <original asm block, unchanged>
    #else
    JA2_ASM_UNPORTED();
    #endif
so the original 32-bit Windows path is kept byte-for-byte and other targets compile. JA2_ASM_UNPORTED
(src/platform/ja2_compat.h) logs once per call site; each guarded block is a Phase B porting item
until a C++ version replaces the #else branch. Blocks already inside an #if with _WIN64 are skipped.
Line endings are preserved. Usage: python3 tools/guard-inline-asm.py [--dry-run] files..."""
import re, sys
OPEN = b'#if defined(_WIN32) && !defined(_WIN64)'
def find_blocks(d):
    i, n, blocks = 0, len(d), []
    while i < n:
        if d.startswith(b'//', i): j = d.find(b'\n', i); i = n if j < 0 else j; continue
        if d.startswith(b'/*', i): j = d.find(b'*/', i + 2); i = n if j < 0 else j + 2; continue
        if d[i:i+1] == b'"':
            j = i + 1
            while j < n and d[j:j+1] not in (b'"', b'\n'): j += 2 if d[j:j+1] == b'\\' else 1
            i = j + 1; continue
        m = re.match(rb'__asm\s*\{', d[i:i+64])
        if m and (i == 0 or not (chr(d[i-1]).isalnum() or d[i-1] == 0x5F)):
            j = i + m.end(); depth = 1
            while j < n and depth:                      # inside asm: ';' and '//' start comments
                if d[j:j+1] in (b';',) or d.startswith(b'//', j):
                    k = d.find(b'\n', j); j = n if k < 0 else k; continue
                if d[j:j+1] == b'{': depth += 1
                elif d[j:j+1] == b'}': depth -= 1
                j += 1
            blocks.append((i, j)); i = j; continue
        i += 1
    return blocks
def guard(d):
    nl = b'\r\n' if b'\r\n' in d else b'\n'
    out, last, cnt = bytearray(), 0, 0
    for s, e in find_blocks(d):
        ls = d.rfind(b'\n', 0, s) + 1
        if d[ls:s].strip(): continue                  # asm not at line start (macro etc.): manual
        prev = d[max(0, ls - 300):ls]
        if b'_WIN64' in prev.split(b'#if')[-1] if b'#if' in prev else False: continue
        le = d.find(b'\n', e); le = len(d) if le < 0 else le + 1
        if d[e:le].strip(): continue                  # code after closing brace: manual
        indent = re.match(rb'[ \t]*', d[ls:s]).group(0)
        out += d[last:ls] + OPEN + nl + d[ls:le] + b'#else' + nl + indent + b'JA2_ASM_UNPORTED();' + nl + b'#endif' + nl
        last = le; cnt += 1
    out += d[last:]
    return bytes(out), cnt
if __name__ == '__main__':
    dry = '--dry-run' in sys.argv; tot = 0
    for f in [a for a in sys.argv[1:] if a != '--dry-run']:
        d = open(f, 'rb').read(); nd, c = guard(d); tot += c
        print(f'{f}: {c} block(s) guarded, {len(find_blocks(d)) - c} left for manual work')
        if not dry and c: open(f, 'wb').write(nd)
    print('total', tot)
