#!/bin/sh
# Release tarball for one architecture. Contains native C11 installer/engine binaries, manifests, presets,
# credits, docs, and optional verified mod payloads.
# Usage: scripts/package.sh [--stage DIR] [--out DIR] [--version V] [--arch x86_64|aarch64] [--langs 'en de fr pl ru'] [--mods-dir DIR] [--hud-atlas ZIP] [--legion2-languages ZIP]
# Output: <out>/ja2-native-port-<ver>-linux-<arch>.tar.gz (+ .sha256) and optionally <out>/ja2-native-port-<ver>-linux-<arch>-all-mods.tar (+ .sha256).
set -eu
cd "$(dirname "$0")/.."
stage=stage out=dist ver='' arch='' langs='' strict=0 mods_dir='' hud_atlas='' hud_atlas_name=''
legion2_languages='' legion2_languages_name=''
while [ $# -gt 0 ]; do
  case "$1" in
    --stage) stage=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --version) ver=${2:?}; shift 2 ;;
    --arch) arch=${2:?}; shift 2 ;;
    --langs) langs=${2:?}; strict=1; shift 2 ;;
    --mods-dir) mods_dir=${2:?}; shift 2 ;;
    --hud-atlas) hud_atlas=${2:?}; shift 2 ;;
    --legion2-languages) legion2_languages=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,6p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
[ -z "$hud_atlas" ] || hud_atlas_name=$(sh scripts/check-hud-atlas.sh "$hud_atlas")
[ -z "$legion2_languages" ] || legion2_languages_name=$(sh scripts/check-staged-mod.sh legion2-languages "$legion2_languages")
for ini in Ja2_Options.INI Skills_Settings.INI; do
  [ -f "installer/plus_ai/$ini" ] || { echo "missing installer/plus_ai/$ini" >&2; exit 1; }
done
[ -f installer/gamecontrollerdb.txt ] || { echo "missing installer/gamecontrollerdb.txt" >&2; exit 1; }
if [ "$strict" = 1 ]; then
  set -f
  # shellcheck disable=SC2086
  set -- $langs
  set +f
  [ $# -gt 0 ] || { echo "--langs requires at least one language" >&2; exit 2; }
  for l do
    case "$l" in en|de|fr|pl|ru) ;; *) echo "unsupported language: $l" >&2; exit 2 ;; esac
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      [ -f "$stage/bin/$exe-$l" ] || { echo "missing $stage/bin/$exe-$l" >&2; exit 1; }
    done
  done
fi
set --
for l in en de fr pl ru; do
  [ ! -f "$stage/bin/ja2-$l" ] || set -- "$@" "$stage/bin/ja2-$l"
done
[ $# -gt 0 ] || { echo "no $stage/bin/ja2-<lang>; run scripts/build-linux.sh --lang en --prefix $stage first" >&2; exit 1; }
for exe in ja2-ub ja2-ai ja2-ub-ai; do
  for l in en de fr pl ru; do
    [ ! -f "$stage/bin/$exe-$l" ] || set -- "$@" "$stage/bin/$exe-$l"
  done
done
for exe in ja2n-install ja2n-campaign ja2-setup-gui ja2-campaign-gui ja2-aimnas-editor; do
  [ ! -f "$stage/bin/$exe" ] || set -- "$@" "$stage/bin/$exe"
done
case "$arch" in x86_64|aarch64|'') ;; *) echo "unsupported arch: $arch" >&2; exit 2 ;; esac
[ -n "$ver" ] || ver=$(git describe --always --dirty 2>/dev/null || echo 1.6.2)
[ -n "${SOURCE_DATE_EPOCH:-}" ] || SOURCE_DATE_EPOCH=$(git log -1 --format=%ct 2>/dev/null || echo 0)
export SOURCE_DATE_EPOCH
mkdir -p "$out"
python3 - "$stage" "$out" "$ver" "$arch" "$mods_dir" "$hud_atlas" "$hud_atlas_name" "$legion2_languages" "$legion2_languages_name" "$@" <<'PY'
import gzip, hashlib, io, json, os, re, sys, tarfile

