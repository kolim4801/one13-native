#!/usr/bin/env python3
# Inventory of a JA2 data tree as the game's VFS sees it: one TSV line per file with layer, virtual path, size and
# sha256. SLF libraries are listed entry by entry (path inside = the library's own path prefix + entry name).
# Reads only; writes the TSV to stdout. Used by the Wildfire extras audit (docs/plan/wildfire-extras.md); the
# output describes the user's own files and stays outside the repository.
# Usage: tools/ja2-inventory.py LAYER_DIR [LAYER_DIR ...]   (lowest priority first, e.g. Data Data-1.13 Data-AR)
import csv, hashlib, os, struct, sys

LEGACY_HEADER = ('# layer', 'path', 'size', 'sha256')
HEADER = (*LEGACY_HEADER, 'format=csv1')

def slf_entries(path):
    with open(path, 'rb') as f:
        d = f.read()
    if len(d) < 532:
        raise ValueError('%s: too short for an SLF header' % path)
    prefix = d[256:512].split(b'\0')[0].decode('latin-1')
    n = struct.unpack_from('<i', d, 512)[0]
    version = struct.unpack_from('<H', d, 522)[0]
    stride = 280 if version >= 0x200 else 276
    base = len(d) - n * stride
    if n < 0 or base < 532:
        raise ValueError('%s: bad entry count %d' % (path, n))
    for i in range(n):
        e = d[base + i * stride: base + (i + 1) * stride]
        if e[264] != 0:  # deleted/old entry
            continue
        off, ln = struct.unpack_from('<II', e, 256)
        if off < 532 or off + ln > base:
            raise ValueError('%s: entry %d outside the file' % (path, i))
        name = e[:256].split(b'\0')[0].decode('latin-1')
        virtual = prefix.rstrip('/\\') + '/' + name.lstrip('/\\') if prefix else name
        yield virtual, d[off:off + ln]

def norm(p):
    return p.replace('\\', '/').lower().lstrip('/')

def main(layers):
    if not layers or layers[0] in ('-h', '--help'):
        print('usage: ja2-inventory.py LAYER_DIR [LAYER_DIR ...]', file=sys.stderr)
        return 2
    for layer in layers:
        if not os.path.isdir(layer):
            print('ja2-inventory.py: not a directory: %s' % layer, file=sys.stderr)
            return 2
    w = csv.writer(sys.stdout, delimiter='\t').writerow
    w(HEADER)
    for layer in layers:
        name = os.path.basename(os.path.normpath(layer))
        # the layer's SLF libraries first, then its loose files: loose files override library entries in the VFS
        # and consumers let later lines win
        for f in sorted(os.listdir(layer)):
            p = os.path.join(layer, f)
            if f.lower().endswith('.slf') and os.path.isfile(p):
                for ep, data in slf_entries(p):
                    w((f'{name}:{f.lower()}', norm(ep).replace('//', '/'), len(data),
                       hashlib.sha256(data).hexdigest()))
        for root, dirs, files in os.walk(layer):
            dirs.sort()
            for f in sorted(files):
                p = os.path.join(root, f)
                rel = norm(os.path.relpath(p, layer))
                if f.lower().endswith('.slf') and root == layer:
                    continue
                h = hashlib.sha256()
                with open(p, 'rb') as fh:
                    for blk in iter(lambda: fh.read(1 << 20), b''):
                        h.update(blk)
                w((name, rel, os.path.getsize(p), h.hexdigest()))
    return 0

if __name__ == '__main__':
    try:
        sys.exit(main(sys.argv[1:]))
    except (OSError, ValueError) as exc:
        print(f'ja2-inventory.py: {exc}', file=sys.stderr)
        sys.exit(2)
