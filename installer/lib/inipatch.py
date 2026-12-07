#!/usr/bin/env python3
"""JA2 Native Port: INI preset patcher (PLAN 7.7, BACKLOG H-6). Own code, stdlib only.

Preset format (UTF-8, '#' comments), one setting per line:
    <file relative to the game dir> [<Section>] <KEY> = <value>
The last matching key's value is replaced in place, preserving key alignment, inline comments, BOM, and
line endings. Existing whitespace immediately after '=' becomes one space. Missing keys go in the last
matching section; missing sections go at EOF.
Keys and sections match case-insensitively.

CLI: inipatch.py <game_dir> <preset> [--state FILE] [--update] [--dry-run]
  --state  JSON file with the values applied last time (game/.preset-applied.json)
  --update re-apply only keys whose current value still equals the value applied last time (user edits win)
"""
import json, os, re, sys

LINE = re.compile(r'^\s*(?P<file>[^\[]+?)\s+\[(?P<sec>[^\]]+)\]\s+(?P<key>[^=\s]+)\s*=\s*(?P<val>.*?)\s*$')
INI_SPACE = ' \t\r\n\v\f'
INI_LINE = re.compile(r'([^\r\n]*)(\r\n|\n|\r|\Z)')


def _value_span(value):
    start = len(value) - len(value.lstrip(' \t'))
    if value[start:start + 1] == '"':
        close = value.find('"', start + 1)
        comment = value.find(';', close + 1) if close != -1 else -1
    else:
        comment = value.find(';')
    end = len(value) if comment == -1 else comment
    return start, start + len(value[start:end].rstrip(INI_SPACE))


def parse_preset(path):
    out = []
    with open(path, encoding='utf-8') as f:
        for n, raw in enumerate(f, 1):
            s = raw.strip()
            if not s or s.startswith('#'):
                continue
            m = LINE.match(s)
            if not m:
                raise ValueError('%s:%d: bad preset line: %s' % (path, n, s))
            out.append((m['file'].strip(), m['sec'].strip(), m['key'], m['val']))
    return out


def ci_path(root, rel):
    """Resolve rel below root case-insensitively (the game data mixes case, e.g. Ja2_Settings.INI)."""
    cur = root
    for part in rel.replace('\\', '/').split('/'):
        exact = os.path.join(cur, part)
        if os.path.exists(exact):
            cur = exact
            continue
        try:
            hit = [e for e in os.listdir(cur) if e.lower() == part.lower()]
        except OSError:
            hit = []
        cur = os.path.join(cur, hit[0] if hit else part)
    return cur


class Ini:
    def __init__(self, path):
        self.path = path
        self.nl = '\r\n'
        self.bom = ''
        self._lines = []
        self._endings = []
        self.trailing = True
        if os.path.exists(path):
            with open(path, 'r', encoding='latin-1', newline='') as f:
                data = f.read()
            if data.startswith('\xef\xbb\xbf'):
                self.bom, data = data[:3], data[3:]
            for line, end in INI_LINE.findall(data):
                if line or end:
                    self._lines.append(line)
                    self._endings.append(end)
            if self._endings:
                self.nl = self._endings[0] or self.nl
                self.trailing = bool(self._endings[-1])

    @property
    def lines(self):
        return self._lines

    @lines.setter
    def lines(self, lines):
        self._lines = lines
        self._endings = [self.nl] * len(lines)

    def _find(self, sec, key):
        sec, key = sec.lower(), key.lower()
        start, end, match = None, None, None
        in_section = False
        for i, line in enumerate(self.lines):
            s = line.strip(INI_SPACE)
            if s.startswith('['):
                name = s[1:].partition(']')[0].strip(INI_SPACE)
                if name:
                    if in_section:
                        end = i
                    in_section = name.lower() == sec
                    if in_section:
                        start, end = i + 1, len(self.lines)
                    continue
            if in_section and not s.startswith((';', '#')) and '=' in s:
                if s.partition('=')[0].strip(INI_SPACE).lower() == key:
                    match = i
        return start, end, match

    def get(self, sec, key):
        _, _, match = self._find(sec, key)
        if match is None:
            return None
        value = self.lines[match].partition('=')[2]
        start, end = _value_span(value)
        return value[start:end].strip(INI_SPACE)

    def _insert(self, index, line):
        if index and not self._endings[index - 1]:
            self._endings[index - 1] = self.nl
        self.lines.insert(index, line)
        self._endings.insert(index, self.nl)

    def set(self, sec, key, val):
        a, b, match = self._find(sec, key)
        if match is not None:
            head, equal, value = self.lines[match].partition('=')
            start, end = _value_span(value)
            if start == end and end < len(value):
                val += ' '
            spacing = ' ' if start else ''
            self.lines[match] = head + equal + spacing + val + value[end:]
            return
        if a is None:
            if self.lines and self.lines[-1].strip(INI_SPACE):
                self._insert(len(self.lines), '')
            self._insert(len(self.lines), '[%s]' % sec)
            a = b = len(self.lines)
        while b > a and not self.lines[b - 1].strip(INI_SPACE):
            b -= 1  # keep blank separator lines after the new key
        self._insert(b, '%s = %s' % (key, val))

    def text(self):
        if not self.lines:
            return self.bom
        body = ''.join(line + end for line, end in zip(self.lines[:-1], self._endings))
        ending = (self._endings[-1] or self.nl) if self.trailing else ''
        return self.bom + body + self.lines[-1] + ending

    def save(self):
        os.makedirs(os.path.dirname(self.path) or '.', exist_ok=True)
        tmp = self.path + '.ja2n-new'
        with open(tmp, 'w', encoding='latin-1', newline='') as f:
            f.write(self.text())
        os.replace(tmp, self.path)


def apply(game, preset_entries, state=None, update=False, dry_run=False, log=print):
    """Apply entries; returns (new_state, changes). state maps 'file|sec|key' -> value applied last time."""
    state = dict(state or {})
    files, changes = {}, []
    for rel, sec, key, val in preset_entries:
        path = ci_path(game, rel)
        ini = files.setdefault(path, Ini(path))
        cur = ini.get(sec, key)
        sk = '%s|%s|%s' % (rel, sec, key)
        if update and sk in state and cur is not None and cur != state[sk]:
            log('keep  %s [%s] %s = %s (changed by the user; preset %s)' % (rel, sec, key, cur, val))
            continue
        if cur != val:
            changes.append((rel, sec, key, cur, val))
            log('set   %s [%s] %s: %s -> %s' % (rel, sec, key, cur if cur is not None else '(missing)', val))
            ini.set(sec, key, val)
        state[sk] = val
    if not dry_run:
        for path, ini in files.items():
            if any(ci_path(game, c[0]) == path for c in changes):
                ini.save()
    return state, changes


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(description='Apply a JA2 Native Port INI preset to a game dir.')
    ap.add_argument('game'); ap.add_argument('preset')
    ap.add_argument('--state'); ap.add_argument('--update', action='store_true'); ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args(argv)
    st = {}
    if a.state and os.path.exists(a.state):
        with open(a.state, encoding='utf-8') as f:
            st = json.load(f)
    st, ch = apply(a.game, parse_preset(a.preset), st, a.update, a.dry_run)
    if a.state and not a.dry_run:
        with open(a.state, 'w', encoding='utf-8') as f:
            json.dump(st, f, indent=1, sort_keys=True)
    print('%d change(s)%s' % (len(ch), ' (dry run)' if a.dry_run else ''))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