stage, out, ver, arch, mods_dir, hud_atlas, hud_atlas_name = sys.argv[1:8]
legion2_languages, legion2_languages_name = sys.argv[8:10]
bins = sys.argv[10:]
MACH = {62: 'x86_64', 183: 'aarch64'}
for b in bins:
    with open(b, 'rb') as f:
        h = f.read(20)
    if h[:4] != b'\x7fELF' or h[4] != 2:
        sys.exit('%s is not a 64-bit ELF binary' % b)
    m = MACH.get(int.from_bytes(h[18:20], 'little' if h[5] == 1 else 'big'))
    if not m or (arch and m != arch):
        sys.exit('%s is not an %s ELF binary' % (b, arch or 'x86_64/aarch64'))
    arch = arch or m

name = 'ja2-native-port-%s-linux-%s' % (ver, arch)
DATA = re.compile(r'\.(slf|sti|smk|bik|wav|ogg|mp3|pcx|jsd|edt|dat|sav|7z|zip|rar|exe|dll|png|jpe?g|bmp|tga)$', re.I)
ALLOWED = lambda d: (d.startswith('installer/custom_imp_faces/IMPFaces/') and d.lower().endswith('.sti')) or d == 'installer/vim1s/cover.png'

files = [(b, 'bin/' + os.path.basename(b), 0o755) for b in bins]
for top in ('installer', 'manifests/lang'):
    for root, dirs, fs in os.walk(top):
        dirs[:] = sorted(d for d in dirs if d not in ('__pycache__', 'win64', 'c', 'lib') and not d.startswith('.'))
        for f in sorted(fs):
            if f.endswith('.pyc') or f.startswith('.'):
                continue
            p = os.path.join(root, f)
            files.append((p, p, 0o755 if os.access(p, os.X_OK) else 0o644))
for p in ('tools/unified-item-pool.py', 'tools/ub-sector-audit.py',
          'tools/metavira-to-113.py', 'tools/aimnas-bigmap-complete.py'):
    files.append((p, p, 0o755))
for p in ('README.md', 'CREDITS.md', 'CHANGELOG.md', 'LICENSE', 'LICENSES.md', 'LEGAL.md', 'docs/user-guide.md',
          'Shaders/xbr/xbr-lv2-noblend.glsl',
          'src/ext/VFS/COPYING', 'src/ext/libpng/LICENSE', 'src/ext/libsmacker/COPYING',
          'src/ext/libbinkdec/COPYING', 'docs/third-party/dr-mp3-LICENSE.txt',
          'src/ext/zlib/README', 'src/ext/VFS/ext/7z/doc/lzma.txt',
          'docs/third-party/lua-5.1-LICENSE.txt', 'docs/third-party/expat-COPYING.txt',
          'docs/third-party/stb-vorbis-LICENSE.txt', 'docs/third-party/utfcpp-LICENSE.txt'):
    files.append((p, p, 0o644))
bad = [d for _, d, _ in files if DATA.search(d) and not ALLOWED(d)]
if bad:
    sys.exit('refusing to package data/binary file types: %s' % bad)
if hud_atlas:
    files.append((hud_atlas, 'mods/' + hud_atlas_name, 0o644))
if legion2_languages:
    files.append((legion2_languages, 'mods/' + legion2_languages_name, 0o644))

mtime = int(os.environ['SOURCE_DATE_EPOCH'])

def add_bytes(t, pkg_root, arc, data, mode):
    i = tarfile.TarInfo('%s/%s' % (pkg_root, arc))
    i.size = len(data)
    i.mode = mode
    i.mtime = mtime
    i.uid = i.gid = 0
    i.uname = i.gname = ''
    t.addfile(i, io.BytesIO(data))

def add_file_stream(t, pkg_root, arc, src, mode):
    st = os.stat(src)
    i = tarfile.TarInfo('%s/%s' % (pkg_root, arc))
    i.size = st.st_size
    i.mode = mode
    i.mtime = mtime
    i.uid = i.gid = 0
    i.uname = i.gname = ''
    with open(src, 'rb') as f:
        t.addfile(i, f)

