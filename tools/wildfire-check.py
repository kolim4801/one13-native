#!/usr/bin/env python3
# Wildfire extras conflict checker (docs/plan/wildfire-extras.md, D-042). Read-only; own code, stdlib only.
# Compares the user's own GOG "Jagged Alliance 2: Wildfire" data with its Classic DLC (vanilla) and with an
# installed Arulco Revisited / 1.13 tree, and lists every Wildfire file that differs from vanilla with its status:
#   ar-identical       AR has the same path with the same bytes (nothing to add)
#   ar-has-path        AR has a file at that path (name collision: SKIP)
#   ar-has-same-bytes  AR has the same bytes under another path (duplicate: SKIP)
#   ar-free/inert      no name or byte overlap, but nothing in AR references it (no effect: SKIP)
#   ar-free/used       no overlap and AR references it (the only possible MERGE candidates; still needs review)
# A file counts as referenced when its full virtual path (case-insensitive, \ or /) occurs in an AR XML/Lua/INI
# table; for maps when AR enables the sector (<sector>_a.dat: a 1 in AltSectors.xml; <sector>_b<N>.dat: "<SECTOR>-<N>"
# in initunderground.lua); for tilesets/<n>/[t/]<file> when Ja2Set.dat.xml lists <file> in tileset n, or (n = 0, the
# engine's generic fallback) in a tileset k that has no tilesets/<k>/<file> of its own in AR.
# Usage: tools/wildfire-check.py --wildfire WF_DATA --classic CLASSIC_DATA --ar LAYER [--ar LAYER ...]
#                                [--ar-inventory TSV] [--out TSV]
#   AR layers lowest priority first, e.g. game/Data game/Data-1.13 game/Data-AR. --ar-inventory: use a saved
#   tools/ja2-inventory.py TSV of the same layers instead of hashing them again. Exit 0 = ok, 2 = usage.
# The TSV describes the user's files: keep it outside the repository.
import argparse, collections, csv, importlib.util, io, os, re, sys
from itertools import chain

here = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('ja2inv', os.path.join(here, 'ja2-inventory.py'))
inv = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(inv)

TEXT = ('.xml', '.lua', '.ini')


def read_inventory(stream, name):
    d = {}
    first = next(stream, '')
    header = tuple(first.rstrip('\r\n').split('\t'))
    quoted = header == inv.HEADER
    has_header = quoted or header == inv.LEGACY_HEADER
    row_number = 2 if has_header else 1
    if quoted:
        reader = csv.reader(stream, delimiter='\t', strict=True)
    else:
        lines = stream if has_header else chain((first,), stream)
        reader = (line.rstrip('\r\n').split('\t') for line in lines)
    while True:
        if quoted:
            row_number = reader.line_num + 2
        try:
            row = next(reader, None)
            if row is None:
                break
            if not row or row == ['']:
                row_number += 1
                continue
            if len(row) != 4:
                raise ValueError('expected four fields')
            layer, path, size, h = row
            if not layer or '\0' in layer:
                raise ValueError('invalid layer')
            if not path or '\0' in path:
                raise ValueError('invalid path')
            if not re.fullmatch(r'[0-9]+', size):
                raise ValueError('invalid size')
            if not re.fullmatch(r'[0-9a-fA-F]{64}', h):
                raise ValueError('invalid SHA-256')
            d[path] = (layer, int(size), h.lower())  # later layers win, as in the VFS
            row_number += 1
        except (csv.Error, ValueError) as exc:
            raise ValueError(f'{name}: row {row_number}: {exc}') from exc
    return d


def inventory(layers=None, tsv=None):
    if tsv:
        with open(tsv, encoding='utf-8', newline='') as stream:
            return read_inventory(stream, tsv)
    buf = io.StringIO(newline='')
    old, sys.stdout = sys.stdout, buf
    try:
        if inv.main(layers):
            raise ValueError(f"Unable to inventory layers: {layers}")
    finally:
        sys.stdout = old
    buf.seek(0)
    return read_inventory(buf, ', '.join(layers))


