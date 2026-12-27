#!/bin/sh
# macOS Apple Silicon (arm64) release build (v1.0.2+): builds all 5 languages (en, de, fr, pl, ru)
# + graphical setup wizard using Homebrew GNU GCC (NEVER Apple Clang: upstream relies on -fno-delete-null-pointer-checks
# for ~80 `this == NULL` checks), bundles SDL2 and GCC runtime dylibs inside stage/lib/ with @executable_path/../lib,
# ad-hoc codesigns everything, and packages .tar.gz + double-clickable .dmg.
# Usage: scripts/build-macos.sh [--version V] [--out DIR] [--langs "en de fr pl ru"] [--mods-dir DIR] [--hud-atlas ZIP] [--legion2-languages ZIP] [--reuse-engines]
set -eu
cd "$(dirname "$0")/.."
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"

ver='' out=dist langs='en de fr pl ru' mods_dir='' hud_atlas='' hud_atlas_name='' reuse_engines=0
legion2_languages='' legion2_languages_name=''
while [ $# -gt 0 ]; do
  case "$1" in
    --version) ver=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    --langs) langs=${2?}; shift 2 ;;
    --mods-dir) mods_dir=${2:?}; shift 2 ;;
    --hud-atlas) hud_atlas=${2:?}; shift 2 ;;
    --legion2-languages) legion2_languages=${2:?}; shift 2 ;;
    --reuse-engines) reuse_engines=1; shift ;;
    -h|--help) sed -n '2,6p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
[ -z "$hud_atlas" ] || hud_atlas_name=$(sh scripts/check-hud-atlas.sh "$hud_atlas")
[ -z "$legion2_languages" ] || legion2_languages_name=$(sh scripts/check-staged-mod.sh legion2-languages "$legion2_languages")
case "$langs" in
  *[![:space:]]*) ;;
  *) echo "at least one language is required (--langs)" >&2; exit 2 ;;
esac
for ini in Ja2_Options.INI Skills_Settings.INI; do
  [ -f "installer/plus_ai/$ini" ] || { echo "missing installer/plus_ai/$ini" >&2; exit 1; }
done
[ -f installer/gamecontrollerdb.txt ] || { echo "missing installer/gamecontrollerdb.txt" >&2; exit 1; }
[ "$(uname -s)" = Darwin ] || { echo "scripts/build-macos.sh must run on macOS" >&2; exit 2; }
[ "$(uname -m)" = arm64 ] || { echo "scripts/build-macos.sh requires a native arm64 shell" >&2; exit 2; }
[ -n "$ver" ] || ver=$(git describe --always --dirty 2>/dev/null || echo 1.6.2)

# Find real GNU GCC (never Apple Clang)
cxx='' cc=''
for n in 16 15 14 13 12; do
  if command -v "g++-$n" >/dev/null 2>&1 && command -v "gcc-$n" >/dev/null 2>&1; then
    cxx=$(command -v "g++-$n"); cc=$(command -v "gcc-$n"); break
  fi
done
[ -n "$cxx" ] || { echo "Homebrew GNU GCC not found (brew install gcc)" >&2; exit 3; }
case "$("$cxx" --version 2>/dev/null | head -n 1)" in
  *clang*) echo "refusing Apple Clang ($cxx): GNU GCC is required for -fno-delete-null-pointer-checks" >&2; exit 1 ;;
esac

command -v cmake >/dev/null 2>&1 || { echo "missing cmake (brew install cmake)" >&2; exit 3; }
command -v pkg-config >/dev/null 2>&1 || { echo "missing pkg-config (brew install pkg-config)" >&2; exit 3; }
pkg-config --exists sdl2 || { echo "missing sdl2 (brew install sdl2)" >&2; exit 3; }
[ -f /opt/homebrew/opt/expat/lib/libexpat.a ] || [ -f /usr/local/opt/expat/lib/libexpat.a ] || { echo "missing expat (brew install expat)" >&2; exit 3; }

if [ -f /opt/homebrew/opt/expat/lib/libexpat.a ]; then
  EXPAT_INC=/opt/homebrew/opt/expat/include
  EXPAT_LIB=/opt/homebrew/opt/expat/lib/libexpat.a