def sha256_stream(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        while True:
            chunk = f.read(4 * 1024 * 1024)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()

def write_common_meta(t, pkg_root):
    install_sh = (
        b'#!/bin/sh\n'
        b'SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'
        b'export JA2_PKG_DIR="$SCRIPT_DIR"\n'
        b'if [ -x "$SCRIPT_DIR/bin/ja2n-install" ]; then\n'
        b'  exec "$SCRIPT_DIR/bin/ja2n-install" "$@"\n'
        b'fi\n'
        b'exec "$SCRIPT_DIR/installer/ja2n-install" "$@"\n'
    )
    add_bytes(t, pkg_root, 'install', install_sh, 0o755)
    if any(os.path.basename(b) == 'ja2-setup-gui' for b in bins):
        setup_sh = (
            b'#!/bin/sh\nset -eu\n'
            b'SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'
            b'export JA2_PKG_DIR="$SCRIPT_DIR"\n'
            b'exec "$SCRIPT_DIR/bin/ja2-setup-gui" "$@"\n'
        )
        add_bytes(t, pkg_root, 'setup-gui', setup_sh, 0o755)
    add_bytes(t, pkg_root, 'VERSION', ('%s linux-%s\n' % (ver, arch)).encode(), 0o644)

light_path = os.path.join(out, name + '.tar.gz')
with open(light_path + '.part', 'wb') as raw, \
        gzip.GzipFile(filename='', mode='wb', fileobj=raw, mtime=mtime) as gz, \
        tarfile.open(fileobj=gz, mode='w', format=tarfile.PAX_FORMAT) as t:
    for src, arc, mode in files:
        add_file_stream(t, name, arc, src, mode)
    write_common_meta(t, name)
os.replace(light_path + '.part', light_path)
lh = sha256_stream(light_path)
with open(light_path + '.sha256', 'w') as f:
    f.write('%s  %s\n' % (lh, os.path.basename(light_path)))
print('package %s (%d files, %d bytes, sha256 %s)' % (light_path, len(files) + 3, os.path.getsize(light_path), lh))

if mods_dir:
    comp_doc = json.load(open('installer/manifests/components.json', encoding='utf-8'))
    mods_list = []
    for c in comp_doc.get('components', []):
        cid = c.get('id')
        if (cid == 'hud-scenery' and hud_atlas) or (cid == 'legion2-languages' and legion2_languages):
            continue
        arc = c.get('download_archive') or c.get('archive')
        if not arc:
            continue
        p = os.path.join(mods_dir, arc)
        exp_sz = c.get('download_size') or c.get('size') or 0
        exp_sha = (c.get('download_sha256') or c.get('sha256') or '').lower()
        if not os.path.isfile(p) or (exp_sz and os.path.getsize(p) != exp_sz):
            sys.exit('missing or size-mismatched verified mod in --mods-dir: %s' % p)
        if exp_sha and sha256_stream(p) != exp_sha:
            sys.exit('sha256-mismatched verified mod in --mods-dir: %s' % p)
        mods_list.append((p, 'mods/' + arc, 0o644))
    full_name = name + '-all-mods'
    full_path = os.path.join(out, full_name + '.tar')
    with open(full_path + '.part', 'wb') as raw, \
            tarfile.open(fileobj=raw, mode='w', format=tarfile.PAX_FORMAT) as t:
        for src, arc, mode in files:
            add_file_stream(t, full_name, arc, src, mode)
        write_common_meta(t, full_name)
        for src, arc, mode in mods_list:
            add_file_stream(t, full_name, arc, src, mode)
    os.replace(full_path + '.part', full_path)
    fh = sha256_stream(full_path)
    with open(full_path + '.sha256', 'w') as f:
        f.write('%s  %s\n' % (fh, os.path.basename(full_path)))
    print('package %s (%d mods bundled, %d bytes, sha256 %s)' % (full_path, len(mods_list), os.path.getsize(full_path), fh))
PY
