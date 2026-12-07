#!/usr/bin/env python3
"""List global functions that a mod's Lua scripts call but our source never registers.
Usage: tools/lua-api-diff.py <game-dir> [data-dir ...]   (default data dirs: Data Data-1.13 Data-AR)
Read-only on the game dir; prints names + first callers. Heuristic (string scan, comments stripped)."""
import glob, os, re, sys
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
game = sys.argv[1]; dirs = sys.argv[2:] or ['Data', 'Data-1.13', 'Data-AR']
reg = set()
for f in glob.glob(root + '/src/**/*.cpp', recursive=True):
    s = open(f, encoding='latin-1').read()
    reg |= set(re.findall(r'lua_register\s*\([^,]+,\s*"(\w+)"', s))
    reg |= set(re.findall(r'\{\s*"(\w+)"\s*,\s*l_\w+\s*\}', s))
calls, defs = {}, set()
for d in dirs:
    for f in glob.glob(f'{game}/{d}/Scripts/**/*.lua', recursive=True):
        s = open(f, encoding='latin-1').read()
        s = re.sub(r'--\[\[.*?\]\]', '', s, flags=re.S); s = re.sub(r'--[^\n]*', '', s)
        defs |= set(re.findall(r'function\s+([\w.:]+)', s))
        for m in re.finditer(r'(?<![\w.:])([A-Za-z_]\w*)\s*\(', s):
            calls.setdefault(m.group(1), set()).add(d + '/' + os.path.relpath(f, f'{game}/{d}'))
skip = {'if', 'elseif', 'while', 'and', 'or', 'not', 'function', 'return', 'until', 'for', 'in', 'local',
        'print', 'pairs', 'ipairs', 'tostring', 'tonumber', 'type', 'require', 'dofile', 'assert', 'error',
        'pcall', 'select', 'unpack', 'next', 'setmetatable', 'getmetatable', 'rawget', 'rawset'}
miss = sorted(k for k in calls if k not in reg and k not in defs and k not in skip)
print(f'{len(reg)} registered, {len(miss)} called-but-unregistered')
for k in miss: print(k, sorted(calls[k])[:3])
