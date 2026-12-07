#!/usr/bin/env python3
"""Mechanical fix (A-3): rewrite #include lines in src/ (excluding src/ext) so that
 - backslashes become '/',
 - project headers use the exact on-disk case (MSVC search order: including file's dir,
   then the include dirs of the VS2010 projects),
 - Windows/CRT headers spelled with odd case ("Windows.h", "Stdio.h") become lowercase.
Only the include line is touched; bytes, encoding and line endings stay as they are.
Usage: python3 tools/fix-include-case.py [--dry-run]   Prints unresolved includes."""
import os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
SRC = os.path.join(ROOT, 'src')
INC_DIRS = ['.', 'ext/VFS/include', 'Utils', 'TileEngine', 'TacticalAI', 'ModularizedTacticalAI', 'Tactical',
            'Strategic', 'Standard Gaming Platform', 'Res', 'lua', 'Laptop', 'Multiplayer', 'Editor',
            'ext/libpng', 'ext/zlib']
SYS_LOWER = {'windows.h', 'stdio.h', 'stdlib.h', 'string.h', 'math.h', 'time.h', 'stdarg.h', 'wchar.h', 'memory.h',
             'malloc.h', 'ddraw.h', 'io.h', 'mbstring.h', 'direct.h', 'mmsystem.h', 'ctype.h'}
_cache = {}
def listdir_ci(d):
    if d not in _cache:
        try: _cache[d] = {n.lower(): n for n in os.listdir(d)}
        except OSError: _cache[d] = {}
    return _cache[d]
def resolve(base, rel):
    """Return the corrected relative spelling if rel exists under base (case-insensitively), else None."""
    cur, out = base, []
    for part in rel.split('/'):
        if part in ('.', '..', ''):
            cur = os.path.normpath(os.path.join(cur, part)) if part else cur; out.append(part); continue
        real = listdir_ci(cur).get(part.lower())
        if real is None: return None
        cur = os.path.join(cur, real); out.append(real)
    return '/'.join(out) if os.path.isfile(cur) else None
INC_RE = re.compile(rb'^(\s*#\s*include\s*)([<"])([^>"]+)([>"])', re.M)
dry = '--dry-run' in sys.argv
changed_files = 0; unresolved = {}
for dp, dn, fn in os.walk(SRC):
    rel_dp = os.path.relpath(dp, SRC)
    if rel_dp == 'ext' or rel_dp.startswith('ext' + os.sep):
        dn[:] = []; continue
    for f in fn:
        if not f.lower().endswith(('.cpp', '.c', '.h', '.hpp', '.inl')): continue
        path = os.path.join(dp, f)
        data = open(path, 'rb').read()
        def fix(m):
            pre, o, name, c = m.group(1), m.group(2), m.group(3).decode('latin-1'), m.group(4)
            n = name.replace('\\', '/')
            if n.lower() in SYS_LOWER and n != n.lower() and resolve(dp, n) is None:
                n = n.lower()
            else:
                for base in [dp] + [os.path.join(SRC, d) for d in INC_DIRS]:
                    r = resolve(base, n)
                    if r is not None: n = r; break
                else:
                    if o == b'"' or '/' in n: unresolved[name] = unresolved.get(name, 0) + 1
            return pre + o + n.encode('latin-1') + c
        new = INC_RE.sub(fix, data)
        if new != data:
            changed_files += 1
            if not dry: open(path, 'wb').write(new)
print(f'changed files: {changed_files}{" (dry run)" if dry else ""}')
for k, v in sorted(unresolved.items(), key=lambda x: -x[1]): print(f'unresolved: {v:4} {k}')