else
  EXPAT_INC=/usr/local/opt/expat/include
  EXPAT_LIB=/usr/local/opt/expat/lib/libexpat.a
fi

if [ "$reuse_engines" -eq 0 ]; then
  # Build static Lua 5.1.5 once in build/macos-deps (Homebrew dropped lua@5.1)
  deps_dir="$PWD/build/macos-deps"
  mkdir -p "$deps_dir"
  if [ ! -f "$deps_dir/lua-5.1.5/src/liblua5.1.a" ]; then
    echo "Building static Lua 5.1.5 for macOS arm64..."
    curl -fL -sS "https://www.lua.org/ftp/lua-5.1.5.tar.gz" -o "$deps_dir/lua-5.1.5.tar.gz"
    tar xzf "$deps_dir/lua-5.1.5.tar.gz" -C "$deps_dir"
    make -C "$deps_dir/lua-5.1.5/src" generic CC="$cc" MYCFLAGS="-O2 -DLUA_USE_POSIX" MYLDFLAGS="" -j"$(sysctl -n hw.ncpu)"
    cp -f "$deps_dir/lua-5.1.5/src/liblua.a" "$deps_dir/lua-5.1.5/src/liblua5.1.a"
  fi
  LUA_INC="$deps_dir/lua-5.1.5/src"
  LUA_LIB="$deps_dir/lua-5.1.5/src/liblua5.1.a"
fi

gen='Unix Makefiles'
command -v ninja >/dev/null 2>&1 && gen=Ninja
jobs=$(sysctl -n hw.ncpu 2>/dev/null || echo 4)
set --
if command -v ccache >/dev/null 2>&1; then
  set -- -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
else
  set -- -DCMAKE_C_COMPILER_LAUNCHER= -DCMAKE_CXX_COMPILER_LAUNCHER=
fi

stage="$PWD/build/release-stage-macos-arm64"
if [ "$reuse_engines" -eq 1 ]; then
  for l in $langs; do
    case "$l" in
      en) def=ENGLISH ;; de) def=GERMAN ;; fr) def=FRENCH ;; pl) def=POLISH ;; ru) def=RUSSIAN ;;
      *) echo "bad lang: $l" >&2; exit 2 ;;
    esac
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      [ -f "$stage/bin/$exe-$l" ] || { echo "missing prebuilt engine $stage/bin/$exe-$l for --reuse-engines" >&2; exit 1; }
    done
  done
  [ -f "$stage/bin/ja2-aimnas-editor" ] || { echo "missing prebuilt AIMNAS editor for --reuse-engines" >&2; exit 1; }
  echo "Reusing prebuilt macOS engine binaries in $stage/bin"
else
  rm -rf "$stage"
fi
mkdir -p "$stage/bin" "$stage/lib"

SDL2_INC="$(pkg-config --variable=includedir sdl2)/SDL2"
SDL2_LIBDIR="$(pkg-config --variable=libdir sdl2)"
SDL2_LIB="$SDL2_LIBDIR/libSDL2.dylib"
[ -d "$SDL2_INC" ] || SDL2_INC=/opt/homebrew/include/SDL2
[ -f "$SDL2_LIB" ] || SDL2_LIB=/opt/homebrew/lib/libSDL2.dylib

build_macos_engine() (
  bdir=$1 exe=$2 output=$3 def=$4 ub=$5 plus_ai=$6 editor=$7
  shift 7
  CC="$cc" CXX="$cxx" cmake -S . -B "$bdir" -G "$gen" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER="$cc" -DCMAKE_CXX_COMPILER="$cxx" \
    -DJA2_LANGUAGE="$def" -DJA2_STATIC_DEPS=ON -DJA2_UB="$ub" -DJA2_PLUS_AI="$plus_ai" -DJA2_EDITOR="$editor" \
    -DJA2_LUA51_INCLUDE_DIR="$LUA_INC" -DJA2_LUA51_LIBRARY="$LUA_LIB" \
    -DJA2_EXPAT_INCLUDE_DIRS="$EXPAT_INC" -DJA2_EXPAT_LIBRARIES="$EXPAT_LIB" \
    -DJA2_SDL2_INCLUDE_DIRS="$SDL2_INC" -DJA2_SDL2_LIBRARIES="$SDL2_LIB" "$@"
  cmake --build "$bdir" -j "$jobs"
  "$bdir/$exe" --version >/dev/null
  cp -f "$bdir/$exe" "$stage/bin/$output"
  strip -S "$stage/bin/$output" 2>/dev/null || true
)

