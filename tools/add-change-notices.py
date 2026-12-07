#!/usr/bin/env python3
"""Add the SFI-SCLA clause 4 change notice to every modified upstream file that lacks one (LEGAL.md section 2).

Usage: python3 tools/add-change-notices.py [--check] [BASE]   (BASE: upstream import commit, default 5a3452d)
For each file under src/ (except src/platform, which is all new code) that differs from BASE and has no
"Modified YYYY-MM-DD" notice in its first 3 lines, inserts as line 1:
  // Modified <dates of the commits that changed it> by the JA2 Native Port contributors: <what>; see git log.
Byte-exact otherwise: keeps the file's line ending (CRLF or LF), encoding and a UTF-8 BOM.
--check: change nothing, list the files that would get a notice, exit 1 if there are any.
"""
import re, subprocess, sys

CATS = [  # (regex on the commit subject, short description); first match wins per commit
    (r'include (paths|case)', 'include paths in on-disk case'),
    (r'UTF-16LE to UTF-8', 're-encoded from UTF-16LE to UTF-8'),
    (r'wide literals|L""->u""', 'wide string literals as char16_t (u"")'),
    (r'wstring|wchar_t -> CHAR16|CHAR16', 'game text as char16_t'),
    (r'extern', 'extern on unsized array declarations'),
    (r'temporaries -> auto', 'iterator references bound to temporaries'),
    (r'Encyclopedia|guiEncyclopedia', 'encyclopedia filter text sizes'),
    (r'unsigned long -> UINT32|LP64|exact-width', '64-bit type widths'),
    (r'.', 'portability fixes for GCC/Linux'),
]
NOTICE = re.compile(rb'Modified \d{4}-\d{2}-\d{2}')


def git(*a):
    return subprocess.run(('git',) + a, check=True, capture_output=True).stdout.decode('utf-8', 'replace')


def main():
    args = [a for a in sys.argv[1:] if a != '--check']
    check = '--check' in sys.argv[1:]
    base = args[0] if args else '5a3452d'
    # --no-renames: a renamed+edited upstream file is still a modified upstream file; C/C++ only (a // line would break
    # CMake or XML files)
    files = [f for f in git('diff', '--no-renames', '--name-only', '--diff-filter=M', base, 'HEAD', '--', 'src', ':!src/platform').splitlines()
             if f and re.search(r'\.(c|cc|cpp|cxx|h|hpp|inl)$', f, re.I)]
    todo = []
    for f in files:
        data = open(f, 'rb').read()
        if any(NOTICE.search(l) for l in data.splitlines()[:3]):
            continue
        todo.append((f, data))
    if check:
        for f, _ in todo:
            print(f)
        print('%d file(s) without a change notice' % len(todo), file=sys.stderr)
        return 1 if todo else 0
    for f, data in todo:
        dates, whats = [], []
        for line in git('log', '--format=%ad\t%s', '--date=short', base + '..HEAD', '--', f).splitlines():
            d, s = line.split('\t', 1)
            if d not in dates:
                dates.append(d)
            w = next(w for r, w in CATS if re.search(r, s))
            if w not in whats:
                whats.append(w)
        dates.sort()
        if not dates:  # uncommitted edit only: the notice must carry a date (clause 4) and match NOTICE next time
            sys.exit('%s: no commit since %s touches it; commit first' % (f, base))
        eol = b'\r\n' if b'\r\n' in data[:4096] or (b'\n' not in data[:4096] and b'\r\n' in data) else b'\n'
        bom = b'\xef\xbb\xbf' if data.startswith(b'\xef\xbb\xbf') else b''
        head = ('// Modified %s by the JA2 Native Port contributors: %s; see git log.' % (', '.join(dates), ', '.join(whats))).encode('ascii')
        with open(f, 'wb') as fh:
            fh.write(bom + head + eol + data[len(bom):])
    print('%d notice(s) added' % len(todo))
    return 0


if __name__ == '__main__':
    sys.exit(main())
