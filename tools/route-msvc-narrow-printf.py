#!/usr/bin/env python3
"""Route narrow printf calls whose literal format uses MSVC wide conversions
(%S, %C, %ls, %ws) to ja2_*_ms (src/platform/wstr16.h), which read them as
16-bit CHAR16 strings like MSVC does (D-003). glibc reads %S/%ls as 32-bit
wchar_t, which broke e.g. the save file names (quicksave went to a file
named "SavedGames"). Windows builds map the names back to the CRT.
Usage: tools/route-msvc-narrow-printf.py [--check]   (idempotent; scans src/)
"""
import os, re, sys
NAMES = {"sprintf": "ja2_sprintf_ms", "snprintf": "ja2_snprintf_ms", "fprintf": "ja2_fprintf_ms"}
CALL = re.compile(r'(?<![A-Za-z0-9_])(sprintf|snprintf|fprintf)(\s*\()([^;]*?)(?<![A-Za-z])"((?:[^"\\]|\\.)*)"')
SPEC = re.compile(r'%[-+ #0]*(?:\d+|\*)?(?:\.(?:\d+|\*))?(hh|h|ll|l|w|I64|L|z)?([A-Za-z%])')
TAG = "ja2_sprintf_ms sprintf"
SHIM = ("// Modified 2026-10-30 by the JA2 Native Port contributors: narrow printf with %S routed to ja2_*_ms (D-003).\r\n"
        "#ifndef JA2_NATIVE\r\n#define ja2_sprintf_ms sprintf\r\n#define ja2_snprintf_ms _snprintf\r\n"
        "#define ja2_fprintf_ms fprintf\r\n#endif\r\n")
def wide(fmt):
    for s in SPEC.finditer(fmt):
        l, c = s.group(1) or "", s.group(2)
        if (c in "SC" and l != "h") or (c in "sc" and l in ("l", "w")):
            return True
    return False
check = "--check" in sys.argv; todo = 0
for root, _, files in os.walk("src"):
    if root.startswith(("src/ext", "src/platform")):
        continue
    for f in sorted(files):
        if not f.endswith((".cpp", ".h")):
            continue
        p = os.path.join(root, f); s = open(p, encoding="latin-1", newline="").read()
        n = 0
        def sub(m):
            global n
            if not wide(m.group(4)):
                return m.group(0)
            n += 1
            return NAMES[m.group(1)] + m.group(0)[len(m.group(1)):]
        t = CALL.sub(sub, s)
        if not n:
            continue
        todo += n; print(("todo " if check else "fixed"), p, n)
        if check:
            continue
        if TAG not in t:
            t = SHIM + t
        open(p, "w", encoding="latin-1", newline="").write(t)
sys.exit(1 if check and todo else 0)