if [ "$reuse_engines" -eq 0 ]; then
  for l in $langs; do
    case "$l" in
      en) def=ENGLISH ;; de) def=GERMAN ;; fr) def=FRENCH ;; pl) def=POLISH ;; ru) def=RUSSIAN ;;
      *) echo "bad lang: $l" >&2; exit 2 ;;
    esac
    for exe in ja2 ja2-ub ja2-ai ja2-ub-ai; do
      ub=OFF plus_ai=OFF
      case "$exe" in ja2-ub*) ub=ON ;; esac
      case "$exe" in *-ai) plus_ai=ON ;; esac
      bdir="$PWD/build/release-macos-$l${exe#ja2}"
      build_macos_engine "$bdir" "$exe" "$exe-$l" "$def" "$ub" "$plus_ai" OFF "$@"
    done
  done
  build_macos_engine "$PWD/build/release-macos-aimnas-editor" ja2 ja2-aimnas-editor ENGLISH OFF OFF ON "$@"
fi

sh scripts/build-installer-c.sh --target macos-arm64 --version "$ver" --out "$stage/bin" \
  --cc "$cc" --sdl2-inc "$SDL2_INC" --sdl2-lib "$SDL2_LIB"

# Follow Mach-O load commands at the original locations before relocating dylibs.
macho_paths() {
  commands=$(otool -arch arm64 -l "$1") || return 1
  printf '%s\n' "$commands" | awk -v kind="$2" '
    $1 == "cmd" { cmd = $2 }
    (kind == "rpath" && cmd == "LC_RPATH" && $1 == "path") ||
    (kind == "import" && cmd ~ /^LC_(LOAD|LOAD_WEAK|REEXPORT|LOAD_UPWARD|LAZY_LOAD)_DYLIB$/ && $1 == "name") {
      sub(/^[[:space:]]*(path|name)[[:space:]]+/, "")
      sub(/ \(offset [0-9]+\)$/, "")
      print
    }'
}

expand_path() {
  case "$1" in
    @loader_path/*) printf '%s/%s\n' "${2%/*}" "${1#*/}" ;;
    @executable_path/*) printf '%s/%s\n' "$stage/bin" "${1#*/}" ;;
    /*) printf '%s\n' "$1" ;;
    *) return 1 ;;
  esac
}

resolve_import() (
  case "$1" in
    @rpath/*)
      while IFS= read -r dir; do
        [ -n "$dir" ] || continue
        candidate="$dir/${1#*/}"
        if [ -f "$candidate" ]; then
          printf '%s\n' "$candidate"
          exit 0
        fi
      done <<EOF
$3
EOF
      exit 1 ;;
    *) candidate=$(expand_path "$1" "$2") || exit 1
       [ -f "$candidate" ] || exit 1
       printf '%s\n' "$candidate" ;;
  esac
)

# A dylib can use its own runpaths and those inherited from its loader chain.
runpaths() (
  paths=$(macho_paths "$1" rpath) || exit 1
  while IFS= read -r path; do
    if expanded=$(expand_path "$path" "$1"); then
      printf '%s\n' "$expanded"
    fi
  done <<EOF
$paths
EOF
  printf '%s\n' "$2"
)

