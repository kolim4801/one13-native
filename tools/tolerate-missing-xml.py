#!/usr/bin/env python3
"""Make a TableData XML reader return TRUE when its file is absent (JA2_NATIVE only).

The r7609 release ja2.exe has no reader for these files and its data ships
without them; the newer trunk source we build requires them (DECISIONS D-028).
Usage: tools/tolerate-missing-xml.py <file.cpp>:<XmlName> ...   (idempotent)
"""
import re, sys
TAG = "(see DECISIONS D-028)"
for arg in sys.argv[1:]:
    path, name = arg.split(":")
    s = open(path, newline="").read()
    if TAG in s:
        print("ok   ", path); continue
    pat = re.compile(r"(\thFile = FileOpen\( fileName, FILE_ACCESS_READ, FALSE \);\r\n\tif \( !hFile \)\r\n)(\t\treturn\s*\(\s*([A-Za-z]+)\s*\);\r\n)")
    m = pat.search(s)
    if not m:
        sys.exit("no FileOpen/return pattern in " + path)
    repl = (m.group(1) + "#ifdef JA2_NATIVE\r\n\t\treturn( TRUE ); // r7609 release data has no %s %s\r\n#else\r\n" % (name, TAG)
            + m.group(2) + "#endif\r\n")
    s = s[:m.start()] + repl + s[m.end():]
    s = "// Modified 2026-10-30 by the JA2 Native Port contributors: missing %s is not fatal.\r\n" % name + s
    open(path, "w", newline="").write(s)
    print("fixed", path)