def ar_texts(layers):
    """AR's loose XML/Lua/INI tables as one lower-case text (\\ -> /), the AltSectors/underground keys and the
    Ja2Set.dat.xml file lists per tileset index."""
    chunks, alt, under, tsets = [], set(), set(), {}
    files_by_rel = {}  # higher layers override lower ones, as in the VFS
    for layer in layers:
        for root, dirs, files in os.walk(layer):
            for f in files:
                if f.lower().endswith(TEXT):
                    p = os.path.join(root, f)
                    files_by_rel[os.path.relpath(p, layer).replace('\\', '/').lower()] = p
    for rel, p in sorted(files_by_rel.items()):
        f = os.path.basename(rel)
        t = open(p, 'rb').read().decode('latin-1').lower().replace('\\', '/')
        # comments never reference anything (initunderground.lua documents "A9-1" in a comment)
        if f.endswith('.lua'):
            t = re.sub(r'--\[(=*)\[.*?\]\1\]', ' ', t, flags=re.S)
            t = re.sub(r'--[^\n]*', ' ', t)
        elif f.endswith('.xml'):
            t = re.sub(r'<!--.*?-->', ' ', t, flags=re.S)
        else:
            t = re.sub(r'(?m)^\s*;.*$', ' ', t)
        chunks.append(t)
        if f.lower() == 'altsectors.xml':
            for row, vals in re.findall(r'<row\s+y="([a-p])">([^<]*)</row>', t):
                for i, v in enumerate(vals.split()):
                    if v == '1':
                        alt.add('%s%d' % (row, i + 1))
        elif f.lower() == 'initunderground.lua':
            under |= set(k.replace('-', '_b') for k in re.findall(r'"([a-p]\d{1,2}-\d)"', t))
        elif f.lower() == 'ja2set.dat.xml':
            tsets = {int(i): set(re.findall(r'<file[^>]*>\s*([^<\s]+)\s*</file>', body))
                     for i, body in re.findall(r'<tileset\s+index="(\d+)">(.*?)</tileset>', t, re.S)}
    text = '\n'.join(chunks)
    # BurstSounds.xml style "sounds/weapons/9mm burst %d.wav": every number the engine may substitute
    pats = {p.strip() for p in re.findall(r'[^<>"\n]*%d[^<>"\n]*', text)}
    expanded = {p.replace('%d', str(i)) for p in pats for i in range(100)}
    return (text, expanded), alt, under, tsets


def referenced(path, ctx, ar):
    (text, expanded), alt, under, tsets = ctx
    parts = path.split('/')
    name = parts[-1]
    m = re.fullmatch(r'([a-p]\d{1,2})(_a|_b\d)(_a)?\.(dat|sti)', name)
    if m and parts[0] in ('maps', 'radarmaps'):
        # _bN_a (an underground alternate) counts as soon as the sector exists: a candidate is reviewed by hand anyway
        return (m.group(1) in alt) if m.group(2) == '_a' else (m.group(1) + m.group(2) in under)
    if parts[0] == 'tilesets' and len(parts) >= 3 and parts[1].isdigit():
        sub = '/'.join(parts[2:-1])
        n = int(parts[1])
        listed = {name, re.sub(r'\.jsd$', '.sti', name)}  # a .jsd belongs to the .sti of the same name
        if n:
            return bool(listed & set(tsets.get(n, ())))
        # tileset 0 is the fallback: used where a tileset lists the file but has no copy of its own (either folder)
        own = lambda k: any('/'.join(['tilesets', str(k)] + s + [x]) in ar for s in ([sub] if sub else [], []) for x in listed)
        return any(listed & set(fs) and not own(k) for k, fs in tsets.items())
    if path in expanded:
        return True
    return re.search(r'(?<![a-z0-9_.-])' + re.escape(path) + r'(?![a-z0-9_])', text) is not None


def classify(wf, cl, ar, ctx):
    by_hash = collections.defaultdict(list)
    for p, (_, _, h) in ar.items():
        by_hash[h].append(p)
    rows = []
    for p, (layer, size, h) in sorted(wf.items()):
        if p in cl and cl[p][2] == h:
            continue
        kind = 'wf-changed' if p in cl else 'wf-new'
        if p in ar:
            st = 'ar-identical' if ar[p][2] == h else 'ar-has-path'
        elif h in by_hash:
            st = 'ar-has-same-bytes'
        else:
            st = 'ar-free/used' if referenced(p, ctx, ar) else 'ar-free/inert'
        rows.append((kind, st, layer, p, size, h))
    return rows


def main(argv):
    ap = argparse.ArgumentParser(description='Wildfire extras conflict checker (read-only)')
    ap.add_argument('--wildfire', required=True)
    ap.add_argument('--classic', required=True)
    ap.add_argument('--ar', action='append', required=True)
    ap.add_argument('--ar-inventory')
    ap.add_argument('--out')
    a = ap.parse_args(argv)
    for d in [a.wildfire, a.classic] + a.ar:
        if not os.path.isdir(d):
            print('not a directory: %s' % d, file=sys.stderr)
            return 2
    if a.ar_inventory and not os.path.isfile(a.ar_inventory):
        print('not a file: %s' % a.ar_inventory, file=sys.stderr)
        return 2
    try:
        wf, cl = inventory([a.wildfire]), inventory([a.classic])
        ar = inventory(tsv=a.ar_inventory) if a.ar_inventory else inventory(a.ar)
    except (OSError, ValueError) as exc:
        print(f'wildfire-check.py: {exc}', file=sys.stderr)
        return 2
    rows = classify(wf, cl, ar, ar_texts(a.ar))
    if a.out:
        with open(a.out, 'w', encoding='utf-8', newline='') as f:
            writer = csv.writer(f, delimiter='\t')
            writer.writerow(('# class', 'status', 'wf_layer', 'path', 'size', 'sha256'))
            writer.writerows(rows)
    c = collections.Counter((r[1], r[3].split('/')[0] if '/' in r[3] else '(root)') for r in rows)
    for (st, top), n in sorted(c.items()):
        print('%-18s %-14s %d' % (st, top, n))
    used = [r[3] for r in rows if r[1] == 'ar-free/used']
    for p in used:
        print('candidate: %s' % p)
    print('wildfire files differing from vanilla: %d; MERGE candidates (ar-free and referenced): %d' % (len(rows), len(used)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