visited="$stage/.dylib-contexts"
: >"$visited"
refreshed="$stage/.refreshed-libs"
: >"$refreshed"
bundle_imports() (
  importer=$1
  # A cycle can keep growing the runpath stack, so guard the active chain separately.
  while IFS= read -r ancestor; do
    if [ -n "$ancestor" ] && /bin/test "$importer" -ef "$ancestor"; then
      exit 0
    fi
  done <<EOF
$3
EOF
  active="$importer
$3"
  paths=$(runpaths "$importer" "$2")
  context=$(printf '%s\0%s' "$importer" "$paths" | shasum -a 256)
  if grep -qxF "$context" "$visited"; then
    exit 0
  fi
  imports=$(macho_paths "$importer" import)
  while IFS= read -r dep; do
    case "$dep" in ''|/System/*|/usr/lib/*) continue ;; esac
    source=$(resolve_import "$dep" "$importer" "$paths") || {
      echo "cannot resolve $dep imported by $importer" >&2
      exit 1
    }
    dest="$stage/lib/${dep##*/}"
    if [ -f "$dest" ]; then
      if /bin/test "$source" -ef "$dest"; then
        :
      elif [ "$reuse_engines" = 1 ] && ! grep -qxF "${dep##*/}" "$refreshed"; then
        cp -L "$source" "$dest"
        chmod 755 "$dest"
        printf '%s\n' "${dep##*/}" >>"$refreshed"
      else
        cmp -s "$source" "$dest" || { echo "conflicting dylibs for $dest" >&2; exit 1; }
      fi
    else
      cp -L "$source" "$dest"
      chmod 755 "$dest"
      printf '%s\n' "${dep##*/}" >>"$refreshed"
    fi
    bundle_imports "$source" "$paths" "$active"
  done <<EOF
$imports
EOF
  printf '%s\n' "$context" >>"$visited"
)

for binary in "$stage/bin/"*; do
  bundle_imports "$binary" '' ''
done

# Homebrew's sdl2-compat can dlopen SDL3 without a Mach-O load command.
for candidate in /opt/homebrew/lib/libSDL3.0.dylib /opt/homebrew/opt/sdl3/lib/libSDL3.0.dylib /usr/local/lib/libSDL3.0.dylib; do
  if [ -f "$candidate" ] && { [ ! -f "$stage/lib/libSDL3.0.dylib" ] || [ "$reuse_engines" = 1 ]; }; then
    cp -L "$candidate" "$stage/lib/libSDL3.0.dylib"
    chmod 755 "$stage/lib/libSDL3.0.dylib"
    bundle_imports "$candidate" '' ''
    [ -e "$stage/lib/libSDL3.dylib" ] || ln -s libSDL3.0.dylib "$stage/lib/libSDL3.dylib"
    break
  fi
done
unlink "$visited"
unlink "$refreshed"

bundle_root=$(cd "$stage" && pwd -P)
for binary in "$stage/bin/"* "$stage/lib/"*; do
  [ -f "$binary" ] || continue
  lipo -verify_arch arm64 "$binary"
  [ ! -L "$binary" ] || continue
  case "$binary" in
    "$stage/lib/"*)
      install_name_tool -id "@loader_path/${binary##*/}" "$binary"
      prefix=@loader_path ;;
    *) prefix=@executable_path/../lib ;;
  esac
  imports=$(macho_paths "$binary" import)
  while IFS= read -r dep; do
    case "$dep" in ''|/System/*|/usr/lib/*) continue ;; esac
    rewritten="$prefix/${dep##*/}"
    if [ "$dep" != "$rewritten" ]; then
      install_name_tool -change "$dep" "$rewritten" "$binary"
    fi
  done <<EOF
