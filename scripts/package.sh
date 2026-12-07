#!/bin/sh
# Release tarball for one architecture (BACKLOG release readiness). Contains the native binaries, the installer,
# the checksum manifests and the docs. NEVER game or mod data: the user's own files are installed by the installer.
# Usage: scripts/package.sh [--stage DIR] [--out DIR] [--version V] [--arch x86_64|aarch64] [--langs 'en de fr pl ru']
#   --stage: dir with bin/ja2-<lang> from scripts/build-linux.sh --prefix DIR (default: stage)
#   --version: default `git describe --always --dirty` (fallback: 1.4.0); --arch: default from the binaries' ELF header
#   --langs: require all four engine variants for each listed language
#   SOURCE_DATE_EPOCH: file times in the tarball (default: last commit time, so rebuilds are byte-identical)
# Output: <out>/ja2-native-port-<version>-linux-<arch>.tar.gz and .sha256 (name pending LEGAL Q3a).
# Exit 0 ok, 1 failed, 2 usage.
set -eu
cd "$(dirname "$0")/.."
stage=stage out=dist ver='' arch='' langs='' strict=0
while [ $# -gt 0 ]; do
  case "$1" in
    --stage) stage=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --version) ver=${2:?}; shift 2 ;;
    --arch) arch=${2:?}; shift 2 ;;
    --langs) langs=${2:?}; strict=1; shift 2 ;;
    -h|--help) sed -n '2,10p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
for ini in Ja2_Options.INI Skills_Settings.INI; do
  [ -f "installer/plus_ai/$ini" ] || { echo "missing installer/plus_ai/$ini" >&2; exit 1; }
done
[ -f installer/gamecontrollerdb.txt ] || { echo "missing installer/gamecontrollerdb.txt" >&2; exit 1; }
if [ "$strict" = 1 ]; then
  set -f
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
for exe in ja2-setup-gui ja2-campaign-gui; do
  [ ! -f "$stage/bin/$exe" ] || set -- "$@" "$stage/bin/$exe"
done
case "$arch" in x86_64|aarch64|'') ;; *) echo "unsupported arch: $arch" >&2; exit 2 ;; esac
[ -n "$ver" ] || ver=$(git describe --always --dirty 2>/dev/null || echo 1.4.0)
# reproducible by default: the last commit time, not the clock
[ -n "${SOURCE_DATE_EPOCH:-}" ] || SOURCE_DATE_EPOCH=$(git log -1 --format=%ct 2>/dev/null || echo 0)
export SOURCE_DATE_EPOCH
mkdir -p "$out"
python3 - "$stage" "$out" "$ver" "$arch" "$@" <<'PY'
import gzip, hashlib, io, os, re, sys, tarfile
stage, out, ver, arch, bins = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5:]
MACH = {62: 'x86_64', 183: 'aarch64'}  # ELF e_machine; checked here so a missing `file` cannot skip it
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
# the only allowed data-like files: our own I.M.P. portraits and the original-art VIM1S console cover (1.0.1)
ALLOWED = lambda d: (d.startswith('installer/custom_imp_faces/IMPFaces/') and d.lower().endswith('.sti')) or d == 'installer/vim1s/cover.png'
files = [(b, 'bin/' + os.path.basename(b), 0o755) for b in bins]
for top in ('installer', 'manifests/lang'):  # lang manifests: --lang auto detection
    for root, dirs, fs in os.walk(top):
        dirs[:] = sorted(d for d in dirs if d not in ('__pycache__', 'win64') and not d.startswith('.'))
        for f in sorted(fs):
            if f.endswith('.pyc') or f.startswith('.'):  # also macOS ._* / .DS_Store
                continue
            p = os.path.join(root, f)
            files.append((p, p, 0o755 if os.access(p, os.X_OK) else 0o644))
for p in ('tools/unified-item-pool.py', 'tools/ub-sector-audit.py',
          'tools/metavira-to-113.py', 'tools/aimnas-bigmap-complete.py'):
    files.append((p, p, 0o755))
for p in ('README.md', 'CHANGELOG.md', 'LICENSE', 'LICENSES.md', 'LEGAL.md', 'docs/user-guide.md',
          'src/ext/VFS/COPYING', 'src/ext/libpng/LICENSE', 'src/ext/libsmacker/COPYING',
          'src/ext/zlib/README', 'src/ext/VFS/ext/7z/doc/lzma.txt',
          'docs/third-party/lua-5.1-LICENSE.txt', 'docs/third-party/expat-COPYING.txt',
          'docs/third-party/stb-vorbis-LICENSE.txt', 'docs/third-party/utfcpp-LICENSE.txt'):  # licences of the statically linked libraries
    files.append((p, p, 0o644))
bad = [d for _, d, _ in files if DATA.search(d) and not ALLOWED(d)]
if bad:
    sys.exit('refusing to package data/binary file types: %s' % bad)
mtime = int(os.environ['SOURCE_DATE_EPOCH'])
def add(t, arc, data, mode):
    i = tarfile.TarInfo('%s/%s' % (name, arc)); i.size = len(data); i.mode = mode; i.mtime = mtime
    i.uid = i.gid = 0; i.uname = i.gname = ''
    t.addfile(i, io.BytesIO(data))
path = os.path.join(out, name + '.tar.gz')
with open(path + '.part', 'wb') as raw, \
        gzip.GzipFile(filename='', mode='wb', fileobj=raw, mtime=mtime) as gz, \
        tarfile.open(fileobj=gz, mode='w', format=tarfile.PAX_FORMAT) as t:  # fixed gzip mtime: reproducible
    for src, arc, mode in files:
        with open(src, 'rb') as f:
            add(t, arc, f.read(), mode)
    add(t, 'install', b'#!/bin/sh\n# Installs from your own game files; see README.md and docs/user-guide.md.\n'
        b'exec "$(dirname "$0")/installer/ja2n-install" "$@"\n', 0o755)
    if any(os.path.basename(b) == 'ja2-setup-gui' for b in bins):
        add(t, 'setup-gui', b'#!/bin/sh\nset -eu\nSCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'
            b'export JA2_PKG_DIR="$SCRIPT_DIR"\nexec "$SCRIPT_DIR/bin/ja2-setup-gui" "$@"\n', 0o755)
    add(t, 'VERSION', ('%s linux-%s\n' % (ver, arch)).encode(), 0o644)
os.replace(path + '.part', path)
h = hashlib.sha256(open(path, 'rb').read()).hexdigest()
with open(path + '.sha256', 'w') as f:
    f.write('%s  %s\n' % (h, os.path.basename(path)))
print('package %s (%d files, %d bytes, sha256 %s)' % (path, len(files) + 2, os.path.getsize(path), h))
PY
