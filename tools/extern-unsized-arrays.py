#!/usr/bin/env python3
"""Mechanical fix: header lines like `STR16 gzFoo[];` (an unsized array at namespace scope without
`extern`) are tentative declarations MSVC accepts but GCC/Clang reject ("storage size isn't
known"). Prefix them with `extern`. Only lines at brace depth 0 (outside struct/class/enum/
function bodies; namespace braces are not counted) are changed. Usage: [--dry-run] (scans src/,
excluding src/ext and src/platform)."""
import os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
SRC = os.path.join(ROOT, 'src')
DECL = re.compile(rb'^([ \t]*)(?!extern\b|static\b|return\b|typedef\b|friend\b)((?:const\s+|unsigned\s+|signed\s+)*[A-Za-z_][\w:]*(?:\s*<[^;{}()]*>)?[\s\*&]+(?:const\s*\*?\s*)*)([A-Za-z_]\w*)(\s*\[\s*\])((?:\s*\[[^\]\n]*\])*\s*;)', re.M)
def depth_map(data):
    # brace depth per offset, ignoring comments/strings; 'namespace X {' braces don't count
    depth = 0; stack = []; out = {}; i = 0; n = len(data); line_start = 0
    while i < n:
        c = data[i:i+1]
        if data.startswith(b'//', i): j = data.find(b'\n', i); i = n if j < 0 else j; continue
        if data.startswith(b'/*', i): j = data.find(b'*/', i + 2); i = n if j < 0 else j + 2; continue
        if c in (b'"', b"'"):
            j = i + 1
            while j < n and data[j:j+1] != c and data[j:j+1] != b'\n': j += 2 if data[j:j+1] == b'\\' else 1
            i = j + 1; continue
        if c == b'\n': out[i + 1] = depth
        if c == b'{':
            head = data[max(0, i - 200):i]; ns = re.search(rb'(namespace(\s+\w+)?|extern\s+"C")\s*$', head)
            stack.append(bool(ns));  depth += 0 if ns else 1
        elif c == b'}' and stack:
            if not stack.pop(): depth -= 1
        i += 1
    return out
def main():
    dry = '--dry-run' in sys.argv; total = 0
    for dp, dn, fn in os.walk(SRC):
        if os.path.relpath(dp, SRC).split(os.sep)[0] in ('ext', 'platform'): dn[:] = []; continue
        for f in fn:
            if not f.lower().endswith(('.h', '.hpp')): continue
            p = os.path.join(dp, f); data = open(p, 'rb').read(); dm = depth_map(data); edits = []
            for m in DECL.finditer(data):
                if dm.get(m.start(), 0 if m.start() == 0 else -1) != 0: continue
                edits.append(m)
            if not edits: continue
            out = bytearray(data)
            for m in reversed(edits): out[m.start(2):m.start(2)] = b'extern '
            for m in edits: print(os.path.relpath(p, SRC), m.group(0).strip().decode('latin-1'))
            total += len(edits)
            if not dry: open(p, 'wb').write(bytes(out))
    print(total, 'declarations', '(dry run)' if dry else '')
main()