$imports
EOF

  imports=$(macho_paths "$binary" import)
  paths=$(runpaths "$binary" '')
  while IFS= read -r dep; do
    case "$dep" in ''|/System/*|/usr/lib/*) continue ;; esac
    resolved_dir=''
    if resolved=$(resolve_import "$dep" "$binary" "$paths"); then
      resolved_dir=$(cd "${resolved%/*}" && pwd -P)
    fi
    # The only staged library symlink is the SDL3 alias to a sibling file.
    case "$resolved_dir" in
      "$bundle_root"|"$bundle_root/"*) ;;
      *) echo "unbundled import $dep in $binary" >&2; exit 1 ;;
    esac
  done <<EOF
$imports
EOF
  codesign --force --sign - "$binary"
done

mkdir -p "$out"
[ -n "${SOURCE_DATE_EPOCH:-}" ] || SOURCE_DATE_EPOCH=$(git log -1 --format=%ct 2>/dev/null || date +%s)
export SOURCE_DATE_EPOCH

# Package release tarball (ja2-native-port-<ver>-macos-arm64.tar.gz)
name="ja2-native-port-$ver-macos-arm64"
python3 - "$stage" "$out" "$ver" "$name" "$hud_atlas" "$hud_atlas_name" "$legion2_languages" "$legion2_languages_name" <<'PY'
import gzip, hashlib, io, os, re, sys, tarfile
stage, out, ver, name, hud_atlas, hud_atlas_name, legion2_languages, legion2_languages_name = sys.argv[1:9]
DATA = re.compile(r'\.(slf|sti|smk|bik|wav|ogg|mp3|pcx|jsd|edt|dat|sav|7z|zip|rar|exe|dll|png|jpe?g|bmp|tga)$', re.I)
ALLOWED = lambda d: (d.startswith('installer/custom_imp_faces/IMPFaces/') and d.lower().endswith('.sti')) or d == 'installer/vim1s/cover.png'

files = []
for f in sorted(os.listdir(os.path.join(stage, 'bin'))):
    files.append((os.path.join(stage, 'bin', f), 'bin/' + f, 0o755))
for f in sorted(os.listdir(os.path.join(stage, 'lib'))):
    files.append((os.path.join(stage, 'lib', f), 'lib/' + f, 0o755))
for top in ('installer', 'manifests/lang'):  # includes installer/plus_ai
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
    sys.exit('refusing to package data files: %s' % bad)
if hud_atlas:
    files.append((hud_atlas, 'mods/' + hud_atlas_name, 0o644))
if legion2_languages:
    files.append((legion2_languages, 'mods/' + legion2_languages_name, 0o644))

mtime = int(os.environ['SOURCE_DATE_EPOCH'])
def add(t, arc, data, mode, linkname=None):
    i = tarfile.TarInfo('%s/%s' % (name, arc)); i.size = len(data); i.mode = mode; i.mtime = mtime
    i.uid = i.gid = 0; i.uname = i.gname = ''
    if linkname is not None:
        i.type = tarfile.SYMTYPE
        i.linkname = linkname
        i.size = 0
        t.addfile(i)
        return
    t.addfile(i, io.BytesIO(data))

tgz = os.path.join(out, name + '.tar.gz')
lib_root = os.path.realpath(os.path.join(stage, 'lib'))
with open(tgz + '.part', 'wb') as raw, gzip.GzipFile(filename='', mode='wb', fileobj=raw, mtime=mtime) as gz, \
     tarfile.open(fileobj=gz, mode='w', format=tarfile.PAX_FORMAT) as t:
    for src, arc, mode in files:
        if arc.startswith('lib/') and os.path.islink(src):
            link = os.readlink(src)
            if '/' in link or link in ('.', '..'):
                sys.exit('refusing to package unexpected stage/lib symlink: %s -> %s' % (src, link))
            try:
                os.stat(src)
            except OSError as exc:
                sys.exit('refusing to package unresolved stage/lib symlink %s: %s' % (src, exc))
            resolved = os.path.realpath(src)
            if resolved == lib_root or os.path.commonpath((lib_root, resolved)) != lib_root:
                sys.exit('refusing to package symlink escaping stage/lib: %s -> %s' % (src, resolved))
            if not os.path.isfile(resolved):
                sys.exit('refusing to package stage/lib symlink to a non-regular file: %s -> %s' % (src, resolved))
            add(t, arc, b'', mode, linkname=link)
            continue
        with open(src, 'rb') as rf:
            add(t, arc, rf.read(), mode)
    add(t, 'install', b'#!/bin/sh\nexport PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"\nSCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexport JA2_PKG_DIR="$SCRIPT_DIR"\nexec "$SCRIPT_DIR/bin/ja2n-install" "$@"\n', 0o755)
    add(t, 'setup-gui', b'#!/bin/sh\nset -eu\nexport PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"\nSCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexport JA2_PKG_DIR="$SCRIPT_DIR"\nexec "$SCRIPT_DIR/bin/ja2-setup-gui" "$@"\n', 0o755)
    add(t, 'VERSION', ('%s macos-arm64\n' % ver).encode(), 0o644)
os.replace(tgz + '.part', tgz)
h = hashlib.sha256(open(tgz, 'rb').read()).hexdigest()
with open(tgz + '.sha256', 'w') as sf:
    sf.write('%s  %s\n' % (h, os.path.basename(tgz)))
print('Built %s (%s)' % (tgz, h))
PY

# Package double-clickable .dmg with Jagged Alliance 2 Setup.app
dmg_src="$PWD/build/dmg-root-macos"
rm -rf "$dmg_src"
app="$dmg_src/Jagged Alliance 2 Setup.app"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources" "$app/Contents/lib"
cp -f "$stage/bin/ja2-setup-gui" "$app/Contents/MacOS/ja2-setup-gui"
cp -a "$stage/lib/"* "$app/Contents/lib/"
tar xzf "$out/$name.tar.gz" -C "$app/Contents/Resources" --strip-components=1

cat >"$app/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleName</key><string>Jagged Alliance 2 Setup</string>
<key>CFBundleExecutable</key><string>ja2-setup-gui</string>
<key>CFBundleIdentifier</key><string>dev.goodoldgames.ja2setup</string>
<key>CFBundleVersion</key><string>$ver</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>NSHighResolutionCapable</key><true/>
</dict></plist>
EOF

cat >"$dmg_src/README.txt" <<EOF
Jagged Alliance 2: Arulco Revisited — Native macOS Apple Silicon Port (v$ver)
===========================================================================

1. Double-click "Jagged Alliance 2 Setup.app" to open the graphical Setup Wizard.
   (If Gatekeeper blocks an unsigned developer app: right-click -> Open, or run:
    xattr -cr "Jagged Alliance 2 Setup.app")
2. Point the Setup Wizard to your existing Jagged Alliance 2 folder or GOG Classic .exe.
3. Click Install, then Finish & Launch (or open "Jagged Alliance 2 Native Port.app" in ~/Applications).
   See CREDITS.md for all mod and engine credits.
EOF

codesign --force --deep --sign - "$app"
dmg_out="$out/$name.dmg"
rm -f "$dmg_out"
hdiutil create -volname "Jagged Alliance 2 v$ver" -srcfolder "$dmg_src" -ov -format UDZO "$dmg_out"
(cd "$out" && shasum -a 256 "$name.dmg" >"$name.dmg.sha256")
ls -lh "$out/$name.tar.gz" "$dmg_out"

if [ -n "$mods_dir" ]; then
  mkdir -p "$app/Contents/Resources/mods"
  python3 - "$PWD/installer/manifests/components.json" "$mods_dir" "$app/Contents/Resources/mods" <<'PY'
import hashlib, json, os, shutil, sys
comp_file, src_dir, dst_dir = sys.argv[1:4]
doc = json.load(open(comp_file, encoding='utf-8'))
def sha256_file(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for chunk in iter(lambda: f.read(4 * 1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()
for c in doc.get('components', []):
    arc = c.get('download_archive') or c.get('archive')
    if not arc:
        continue
    if c.get('id') in ('hud-scenery', 'legion2-languages') and os.path.isfile(os.path.join(dst_dir, arc)):
        continue
    src = os.path.join(src_dir, arc)
    sz = c.get('download_size') or c.get('size') or 0
    sha = (c.get('download_sha256') or c.get('sha256') or '').lower()
    if not os.path.isfile(src) or (sz and os.path.getsize(src) != sz):
        sys.exit('missing or size-mismatched mod archive: %s' % src)
    if sha and sha256_file(src) != sha:
        sys.exit('sha256-mismatched mod archive: %s' % src)
    shutil.copy2(src, os.path.join(dst_dir, arc))
PY
  cat >"$dmg_src/README.txt" <<EOF
Jagged Alliance 2: Arulco Revisited — Native macOS Full Offline Edition (v$ver)
=============================================================================

Includes all 26 verified mod archives (27 campaigns + IoV Revised Arsenal) offline inside the app bundle!
1. Double-click "Jagged Alliance 2 Setup.app" (if Gatekeeper blocks: right-click -> Open,
   or run: xattr -cr "Jagged Alliance 2 Setup.app").
2. Point the Setup Wizard to your Jagged Alliance 2 folder or GOG Classic .exe.
3. Click Install, then open "Jagged Alliance 2 Native Port.app" in ~/Applications!
EOF
  codesign --force --deep --sign - "$app"
  dmg_full="$out/$name-all-mods.dmg"
  rm -f "$dmg_full"
  hdiutil create -volname "JA2 Native v$ver All Mods" -srcfolder "$dmg_src" -ov -format UDRO "$dmg_full"
  (cd "$out" && shasum -a 256 "$name-all-mods.dmg" >"$name-all-mods.dmg.sha256")
  ls -lh "$dmg_full"
fi
