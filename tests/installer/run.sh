#!/bin/sh
# Pure C11 installer & campaign launcher test suite (ZERO Python/7-Zip at runtime).
# Usage: tests/installer/run.sh   (exit 0 = all checks passed)
set -u
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
t=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-insttest.XXXXXX")
http_pid=""
preload_dir=""
cleanup() {
  [ -n "$http_pid" ] && kill "$http_pid" 2>/dev/null || true
  [ -n "$preload_dir" ] && rm -rf "$preload_dir"
  rm -rf "$t"
}
trap cleanup EXIT

fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=$((fail + 1)); }
check() { if eval "$2"; then ok "$1"; else bad "$1"; fi; }

${CC:-cc} -std=c11 -O2 -Wall -Wextra -ffunction-sections -Wl,--gc-sections -I"$repo/installer/c" \
  "$here/food_manifest_test.c" "$repo/installer/c/ja2c_json.c" "$repo/installer/c/ja2c_fs.c" \
  -o "$t/food_manifest_test" || exit 1
check "campaign manifest pins backgrounds and enables Bobby Ray for every UB campaign" \
  '"$t/food_manifest_test" "$repo/installer/manifests/campaigns.json"'

# 0. Compile input_settings fixture + all 4 pure C11 installer/launcher binaries
JA2N_TEST_INPUT_SETTINGS="$t/input-settings"
export JA2N_TEST_INPUT_SETTINGS
${CC:-cc} -std=c11 -O2 -Wall -Wextra $(pkg-config --cflags sdl2) -I"$repo/src/platform" \
  "$here/input_settings_fixture.c" "$repo/src/platform/input_settings.c" \
  -Wl,--wrap=SDL_ShowMessageBox $(pkg-config --libs sdl2) -o "$JA2N_TEST_INPUT_SETTINGS" || exit 1

mkdir -p "$t/cbin"
sh "$repo/scripts/build-installer-c.sh" --target "linux-$(uname -m)" --version 1.7.6 --out "$t/cbin" || exit 1

# A preload interposer must not depend on ASan, even when CC includes sanitizer flags.
case "$t" in
  *[[:space:]]*) preload_dir=$(mktemp -d /tmp/ja2n-preload.XXXXXX); rename_so="$preload_dir/rename_failure.so" ;;
  *) rename_so="$t/rename_failure.so" ;;
esac
cc -std=c11 -O2 -Wall -Wextra -fPIC -shared "$here/rename_failure.c" -ldl \
  -o "$rename_so" || exit 1
${CC:-gcc} -std=c11 -O2 -Wall -Wextra -I"$repo/installer/c" \
  "$here/legion2_language_fixture.c" "$repo/installer/c/ja2c_hash.c" \
  -o "$t/legion2_language_fixture" || exit 1

for b in ja2n-install ja2n-campaign ja2-setup-gui ja2-campaign-gui; do
  extra=$(readelf -d "$t/cbin/$b" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p' | grep -vE '^(libc\.so\.6|libm\.so\.6|ld-linux-(x86-64|aarch64)\.so\.[12]|libSDL2-2\.0\.so\.0)$' || true)
  check "C11 binary $b has zero C++/Python shared libs" '[ -z "$extra" ]'
done

# Build stripped runtime PATH with ZERO python3 / 7z / 7za / 7zz
mkdir -p "$t/nopystrip"
for cmd in sh bash mkdir rm mv cp cat ls grep sed awk env dirname basename chmod tr head tail cut sort uniq touch ln wc curl date true false; do
  p=$(command -v "$cmd" 2>/dev/null || true)
  [ -n "$p" ] && ln -sf "$p" "$t/nopystrip/$cmd"
done
check "stripped PATH excludes python3 and 7z tools" '! PATH="$t/nopystrip" command -v python3 >/dev/null 2>&1 && ! PATH="$t/nopystrip" command -v 7z >/dev/null 2>&1 && ! PATH="$t/nopystrip" command -v 7za >/dev/null 2>&1'

# Generate synthetic game files, manifests, verified .zip mods, and package staging using python3 harness
python3 - "$t" "$repo" <<'PY'
import hashlib, json, os, shutil, struct, sys, zipfile

t, repo = sys.argv[1], sys.argv[2]

def w(p, b):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'wb') as f:
        f.write(b)

def make_slf(lib_name, entry_count=0):
    hdr = bytearray(532)
    lib = lib_name.encode('ascii')[:255]
    out_n = (lib_name + '\\').encode('ascii')[:255]
    hdr[0:len(lib)] = lib
    hdr[256:256+len(out_n)] = out_n
    struct.pack_into('<iiHHii', hdr, 512, entry_count, entry_count, 0x0200, 0x0100, 0, 0)
    return bytes(hdr)

def build_orig(base_dir):
    files = []
    for n, lname in (('Ambient.slf', 'AMBIENT'), ('Data.slf', 'DATA'), ('Faces.slf', 'FACES'), ('Maps.slf', 'MAPS')):
        b = make_slf(lname) + (n.encode() * 64)
        w(os.path.join(base_dir, 'DATA', n.upper()), b)
        files.append({'path': 'Data/' + n, 'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()})
    w(os.path.join(base_dir, 'JA2.exe'), b'MZ')
    return files

orig_files = build_orig(os.path.join(t, 'orig', 'Jagged Alliance 2 Gold'))
wf_good = os.path.join(t, 'wf', 'Jagged Alliance 2 Wildfire')
w(os.path.join(wf_good, 'WF6.exe'), b'MZ')
build_orig(os.path.join(wf_good, 'Jagged Alliance 2 Classic'))

wf_nodlc = os.path.join(t, 'wf_nodlc', 'Jagged Alliance 2 Wildfire')
w(os.path.join(wf_nodlc, 'WF6.exe'), b'MZ')

md = os.path.join(t, 'manifests')
os.makedirs(md, exist_ok=True)
json.dump({'format': 'ja2n-base-manifest-1', 'edition': 'test-1', 'lang': 'en', 'files': orig_files},
          open(os.path.join(md, 'base-gog-test.json'), 'w'))
json.dump({'files': orig_files}, open(os.path.join(md, 'base-hashes.json'), 'w'))

# Mod archive SCI-TEST.zip
mod = os.path.join(t, 'stage', 'SCI-TEST')
w(os.path.join(mod, 'Data-AR', 'x.txt'), b'ar-data')
w(os.path.join(mod, 'Data-AR', 'Loadscreens', 'JA2LOGO.png'), b'logo')
w(os.path.join(mod, 'Data-1.13', 'Ja2_Options.INI'), b'[Strategic Progress Settings]\r\nALTERNATE_PROGRESS_CALCULATION = FALSE\r\n')
w(os.path.join(mod, 'Data-1.13', 'TableData', 'Items', 'Items.xml'), b'<ITEMLIST/>')
w(os.path.join(mod, 'Data-1.13', 'Scripts', 'Intro.lua'), b'-- shared intro fixture\n')
w(os.path.join(mod, 'Profiles', 'UserProfile_JA2AR', 'Ja2_sp.ini'), b'[JA2 Singleplayer Initial Settings]\r\nDIFFICULTY_LEVEL = 1\r\n')
w(os.path.join(mod, 'Ja2.ini'), b'[Ja2 Settings]\r\nVFS_CONFIG_INI = vfs_config.AR.ini\r\n')
w(os.path.join(mod, 'vfs_config.AR.ini'), b'[vfs]\r\n')

arc_dir = os.path.join(t, 'mods_local')
os.makedirs(arc_dir, exist_ok=True)
arc = os.path.join(arc_dir, 'SCI-TEST.zip')
with zipfile.ZipFile(arc, 'w') as z:
    for r, _, fs in os.walk(mod):
        for f in sorted(fs):
            p = os.path.join(r, f)
            z.write(p, os.path.relpath(p, mod))

ab = open(arc, 'rb').read()
asha = hashlib.sha256(ab).hexdigest()
w(os.path.join(t, 'mods_srv', 'SCI-TEST.zip'), ab)
w(os.path.join(t, 'mods_bad', 'SCI-TEST.zip'), ab + b'X')

umod = os.path.join(t, 'stage_unsafe')
w(os.path.join(umod, 'ja2.exe'), b'MZ')
u_dir = os.path.join(t, 'mods_unsafe')
os.makedirs(u_dir, exist_ok=True)
uarc = os.path.join(u_dir, 'SCI-TEST.zip')
with zipfile.ZipFile(uarc, 'w') as z:
    z.write(os.path.join(umod, 'ja2.exe'), 'ja2.exe')
uab = open(uarc, 'rb').read()
u_md = os.path.join(t, 'manifests_unsafe')
os.makedirs(u_md, exist_ok=True)
json.dump({'format': 'ja2n-base-manifest-1', 'edition': 'test-1', 'lang': 'en', 'files': orig_files},
          open(os.path.join(u_md, 'base-gog-test.json'), 'w'))
json.dump({'files': orig_files}, open(os.path.join(u_md, 'base-hashes.json'), 'w'))
json.dump({'components': [{
    'id': 'sci-7609-ar', 'name': 'Unsafe Mod', 'campaign_id': 'arulco-revisited',
    'authors': ['Author One'], 'archive': 'SCI-TEST.zip', 'download_archive': 'SCI-TEST.zip',
    'size': len(uab), 'sha256': hashlib.sha256(uab).hexdigest(),
    'download_size': len(uab), 'download_sha256': hashlib.sha256(uab).hexdigest(),
    'default': True, 'root_marker': 'Data-AR', 'layers': ['Data-AR']
}]}, open(os.path.join(u_md, 'components.json'), 'w'))
json.dump({'campaigns': []}, open(os.path.join(u_md, 'campaigns.json'), 'w'))

ar_component = {
    'id': 'sci-7609-ar', 'name': 'Test AR 1.4 Mod', 'campaign_id': 'arulco-revisited',
    'authors': ['Author One', 'Author Two'], 'urls': ['https://example.invalid/'],
    'archive': 'SCI-TEST.zip', 'download_archive': 'SCI-TEST.zip',
    'download_url': 'https://goodoldgames.dev/media/ja2-mods/SCI-TEST.zip',
    'size': len(ab), 'sha256': asha, 'download_size': len(ab), 'download_sha256': asha,
    'default': True, 'root_marker': 'Data-AR',
    'layers': ['Data-1.13', 'Data-AR', 'Profiles', 'Ja2.ini', 'vfs_config.AR.ini']
}
json.dump({'components': [ar_component]}, open(os.path.join(md, 'components.json'), 'w'))

json.dump({'campaigns': [{
    'id': 'arulco-revisited', 'name': 'Arulco Revisited 1.4 (Test)',
    'authors': ['Author One', 'Author Two'], 'version': '1.4', 'component_id': 'sci-7609-ar',
    'engine': 'ja2', 'requires_base': ['ja2-classic'], 'mod_layers': ['Data-AR'],
    'profile_dir': 'Profiles/UserProfile_JA2AR', 'vfs_config': 'vfs_config.AR.ini'
}]}, open(os.path.join(md, 'campaigns.json'), 'w'))

# An individual campaign archive relying on the separately packaged 1.13 foundation.
deps_md = os.path.join(t, 'manifests_shared')
shutil.copytree(md, deps_md)
only_thin = os.path.join(t, 'mods_thin_only')
os.makedirs(only_thin, exist_ok=True)
thin_arc = os.path.join(only_thin, 'THIN-TEST.zip')
with zipfile.ZipFile(thin_arc, 'w') as z:
    z.writestr('Data-Thin/story.txt', b'campaign without shared data')
shutil.copy2(thin_arc, arc_dir)
thin = open(thin_arc, 'rb').read()
json.dump({'components': [ar_component, {
    'id': 'mod-thin', 'name': 'Thin campaign', 'campaign_id': 'tc-thin', 'archive': 'THIN-TEST.zip',
    'size': len(thin), 'sha256': hashlib.sha256(thin).hexdigest(),
    'root_marker': 'Data-Thin', 'layers': ['Data-Thin']
}]}, open(os.path.join(deps_md, 'components.json'), 'w'))
json.dump({'campaigns': [
    {'id': 'ja2-113', 'name': 'JA2 v1.13 Vanilla', 'engine': 'ja2', 'mod_layers': ['Data-1.13']},
    {'id': 'tc-thin', 'name': 'Thin campaign', 'engine': 'ja2', 'component_id': 'mod-thin',
     'requires_base': ['ja2-classic'], 'mod_layers': ['Data-1.13', 'Data-Thin']},
    {'id': 'ub-thin', 'name': 'Thin UB campaign', 'engine': 'ja2-ub', 'component_id': 'mod-thin',
     'requires_base': ['ja2-classic', 'ja2-ub'], 'mod_layers': ['Data-1.13', 'Data-Thin']}
]}, open(os.path.join(deps_md, 'campaigns.json'), 'w'))

open(os.path.join(t, 'preset'), 'w').write(
    'Profiles/UserProfile_JA2AR/Ja2_sp.ini [JA2 Singleplayer Initial Settings] DIFFICULTY_LEVEL = 3\n'
    'Data-1.13/Ja2_Options.INI [Strategic Progress Settings] ALTERNATE_PROGRESS_CALCULATION = TRUE\n'
    'Ja2.ini [Native] scale = fit\n')

os.makedirs(os.path.join(t, 'lang'), exist_ok=True)
open(os.path.join(t, 'lang', 'de.sha256'), 'w').write('lang=de\nname=Deutsch\nmarker=Data/German.slf\n')
open(os.path.join(t, 'lang', 'fr.sha256'), 'w').write('lang=fr\nname=French\nmarker=Data/French.slf\n')

# Package dir for ja2-setup-gui --auto-install / screenshot
pkg = os.path.join(t, 'pkg')
os.makedirs(os.path.join(pkg, 'bin'), exist_ok=True)
os.makedirs(os.path.join(pkg, 'lib'), exist_ok=True)
w(os.path.join(pkg, 'lib', 'libSDL3.0.dylib'), b'sdl3-dummy')
os.symlink('libSDL3.0.dylib', os.path.join(pkg, 'lib', 'libSDL3.dylib'))
os.symlink('/etc/passwd', os.path.join(pkg, 'lib', 'bad.dylib'))
os.makedirs(os.path.join(pkg, 'installer', 'manifests'), exist_ok=True)
os.makedirs(os.path.join(pkg, 'manifests', 'lang'), exist_ok=True)
os.makedirs(os.path.join(pkg, 'installer', 'preset'), exist_ok=True)
shutil.copytree(md, os.path.join(pkg, 'installer', 'manifests'), dirs_exist_ok=True)
shutil.copytree(os.path.join(t, 'lang'), os.path.join(pkg, 'manifests', 'lang'), dirs_exist_ok=True)
shutil.copy2(os.path.join(t, 'preset'), os.path.join(pkg, 'installer', 'preset', 'default.ini-patch'))
shutil.copy2(os.path.join(repo, 'CREDITS.md'), os.path.join(pkg, 'CREDITS.md'))
shutil.copy2(os.path.join(repo, 'installer', 'gamecontrollerdb.txt'), os.path.join(pkg, 'installer', 'gamecontrollerdb.txt'))
if os.path.isdir(os.path.join(repo, 'installer', 'plus_ai')):
    shutil.copytree(os.path.join(repo, 'installer', 'plus_ai'), os.path.join(pkg, 'installer', 'plus_ai'), dirs_exist_ok=True)
if os.path.isdir(os.path.join(repo, 'installer', 'custom_imp_faces')):
    shutil.copytree(os.path.join(repo, 'installer', 'custom_imp_faces'), os.path.join(pkg, 'installer', 'custom_imp_faces'), dirs_exist_ok=True)
face = os.path.join(pkg, 'installer', 'custom_imp_faces', 'IMPFaces', '220.sti')
if not os.path.exists(face):
    w(face, b'STCI' + b'\x00' * 60)
PY

for asset in Shaders/xbr/xbr-lv2-noblend.glsl tools/metavira-to-113.py; do
  if [ -f "$repo/$asset" ]; then
    mkdir -p "$t/pkg/${asset%/*}" && cp "$repo/$asset" "$t/pkg/$asset" || exit 1
  fi
done

cat >"$t/fakebin" <<'SH'
#!/bin/sh
case "$#:${1-}" in
  1:--version) echo "ja2 test 1.5.2" ;;
  0:|1:--pad-mapper) printf '%s\n' "${0##*/}" "$(pwd -P)" "$@" ;;
  1:--input-settings|2:--input-settings) shift; exec "$JA2N_TEST_INPUT_SETTINGS" "$@" ;;
  *) exit 0 ;;
esac
SH
chmod +x "$t/fakebin"
cp "$t/fakebin" "$t/pkg/bin/ja2-en"
cp "$t/cbin/ja2-campaign-gui" "$t/pkg/bin/ja2-campaign-gui" 2>/dev/null || true
chmod +x "$t/pkg/bin/"*

run_c_inst() {
  PATH="$t/nopystrip" "$t/cbin/ja2n-install" "$@"
}

# 1. CLI metadata & usage validation under stripped PATH
v=$(run_c_inst --version 2>&1)
check "ja2n-install --version prints 1.7.6" 'echo "$v" | grep -Fq "1.7.6"'
cr=$(run_c_inst --manifests "$t/manifests" --credits 2>&1)
check "ja2n-install --credits prints SFI-SCLA and mod authors" 'echo "$cr" | grep -q "Author One" && echo "$cr" | grep -q "Sir-Tech"'
dt=$(run_c_inst --detect 2>&1)
check "ja2n-install --detect emits JSON" 'echo "$dt" | grep -q "\"classic\""'

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --original "$t/orig" --prefix "$t/pi" --input gamepad --no-mods --no-launcher >"$t/l-badin" 2>&1; rc=$?
check "unknown --input returns exit 2 and installs nothing" '[ "$rc" = 2 ] && grep -qi "unknown gamepad" "$t/l-badin" && [ ! -e "$t/pi/game" ]'

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --gog-installer "$t/fake.exe" --link --prefix "$t/plk" >"$t/l-link" 2>&1; rc=$?
check "--link with --gog-installer returns exit 2" '[ "$rc" = 2 ]'

# 2. Local verified .zip install (stripped PATH)
P="$t/prefix" G="$P/game"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --bindir "$t/bin" --appdir "$t/apps" --pkg-root "$t/pkg" --mods-dir "$t/mods_local" \
  --original "$t/orig" --prefix "$P" --ar --input "pad, keyboard,pad" --yes >"$t/l-inst" 2>&1; rc=$?
check "local verified install succeeds under stripped PATH" '[ "$rc" = 0 ]'
check "Ja2.ini deduplicated input=pad,keyboard and mod Data-AR/x.txt extracted" 'grep -q "input = pad,keyboard" "$G/Ja2.ini" && [ -f "$G/Data-AR/x.txt" ]'
check "fresh installation selects Linear and CRT without curve or xBR" \
  'grep -q "^filter = linear" "$G/Ja2.ini" && grep -q "^crt_scanlines = 1" "$G/Ja2.ini" && grep -q "^arcade_curve = 0" "$G/Ja2.ini" && ! grep -qi "^xbr_lv2_noblend[[:space:]]*=[[:space:]]*1" "$G/Ja2.ini"'
check "CREDITS.md copied and launcher executable created" '[ -f "$P/CREDITS.md" ] && [ -x "$t/bin/ja2-native-port" ]'
check "safe lib symlink preserved and unsafe symlink rejected" '[ -L "$P/lib/libSDL3.dylib" ] && [ "$(readlink "$P/lib/libSDL3.dylib")" = "libSDL3.0.dylib" ] && [ ! -e "$P/lib/bad.dylib" ] && [ ! -L "$P/lib/bad.dylib" ]'
check "prefix includes custom IMP face assets" '[ -f "$P/installer/custom_imp_faces/IMPFaces/220.sti" ]'
check "prefix includes Plus AI INI files" '[ -d "$P/installer/plus_ai" ] && ls "$P/installer/plus_ai"/*.INI >/dev/null 2>&1'
check "prefix includes the xBR shader" '[ -f "$P/Shaders/xbr/xbr-lv2-noblend.glsl" ]'
check "prefix includes the Metavira converter" '[ -f "$P/tools/metavira-to-113.py" ]'
run_c_inst --manifests "$t/manifests_unsafe" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --pkg-root "$t/pkg" --mods-dir "$t/mods_unsafe" --original "$t/orig" --prefix "$t/punsafe" --no-launcher --yes >"$t/l-unsafe" 2>&1; rc_u=$?
check "unsafe .exe inside mod zip fails closed" '[ "$rc_u" != 0 ] && grep -qi "Forbidden extension" "$t/l-unsafe" && [ ! -e "$t/punsafe/game/ja2.exe" ]'

# 3. --update preserves saves, user comment, user INI changes & applies flags
mkdir -p "$G/Profiles/UserProfile_JA2AR/SavedGames"
echo "savebytes" > "$G/Profiles/UserProfile_JA2AR/SavedGames/test.sav"
printf '\n; user trailing comment\n' >> "$G/Ja2.ini"
sed -i 's/input = pad,keyboard/input = keyboard/' "$G/Ja2.ini"

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --bindir "$t/bin" --appdir "$t/apps" --pkg-root "$t/pkg" --mods-dir "$t/mods_local" \
  --original "$t/orig" --prefix "$P" --ar --input mouse --coop on --adult-content on --original-title --update --yes >"$t/l-upd1" 2>&1; rc=$?
check "--update preserves saves, comment, user input=keyboard, sets coop=1 and drops title override" \
  '[ "$rc" = 0 ] && [ -f "$G/Profiles/UserProfile_JA2AR/SavedGames/test.sav" ] && grep -q "; user trailing comment" "$G/Ja2.ini" && grep -q "input = keyboard" "$G/Ja2.ini" && grep -q "coop = 1" "$G/Ja2.ini" && [ ! -e "$G/Data-AR/Loadscreens/JA2LOGO.png" ]'

# 4. --uninstall save guard and --purge-saves
run_c_inst --uninstall --prefix "$P" --bindir "$t/bin" --appdir "$t/apps" >"$t/l-un1" 2>&1; rc=$?
check "--uninstall refuses deleting prefix when saves exist without --yes" '[ "$rc" != 0 ] && [ -d "$P" ]'
run_c_inst --uninstall --purge-saves --prefix "$P" --bindir "$t/bin" --appdir "$t/apps" >"$t/l-un2" 2>&1; rc=$?
check "--uninstall --purge-saves removes prefix and launcher" '[ "$rc" = 0 ] && [ ! -e "$P" ]'

# 5. Mock HTTP GET-only test (HEAD returns 500, GET returns 200)
python3 - "$t/mods_srv" "$t/http_port" <<'PY' &
import functools, http.server, os, sys
root, port_file = sys.argv[1], sys.argv[2]
class NoHeadHandler(http.server.SimpleHTTPRequestHandler):
    def do_HEAD(self):
        self.send_error(500, "HEAD forbidden on large R2 objects")
    def log_message(self, *args):
        pass
srv = http.server.ThreadingHTTPServer(('127.0.0.1', 0), functools.partial(NoHeadHandler, directory=root))
open(port_file, 'w').write(str(srv.server_address[1]))
srv.serve_forever()
PY
http_pid=$!
i=0
while [ ! -s "$t/http_port" ] && [ "$i" -lt 30 ]; do sleep 0.1; i=$((i+1)); done
PORT=$(cat "$t/http_port")

# Test --offline refusal when archive is missing
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --pkg-root "$t/pkg" --mods-dir "$t/empty_mods" --offline --original "$t/orig" --prefix "$t/poff" --no-launcher --yes >"$t/l-off" 2>&1; rc=$?
check "--offline refuses missing local mod archive" '[ "$rc" != 0 ] && [ ! -f "$t/poff/game/Data-AR/x.txt" ]'

# Test --mod ID parsing (reject unknown ID, do not fall back to sci-7609-ar)
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --pkg-root "$t/pkg" --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pbadmod" --mod nonexistent-mod-id --no-launcher --yes >"$t/l-badmod" 2>&1; rc=$?
check "--mod nonexistent-mod-id fails with Unknown mod id" '[ "$rc" != 0 ] && grep -qi "Unknown mod id" "$t/l-badmod"'

# Test live HTTP GET download with HEAD returning 500 under stripped PATH
PHTTP="$t/phttp"
JA2N_MODS_BASE_URL="http://127.0.0.1:$PORT" run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" \
  --preset "$t/preset" --binary "$t/fakebin" --pkg-root "$t/pkg" --mods-dir "$t/empty_mods" \
  --original "$t/orig" --prefix "$PHTTP" --no-launcher --yes >"$t/l-http" 2>&1; rc=$?
check "HTTP GET-only mod download (HEAD->500) succeeds under stripped PATH" '[ "$rc" = 0 ] && [ -f "$PHTTP/game/Data-AR/x.txt" ]'

kill "$http_pid" 2>/dev/null || true
http_pid=""

# Test --mod sci-7609-ar without =PATH reuses prefix/mods-cache without re-downloading
JA2N_MODS_BASE_URL="http://127.0.0.1:9" run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" \
  --preset "$t/preset" --binary "$t/fakebin" --pkg-root "$t/pkg" --mods-dir "$t/empty_mods" \
  --original "$t/orig" --prefix "$PHTTP" --mod sci-7609-ar --update --no-launcher --yes >"$t/l-http-cache" 2>&1; rc=$?
check "--mod sci-7609-ar without =PATH reuses mods-cache without re-downloading" '[ "$rc" = 0 ] && grep -q "Found local mod archive." "$t/l-http-cache"'

# 6. Wildfire DLC detection & corrupt base verify
wf_metadata="$t/wf/Jagged Alliance 2 Wildfire/Jagged Alliance 2 Classic/DATA/._DATA.SLF"
printf 'AppleDouble metadata' > "$wf_metadata"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --original "$t/wf" --prefix "$t/pwf" --no-mods --no-launcher --yes >"$t/l-wf" 2>&1; rc=$?
check "Wildfire folder redirects to Classic DLC cleanly" '[ "$rc" = 0 ] && [ -f "$t/pwf/game/Data/DATA.SLF" ]'
check "base installation leaves AppleDouble SLF metadata at the source" \
  '[ "$rc" = 0 ] && [ -f "$wf_metadata" ] && [ ! -e "$t/pwf/game/Data/._DATA.SLF" ]'

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --original "$t/wf_nodlc" --prefix "$t/pwfn" --no-mods --no-launcher --yes >"$t/l-wfn" 2>&1; rc=$?
check "DLC-less Wildfire reports Classic DLC requirement" '[ "$rc" != 0 ] && grep -qi "Classic DLC" "$t/l-wfn"'

cp -a "$t/orig" "$t/orig_bad"
echo "CORRUPT" > "$t/orig_bad/Jagged Alliance 2 Gold/DATA/FACES.SLF"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --original "$t/orig_bad" --prefix "$t/pbad" --no-mods --no-launcher --yes >"$t/l-bad" 2>&1; rc=$?
check "corrupt Faces.slf exits 4 without --force" '[ "$rc" = 4 ]'

# 7. Pure C11 Campaign CLI & SDL2 GUIs (headless & dummy video)
PATH="$t/nopystrip" "$t/cbin/ja2n-campaign" --game-dir "$PHTTP/game" --bin-dir "$PHTTP/bin" --manifests "$t/manifests" --list >"$t/l-clist" 2>&1; rc=$?
check "ja2n-campaign --list shows installed arulco-revisited" '[ "$rc" = 0 ] && grep -q "arulco-revisited.*\[installed\]" "$t/l-clist"'

PATH="$t/nopystrip" "$t/cbin/ja2n-campaign" --game-dir "$PHTTP/game" --bin-dir "$PHTTP/bin" --manifests "$t/manifests" --status-tsv >"$t/l-ctsv" 2>&1; rc=$?
check "ja2n-campaign --status-tsv succeeds" '[ "$rc" = 0 ] && grep -q "^arulco-revisited" "$t/l-ctsv"'

PATH="$t/nopystrip" "$t/cbin/ja2n-campaign" --game-dir "$PHTTP/game" --bin-dir "$PHTTP/bin" --manifests "$t/manifests" --prepare arulco-revisited >"$t/l-cprep" 2>&1; rc=$?
check "ja2n-campaign --prepare generates vfs_config ini" '[ "$rc" = 0 ] && [ -f "$PHTTP/game/vfs_config.ja2n-arulco-revisited.ini" ]'

PATH="$t/nopystrip" "$t/cbin/ja2-setup-gui" --pkg-dir "$t/pkg" --mods-dir "$t/mods_local" --offline --auto-install \
  --original "$t/orig" --prefix "$t/pgui" --ar >"$t/l-gui-auto" 2>&1; rc=$?
check "ja2-setup-gui --auto-install completes under stripped PATH" '[ "$rc" = 0 ] && [ -f "$t/pgui/game/Data-AR/x.txt" ]'

SDL_VIDEODRIVER=dummy PATH="$t/nopystrip" "$t/cbin/ja2-setup-gui" --pkg-dir "$t/pkg" --screenshot "$t/setup.bmp" --exit-after-ms 250 >"$t/l-sg" 2>&1; rc=$?
check "ja2-setup-gui renders SDL2 screenshot cleanly" '[ "$rc" = 0 ] && [ -s "$t/setup.bmp" ]'

SDL_VIDEODRIVER=dummy PATH="$t/nopystrip" "$t/cbin/ja2-campaign-gui" --game-dir "$PHTTP/game" --bin-dir "$PHTTP/bin" --manifests "$t/manifests" --screenshot "$t/camp.bmp" --exit-after-ms 250 >"$t/l-cg" 2>&1; rc=$?
check "ja2-campaign-gui renders SDL2 screenshot cleanly" '[ "$rc" = 0 ] && [ -s "$t/camp.bmp" ]'

# 8. Desktop actions, input-settings fixture, PlusAI, custom IMP faces, H-8 language gate, --vim1s
PV="$t/pvim"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --bindir "$t/bin2" --appdir "$t/apps2" --pkg-root "$t/pkg" --mods-dir "$t/mods_local" \
  --original "$t/orig" --prefix "$PV" --ar --vim1s --yes >"$t/l-vim" 2>&1; rc=$?
check "--vim1s creates launch.sh, PlusAI data, IMPPortraits.xml and desktop actions" \
  '[ "$rc" = 0 ] && [ -x "$PV/launch.sh" ] && [ -f "$PV/game/Data-PlusAI/Skills_Settings.INI" ] && [ -f "$PV/game/Data/TableData/IMPPortraits.xml" ] && grep -q "Actions=ControllerMapping;InputSettings;" "$t/apps2/ja2-native-port.desktop"'

"$t/bin2/ja2-native-port" --input-settings keyboard >"$t/l-inset" 2>&1; rc_is=$?
check "launcher --input-settings sets [Native] input=keyboard" \
  '[ "$rc_is" = 0 ] && grep -q "input = keyboard" "$PV/game/Ja2.ini"'

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --original "$t/orig" --prefix "$t/plde1" --lang de --no-mods --no-launcher --yes >"$t/l-de1" 2>&1; rc=$?
check "H-8: absent --lang de refuses install (exit 4)" '[ "$rc" = 4 ] && [ ! -e "$t/plde1/game" ]'

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --original "$t/orig" --prefix "$t/plde2" --lang de --force --no-mods --no-launcher --yes >"$t/l-de2" 2>&1; rc=$?
check "H-8: --lang de --force overrides with warning and installs ja2-de" '[ "$rc" = 0 ] && [ -x "$t/plde2/bin/ja2-de" ]'

DRY_OUT=$(PATH="$t/nopystrip" "$t/cbin/ja2n-campaign" --game-dir "$PV/game" --bin-dir "$PV/bin" --manifests "$t/manifests" --play arulco-revisited --dry-run 2>&1)
check "ja2n-campaign --play --dry-run emits launch command" 'echo "$DRY_OUT" | grep -q -- "--campaign-id arulco-revisited"'

python3 - "$t" <<'PY'
import hashlib, os, shutil, struct, sys
t = sys.argv[1]
orig = os.path.join(t, 'orig_de_case')
shutil.copytree(os.path.join(t, 'orig', 'Jagged Alliance 2 Gold'), orig)
def slf(name):
    b = bytearray(532)
    b[0:len(name)] = name.encode()
    struct.pack_into('<iiHHii', b, 512, 0, 0, 0x0200, 0x0100, 0, 0)
    return bytes(b) + name.encode() * 32
big = slf('BIGITEMS')
ger = slf('GERMAN')
open(os.path.join(orig, 'DATA', 'Bigitems.slf'), 'wb').write(big)
open(os.path.join(orig, 'DATA', 'GERMAN.SLF'), 'wb').write(ger)
ld = os.path.join(t, 'lang_case')
os.makedirs(ld, exist_ok=True)
open(os.path.join(ld, 'de.sha256'), 'w').write(
    f"lang=de\nname=Deutsch\nmarker=Data/GERMAN.SLF\n"
    f"{hashlib.sha256(big).hexdigest()} Data/BIGITEMS.SLF\n"
    f"{hashlib.sha256(ger).hexdigest()} Data/GERMAN.SLF\n"
)
PY
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang_case" --binary "$t/fakebin" \
  --original "$t/orig_de_case" --prefix "$t/pde_case" --lang de --no-mods --no-launcher --yes >"$t/l-de-case" 2>&1; rc=$?
check "H-8: --lang de preserves case-mismatched SLF without deleting twin" \
  '[ "$rc" = 0 ] && [ -f "$t/pde_case/game/Data/BIGITEMS.SLF" ] && [ -f "$t/pde_case/game/Data/AMBIENT.SLF" ] && cmp -s "$t/orig_de_case/DATA/Bigitems.slf" "$t/pde_case/game/Data/BIGITEMS.SLF"'

# Regression: BusyBox compatibility (no tar -z)
mkdir -p "$t/bb_run/ja2-native-port-1.5.2-linux-x86_64"
printf '#!/bin/sh\necho STUB_LIGHT_RUN_OK\n' > "$t/bb_run/ja2-native-port-1.5.2-linux-x86_64/install"
chmod 0755 "$t/bb_run/ja2-native-port-1.5.2-linux-x86_64/install"
(cd "$t/bb_run" && tar czf "ja2-native-port-1.5.2-linux-x86_64.tar.gz" "ja2-native-port-1.5.2-linux-x86_64")
sh scripts/make-run.sh "$t/bb_run/ja2-native-port-1.5.2-linux-x86_64.tar.gz" --out "$t/bb_out"
REAL_TAR=$(command -v tar)
mkdir -p "$t/bb_bin"
cat > "$t/bb_bin/tar" << EOF
#!/bin/sh
prev=""
i=0
for a in "\$@"; do
  i=\$((i + 1))
  case "\$prev" in -f|-C) prev=""; continue ;; esac
  if [ "\$i" -eq 1 ]; then
    case "\$a" in *z*) echo "busybox stub: -z not supported" >&2; exit 2 ;; esac
  fi
  case "\$a" in
    -z|-[!-]*z*|--gzip|--gunzip) echo "busybox stub: -z not supported" >&2; exit 2 ;;
    -f|-C) prev="\$a" ;;
  esac
done
exec $REAL_TAR "\$@"
EOF
chmod 0755 "$t/bb_bin/tar"
    BB_OUT=$(PATH="$t/bb_bin:$PATH" JA2N_IGNORE_ARCH=1 sh "$t/bb_out/ja2-native-port-1.5.2-linux-x86_64-light.run" --cli 2>&1); rc=$?
    check "make-run.sh -light.run unpacks with gzip -dc without tar -z (BusyBox)" '[ "$rc" = 0 ] && [ -f "$t/bb_out/ja2-native-port-1.5.2-linux-x86_64-light.run.sha256" ] && echo "$BB_OUT" | grep -q "STUB_LIGHT_RUN_OK"'

# 9. First-run launcher defaults, ja2-launcher placement, save isolation, Chopper Extract, display modes, every button
rm -f "$PV/game/.ja2n-launcher.ini"
DUMP_DEF=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --game-dir "$PV/game" --bin-dir "$PV/bin" --manifests "$t/manifests" --script "dump;quit" 2>&1)
check "first-run --auto-launch opens selector with default arulco-revisited + plus-ai" \
  'echo "$DUMP_DEF" | grep -q "DUMP .*id=arulco-revisited .*engine=plus-ai "'

check "same-folder ja2-launcher scripts exist with --launcher and play-ja2 passes --auto-launch" \
  '[ -x "$PV/ja2-launcher" ] && [ -x "$PV/game/ja2-launcher" ] && grep -q -- "--launcher" "$PV/ja2-launcher" && grep -q -- "--launcher" "$PV/game/ja2-launcher" && grep -q -- "--auto-launch" "$PV/play-ja2"'

printf '[Launcher]\nfirst_run_done = 1\nlast_campaign = arulco-revisited\nlast_engine = plus-ai\n' > "$PV/game/.ja2n-launcher.ini"
DRY_AUTO=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --dry-run --game-dir "$PV/game" --bin-dir "$PV/bin" --manifests "$t/manifests" 2>&1)
check "second run --auto-launch boots startup campaign directly without opening selector" \
  'echo "$DRY_AUTO" | grep -q -- "--campaign-id arulco-revisited" && ! echo "$DRY_AUTO" | grep -q "DUMP"'

DUMP_FORCED=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --script "dump;quit" --game-dir "$PV/game" --bin-dir "$PV/bin" --manifests "$t/manifests" 2>&1)
check "--launcher forces selector even when first_run_done=1" \
  'echo "$DUMP_FORCED" | grep -q "DUMP "'

# 10. Per-campaign savegame isolation, per-language save count, UB options, Chopper Extract handoff
mkdir -p "$t/pf2/bin" "$t/pf2/game/Data" "$t/pf2/game/Data-PlusAI" "$t/pf2/game/Data-AR" \
  "$t/pf2/game/Data-UB-GOG/Campaigns/Unfinished Business" "$t/pf2/game/Data-B2B" \
  "$t/pf2/game/Data-HudScenery/Interface/HudTerrain" \
  "$t/pf2/game/Profiles/UserProfile_JA2AR_AI/SavedGames" "$t/pf2/game/Profiles/UserProfile_JA2AR_AI/SavedGames-de" \
  "$t/manifests2"
cp "$t/manifests/base-gog-test.json" "$t/manifests/base-hashes.json" "$t/manifests2/"
printf '{"components":[]}\n' > "$t/manifests2/components.json"
python3 - "$repo" "$t/manifests2/campaigns.json" <<'PY'
import json, os, sys
repo, dst = sys.argv[1], sys.argv[2]
real_cat = json.load(open(os.path.join(repo, 'installer', 'manifests', 'campaigns.json')))
out = {
    'ub_option_sections': real_cat['ub_option_sections'],
    'campaigns': [
        {
            'id': 'ja2-classic', 'name': 'Jagged Alliance 2 Classic', 'engine': 'ja2',
            'requires_base': ['ja2-classic'], 'mod_layers': [],
            'profile_dir': 'Profiles/UserProfile', 'vfs_config': 'vfs_config.JA2Native.ini',
            'ngplus_compatible': True
        },
        {
            'id': 'arulco-revisited', 'name': 'Arulco Revisited 1.4', 'engine': 'ja2',
            'requires_base': ['ja2-classic'], 'mod_layers': ['Data-AR'],
            'profile_dir': 'Profiles/UserProfile_JA2AR', 'vfs_config': 'vfs_config.AR.ini',
            'ngplus_compatible': True
        },
        {
            'id': 'ub-b2b', 'name': 'Back to Business (UB)', 'engine': 'ja2-ub',
            'requires_base': ['ja2-ub'], 'mod_layers': ['Data-B2B'],
            'profile_dir': 'Profiles/UserProfile_B2B', 'vfs_config': 'vfs_config.B2B.ini',
            'ngplus_compatible': True,
            'ub_options_overrides': {'USE_ENEMY_ARMY_XMLS': 'TRUE'}
        }
    ]
}
json.dump(out, open(dst, 'w'), indent=2)
PY

cp "$t/orig/Jagged Alliance 2 Gold/DATA/"*.SLF "$t/pf2/game/Data/"
printf 'AppleDouble metadata' > "$t/pf2/game/Data/._DATA.SLF"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/FACES.SLF" "$t/pf2/game/Data-UB-GOG/FACES.SLF"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/DATA.SLF" "$t/pf2/game/Data-UB-GOG/TILESETS.SLF"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/DATA.SLF" "$t/pf2/game/Data/GERMAN.SLF"
echo "ai" > "$t/pf2/game/Data-PlusAI/Skills_Settings.INI"
echo "ar" > "$t/pf2/game/Data-AR/x.txt"
echo "b2b" > "$t/pf2/game/Data-B2B/x.txt"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/MAPS.SLF" "$t/pf2/game/Data-UB-GOG/Campaigns/Unfinished Business/MAPS.SLF"
printf 'SAV1' > "$t/pf2/game/Profiles/UserProfile_JA2AR_AI/SavedGames/Slot01.sav"
printf 'SAV2' > "$t/pf2/game/Profiles/UserProfile_JA2AR_AI/SavedGames/Slot02.sav"
printf 'SAVDE' > "$t/pf2/game/Profiles/UserProfile_JA2AR_AI/SavedGames-de/Slot01.sav"
for b in ja2 ja2-de ja2-ai ja2-ai-de ja2-ub ja2-ub-de ja2-ub-ai ja2-ub-ai-de; do
  printf '#!/bin/sh\nexit 0\n' > "$t/pf2/bin/$b"
  chmod 0755 "$t/pf2/bin/$b"
done

"$t/cbin/ja2n-campaign" --prepare ja2-classic --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" >/dev/null
"$t/cbin/ja2n-campaign" --prepare arulco-revisited --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" >/dev/null
"$t/cbin/ja2n-campaign" --prepare ub-b2b --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" >/dev/null
check "campaign preparation ignores existing AppleDouble SLF files" \
  '[ -f "$t/pf2/game/Data/._DATA.SLF" ] && grep -q "Data/DATA.SLF" "$t/pf2/game/vfs_config.ja2n-arulco-revisited.ini" && ! grep -Fq "Data/._DATA.SLF" "$t/pf2/game/vfs_config.ja2n-arulco-revisited.ini"'
PROFS=$(grep -h "^PROFILE_ROOT" "$t/pf2/game/vfs_config.ja2n-"*.ini | sort -u | wc -l)
check "3 prepared campaigns have distinct PROFILE_ROOTs, active Ja2.ini VFS, and UB_Options.ini overrides" \
  '[ "$PROFS" = "3" ] && grep -q "VFS_CONFIG_INI = vfs_config.ja2n-ub-b2b.ini" "$t/pf2/game/Ja2.ini" && grep -q "USE_ENEMY_ARMY_XMLS = TRUE" "$t/pf2/game/Profiles/UserProfile_B2B_AI/UB_Options.ini" && grep -q "Data-UB-GOG/FACES.SLF" "$t/pf2/game/vfs_config.ja2n-ub-b2b.ini" && grep -q "Data/GERMAN.SLF" "$t/pf2/game/vfs_config.ja2n-ub-b2b.ini"'
check "shared HUD scenery is mounted below campaign-specific art" \
  'grep -q "^PATH = Data-HudScenery" "$t/pf2/game/vfs_config.ja2n-ja2-classic.ini" &&
   grep -q "^PATH = Data-HudScenery" "$t/pf2/game/vfs_config.ja2n-ub-b2b.ini" &&
   awk "/^PATH = Data-HudScenery/{shared=NR} /^PATH = Data-AR/{mod=NR} END{exit !(shared && mod > shared)}" "$t/pf2/game/vfs_config.ja2n-arulco-revisited.ini"'

aim_game="$t/aimnas/game"
aim_vfs="$aim_game/vfs_config.ja2n-tc-aimnas.ini"
mkdir -p "$aim_game/Data-AIM" "$aim_game/Data-Bigmaps"
prepare_aimnas() {
  "$t/cbin/ja2n-campaign" --prepare tc-aimnas --manifests "$repo/installer/manifests" \
    --game-dir "$aim_game" --bin-dir "$t/pf2/bin" --engine classic >/dev/null
}
check "AIMNAS prepares with the original Bigmaps layer alone" \
  'prepare_aimnas && grep -Eq "^PATH = Data-Bigmaps[[:space:]]*$" "$aim_vfs" &&
   ! grep -q "^PATH = Data-Bigmaps-Complete" "$aim_vfs"'
mkdir "$aim_game/Data-Bigmaps-Complete"
aimnas_overlays_in_order() {
  awk '/^PATH = Data-Bigmaps[[:space:]]*$/ { original = NR }
       /^PATH = Data-Bigmaps-Complete[[:space:]]*$/ { expansion = NR }
       END { exit !(original && expansion > original) }' "$aim_vfs"
}
check "AIMNAS mounts expansion maps above the original Bigmaps layer" \
  'prepare_aimnas && aimnas_overlays_in_order'

legion_game="$t/legion-language/game"
legion_vfs="$legion_game/vfs_config.ja2n-tc-legion2.ini"
mkdir -p "$legion_game/Data-Legion2"
prepare_legion() {
  "$t/cbin/ja2n-campaign" --prepare tc-legion2 --manifests "$repo/installer/manifests" \
    --game-dir "$legion_game" --bin-dir "$t/pf2/bin" --engine classic --lang "$1" >/dev/null
}
check "Legion 2 still prepares a profile with the original compact package" \
  'prepare_legion en && ! grep -q "^PATH = Data-Legion2-Language/" "$legion_vfs"'
for locale in English German Polish Russian; do
  mkdir -p "$legion_game/Data-Legion2-Language/$locale/NPCData"
  printf '%s quote fixture\n' "$locale" > "$legion_game/Data-Legion2-Language/$locale/NPCData/101.EDT"
done
for pair in en:English de:German fr:English pl:Polish ru:Russian; do
  lang=${pair%:*} locale=${pair#*:}
  check "Legion 2 mounts only $locale campaign text for $lang above its common data" \
    'prepare_legion "$lang" &&
     awk -v locale="$locale" '\''/^PATH = Data-Legion2[[:space:]]*$/ { common = NR }
          /^PATH = Data-Legion2-Language\// {
            sub(/[[:space:]]+$/, ""); ++overlays
            if ($0 == "PATH = Data-Legion2-Language/" locale) chosen = NR
          }
          END { exit !(common && chosen > common && overlays == 1) }'\'' "$legion_vfs"'
done
check "Legion 2 language data stays out of other campaign profiles" \
  '"$t/cbin/ja2n-campaign" --prepare ja2-113 --manifests "$repo/installer/manifests" \
    --game-dir "$legion_game" --bin-dir "$t/pf2/bin" --engine classic --lang pl >/dev/null &&
   ! grep -q "^PATH = Data-Legion2-Language/" "$legion_game/vfs_config.ja2n-ja2-113.ini"'

ub_game="$t/ub-start/game"
ub_base="$ub_game/Data-UB/AddOns/Data-UB-1.13"
ub_custom_maps="$ub_game/Data-CriticalEdge/Campaigns/Critical Edge"
mkdir -p "$ub_game/Data-1.13" "$ub_base" "$ub_custom_maps"
printf '[Strategic Gamestart Settings]\nDEFAULT_ARRIVAL_SECTOR_X = 9\nDEFAULT_ARRIVAL_SECTOR_Y = 1\n[Tactical Gameplay Settings]\nINITIAL_MERC_ARRIVAL_LOCATION = 4870\n' > "$ub_game/Data-1.13/Ja2_Options.INI"
printf '[Strategic Gamestart Settings]\nDEFAULT_ARRIVAL_SECTOR_X = 7\nDEFAULT_ARRIVAL_SECTOR_Y = 8\n[Tactical Gameplay Settings]\nINITIAL_MERC_ARRIVAL_LOCATION = 15427\n' > "$ub_base/Ja2_Options.INI"
printf '[Unfinished Business Settings]\nJERRY_GRIDNO = 15109\n[Campaign Settings]\nMAKE_STRATEGIC_MOVEMENT_COSTS = FALSE\n' > "$ub_base/UB_Options.INI"
printf '[Campaigns]\nCurrent Campaign=Critical Edge\n' > "$ub_game/Data-CriticalEdge/Campaign.ini"
printf 'map fixture' > "$ub_custom_maps/H7.dat"
prepare_critical_edge() {
  "$t/cbin/ja2n-campaign" --prepare ub-critical-edge --manifests "$repo/installer/manifests" \
    --game-dir "$ub_game" --bin-dir "$t/pf2/bin" --engine classic >/dev/null
}
ub_profile="$ub_game/Profiles/UserProfile_CriticalEdge/Ja2_Options.INI"
ub_vfs="$ub_game/vfs_config.ja2n-ub-critical-edge.ini"
ub_start_is_h7() {
  grep -Eq '^DEFAULT_ARRIVAL_SECTOR_X = 7[[:space:]]*$' "$ub_profile" &&
    grep -Eq '^DEFAULT_ARRIVAL_SECTOR_Y = 8[[:space:]]*$' "$ub_profile" &&
    grep -Eq '^INITIAL_MERC_ARRIVAL_LOCATION = 15427[[:space:]]*$' "$ub_profile"
}
check "Critical Edge seeds its UB arrival rather than the Classic A9 default" 'prepare_critical_edge && ub_start_is_h7'
check "Critical Edge applies map settings in the UB engine file and keeps other options" \
  'grep -q "^MAKE_STRATEGIC_MOVEMENT_COSTS = TRUE" "${ub_profile%/*}/UB_Options.ini" && grep -q "^JERRY_GRIDNO = 15109" "${ub_profile%/*}/UB_Options.ini"'
check "Critical Edge mounts its named campaign maps as Maps" \
  "awk '/^PATH = Data-CriticalEdge\\/Campaigns\\/Critical Edge/ {getline; if (\$0 ~ /^MOUNT_POINT = Maps/) found=1} END {exit !found}' \"\$ub_vfs\""
cp "$ub_game/Data-1.13/Ja2_Options.INI" "$ub_profile"
printf '\n[Custom]\nSENTINEL = preserve-me\n' >> "$ub_profile"
check "Critical Edge repairs an old Classic arrival and preserves other options" \
  'prepare_critical_edge && ub_start_is_h7 && grep -q "^SENTINEL = preserve-me" "$ub_profile"'
cp "$ub_game/Data-1.13/Ja2_Options.INI" "$ub_profile"
printf 'custom arrival' > "$ub_custom_maps/A9.dat"
check "Critical Edge preserves an A9 profile when the campaign actually supplies A9" \
  'prepare_critical_edge && grep -q "^DEFAULT_ARRIVAL_SECTOR_X = 9" "$ub_profile" && grep -q "^DEFAULT_ARRIVAL_SECTOR_Y = 1" "$ub_profile"'
touch "$ub_custom_maps/A9.nomap"
check "Critical Edge repairs an A9 start when the campaign disables that map" 'prepare_critical_edge && ub_start_is_h7'

ub_slf_game="$t/ub-slf-start/game"
ub_slf_base="$ub_slf_game/Data-UB/AddOns/Data-UB-1.13"
ub_slf_maps="$ub_slf_game/Data-UB-GOG/Campaigns/Unfinished Business/MAPS.SLF"
ub_slf_profile="$ub_slf_game/Profiles/UserProfile_UB/Ja2_Options.INI"
mkdir -p "$ub_slf_game/Data-1.13" "$ub_slf_base" "${ub_slf_maps%/*}" "${ub_slf_profile%/*}"
cp "$ub_game/Data-1.13/Ja2_Options.INI" "$ub_slf_game/Data-1.13/Ja2_Options.INI"
cp "$ub_base/Ja2_Options.INI" "$ub_slf_base/Ja2_Options.INI"
cp "$ub_slf_game/Data-1.13/Ja2_Options.INI" "$ub_slf_profile"
make_ub_start_slf() {
  dd if=/dev/zero of="$ub_slf_maps" bs=814 count=1 2>/dev/null || return 1
  printf 'MAPS.SLF' | dd of="$ub_slf_maps" bs=1 seek=0 conv=notrunc 2>/dev/null || return 1
  printf '\001\000\000\000\001\000\000\000\000\002\000\002' |
    dd of="$ub_slf_maps" bs=1 seek=512 conv=notrunc 2>/dev/null || return 1
  printf 'ub' | dd of="$ub_slf_maps" bs=1 seek=532 conv=notrunc 2>/dev/null || return 1
  printf '%s' "$1" | dd of="$ub_slf_maps" bs=1 seek=534 conv=notrunc 2>/dev/null || return 1
  printf '\024\002\000\000\002\000\000\000' |
    dd of="$ub_slf_maps" bs=1 seek=790 conv=notrunc 2>/dev/null
}
prepare_tracona_slf() {
  "$t/cbin/ja2n-campaign" --prepare tracona-ub --manifests "$repo/installer/manifests" \
    --game-dir "$ub_slf_game" --bin-dir "$t/pf2/bin" --engine classic >/dev/null
}
check "Tracona repairs a Classic start when H7 is in MAPS.SLF" \
  'make_ub_start_slf H7.DAT && prepare_tracona_slf &&
   grep -Eq "^DEFAULT_ARRIVAL_SECTOR_X = 7[[:space:]]*$" "$ub_slf_profile" &&
   grep -Eq "^DEFAULT_ARRIVAL_SECTOR_Y = 8[[:space:]]*$" "$ub_slf_profile" &&
   grep -Eq "^INITIAL_MERC_ARRIVAL_LOCATION = 15427[[:space:]]*$" "$ub_slf_profile"'
cp "$ub_slf_game/Data-1.13/Ja2_Options.INI" "$ub_slf_profile"
mkdir -p "$ub_slf_game/Data-UB/Maps"
printf 'map fixture' > "$ub_slf_game/Data-UB/Maps/H7.dat"
check "Tracona preserves A9 when it is in MAPS.SLF" \
  'make_ub_start_slf A9.DAT && prepare_tracona_slf &&
   grep -Eq "^DEFAULT_ARRIVAL_SECTOR_X = 9[[:space:]]*$" "$ub_slf_profile" &&
   grep -Eq "^DEFAULT_ARRIVAL_SECTOR_Y = 1[[:space:]]*$" "$ub_slf_profile"'

EN_SAVES=$("$t/cbin/ja2n-campaign" --lang en --status-tsv --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" | awk -F'\t' '$1=="arulco-revisited"{print $5}')
DE_SAVES=$("$t/cbin/ja2n-campaign" --lang de --status-tsv --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" | awk -F'\t' '$1=="arulco-revisited"{print $5}')
check "per-language save counts isolate SavedGames (2) vs SavedGames-de (1)" '[ "$EN_SAVES" = "2" ] && [ "$DE_SAVES" = "1" ]'

cat > "$t/pf2/bin/ja2-ai" <<'SH'
#!/bin/sh
if [ "${1-}" = --pad-mapper ]; then
  printf 'JA2N_NGPLUS_DISABLE=%s JA2N_NGPLUS_present=%s\n' "${JA2N_NGPLUS_DISABLE-}" "${JA2N_NGPLUS+yes}"
  exit 0
fi
gd=$(pwd)
mkdir -p "$gd/Profiles/Shared"
printf 'campaign=arulco-revisited\n' > "$gd/Profiles/Shared/ngplus_extract.txt"
cat > "$gd/Profiles/Shared/campaign_handoff.ini" <<EOF
[Handoff]
source=chopper_extract
from=arulco-revisited
recommended_next=ub-b2b
export_path=$gd/Profiles/Shared/ngplus_extract.txt
ngplus_file=$gd/Profiles/Shared/ngplus_extract.txt
run=1
EOF
exit 0
SH
chmod 0755 "$t/pf2/bin/ja2-ai"
printf '[Launcher]\nfirst_run_done = 1\nlast_campaign = arulco-revisited\nlast_engine = plus-ai\n' > "$t/pf2/game/.ja2n-launcher.ini"
# Remap passes a literal empty NG+ path to the common campaign launcher.
NG_EMPTY_ENV=$(
  unset JA2N_NGPLUS_DISABLE JA2N_NGPLUS
  SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --engine plus-ai \
    --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" --script 'key:c;quit'
)
NG_EMPTY_RC=$?
check "Empty NG+ path sets JA2N_NGPLUS_DISABLE=1 and keeps JA2N_NGPLUS unset" \
  '[ "$NG_EMPTY_RC" = 0 ] && printf "%s\n" "$NG_EMPTY_ENV" | grep -Fxq "JA2N_NGPLUS_DISABLE=1 JA2N_NGPLUS_present="'
HANDOFF_DUMP=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" --script "dump;quit" 2>&1)
check "Chopper Extract handoff reopens selector with next campaign pre-selected" \
  'echo "$HANDOFF_DUMP" | grep -q "DUMP .*id=ub-b2b"'

ng_launcher="$t/cbin/ja2-campaign-gui"
ng_game="$t/ng-default"
mkdir -p "$ng_game/Profiles/Shared"
ng_export="$ng_game/Profiles/Shared/ngplus_extract.txt.ja2n-victory-test.ngp"
printf 'format=1\nrun=1\nitems=deadbeef\nmoney=125000\n' > "$ng_export"
printf '[Handoff]\nsource=chopper_extract\nexport_path=%s\n' "$ng_export" > "$ng_game/Profiles/Shared/campaign_handoff.ini"
ng_launch() {
  SDL_VIDEODRIVER=dummy "$ng_launcher" --game-dir "$ng_game" --bin-dir "$t/pf2/bin" \
    --manifests "$t/manifests2" "$@"
}
NG_DEFAULT=$(ng_launch --launcher --script 'dump;quit')
check "Launcher defaults to automatic NG+ with 10 percent cash" \
  'echo "$NG_DEFAULT" | grep -q "ngplus=auto ngplus_source=1 ngplus_money=10 ngplus_dead=stay"'
NG_ARGS=$(ng_launch --play arulco-revisited --dry-run)
check "Launcher direct play passes the automatic carryover to the engine" \
  'echo "$NG_ARGS" | grep -Fq -- "--ngplus-import $ng_export"'
ln -s "$t/manifests2" "$ng_game/manifests"
NG_AUTO_MANIFEST=$(SDL_VIDEODRIVER=dummy "$ng_launcher" --game-dir "$ng_game" --bin-dir "$t/pf2/bin" \
  --play arulco-revisited --dry-run)
check "Launcher discovers the local manifests when launching an extracted squad" \
  'echo "$NG_AUTO_MANIFEST" | grep -Fq -- "--ngplus-import $ng_export"'
ng_launch --launcher --script 'click:866,56;click:866,56;click:725,56;quit'
NG_OFF=$(ng_launch --launcher --script 'dump;quit')
NG_OFF_ARGS=$(ng_launch --play arulco-revisited --dry-run)
check "Launcher remembers fresh start and separate cash choice" \
  'echo "$NG_OFF" | grep -q "ngplus=off ngplus_source=0 ngplus_money=50" &&
   echo "$NG_OFF_ARGS" | grep -q "JA2N_NGPLUS_DISABLE=1" &&
   ! echo "$NG_OFF_ARGS" | grep -q -- "--ngplus-import"'
printf '[Native]\nngplus_money = 17%%\n' > "$ng_game/Ja2.ini"
NG_SAVED=$(ng_launch --launcher --script 'click:725,56;dump;quit')
check "Re-enabling automatic carryover preserves the existing cash percentage" \
  'echo "$NG_SAVED" | grep -q "ngplus=auto ngplus_source=1 ngplus_money=17"'
ng_launch --launcher --script 'click:877,22;quit'
NG_REVIVE=$(ng_launch --launcher --script 'dump;quit')
check "Launcher saves the fallen merc option independently of cash and NG+" \
  'echo "$NG_REVIVE" | grep -q "ngplus=auto ngplus_source=1 ngplus_money=17 ngplus_dead=revive" &&
   grep -Eq "^ngplus_dead *= *revive" "$ng_game/Ja2.ini"'

ng_saves="$ng_game/Profiles/UserProfile_JA2AR_AI/SavedGames"
mkdir -p "$ng_saves"
cp "$ng_export" "$ng_saves/Quick.sav.ngp"
cp "$ng_export" "$ng_game/ngplus.txt"
ng_victory="$ng_game/Profiles/Shared/ngplus_victory.txt"
cp "$ng_export" "$ng_victory"
printf '[Handoff]\nexport_path=%s\n' "$ng_victory" > "$ng_game/Profiles/Shared/campaign_handoff.ini"
NG_VICTORY=$(ng_launch --play arulco-revisited --dry-run)
check "Launcher requires a chopper export even with saves, victory and legacy imports" \
  'echo "$NG_VICTORY" | grep -q "JA2N_NGPLUS_DISABLE=1" &&
   ! echo "$NG_VICTORY" | grep -q -- "--ngplus-import"'
printf 'chopper_export_path=%s\n' "$ng_export" >> "$ng_game/Profiles/Shared/campaign_handoff.ini"
NG_RETAINED=$(ng_launch --play arulco-revisited --dry-run)
check "A later victory retains the last valid chopper export" \
  'echo "$NG_RETAINED" | grep -Fq -- "--ngplus-import $ng_export"'
printf '[Handoff]\nexport_path=%s\nchopper_export_path=%s\n' "$ng_victory" "${ng_export#"$ng_game"/}" \
  > "$ng_game/Profiles/Shared/campaign_handoff.ini"
NG_RELATIVE=$(cd "$t" && ng_launch --play arulco-revisited --dry-run)
check "Launcher resolves a relative chopper_export_path against the game directory" \
  'echo "$NG_RELATIVE" | grep -Fq -- "--ngplus-import $ng_export"'

# 11. Distinct filter/effect previews and full scripted button clicks.
for m in linear sharp integer crt; do
  scanlines=0; [ "$m" != crt ] || scanlines=1
  SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --display-mode "$m" --crt-scanlines "$scanlines" --arcade-curve 0 \
    --screenshot "$t/disp_$m.bmp" --exit-after-ms 250 \
    --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" >/dev/null 2>&1
done
UNIQ_SHOTS=$(sha256sum "$t/disp_"*.bmp | awk '{print $1}' | sort -u | wc -l)
check "4 display modes produce 4 distinct non-empty BMP screenshots" '[ "$UNIQ_SHOTS" = "4" ] && [ -s "$t/disp_crt.bmp" ]'

SCRIPT_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "click:418,12;key:esc;click:536,12;click:74,516;click:286,516;click:766,516;click:286,456;click:432,456;click:592,456;click:764,456;click:652,8;click:36,544;click:258,544;click:452,544;click:646,544;click:120,98;click:386,584;dump;click:826,584" 2>&1)
check "scripted buttons update startup, engine, Sharp filter and CRT independently" \
  'echo "$SCRIPT_OUT" | grep -q "id=ja2-classic startup=ja2-classic engine=classic display=sharp ready=3.*crt=0 curve=0"'

mkdir -p "$t/pf2_miss/game/Data" "$t/pf2_miss/game/Data-PlusAI" "$t/pf2_miss/game/Data-AR" "$t/pf2_miss/game/Data-B2B"
cp -r "$t/pf2/bin" "$t/pf2_miss/"
cp "$t/pf2/game/Data/"*.SLF "$t/pf2_miss/game/Data/"
cp "$t/pf2/game/Data-PlusAI/Skills_Settings.INI" "$t/pf2_miss/game/Data-PlusAI/"
cp "$t/pf2/game/Data-AR/x.txt" "$t/pf2_miss/game/Data-AR/"
cp "$t/pf2/game/Data-B2B/x.txt" "$t/pf2_miss/game/Data-B2B/"
MISS_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2_miss/game" --bin-dir "$t/pf2_miss/bin" --manifests "$t/manifests2" \
  --script "click:36,584;dump;click:766,516;click:826,584" 2>&1)
check "missing-base !all_ready state opens Base Games modal via button click" 'echo "$MISS_OUT" | grep -q "modal=1"'

mkdir -p "$t/fake_home/Downloads"
touch "$t/fake_home/Downloads/setup_ja2_-_unfinished_business_1.01_(test).exe"
DETECT_JSON=$(HOME="$t/fake_home" "$t/cbin/ja2n-install" --detect 2>&1)
check "ja2n-install --detect --json discovers UB GOG installer under ub_gog" \
  'echo "$DETECT_JSON" | grep -q "\"ub_gog\"" && echo "$DETECT_JSON" | grep -q "unfinished_business_1.01"'

CRED_OUT=$("$t/cbin/ja2n-install" --credits --manifests "$t/manifests" 2>&1)
check "--credits disclaimer mentions one13-native and Strategy First but not ja2-stracciatella" \
  'echo "$CRED_OUT" | grep -q "one13-native" && echo "$CRED_OUT" | grep -q "Strategy First" && ! echo "$CRED_OUT" | grep -q "ja2-stracciatella"'

check "ja2n-campaign --version reports 1.7.6" \
  '"$t/cbin/ja2n-campaign" --version | grep -q "^ja2n-campaign 1\.7\.6$"'

MISS_BANNER_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2_miss/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "click:300,645;dump;click:766,516;click:826,584" 2>&1)
check "missing-base footer alert banner click opens Base Games modal" \
  'echo "$MISS_BANNER_OUT" | grep -q "modal=1"'

mkdir -p "$t/pf2_miss_both/game/Data"
cp -r "$t/pf2/bin" "$t/pf2_miss_both/"
MISS_BOTH_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2_miss_both/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "dump;click:300,645;dump;click:766,516;click:826,584" 2>&1)
check "missing both base games has ready=0 before click and modal=1 after footer alert banner click" \
  'echo "$MISS_BOTH_OUT" | grep -q "ready=0" && echo "$MISS_BOTH_OUT" | grep -q "modal=1"'

printf '[Launcher]\nfirst_run_done = 1\nlast_campaign = arulco-revisited\n' > "$t/pf2_miss/game/.ja2n-launcher.ini"
SET_STARTUP_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2_miss/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "click:120,98;click:410,584;dump;click:826,584" 2>&1)
check "Set Startup works when !all_ready, updating startup and ini" \
  'echo "$SET_STARTUP_OUT" | grep -q "startup=ja2-classic" && grep -q "last_campaign = ja2-classic" "$t/pf2_miss/game/.ja2n-launcher.ini"'

cat > "$t/pf2_miss/game/.ja2n-launcher.ini" <<EOF
[Launcher]
classic_source = /tmp/test_classic
classic_source_is_gog = 1
ub_source = /tmp/test_ub.exe
ub_source_is_gog = 1
mods_dir = /tmp/test_mods
EOF
SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2_miss/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "click:764,456;click:536,12;click:774,288;key:esc;click:826,584" >/dev/null 2>&1
check "per-original target persistence keeps classic/ub sources while clearing mods_dir" \
  'grep -q "classic_source = /tmp/test_classic" "$t/pf2_miss/game/.ja2n-launcher.ini" && grep -q "ub_source = /tmp/test_ub.exe" "$t/pf2_miss/game/.ja2n-launcher.ini" && grep -q "ub_source_is_gog = 1" "$t/pf2_miss/game/.ja2n-launcher.ini" && ! grep -q "/tmp/test_mods" "$t/pf2_miss/game/.ja2n-launcher.ini"'

failed_import="$t/failed-import"
mkdir -p "$failed_import/mods-cache" "$failed_import/game/mods-cache" \
  "$failed_import/game/.ja2n-online-pkg" "$failed_import/invalid-source"
printf 'prefix cache\n' > "$failed_import/mods-cache/user-archive"
printf 'game cache\n' > "$failed_import/game/mods-cache/user-archive"
printf '[Launcher]\nclassic_source = %s\nclassic_source_is_gog = 1\n' "$failed_import/invalid-source" \
  > "$failed_import/game/.ja2n-launcher.ini"
FAILED_IMPORT_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher \
  --game-dir "$failed_import/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --exit-after-ms 3000 --script 'key:b;click:800,166;wait_idle;dump;quit' 2>&1)
check "Failed Classic import cleans launcher temp files and preserves both user mods-cache directories" \
  'echo "$FAILED_IMPORT_OUT" | grep -q " modal=1 busy=0 " &&
   [ ! -e "$failed_import/game/.ja2n-online-pkg" ] && [ ! -e "$failed_import/game/Data" ] &&
   [ "$(cat "$failed_import/mods-cache/user-archive")" = "prefix cache" ] &&
   [ "$(cat "$failed_import/game/mods-cache/user-archive")" = "game cache" ]'

mkdir -p "$t/ub_only_orig/Data" "$t/ub_only_orig/Campaigns/Unfinished Business"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/FACES.SLF" "$t/ub_only_orig/Data/"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/DATA.SLF" "$t/ub_only_orig/Data/"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/MAPS.SLF" "$t/ub_only_orig/Campaigns/Unfinished Business/"
"$t/cbin/ja2n-install" --yes --no-shortcuts --no-selftest --base-only --original "$t/ub_only_orig" --prefix "$t/cross_c" --pkg-root "$t/pkg" --manifests "$t/manifests" --lang-manifests "$repo/manifests/lang" --bin-dir "$t/pf2/bin" >/dev/null 2>&1
RC_CC=$?
"$t/cbin/ja2n-install" --yes --no-shortcuts --no-selftest --base-only --original "$t/orig/Jagged Alliance 2 Gold" --ub-original "$t/orig/Jagged Alliance 2 Gold" --prefix "$t/cross_u" --pkg-root "$t/pkg" --manifests "$t/manifests" --lang-manifests "$repo/manifests/lang" --bin-dir "$t/pf2/bin" >/dev/null 2>&1
RC_CU=$?
check "cross-rejection between Classic and UB installation sources" '[ "$RC_CC" != 0 ] && [ "$RC_CU" != 0 ]'

ub_swap_prefix="$t/ub-swap"
ub_swap_src="$t/ub-swap-source"
ub_swap_manifests="$t/ub-swap-manifests"
ub_swap_maps="$ub_swap_src/Data/Campaigns/Unfinished Business/MAPS.SLF"
mkdir -p "${ub_swap_maps%/*}" "$ub_swap_prefix/game/Data-UB-GOG" "$ub_swap_prefix/game/Data-UB-GOG.bak" || exit 1
ub_swap_dst="$(cd "$ub_swap_prefix/game" && pwd -P)/Data-UB-GOG"
python3 - "$ub_swap_maps" <<'PY' || exit 1
import struct
import sys

shdr = bytearray(532)
shdr[0:8] = b'MAPS.SLF'
struct.pack_into('<iiHHii', shdr, 512, 1, 1, 0x0200, 0x0200, 0, 0)
blob = b'H7'
d = bytearray(280)
d[0:6] = b'H7.DAT'
struct.pack_into('<IIBBBB', d, 256, 532, len(blob), 0, 0, 0, 0)
with open(sys.argv[1], 'wb') as f:
    f.write(shdr); f.write(blob); f.write(d)
PY
cp -R "$t/manifests" "$ub_swap_manifests" || exit 1
printf '{"files":[{"path":"Data/Campaigns/Unfinished Business/MAPS.SLF","size":%s}]}\n' \
  "$(wc -c < "$ub_swap_maps")" > "$ub_swap_manifests/base-ub-gog-17724.json"
printf 'original UB data\n' > "$ub_swap_dst/keep.txt"
printf 'stale UB backup\n' > "$ub_swap_dst.bak/stale.txt"
JA2N_TEST_FAIL_RENAME="$ub_swap_dst" \
  LD_PRELOAD="$rename_so${LD_PRELOAD:+:$LD_PRELOAD}" ASAN_OPTIONS="${ASAN_OPTIONS:+$ASAN_OPTIONS:}verify_asan_link_order=0" \
  "$t/cbin/ja2n-install" --yes --no-shortcuts --no-selftest --base-only \
  --original "$t/orig/Jagged Alliance 2 Gold" --ub-original "$ub_swap_src" --prefix "$ub_swap_prefix" \
  --pkg-root "$t/pkg" --manifests "$ub_swap_manifests" --lang-manifests "$repo/manifests/lang" \
  --bin-dir "$t/pf2/bin" > "$t/l-ub-swap-rollback" 2>&1
rc_ub_swap=$?
check "Failed UB activation restores the existing Data-UB-GOG directory" \
  '[ "$rc_ub_swap" != 0 ] && grep -q "Failed activating Data-UB-GOG" "$t/l-ub-swap-rollback" &&
   [ -d "$ub_swap_dst" ] && [ "$(cat "$ub_swap_dst/keep.txt")" = "original UB data" ] &&
   [ ! -e "$ub_swap_dst.bak" ] && [ ! -e "$ub_swap_prefix/game/.ja2n-Data-UB-GOG.tmp" ]'

printf '[Launcher]\nfirst_run_done = 1\nlast_campaign = arulco-revisited\nlast_engine = plus-ai\n' > "$t/pf2/game/.ja2n-launcher.ini"
NONREP_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "click:652,8;dump;click:826,584" 2>&1)
check "non-replaying --script toggles engine once without replaying back" \
  'echo "$NONREP_OUT" | grep -q "DUMP .*engine=classic"'

rm -rf "$t/crt_def" && mkdir -p "$t/crt_def/bin"
cp -a "$t/pf2/game" "$t/crt_def/game"
for b in ja2 ja2-ai ja2-ub ja2-ub-ai; do
  printf '#!/bin/sh\nexit 0\n' > "$t/crt_def/bin/$b"
  chmod 0755 "$t/crt_def/bin/$b"
done
rm -f "$t/crt_def/game/.ja2n-launcher.ini" "$t/crt_def/game/Profiles/Shared/campaign_handoff.ini"
printf '[Ja2 Settings]\nSCREEN_RESOLUTION = 0\n' > "$t/crt_def/game/Ja2.ini"
CRT_DEF_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/crt_def/game" --bin-dir "$t/crt_def/bin" --manifests "$t/manifests2" \
  --script "dump;click:826,584" 2>&1)
SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --game-dir "$t/crt_def/game" --bin-dir "$t/crt_def/bin" --manifests "$t/manifests2" \
  --script "click:566,584" >/dev/null 2>&1

check "fresh launcher defaults to Linear with CRT on and curve off" \
  'echo "$CRT_DEF_OUT" | grep -q "display=linear.*crt=1 curve=0" && grep -q "display_mode = linear" "$t/crt_def/game/.ja2n-launcher.ini" && grep -q "^crt_scanlines = 1" "$t/crt_def/game/Ja2.ini" && grep -q "^arcade_curve = 0" "$t/crt_def/game/Ja2.ini" && grep -q "^filter = linear" "$t/crt_def/game/Ja2.ini"'

display_gui() {
  SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/crt_def/game" \
    --bin-dir "$t/crt_def/bin" --manifests "$t/manifests2" "$@"
}
DISPLAY_MODULAR=$(display_gui --display-mode linear --crt-scanlines 0 --arcade-curve 1 \
  --script 'dump;click:475,469;dump;click:621,469;dump;click:742,469;dump;quit')
DISPLAY_RELOAD=$(display_gui --script 'dump;quit')
check "filter selection preserves independent scanlines and curve toggles and restarts" \
  'echo "$DISPLAY_MODULAR" | grep -q "display=linear.*crt=0 curve=1" && echo "$DISPLAY_MODULAR" | grep -q "display=xbr.*crt=0 curve=1" && echo "$DISPLAY_MODULAR" | grep -q "display=sharp.*crt=0 curve=1" && echo "$DISPLAY_RELOAD" | grep -q "display=sharp.*crt=1 curve=1" && grep -q "^filter = nearest" "$t/crt_def/game/Ja2.ini" && grep -q "^xbr_lv2_noblend = 0" "$t/crt_def/game/Ja2.ini"'

rm -f "$t/crt_def/game/.ja2n-launcher.ini"
printf '[Ja2 Settings]\nSCREEN_RESOLUTION = 0\n\n[Native]\nxbr_lv2_noblend = 1\ncrt = 1\nfilter = linear\n' > "$t/crt_def/game/Ja2.ini"
LEGACY_XBR_OUT=$(display_gui --script 'dump;key:s;dump;quit')
check "untouched legacy xBR keeps CRT fallback without adding scanlines to working xBR" \
  'echo "$LEGACY_XBR_OUT" | grep -q "display=xbr.*crt=0 curve=0" && grep -q "^crt = 1" "$t/crt_def/game/Ja2.ini" && ! grep -q "^crt_scanlines =" "$t/crt_def/game/Ja2.ini"'

rm -f "$t/crt_def/game/.ja2n-launcher.ini"
printf '[Ja2 Settings]\nSCREEN_RESOLUTION = 0\n\n[Native]\ncrt = 0\nfilter = nearest\n' > "$t/crt_def/game/Ja2.ini"
SHARP_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/crt_def/game" --bin-dir "$t/crt_def/bin" --manifests "$t/manifests2" \
  --script "dump;click:826,584" 2>&1)

rm -f "$t/crt_def/game/.ja2n-launcher.ini"
printf '[Ja2 Settings]\nSCREEN_RESOLUTION = 0\n\n[Native]\ncrt = 0\nfilter = linear\n' > "$t/crt_def/game/Ja2.ini"
LINEAR_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/crt_def/game" --bin-dir "$t/crt_def/bin" --manifests "$t/manifests2" \
  --script "dump;click:826,584" 2>&1)

check "native ini fallback respects crt=0 sharp and linear overrides" \
  'echo "$SHARP_OUT" | grep -q "display=sharp" && echo "$LINEAR_OUT" | grep -q "display=linear"'

# Launcher presets use the same Ja2.ini resolution IDs that the engine reads.
(
  mkdir -p "$t/resolution/game" "$t/resolution/bin"
  cp -a "$t/crt_def/game/Data" "$t/crt_def/game/Data-AR" "$t/resolution/game/"
  cat > "$t/resolution/bin/ja2" <<'SH'
#!/bin/sh
grep 'SCREEN_RESOLUTION' Ja2.ini
SH
  chmod 0755 "$t/resolution/bin/ja2"
  res_gui() {
    script=$1; shift
    SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --engine classic \
      --game-dir "$t/resolution/game" --bin-dir "$t/resolution/bin" \
      --manifests "$repo/installer/manifests" --exit-after-ms 1200 --script "$script" "$@"
  }
  res_cli() {
    "$t/cbin/ja2n-campaign" --engine classic --game-dir "$t/resolution/game" \
      --bin-dir "$t/resolution/bin" --manifests "$repo/installer/manifests" "$@" arulco-revisited
  }
  res_gui 'key:f3;resolution-dump;key:esc;quit' > "$t/res-fresh"
  res_cli --prepare >/dev/null
  grep -Ei '^SCREEN_RESOLUTION = 0[[:space:]]*$' "$t/resolution/game/Ja2.ini" >> "$t/res-fresh"
  res_gui 'key:f3;key:right;key:enter;key:esc;quit'
  res_cli --play > "$t/res-wide"
  res_gui 'key:f3;click:340,384;resolution-dump;key:esc;quit' > "$t/res-side-default"
  res_cli --play > "$t/res-custom"
  res_gui 'key:f3;click:350,203;resolution-dump;key:esc;quit' > "$t/res-side-off"
  res_gui 'key:f3;resolution-dump;key:right;key:enter;key:s;resolution-dump;click:340,384;resolution-dump;key:s;resolution-dump;key:esc;quit' > "$t/res-side-roundtrip"
  grep -Ei '^side_fields = 1[[:space:]]*$' "$t/resolution/game/Ja2.ini" >> "$t/res-side-roundtrip"
  res_gui 'key:m;key:r;quit'
  cat "$t/resolution/game/.ja2n-launcher.ini" "$t/resolution/game/Ja2.ini" > "$t/res-launcher-prefs"

  # 160 is the port's current save version. GAME_OPTIONS follows the disk header.
  saves="$t/resolution/game/Profiles/UserProfile_JA2AR/SavedGames"
  dd if=/dev/zero of="$saves/Slot01.sav" bs=1 count=1840 2>/dev/null
  printf '\240\000\000\000' | dd of="$saves/Slot01.sav" bs=1 conv=notrunc 2>/dev/null
  printf '\010' | dd of="$saves/Slot01.sav" bs=1 seek=1334 conv=notrunc 2>/dev/null
  res_gui 'key:f3;resolution-dump;key:esc;quit' > "$t/res-eight"
  printf '\012' | dd of="$saves/Slot01.sav" bs=1 seek=1334 conv=notrunc 2>/dev/null
  res_gui 'key:f3;resolution-dump;key:esc;quit' > "$t/res-ten"
  # Cycling the target-slot selector must not bypass the actual save requirement.
  res_gui 'key:f3;key:y;click:600,396;key:x;resolution-dump;key:esc;dump;quit' > "$t/res-xbr-ten"
  cp "$t/resolution/game/Ja2.ini" "$t/res-ten-before.ini"
  res_gui 'key:f3;key:y;click:260,236;resolution-dump;key:y;click:260,236;resolution-dump;key:y;click:260,236;resolution-dump;key:esc;quit' > "$t/res-click-ten"
  cmp -s "$t/res-ten-before.ini" "$t/resolution/game/Ja2.ini"
  echo "ini_unchanged=$?" >> "$t/res-click-ten"
  printf '\010' | dd of="$saves/Slot01.sav" bs=1 seek=1334 conv=notrunc 2>/dev/null
  printf '\n[User Example]\nKeepMySetting = 37\n' >> "$t/resolution/game/Ja2.ini"
  res_gui 'key:f3;key:x;resolution-dump;key:esc;dump;quit' --crt-scanlines 0 --arcade-curve 1 > "$t/res-xbr-eight"
  res_cli --play >> "$t/res-xbr-eight"
  grep -E '^(xbr_lv2_noblend|crt_scanlines|arcade_curve|KeepMySetting) = ' "$t/resolution/game/Ja2.ini" >> "$t/res-xbr-eight"

  printf '[Ja2 Settings]\nSCREEN_RESOLUTION = 25\nCUSTOM_SCREEN_RESOLUTION_X = 3840\nCUSTOM_SCREEN_RESOLUTION_Y = 2160\n' > "$t/resolution/game/Ja2.ini"
  res_cli --play > "$t/res-existing"
)
check "fresh launcher recommends 640x480 and 1280x720 and prepares ID 0" \
  'grep -q "resolution=640x480.*rec43=640x480.*rec169=1280x720" "$t/res-fresh" && grep -q "^SCREEN_RESOLUTION = 0" "$t/res-fresh"'
check "launcher persists selected 1280x720 ID through campaign launch" \
  'grep -q "^SCREEN_RESOLUTION = 4" "$t/res-wide"'
check "launcher persists selected 1440x1080 custom ID and dimensions through campaign launch" \
  'grep -q "^SCREEN_RESOLUTION = 25" "$t/res-custom" && grep -q "^CUSTOM_SCREEN_RESOLUTION_X = 1440" "$t/res-custom" && grep -q "^CUSTOM_SCREEN_RESOLUTION_Y = 1080" "$t/res-custom"'
check "selecting 4:3 enables side panels by default and the launcher can disable them" \
  'grep -q "resolution=1440x1080.*side_panels=on" "$t/res-side-default" && grep -q "resolution=1440x1080.*side_panels=off" "$t/res-side-off"'
check "side panel preference persists through reopening and switching to widescreen" \
  '[ "$(grep -c "resolution=1440x1080.*side_panels=off" "$t/res-side-roundtrip")" -eq 2 ] && grep -q "resolution=1280x720.*side_panels=unavailable" "$t/res-side-roundtrip" && grep -q "resolution=1440x1080.*side_panels=on" "$t/res-side-roundtrip" && grep -q "^side_fields = 1" "$t/res-side-roundtrip"'
check "launcher no longer creates background mute preferences" \
  'grep -q "^plus_ai_artillery = full" "$t/res-launcher-prefs" && ! grep -qi "^mute_unfocused[[:space:]]*=" "$t/res-launcher-prefs"'
check "launcher recommends the lowest compatible resolution for eight or ten saved slots" \
  'grep -q "rec43=800x600.*rec169=1280x720" "$t/res-eight" && grep -q "rec43=1024x768.*rec169=1600x900" "$t/res-ten"'
check "combined xBR preset cannot downgrade the resolution required by a ten-slot save" \
  'grep -q "resolution=1440x1080" "$t/res-xbr-ten" && ! grep -q "display=xbr" "$t/res-xbr-ten"'
check "cycling squad slots and clicking 640x480 cannot save a six-slot resolution for a ten-slot save" \
  '[ "$(grep -c "resolution=1440x1080" "$t/res-click-ten")" -eq 3 ] &&
   grep -q "^ini_unchanged=0$" "$t/res-click-ten"'
check "combined xBR preset keeps both effects and unrelated settings" \
  'grep -q "resolution=1280x720" "$t/res-xbr-eight" && grep -q "display=xbr.*crt=0 curve=1" "$t/res-xbr-eight" && grep -q "^SCREEN_RESOLUTION = 4" "$t/res-xbr-eight" && grep -q "^xbr_lv2_noblend = 1" "$t/res-xbr-eight" && grep -q "^crt_scanlines = 0" "$t/res-xbr-eight" && grep -q "^arcade_curve = 1" "$t/res-xbr-eight" && grep -q "^KeepMySetting = 37" "$t/res-xbr-eight"'
check "campaign launch preserves pre-existing custom 4K without offering it as a new preset" \
  'grep -q "^SCREEN_RESOLUTION = 25" "$t/res-existing" && grep -q "^CUSTOM_SCREEN_RESOLUTION_X = 3840" "$t/res-existing" && grep -q "^CUSTOM_SCREEN_RESOLUTION_Y = 2160" "$t/res-existing"'
# Selecting xBR without OpenGL leaves the explicit CRT preference alone.
XBR_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --display-mode xbr --launcher --game-dir "$t/crt_def/game" --bin-dir "$t/crt_def/bin" --manifests "$t/manifests2" \
  --script "dump;click:826,584" 2>&1)
check "xBR can be selected without a preview and does not turn on CRT" \
  'echo "$XBR_OUT" | grep -q "display=xbr.*crt=0 curve=0.*xbr_preview=0" && grep -q "^xbr_lv2_noblend = 1" "$t/crt_def/game/Ja2.ini" && grep -q "^crt = 0" "$t/crt_def/game/Ja2.ini"'

# 12. Regression suite: Grunty 06.STI SLF priority, 4 display BMPs, zoom modal, --link-base VFS, --update rollback, --mod, --detect skip, --base-only auto, Shift+F11 reload
rm -rf "$t/pf_grunty" && cp -a "$t/crt_def" "$t/pf_grunty"
python3 - "$t/pf_grunty/game/Data/FACES.SLF" <<'PY'
import os, struct, sys
out_slf = sys.argv[1]
def make_etrle_sti(w, h, mode):
    pal = bytearray(256 * 3)
    cols = [(0,0,0), (80,104,72), (212,158,120), (60,176,204), (255,255,255)]
    for i, (r,g,b) in enumerate(cols):
        pal[i*3:i*3+3] = bytes([r,g,b])
    rle = bytearray()
    for y in range(h):
        rle.append(w)
        for x in range(w):
            if mode == 'dummy':
                rle.append(3)
            elif y < 14:
                rle.append(1)
            elif 14 <= y <= 18 and 10 <= x <= 37:
                rle.append(4 if (y == 15 and x in (16, 30)) else 3)
            else:
                rle.append(2 if 11 <= x <= 36 else 1)
        rle.append(0)
    hdr = bytearray(64)
    hdr[0:4] = b'STCI'
    struct.pack_into('<IHHI', hdr, 16, 0x28, h, w, 256)
    struct.pack_into('<H', hdr, 28, 1)
    hdr[44] = 8
    sub = struct.pack('<IIhhHH', 0, len(rle), 0, 0, h, w)
    return bytes(hdr) + bytes(pal) + sub + bytes(rle)
e_sub = make_etrle_sti(24, 21, 'dummy')
e_root = make_etrle_sti(48, 43, 'grunty')
items = [('33FACE\\06.STI', e_sub), ('06.STI', e_root)]
shdr = bytearray(532)
shdr[0:9] = b'FACES.SLF'
struct.pack_into('<iiHHii', shdr, 512, len(items), len(items), 0x0200, 0x0200, 0, 0)
body = bytearray()
dirs = bytearray()
off = 532
for name, blob in items:
    body += blob
    d = bytearray(280)
    nb = name.encode('ascii')
    d[0:len(nb)] = nb
    struct.pack_into('<IIBBBB', d, 256, off, len(blob), 0, 0, 0, 0)
    dirs += d
    off += len(blob)
with open(out_slf, 'wb') as f:
    f.write(shdr); f.write(body); f.write(dirs)
PY
for m in linear sharp integer crt; do
  scanlines=0; [ "$m" != crt ] || scanlines=1
  SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --display-mode "$m" --crt-scanlines "$scanlines" --arcade-curve 0 \
    --screenshot "$t/gdisp_$m.bmp" --exit-after-ms 250 \
    --manifests "$t/manifests2" --game-dir "$t/pf_grunty/game" --bin-dir "$t/pf_grunty/bin" >/dev/null 2>&1
done
UNIQ_GRUNTY=$(sha256sum "$t/gdisp_"*.bmp | awk '{print $1}' | sort -u | wc -l)
ZOOM_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf_grunty/game" --bin-dir "$t/pf_grunty/bin" --manifests "$t/manifests2" \
  --script "dump;click:120,470;dump;key:esc;dump;click:826,584" 2>&1)
check "Grunty 06.STI loads over 33FACE/06.STI, gives 4 unique BMPs, and zoom modal opens/closes" \
  '[ "$UNIQ_GRUNTY" = "4" ] && echo "$ZOOM_OUT" | grep -q "grunty=1" && echo "$ZOOM_OUT" | grep -q "zoom=1" && echo "$ZOOM_OUT" | grep -q "zoom=0"'
ASPECT_OK=$(python3 - "$t" <<'PY'
import struct, sys
t = sys.argv[1]
exp = {'linear': (214, 96), 'sharp': (214, 96), 'crt': (214, 96), 'integer': (192, 86)}
for mode, want in exp.items():
    with open(f'{t}/gdisp_{mode}.bmp', 'rb') as f:
        b = f.read()
    off = struct.unpack_from('<I', b, 10)[0]
    w, h_raw = struct.unpack_from('<ii', b, 18)
    bpp = struct.unpack_from('<H', b, 28)[0]
    bypp = bpp // 8
    h = abs(h_raw)
    stride = ((w * bypp + 3) // 4) * 4
    minx, miny, maxx, maxy = 9999, 9999, -1, -1
    for y in range(432, 528):
        row = off + ((h - 1 - y) if h_raw > 0 else y) * stride
        for x in range(46, 274):
            p = row + x * bypp
            if b[p] > 4 or b[p + 1] > 4 or b[p + 2] > 4:
                if x < minx: minx = x
                if x > maxx: maxx = x
                if y < miny: miny = y
                if y > maxy: maxy = y
    got = (maxx - minx + 1, maxy - miny + 1)
    if got != want:
        print(f'MISMATCH {mode}: got={got} want={want}')
        sys.exit(1)
print('ASPECT_OK')
PY
)
check "Grunty inline display preview preserves aspect ratio in all 4 modes (214x96 fit, 192x86 2x)" \
  '[ "$ASPECT_OK" = "ASPECT_OK" ]'

# --link symlinks are included in VFS mounts
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --link --original "$t/orig" --prefix "$t/plink" --no-mods --no-launcher --yes >"$t/l-link" 2>&1; rc_lk=$?
"$t/cbin/ja2n-campaign" --prepare ja2-classic --manifests "$t/manifests2" --game-dir "$t/plink/game" --bin-dir "$t/plink/bin" >/dev/null 2>&1
check "--link symlinked SLFs appear in generated VFS config" \
  '[ "$rc_lk" = 0 ] && [ -L "$t/plink/game/Data/DATA.SLF" ] && grep -q "Data/DATA.SLF" "$t/plink/game/vfs_config.ja2n-ja2-classic.ini"'

# --update INI preservation & failed rollback
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pupd" --ar --no-launcher --yes >"$t/l-upd0" 2>&1
mkdir -p "$t/pupd/game/Data-1.13"
printf '[CustomUser]\nkeep = 42\n' >> "$t/pupd/game/Ja2.ini"
printf '[Tactical Settings]\nCUSTOM_SENTINEL = KEEP_ME\n' > "$t/pupd/game/Data-1.13/Ja2_Options.INI"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/empty_mods" --offline --original "$t/orig" --prefix "$t/pupd" --ar --update --no-launcher --yes >"$t/l-updfail" 2>&1; rc_uf=$?
check "--update failure rolls back user INIs with no stale .bak files" \
  '[ "$rc_uf" != 0 ] && grep -q "keep = 42" "$t/pupd/game/Ja2.ini" && grep -q "CUSTOM_SENTINEL = KEEP_ME" "$t/pupd/game/Data-1.13/Ja2_Options.INI" && [ ! -e "$t/pupd/game/.ja2n-update-ja2ini.bak" ]'
cp "$t/preset" "$t/preset-res-update"
cat >> "$t/preset-res-update" <<'EOF'
Ja2.ini [Ja2 Settings] SCREEN_RESOLUTION = 0
Ja2.ini [Native] filter = linear
Ja2.ini [Native] xbr_lv2_noblend = 0
Ja2.ini [Native] crt = 0
Ja2.ini [Native] crt_scanlines = 1
Ja2.ini [Native] arcade_curve = 0
EOF
cat > "$t/pupd/game/Ja2.ini" <<'EOF'
[CustomUser]
keep = 42

[Ja2 Settings]
SCREEN_RESOLUTION = 25
CUSTOM_SCREEN_RESOLUTION_X = 3440
CUSTOM_SCREEN_RESOLUTION_Y = 1440

[Native]
filter = linear
xbr_lv2_noblend = 1
crt = 1
arcade_curve = 1
EOF
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset-res-update" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pupd" --ar --update --no-launcher --yes >"$t/l-updok" 2>&1; rc_uo=$?
check "--update success preserves user INIs across re-install" \
  '[ "$rc_uo" = 0 ] && grep -q "keep = 42" "$t/pupd/game/Ja2.ini" && grep -q "CUSTOM_SENTINEL = KEEP_ME" "$t/pupd/game/Data-1.13/Ja2_Options.INI"'
check "--update preserves an older custom resolution without matching preset metadata" \
  '[ "$rc_uo" = 0 ] && grep -q "^SCREEN_RESOLUTION = 25" "$t/pupd/game/Ja2.ini" && grep -q "^CUSTOM_SCREEN_RESOLUTION_X = 3440" "$t/pupd/game/Ja2.ini" && grep -q "^CUSTOM_SCREEN_RESOLUTION_Y = 1440" "$t/pupd/game/Ja2.ini"'
check "--update preserves legacy xBR CRT fallback and the curve preference" \
  '[ "$rc_uo" = 0 ] && grep -q "^xbr_lv2_noblend = 1" "$t/pupd/game/Ja2.ini" && grep -q "^crt = 1" "$t/pupd/game/Ja2.ini" && ! grep -q "^crt_scanlines =" "$t/pupd/game/Ja2.ini" && grep -q "^arcade_curve = 1" "$t/pupd/game/Ja2.ini"'

# --mod campaign id resolution & malformed --mod rejection
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pcampm" --mod arulco-revisited --no-launcher --yes >"$t/l-cm" 2>&1; rc_cm=$?
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --original "$t/orig" --prefix "$t/pbadm2" --mod =bad --no-launcher --yes >"$t/l-bm2" 2>&1; rc_bm2=$?
check "--mod resolves campaign id and rejects malformed =bad (exit 2)" \
  '[ "$rc_cm" = 0 ] && [ -f "$t/pcampm/game/Data-AR/x.txt" ] && [ "$rc_bm2" = 2 ]'

run_c_inst --manifests "$t/manifests_shared" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pshared" --mod tc-thin \
  --offline --no-launcher --yes >"$t/l-shared" 2>&1; rc_shared=$?
check "fresh --mod installs the required 1.13 layer without installing AR" \
  '[ "$rc_shared" = 0 ] && [ -f "$t/pshared/game/Data-1.13/Scripts/Intro.lua" ] &&
   [ -f "$t/pshared/game/Data-Thin/story.txt" ] && [ ! -e "$t/pshared/game/Data-AR" ]'

printf '%s\n' '-- local intro' > "$t/pshared/game/Data-1.13/Scripts/Intro.lua"
run_c_inst --manifests "$t/manifests_shared" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --mods-dir "$t/mods_thin_only" --original "$t/orig" --prefix "$t/pshared" --mod mod-thin \
  --update --offline --no-launcher --yes >"$t/l-shared-update" 2>&1; rc_shared_update=$?
check "individual campaign update keeps an existing 1.13 foundation without another archive" \
  '[ "$rc_shared_update" = 0 ] && grep -q "local intro" "$t/pshared/game/Data-1.13/Scripts/Intro.lua" &&
   ! grep -q "Installing shared JA2 v1.13 data" "$t/l-shared-update"'

mkdir -p "$t/pshared-partial/game/Data-1.13/TableData/Items"
printf '%s\n' '<CUSTOMITEMS/>' > "$t/pshared-partial/game/Data-1.13/TableData/Items/Items.xml"
run_c_inst --manifests "$t/manifests_shared" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pshared-partial" --mod mod-thin \
  --offline --no-launcher --yes >"$t/l-shared-partial" 2>&1; rc_shared_partial=$?
check "individual campaign install fills a missing foundation script while keeping existing data" \
  '[ "$rc_shared_partial" = 0 ] && [ -f "$t/pshared-partial/game/Data-1.13/Scripts/Intro.lua" ] &&
   grep -q CUSTOMITEMS "$t/pshared-partial/game/Data-1.13/TableData/Items/Items.xml"'

run_c_inst --manifests "$t/manifests_shared" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pshared-explicit" --mod sci-7609-ar --mod mod-thin \
  --offline --no-launcher --yes >"$t/l-shared-explicit" 2>&1; rc_shared_explicit=$?
check "explicit SCI plus individual campaign installs both without extracting the SCI a second time" \
  '[ "$rc_shared_explicit" = 0 ] && [ -f "$t/pshared-explicit/game/Data-AR/x.txt" ] &&
   [ -f "$t/pshared-explicit/game/Data-Thin/story.txt" ] &&
   ! grep -q "Installing shared JA2 v1.13 data" "$t/l-shared-explicit"'

run_c_inst --manifests "$t/manifests_shared" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --mods-dir "$t/mods_thin_only" --original "$t/orig" --prefix "$t/pshared-missing" --mod mod-thin \
  --offline --no-launcher --yes >"$t/l-shared-missing" 2>&1; rc_shared_missing=$?
check "offline individual campaign install fails before copying campaign data without the required SCI" \
  '[ "$rc_shared_missing" != 0 ] && [ ! -e "$t/pshared-missing/game/Data-Thin" ] &&
   grep -qi "SCI-TEST.zip" "$t/l-shared-missing"'

run_c_inst --manifests "$t/manifests_shared" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pshared-ub" --mod ub-thin \
  --offline --no-launcher --yes >"$t/l-shared-ub" 2>&1; rc_shared_ub=$?
cp "$t/fakebin" "$t/pkg/bin/ja2-ub-en"
ub_test_game="$t/pshared-ub/game"
"$t/cbin/ja2n-campaign" --game-dir "$ub_test_game" --bin-dir "$t/pkg/bin" \
  --manifests "$t/manifests_shared" --lang en --status > "$t/l-shared-ub-missing"
mkdir -p "$ub_test_game/Data-UB-GOG/Campaigns/Unfinished Business"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/MAPS.SLF" "$ub_test_game/Data-UB-GOG/Campaigns/Unfinished Business/"
"$t/cbin/ja2n-campaign" --game-dir "$ub_test_game" --bin-dir "$t/pkg/bin" \
  --manifests "$t/manifests_shared" --lang en --status > "$t/l-shared-ub-present"
check "individual UB campaign receives shared 1.13 and still needs the UB base archives" \
  '[ "$rc_shared_ub" = 0 ] && [ -f "$ub_test_game/Data-1.13/Scripts/Intro.lua" ] &&
   [ -f "$ub_test_game/Data-Thin/story.txt" ] &&
   awk -F "\t" '\''$1 == "ub-thin" && $4 == 0 { missing = 1 } END { exit !missing }'\'' "$t/l-shared-ub-missing" &&
   awk -F "\t" '\''$1 == "ub-thin" && $4 == 1 { present = 1 } END { exit !present }'\'' "$t/l-shared-ub-present"'

# Auto-detect skips installed port dirs
mkdir -p "$t/det_home/Games/port_inst/game/Data"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/"*.SLF "$t/det_home/Games/port_inst/game/Data/"
printf '{"version":"1.5.2"}\n' > "$t/det_home/Games/port_inst/.ja2n-install.json"
DET_SKIP=$(HOME="$t/det_home" "$t/cbin/ja2n-install" --detect 2>&1)
check "--detect skips installed JA2 Native Port directory" \
  '! echo "$DET_SKIP" | grep -q "port_inst"'

# --base-only auto-launch picks installed ja2-classic & launcher reloads prefs after Shift+F11 exit
mkdir -p "$t/base113-manifests"
cp "$t/manifests/"*.json "$t/base113-manifests/"
cp "$repo/installer/manifests/campaigns.json" "$t/base113-manifests/"
run_c_inst --manifests "$t/base113-manifests" --lang-manifests "$t/lang" \
  --mods-dir "$t/mods_local" --bin-dir "$t/pf2/bin" --original "$t/orig" \
  --prefix "$t/base113" --base-only --offline --yes --no-shortcuts >"$t/l-base113" 2>&1
rc_base113=$?
BASE113=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --game-dir "$t/base113/game" \
  --bin-dir "$t/base113/bin" --manifests "$t/base113-manifests" --script 'dump;quit' 2>&1)
check "published campaign catalog starts a base-only install on JA2 v1.13 Vanilla" \
  '[ "$rc_base113" = 0 ] && [ -f "$t/base113/game/Data-1.13/TableData/Items/Items.xml" ] &&
   [ ! -e "$t/base113/game/Data-AR" ] && echo "$BASE113" | grep -q "id=ja2-113 startup=ja2-113 .*ready=1"'

printf '[Launcher]\nfirst_run_done = 1\n' > "$t/plink/game/.ja2n-launcher.ini"
DRY_BASE=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --dry-run --game-dir "$t/plink/game" --bin-dir "$t/plink/bin" --manifests "$t/manifests2" 2>&1)
cat > "$t/pf_grunty/bin/ja2-ai" <<'SH'
#!/bin/sh
printf '[Ja2 Settings]\nSCREEN_RESOLUTION = 0\n\n[Native]\ncrt = 0\nfilter = linear\ninteger_scale = 0\n' > "$(pwd)/Ja2.ini"
exit 0
SH
chmod 0755 "$t/pf_grunty/bin/ja2-ai"
cat > "$t/pf_grunty/game/.ja2n-launcher.ini" <<EOF
[Launcher]
first_run_done = 1
last_campaign = arulco-revisited
last_engine = plus-ai
display_mode = crt
EOF
RELOAD_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf_grunty/game" --bin-dir "$t/pf_grunty/bin" --manifests "$t/manifests2" \
  --exit-after-ms 4000 --script "click:566,584;dump;click:826,584" 2>&1)
check "--base-only auto-launch finds ja2-classic and Shift+F11 Ja2.ini edit reloads in launcher" \
  'echo "$DRY_BASE" | grep -q -- "--campaign-id ja2-classic" && echo "$RELOAD_OUT" | grep -q "display=linear"'

# Round 2 regressions: --name validation, --mod CWD/dir/--without, --mods-dir append, lowercase ja2.ini --update, .ja2n-launch-lang, relative paths, tracona-expanded handoff, .7z archive_subpath
run_c_inst --original "$t/orig" --name "" --no-mods --no-launcher --yes >"$t/l-badn1" 2>&1; rc_bn1=$?
run_c_inst --original "$t/orig" --name "../escape" --no-mods --no-launcher --yes >"$t/l-badn2" 2>&1; rc_bn2=$?
touch "$t/plain_mod.zip"
(cd "$t" && mkdir -p arulco-revisited && run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pmod_cwd" --mod arulco-revisited --no-launcher --yes >"$t/l-mcwd" 2>&1); rc_mcwd=$?
run_c_inst --original "$t/orig" --prefix "$t/pmod_rawf" --mod "$t/plain_mod.zip" --no-launcher --yes >"$t/l-mrawf" 2>&1; rc_mrawf=$?
mkdir -p "$t/empty_mods2"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --original "$t/orig" --prefix "$t/pwo" --mod ub-b2b --all-mods --without ub-b2b --without arulco-revisited --mods-dir "$t/empty_mods2" --offline --no-launcher --yes >"$t/l-pwo" 2>&1; rc_pwo=$?
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --original "$t/orig" --prefix "$t/pmdapp" --mod sci-7609-ar="$t/mods_local/SCI-TEST.zip" --mods-dir "$t/empty_mods2" --offline --no-launcher --yes >"$t/l-mdapp" 2>&1; rc_mdapp=$?
check "Round 2 CLI guards: invalid --name rejected, --mod CWD dir collision resolved, bare path rejected, --all-mods resets --mod, --mods-dir appends" \
  '[ "$rc_bn1" = 2 ] && [ "$rc_bn2" = 2 ] && [ "$rc_mcwd" = 0 ] && [ -f "$t/pmod_cwd/game/Data-AR/x.txt" ] && [ "$rc_mrawf" = 2 ] && [ "$rc_pwo" = 0 ] && [ ! -e "$t/pwo/game/Data-AR/x.txt" ] && [ "$rc_mdapp" = 0 ] && [ -f "$t/pmdapp/game/Data-AR/x.txt" ]'

run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pupd_lc" --ar --no-launcher --yes >"$t/l-ulc0" 2>&1
mv "$t/pupd_lc/game/Ja2.ini" "$t/pupd_lc/game/ja2.ini"
printf '\n[CustomUser]\nkeep_lc = 99\n' >> "$t/pupd_lc/game/ja2.ini"
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pupd_lc" --ar --update --no-launcher --yes >"$t/l-ulc1" 2>&1; rc_ulc=$?
check "Round 2 --update lowercase ja2.ini restored without leaving duplicate Ja2.ini" \
  '[ "$rc_ulc" = 0 ] && grep -q "keep_lc = 99" "$t/pupd_lc/game/ja2.ini" && [ ! -e "$t/pupd_lc/game/Ja2.ini" ]'

mkdir -p "$t/de_auto/game/Data" "$t/de_auto/game/Profiles/UserProfile_JA2AR/SavedGames-de" "$t/de_auto/game/Data-AR" "$t/de_auto/bin"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/"*.SLF "$t/de_auto/game/Data/"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/DATA.SLF" "$t/de_auto/game/Data/GERMAN.SLF"
printf 'de\n' > "$t/de_auto/game/.ja2n-launch-lang"
printf '[Ja2 Settings]\n' > "$t/de_auto/game/Ja2.ini"
printf 'ar' > "$t/de_auto/game/Data-AR/x.txt"
printf '#!/bin/sh\nexit 0\n' > "$t/de_auto/bin/ja2-de" && chmod 0755 "$t/de_auto/bin/ja2-de"
printf 'SAVDE' > "$t/de_auto/game/Profiles/UserProfile_JA2AR/SavedGames-de/S1.sav"
DE_AUTO_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/de_auto/game" --bin-dir "$t/de_auto/bin" --manifests "$t/manifests2" --exit-after-ms 3000 --script "dump;click:826,584" 2>&1)
printf '[Launcher]\nfirst_run_done = 1\nlast_campaign = arulco-revisited\n' > "$t/de_auto/game/.ja2n-launcher.ini"
DE_DRY=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --dry-run --game-dir "$t/de_auto/game" --bin-dir "$t/de_auto/bin" --manifests "$t/manifests2" 2>&1)
printf 'NGP' > "$t/pf2/carry.ngp"
REL_CLI_OUT=$(cd "$t" && ./cbin/ja2n-campaign --game-dir ./pf2/game --bin-dir ./pf2/bin --manifests ./manifests2 --engine plus-ai --ngplus ./pf2/carry.ngp --play arulco-revisited --dry-run 2>&1)
rm -rf "$t/tr_test" && cp -a "$t/pf2" "$t/tr_test"
rm -f "$t/tr_test/game/Profiles/Shared/campaign_handoff.ini"
printf '[Launcher]\nfirst_run_done = 1\nlast_campaign = arulco-revisited\nlast_engine = plus-ai\n' > "$t/tr_test/game/.ja2n-launcher.ini"
mkdir -p "$t/tr_test/game/Data-Tracona-Expanded" "$t/tr_test/manifests"
printf 'te' > "$t/tr_test/game/Data-Tracona-Expanded/x.txt"
python3 - "$t/manifests2/campaigns.json" "$t/tr_test/manifests/campaigns.json" "$t/manifests/components.json" "$t/tr_test/manifests/components.json" <<'PY'
import json, shutil, sys
c = json.load(open(sys.argv[1]))
c['campaigns'].append({'id':'tracona-expanded','name':'Tracona Expanded','engine':'ja2-ub','requires_base':['ja2-ub'],'mod_layers':['Data-Tracona-Expanded'],'profile_dir':'Profiles/UserProfile_TraconaExp','vfs_config':'vfs_config.TE.ini','ngplus_compatible':True})
json.dump(c, open(sys.argv[2], 'w'))
shutil.copyfile(sys.argv[3], sys.argv[4])
PY
cat > "$t/tr_test/bin/ja2-ai" <<'SH'
#!/bin/sh
mkdir -p "$(pwd)/Profiles/Shared"
printf '[Handoff]\nfrom=arulco-revisited\nrecommended_next=tracona\nsquad_count=2\n' > "$(pwd)/Profiles/Shared/campaign_handoff.ini"
exit 0
SH
chmod 0755 "$t/tr_test/bin/ja2-ai"
TR_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/tr_test/game" --bin-dir "$t/tr_test/bin" --manifests "$t/tr_test/manifests" --exit-after-ms 4000 --script "click:566,584;dump;click:826,584" 2>&1)
check "Round 2 Scope C: .ja2n-launch-lang auto-read, relative --bin-dir/--ngplus canonicalized, tracona->tracona-expanded" \
  'echo "$DE_AUTO_OUT" | grep -q "ready=2" && echo "$DE_DRY" | grep -q "^JA2N_NGPLUS_DISABLE=1 $t/de_auto/bin/ja2-de --campaign-id arulco-revisited" && echo "$REL_CLI_OUT" | grep -q -- "--ngplus-import $t/pf2/carry.ngp" && echo "$REL_CLI_OUT" | grep -q "^$t/pf2/bin/ja2-ai " && echo "$TR_OUT" | grep -q "id=tracona-expanded"'

seven_zip=
for tool in 7zz 7z 7za; do
  if command -v "$tool" >/dev/null 2>&1; then
    seven_zip=$tool
    break
  fi
done
if [ -n "$seven_zip" ]; then
  mkdir -p "$t/s7z/JA2 Test7z/Data/Maps" "$t/s7z/JA2 Test7z/Data-Gfx" "$t/mods_7z" "$t/man7z"
  cp "$t/manifests"/base-*.json "$t/man7z/"
  printf 'mapdata' > "$t/s7z/JA2 Test7z/Data/Maps/s1.dat"
  printf 'gfx' > "$t/s7z/JA2 Test7z/Data-Gfx/icon.sti"
  printf '[Campaign]\nName = Test7z\n' > "$t/s7z/JA2 Test7z/Campaign.ini"
  (cd "$t/s7z" && "$seven_zip" a -t7z "$t/mods_7z/mod7z.7z" . >/dev/null)
  python3 - "$t/mods_7z/mod7z.7z" "$t/man7z" <<'PY'
import hashlib, json, os, sys
p = sys.argv[1]; man = sys.argv[2]; b = open(p,'rb').read()
json.dump({'components':[{'id':'mod-test7z','name':'Test 7z','campaign_id':'tc-test7z','archive':'mod7z.7z','size':len(b),'sha256':hashlib.sha256(b).hexdigest(),'default':False,'archive_subpath':'JA2 Test7z/Data','extra_subpaths':[{'src':'JA2 Test7z/Data-Gfx','dst':'Data-Graphics-T7Z'}],'extra_files':['JA2 Test7z/Campaign.ini']}]}, open(os.path.join(man,'components.json'),'w'))
json.dump({'campaigns':[{'id':'tc-test7z','name':'Test 7z','component_id':'mod-test7z','engine':'ja2','requires_base':['ja2-classic'],'mod_layers':['Data-1.13','Data-T7Z'],'profile_dir':'Profiles/UserProfile_T7Z','vfs_config':'vfs_config.T7Z.ini'}]}, open(os.path.join(man,'campaigns.json'),'w'))
PY
  "$t/cbin/ja2n-install" --manifests "$t/man7z" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z" --mod mod-test7z --no-launcher --yes >"$t/l-7z" 2>&1; rc_7z=$?
  check "Round 2 .7z archive_subpath, extra_subpaths, and extra_files extract into layer dirs" \
    '[ "$rc_7z" = 0 ] && [ -f "$t/p7z/game/Data-T7Z/Maps/s1.dat" ] && [ -f "$t/p7z/game/Data-T7Z/Campaign.ini" ] && [ -f "$t/p7z/game/Data-Graphics-T7Z/icon.sti" ] && [ ! -e "$t/p7z/game/Maps/s1.dat" ] && [ ! -e "$t/p7z/game/Campaign.ini" ]'

  mkdir -p "$t/outside_7z" "$t/p7z_dstsym/game"
  ln -s "$t/outside_7z" "$t/p7z_dstsym/game/Data-T7Z"
  "$t/cbin/ja2n-install" --manifests "$t/man7z" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_dstsym" --mod mod-test7z --no-launcher --yes >"$t/l-7zdstsym" 2>&1; rc_7zdstsym=$?
  check ".7z destination symlink fails without writing outside game directory" \
    '[ "$rc_7zdstsym" != 0 ] && [ -L "$t/p7z_dstsym/game/Data-T7Z" ] && [ ! -e "$t/outside_7z/Campaign.ini" ] && [ ! -e "$t/outside_7z/Maps/s1.dat" ]'

  cp -a "$t/p7z" "$t/p7z_merge"
  printf 'keep' > "$t/p7z_merge/game/Data-T7Z/Maps/keep.dat"
  printf 'oldmap' > "$t/p7z_merge/game/Data-T7Z/Maps/s1.dat"
  "$t/cbin/ja2n-install" --manifests "$t/man7z" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_merge" --mod mod-test7z --update --no-launcher --yes >"$t/l-7zmerge" 2>&1; rc_7zmerge=$?
  check ".7z update merges into non-empty layer without clobbering existing files" \
    '[ "$rc_7zmerge" = 0 ] && [ "$(cat "$t/p7z_merge/game/Data-T7Z/Maps/s1.dat")" = "mapdata" ] && [ "$(cat "$t/p7z_merge/game/Data-T7Z/Maps/keep.dat")" = "keep" ] && [ "$(cat "$t/p7z_merge/game/Data-Graphics-T7Z/icon.sti")" = "gfx" ]'

  mkdir -p "$t/s7z_root/Data" "$t/s7z_root/Data-RootMod" "$t/man7z_root"
  printf 'patch' > "$t/s7z_root/Data/mod_patch.txt"
  printf 'rootmod' > "$t/s7z_root/Data-RootMod/info.txt"
  printf 'new_ini' > "$t/s7z_root/Ja2.ini"
  (cd "$t/s7z_root" && "$seven_zip" a -t7z "$t/mods_7z/mod7z_root.7z" . >/dev/null)
  cp "$t/manifests"/base-*.json "$t/man7z_root/"
  python3 - "$t/mods_7z/mod7z_root.7z" "$t/man7z_root" <<'PY'
import hashlib, json, os, sys
p = sys.argv[1]; man = sys.argv[2]; b = open(p,'rb').read()
json.dump({'components':[{'id':'mod-root7z','name':'Root 7z','campaign_id':'tc-root7z','archive':'mod7z_root.7z','size':len(b),'sha256':hashlib.sha256(b).hexdigest(),'default':False,'archive_subpath':''}]}, open(os.path.join(man,'components.json'),'w'))
json.dump({'campaigns':[{'id':'tc-root7z','name':'Root 7z','component_id':'mod-root7z','engine':'ja2','requires_base':['ja2-classic'],'mod_layers':['Data-RootMod'],'profile_dir':'Profiles/UserProfile_Root7Z','vfs_config':'vfs_config.Root7Z.ini'}]}, open(os.path.join(man,'campaigns.json'),'w'))
PY
  cp -a "$t/p7z" "$t/p7z_root"
  printf 'old_ini' > "$t/p7z_root/game/Ja2.ini"
  "$t/cbin/ja2n-campaign" --install-mod mod-root7z "$t/mods_7z" --offline --manifests "$t/man7z_root" \
    --game-dir "$t/p7z_root/game" --bin-dir "$t/p7z_root/bin" >"$t/l-7zroot" 2>&1; rc_7zroot=$?
  check "rootless .7z merges into Data and replaces existing root Ja2.ini without clobbering Data/*.slf" \
    '[ "$rc_7zroot" = 0 ] && [ -f "$t/p7z_root/game/Data/DATA.SLF" ] && [ "$(cat "$t/p7z_root/game/Data/mod_patch.txt")" = "patch" ] && [ "$(cat "$t/p7z_root/game/Data-RootMod/info.txt")" = "rootmod" ] && [ "$(cat "$t/p7z_root/game/Ja2.ini")" = "new_ini" ]'

  cp -a "$t/p7z" "$t/p7z_nestrb"
  rm -rf "$t/p7z_nestrb/game/Data-T7Z/Maps"
  printf 'orig_camp' > "$t/p7z_nestrb/game/Data-T7Z/Campaign.ini"
  ln -s "$t/outside_7z" "$t/p7z_nestrb/game/Data-T7Z/Maps"
  "$t/cbin/ja2n-install" --manifests "$t/man7z" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_nestrb" --mod mod-test7z --update --no-launcher --yes >"$t/l-7znestrb" 2>&1; rc_7znestrb=$?
  check ".7z nested destination symlink fails and rolls back cleanly" \
    '[ "$rc_7znestrb" != 0 ] && [ ! -e "$t/outside_7z/s1.dat" ] && [ "$(cat "$t/p7z_nestrb/game/Data-T7Z/Campaign.ini")" = "orig_camp" ]'

  cp -a "$t/p7z" "$t/p7z_layerrb"
  printf 'orig_camp' > "$t/p7z_layerrb/game/Data-T7Z/Campaign.ini"
  printf 'keep' > "$t/p7z_layerrb/game/Data-T7Z/Maps/keep.dat"
  rm -f "$t/p7z_layerrb/game/Data-T7Z/Maps/s1.dat"
  rm -rf "$t/p7z_layerrb/game/Data-Graphics-T7Z"
  ln -s "$t/outside_7z" "$t/p7z_layerrb/game/Data-Graphics-T7Z"
  "$t/cbin/ja2n-install" --manifests "$t/man7z" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_layerrb" --mod mod-test7z --update --no-launcher --yes >"$t/l-7zlayerrb" 2>&1; rc_7zlayerrb=$?
  check ".7z multi-layer extraction failure rolls back previous layer changes" \
    '[ "$rc_7zlayerrb" != 0 ] && [ "$(cat "$t/p7z_layerrb/game/Data-T7Z/Campaign.ini")" = "orig_camp" ] && [ "$(cat "$t/p7z_layerrb/game/Data-T7Z/Maps/keep.dat")" = "keep" ] && [ ! -e "$t/p7z_layerrb/game/Data-T7Z/Maps/s1.dat" ] && [ ! -e "$t/outside_7z/icon.sti" ]'

  cp -a "$t/p7z" "$t/p7z_typemismatch"
  rm -rf "$t/p7z_typemismatch/game/Data-T7Z"
  printf 'regular_file' > "$t/p7z_typemismatch/game/Data-T7Z"
  "$t/cbin/ja2n-install" --manifests "$t/man7z" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_typemismatch" --mod mod-test7z --update --no-launcher --yes >"$t/l-7ztypemismatch" 2>&1; rc_7ztypemismatch=$?
  check ".7z extraction fails when destination layer path is a regular file" \
    '[ "$rc_7ztypemismatch" != 0 ] && [ -f "$t/p7z_typemismatch/game/Data-T7Z" ] && [ ! -d "$t/p7z_typemismatch/game/Data-T7Z" ] && [ ! -L "$t/p7z_typemismatch/game/Data-T7Z" ] && [ "$(cat "$t/p7z_typemismatch/game/Data-T7Z")" = "regular_file" ]'

  # Round 3 B1+B3: .7z symlink trap fails closed, and local .7z matched_sha is NOT overwritten by download_sha256
  mkdir -p "$t/s7z_sym/JA2 Test7z/Data/Maps" "$t/man7z_sha"
  printf 'mapdata' > "$t/s7z_sym/JA2 Test7z/Data/Maps/s1.dat"
  ln -s /etc/hosts "$t/s7z_sym/JA2 Test7z/Campaign.ini"
  (cd "$t/s7z_sym" && "$seven_zip" a -t7z -snl "$t/mods_7z/mod7z_sym.7z" . >/dev/null)
  cp "$t/manifests"/base-*.json "$t/man7z_sha/"
  python3 - "$t/mods_7z/mod7z.7z" "$t/mods_7z/mod7z_sym.7z" "$t/man7z_sha" <<'PY'
import hashlib, json, os, sys
b_ok = open(sys.argv[1],'rb').read()
b_sym = open(sys.argv[2],'rb').read()
man = sys.argv[3]
sha_ok = hashlib.sha256(b_ok).hexdigest()
json.dump({'components':[
  {'id':'mod-test7z','name':'Test 7z','campaign_id':'tc-test7z','archive':'mod7z.7z','size':len(b_ok),'sha256':sha_ok,'download_archive':'alt_missing.zip','download_size':999,'download_sha256':'1'*64,'default':False,'archive_subpath':'JA2 Test7z/Data','extra_files':['JA2 Test7z/Campaign.ini']},
  {'id':'mod-test7z-sym','name':'Test 7z Sym','campaign_id':'tc-test7z-sym','archive':'mod7z_sym.7z','size':len(b_sym),'sha256':hashlib.sha256(b_sym).hexdigest(),'default':False,'archive_subpath':'JA2 Test7z/Data','extra_files':['JA2 Test7z/Campaign.ini']}
]}, open(os.path.join(man,'components.json'),'w'))
json.dump({'campaigns':[
  {'id':'tc-test7z','name':'Test 7z','component_id':'mod-test7z','engine':'ja2','requires_base':['ja2-classic'],'mod_layers':['Data-1.13','Data-T7Z'],'profile_dir':'Profiles/UserProfile_T7Z','vfs_config':'vfs_config.T7Z.ini'},
  {'id':'tc-test7z-sym','name':'Test 7z Sym','component_id':'mod-test7z-sym','engine':'ja2','requires_base':['ja2-classic'],'mod_layers':['Data-1.13','Data-T7Z'],'profile_dir':'Profiles/UserProfile_T7Z','vfs_config':'vfs_config.T7Z.ini'}
]}, open(os.path.join(man,'campaigns.json'),'w'))
open(os.path.join(man, 'expected_sha.txt'), 'w').write(sha_ok)
PY
  "$t/cbin/ja2n-install" --manifests "$t/man7z_sha" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_sha" --mod mod-test7z --no-launcher --yes >"$t/l-7zsha" 2>&1; rc_7zsha=$?
  "$t/cbin/ja2n-install" --manifests "$t/man7z_sha" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --mods-dir "$t/mods_7z" --offline --original "$t/orig" --prefix "$t/p7z_sym" --mod mod-test7z-sym --no-launcher --yes >"$t/l-7zsym" 2>&1; rc_7zsym=$?
  cp -a "$t/pwo" "$t/p7z_camp"
  "$t/cbin/ja2n-campaign" --install-mod tc-test7z "$t/mods_7z" --offline --manifests "$t/man7z_sha" --game-dir "$t/p7z_camp/game" --bin-dir "$t/p7z_camp/bin" >"$t/l-7zcamp" 2>&1; rc_7zcamp=$?
  EXP_SHA=$(cat "$t/man7z_sha/expected_sha.txt")
  check "Round 3 B1+B3: .7z symlink in extra_files fails closed and local .7z keeps archive sha256 over download_sha256" \
    '[ "$rc_7zsha" = 0 ] && grep -q "$EXP_SHA" "$t/p7z_sha/game/.ja2n-installed-mods.json" && [ "$rc_7zcamp" = 0 ] && grep -q "$EXP_SHA" "$t/p7z_camp/game/.ja2n-installed-mods.json" && [ "$rc_7zsym" != 0 ] && grep -qi "symlink" "$t/l-7zsym" && [ ! -e "$t/p7z_sym/game/Data-T7Z" ]'
fi

# Round 3 B2+C2: .zip partial failure rolls back target_dir even with empty layers[], and NO ENGINE row badge refuses mod install
mkdir -p "$t/mods_zfail" "$t/man_zf"
cp "$t/manifests"/base-*.json "$t/man_zf/"
python3 - "$t/mods_zfail/bad_b2b.zip" "$t/man_zf" <<'PY'
import hashlib, json, os, sys, zipfile
zpath, man = sys.argv[1], sys.argv[2]
with zipfile.ZipFile(zpath, 'w') as z:
    z.writestr('Data-B2B/ok.txt', b'partial')
    z.writestr('Data-B2B/bad.exe', b'MZ')
b = open(zpath, 'rb').read()
json.dump({'components':[{'id':'mod-b2b-t','name':'B2B Test','campaign_id':'ub-b2b-t','archive':'bad_b2b.zip','size':len(b),'sha256':hashlib.sha256(b).hexdigest(),'default':False,'archive_subpath':'Bad/Data','target_dir':'Data-B2B'}]}, open(os.path.join(man,'components.json'),'w'))
json.dump({'campaigns':[{'id':'ub-b2b-t','name':'B2B Test','component_id':'mod-b2b-t','engine':'ja2','requires_base':['ja2-classic'],'mod_layers':['Data-1.13','Data-B2B'],'profile_dir':'Profiles/UP_B2B','vfs_config':'vfs_config.B2B.ini'}]}, open(os.path.join(man,'campaigns.json'),'w'))
PY
run_c_inst --manifests "$t/man_zf" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_zfail" --offline --original "$t/orig" --prefix "$t/pzf" --mod mod-b2b-t --no-launcher --yes >"$t/l-zf" 2>&1; rc_zf=$?
rm -rf "$t/noeng_t" && cp -a "$t/pf2" "$t/noeng_t"
rm -rf "$t/noeng_t/game/Data-B2B" "$t/noeng_t/bin/ja2-ub" "$t/noeng_t/bin/ja2-ub-ai"
mkdir -p "$t/noeng_mods"
python3 - "$t/noeng_mods/ub-b2b.zip" "$t/manifests2" "$t/noeng_man" <<'PY'
import hashlib, json, os, shutil, sys, zipfile
zp, msrc, mdst = sys.argv[1], sys.argv[2], sys.argv[3]
shutil.copytree(msrc, mdst, dirs_exist_ok=True)
with zipfile.ZipFile(zp, 'w') as z:
    z.writestr('Data-B2B/x.txt', b'b2b')
b = open(zp, 'rb').read()
json.dump({'components':[{'id':'mod-b2b','name':'B2B','campaign_id':'ub-b2b','archive':'ub-b2b.zip','size':len(b),'sha256':hashlib.sha256(b).hexdigest(),'default':False,'target_dir':'Data-B2B'}]}, open(os.path.join(mdst,'components.json'),'w'))
PY
NOENG_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/noeng_t/game" --bin-dir "$t/noeng_t/bin" --manifests "$t/noeng_man" --mods-dir "$t/noeng_mods" \
  --exit-after-ms 3000 --script "click:840,172;wait:150;dump;click:826,584" 2>&1)
check "Round 3 B2+C2: .zip partial failure rolls back target_dir and NO ENGINE badge does not install mod" \
  '[ "$rc_zf" != 0 ] && [ ! -e "$t/pzf/game/Data-B2B" ] && [ ! -e "$t/noeng_t/game/Data-B2B/x.txt" ] && echo "$NOENG_OUT" | grep -q "ready=2 modal=0 busy=0"'

rm -rf "$t/ub_vfs_mod" && cp -a "$t/pf2" "$t/ub_vfs_mod"
python3 - "$t/ub_vfs_mod" "$t/pf2/game/Data/MAPS.SLF" <<'PY'
import json, os, shutil, sys, zipfile
root, maps_slf = sys.argv[1], sys.argv[2]
game = os.path.join(root, 'game')
man = os.path.join(root, 'man')
os.makedirs(man, exist_ok=True)
camps = [
    {'id': 'ub-rubicon', 'name': 'Rubicon', 'engine': 'ja2-ub', 'requires_base': ['ja2-ub'], 'mod_layers': ['Data-Rubicon'], 'profile_dir': 'Profiles/UP_RUB'},
    {'id': 'ub-shady-job', 'name': 'Shady Job', 'engine': 'ja2-ub', 'requires_base': ['ja2-ub'], 'mod_layers': ['Data-ShadyJob'], 'profile_dir': 'Profiles/UP_SJ'},
    {'id': 'ub-b2b', 'name': 'Back to Business', 'engine': 'ja2-ub', 'requires_base': ['ja2-ub'], 'mod_layers': ['Data-B2B'], 'profile_dir': 'Profiles/UP_B2B'},
    {'id': 'ub-sog69', 'name': 'SOG69', 'engine': 'ja2-ub', 'requires_base': ['ja2-ub'], 'mod_layers': ['Data-SOG69'], 'profile_dir': 'Profiles/UP_SOG'},
]
json.dump({'campaigns': camps, 'unified_gameplay_preset': {
    'Ja2_Options.INI': {'Tactical Suppression Fire Settings': {'SUPPRESSION_EFFECTIVENESS': 37}},
}}, open(os.path.join(man, 'campaigns.json'), 'w'))
json.dump({'components': []}, open(os.path.join(man, 'components.json'), 'w'))

os.makedirs(os.path.join(game, 'Data-UB', 'Campaigns', 'Unfinished Business'), exist_ok=True)
shutil.copyfile(maps_slf, os.path.join(game, 'Data-UB', 'Campaigns', 'Unfinished Business', 'MAPS.SLF'))

# ub-rubicon: MAPS.SLF inside Campaigns/Unfinished Business/
os.makedirs(os.path.join(game, 'Data-Rubicon', 'Campaigns', 'Rubicon'), exist_ok=True)
os.makedirs(os.path.join(game, 'Data-Rubicon', 'Campaigns', 'Unfinished Business'), exist_ok=True)
open(os.path.join(game, 'Data-Rubicon', 'Campaign.ini'), 'w').write('[Campaigns]\nCurrent Campaign=Rubicon\n')
shutil.copyfile(maps_slf, os.path.join(game, 'Data-Rubicon', 'Campaigns', 'Unfinished Business', 'MAPS.SLF'))

# ub-shady-job: loose maps inside Campaigns/Unfinished Business/ and Current Campaign=SJ
os.makedirs(os.path.join(game, 'Data-ShadyJob', 'Campaigns', 'SJ'), exist_ok=True)
os.makedirs(os.path.join(game, 'Data-ShadyJob', 'Campaigns', 'Unfinished Business'), exist_ok=True)
open(os.path.join(game, 'Data-ShadyJob', 'Campaign.ini'), 'w').write('[Campaigns]\nCurrent Campaign=SJ\n')
open(os.path.join(game, 'Data-ShadyJob', 'Campaigns', 'Unfinished Business', 'h7.dat'), 'wb').write(b'SJ_H7')

# ub-b2b: both Unfinished Business/ and Back to Business/ (Current Campaign must win)
os.makedirs(os.path.join(game, 'Data-B2B', 'Campaigns', 'Back to Business'), exist_ok=True)
os.makedirs(os.path.join(game, 'Data-B2B', 'Campaigns', 'Unfinished Business'), exist_ok=True)
open(os.path.join(game, 'Data-B2B', 'Campaign.ini'), 'w').write('[Campaigns]\nCurrent Campaign = Back to Business ; comment\n')

# ub-sog69: D9.zip unpack, existing G11.dat preserved, ../evil.dat in I3.zip rejected
sog_dir = os.path.join(game, 'Data-SOG69', 'Campaigns', "Vietnam SOG '69")
os.makedirs(sog_dir, exist_ok=True)
open(os.path.join(game, 'Data-SOG69', 'Campaign.ini'), 'w').write("[Campaigns]\nCurrent Campaign=Vietnam SOG '69\n")
with zipfile.ZipFile(os.path.join(sog_dir, 'D9.zip'), 'w') as z: z.writestr('D9.dat', b'NEW_D9')
open(os.path.join(sog_dir, 'G11.dat'), 'wb').write(b'KEEP_G11')
with zipfile.ZipFile(os.path.join(sog_dir, 'G11.zip'), 'w') as z: z.writestr('G11.dat', b'OVERWRITE_G11')
with zipfile.ZipFile(os.path.join(sog_dir, 'I3.zip'), 'w') as z: z.writestr('../evil.dat', b'BAD')
PY

for uc in ub-rubicon ub-shady-job ub-b2b ub-sog69; do
  "$t/cbin/ja2n-campaign" --prepare "$uc" --manifests "$t/ub_vfs_mod/man" --game-dir "$t/ub_vfs_mod/game" --bin-dir "$t/pf2/bin" >/dev/null
done
check "UB mod layer mounts MAPS.SLF and loose maps below Current Campaign with inline comments" \
  'awk "/PATH = Data-UB-GOG\/Campaigns\/Unfinished Business\/MAPS.SLF/{base=NR; if ((getline m)>0) { sub(/\r$/,\"\",m); base_mp=(m==\"MOUNT_POINT = Maps\") }} /PATH = Data-Rubicon\/Campaigns\/Unfinished Business\/MAPS.SLF/{mod=NR; if ((getline m)>0) { sub(/\r$/,\"\",m); mod_mp=(m==\"MOUNT_POINT = Maps\") }} END{exit !(base && mod > base && base_mp && mod_mp)}" "$t/ub_vfs_mod/game/vfs_config.ja2n-ub-rubicon.ini" &&
   awk "/PATH = Data-ShadyJob\/Campaigns\/Unfinished Business/{ub=NR} /PATH = Data-ShadyJob\/Campaigns\/SJ/{cur=NR} END{exit !(ub && cur > ub)}" "$t/ub_vfs_mod/game/vfs_config.ja2n-ub-shady-job.ini" &&
   awk "/PATH = Data-B2B\/Campaigns\/Unfinished Business/{ub=NR} /PATH = Data-B2B\/Campaigns\/Back to Business/{cur=NR} END{exit !(ub && cur > ub)}" "$t/ub_vfs_mod/game/vfs_config.ja2n-ub-b2b.ini"'
check "Unified gameplay preset writes numeric JSON values as decimal INI values" \
  'grep -Eq "^SUPPRESSION_EFFECTIVENESS[[:space:]]*=[[:space:]]*37[[:space:]]*$" "$t/ub_vfs_mod/game/Profiles/UP_B2B/Ja2_Options.INI"'
check "UB zipped sector maps unpack when missing, keep existing, and block zip traversal" \
  '[ "$(cat "$t/ub_vfs_mod/game/Data-SOG69/Campaigns/Vietnam SOG '\''69/D9.dat")" = "NEW_D9" ] &&
   [ "$(cat "$t/ub_vfs_mod/game/Data-SOG69/Campaigns/Vietnam SOG '\''69/G11.dat")" = "KEEP_G11" ] &&
   [ ! -e "$t/ub_vfs_mod/game/Data-SOG69/Campaigns/evil.dat" ]'

rm -rf "$t/aim_v2"
mkdir -p "$t/aim_v2/bin" "$t/aim_v2/game/Data" "$t/aim_v2/game/Data-AIM" "$t/aim_v2/game/Data-Bigmaps"
cp "$t/pf2/game/Data/MAPS.SLF" "$t/aim_v2/game/Data/MAPS.SLF"
MOCK_LOG="$t/aim_v2/mock_editor.log"
: > "$MOCK_LOG"
printf '#!/bin/sh\nexit 0\n' > "$t/aim_v2/bin/ja2"
chmod 0755 "$t/aim_v2/bin/ja2"
cat > "$t/aim_v2/bin/ja2-aimnas-editor" <<EOF
#!/bin/sh
set -eu
opt="\$1"
target="\$2"
case "\$opt" in
  --build-aimnas-batch)
    echo "batch" >> "$MOCK_LOG"
    mkdir -p "\$target/Maps" "\$target/TableData/Map"
    printf 'override\n' > "\$target/Mod_Settings.Override"
    printf '<SAM/>\n' > "\$target/TableData/Map/SamSites.xml"
    printf '<CREATURES/>\n' > "\$target/TableData/Map/CreaturePlacements.xml"
    for m in E13_b1_a.dat P3_m.dat G16.dat I16.dat M7.dat J14_b1.dat; do
      printf 'BATCH_%s\n' "\$m" > "\$target/Maps/\$m"
    done
    dd if=/dev/zero of="\$target/Maps/I14_b1.dat" bs=1000 count=610 status=none 2>/dev/null || python3 -c "open(r'\$target/Maps/I14_b1.dat','wb').write(b'\\0'*610000)"
    ;;
  --build-aimnas-h13|--build-aimnas-h14|--build-aimnas-h15|--build-aimnas-i14)
    echo "\$opt" >> "$MOCK_LOG"
    printf 'NEW_V2_%s' "\$opt" > "\$target"
    ;;
  *)
    exit 1
    ;;
esac
EOF
chmod 0755 "$t/aim_v2/bin/ja2-aimnas-editor"

"$t/cbin/ja2n-campaign" --launch tc-aimnas --manifests "$repo/installer/manifests" \
  --game-dir "$t/aim_v2/game" --bin-dir "$t/aim_v2/bin" --engine classic >/dev/null
aim_v2_calls_1=$(wc -l < "$MOCK_LOG" | tr -d ' ')
"$t/cbin/ja2n-campaign" --launch tc-aimnas --manifests "$repo/installer/manifests" \
  --game-dir "$t/aim_v2/game" --bin-dir "$t/aim_v2/bin" --engine classic >/dev/null
aim_v2_calls_2=$(wc -l < "$MOCK_LOG" | tr -d ' ')
aim_v2_layer="$t/aim_v2/game/Data-Bigmaps-Complete"
check "AIMNAS v2 fresh build generates all required outputs and is idempotent on relaunch" \
  '[ -f "$aim_v2_layer/.aimnas-complete-v2" ] &&
   [ "$(wc -c < "$aim_v2_layer/Maps/I14_b1.dat" | tr -d " ")" -gt 600000 ] &&
   [ -f "$aim_v2_layer/Maps/H13.dat" ] &&
   [ -f "$aim_v2_layer/Maps/H14.dat" ] &&
   [ -f "$aim_v2_layer/Maps/H15.dat" ] &&
   [ -f "$aim_v2_layer/Maps/I14.dat" ] &&
   [ -f "$aim_v2_layer/Maps/E13_b1_a.dat" ] &&
   [ -f "$aim_v2_layer/Maps/P3_m.dat" ] &&
   [ -f "$aim_v2_layer/Maps/G16.dat" ] &&
   [ -f "$aim_v2_layer/Maps/I16.dat" ] &&
   [ -f "$aim_v2_layer/Maps/M7.dat" ] &&
   [ -f "$aim_v2_layer/Maps/J14_b1.dat" ] &&
   [ -f "$aim_v2_layer/Mod_Settings.Override" ] &&
   [ -f "$aim_v2_layer/TableData/Map/SamSites.xml" ] &&
   [ -f "$aim_v2_layer/TableData/Map/CreaturePlacements.xml" ] &&
   [ "$aim_v2_calls_1" = "5" ] &&
   [ "$aim_v2_calls_2" = "$aim_v2_calls_1" ]'

mkdir -p "$t/aim_v2/upg/Data" "$t/aim_v2/upg/Data-AIM" "$t/aim_v2/upg/Data-Bigmaps" "$t/aim_v2/upg/Data-Bigmaps-Complete/Maps"
cp "$t/pf2/game/Data/MAPS.SLF" "$t/aim_v2/upg/Data/MAPS.SLF"
printf 'OLD_V1_I14' > "$t/aim_v2/upg/Data-Bigmaps-Complete/Maps/I14.dat"
dd if=/dev/zero of="$t/aim_v2/upg/Data-Bigmaps-Complete/Maps/I14_b1.dat" bs=1 count=100 status=none 2>/dev/null || python3 -c "open('$t/aim_v2/upg/Data-Bigmaps-Complete/Maps/I14_b1.dat','wb').write(b'\\0'*100)"
for m in H13.dat H14.dat H15.dat; do
  printf 'OLD_V1_%s' "$m" > "$t/aim_v2/upg/Data-Bigmaps-Complete/Maps/$m"
done
printf 'KEEP_CUSTOM_MAP' > "$t/aim_v2/upg/Data-Bigmaps-Complete/Maps/custom_user.dat"
printf 'KEEP_NOTE' > "$t/aim_v2/upg/Data-Bigmaps-Complete/custom_note.txt"
aim_upg_layer="$t/aim_v2/upg/Data-Bigmaps-Complete"
JA2N_TEST_FAIL_RENAME="$aim_upg_layer/.aimnas-complete-v2" \
  LD_PRELOAD="$rename_so${LD_PRELOAD:+:$LD_PRELOAD}" ASAN_OPTIONS="${ASAN_OPTIONS:+$ASAN_OPTIONS:}verify_asan_link_order=0" \
  "$t/cbin/ja2n-campaign" --launch tc-aimnas --manifests "$repo/installer/manifests" \
  --game-dir "$t/aim_v2/upg" --bin-dir "$t/aim_v2/bin" --engine classic >"$t/l-aim-rollback" 2>&1
rc_aim_rollback=$?
check "AIMNAS failed upgrade restores v1 files and removes added files and marker" \
  '[ "$rc_aim_rollback" != 0 ] &&
   [ "$(cat "$aim_upg_layer/Maps/I14.dat")" = "OLD_V1_I14" ] &&
   [ "$(wc -c < "$aim_upg_layer/Maps/I14_b1.dat" | tr -d " ")" = 100 ] &&
   [ "$(cat "$aim_upg_layer/Maps/H13.dat")" = "OLD_V1_H13.dat" ] &&
   [ "$(cat "$aim_upg_layer/Maps/H14.dat")" = "OLD_V1_H14.dat" ] &&
   [ "$(cat "$aim_upg_layer/Maps/H15.dat")" = "OLD_V1_H15.dat" ] &&
   [ ! -e "$aim_upg_layer/Maps/E13_b1_a.dat" ] &&
   [ ! -e "$aim_upg_layer/Mod_Settings.Override" ] &&
   [ ! -e "$aim_upg_layer/TableData/Map/SamSites.xml" ] &&
   [ ! -e "$aim_upg_layer/TableData/Map/CreaturePlacements.xml" ] &&
   [ ! -e "$aim_upg_layer/.aimnas-complete-v2" ] &&
   [ "$(cat "$aim_upg_layer/custom_note.txt")" = KEEP_NOTE ]'
"$t/cbin/ja2n-campaign" --launch tc-aimnas --manifests "$repo/installer/manifests" \
  --game-dir "$t/aim_v2/upg" --bin-dir "$t/aim_v2/bin" --engine classic >/dev/null
aim_upg_layer="$t/aim_v2/upg/Data-Bigmaps-Complete"
check "AIMNAS v1 to v2 upgrade replaces stale maps, adds ancillary files, and preserves custom user files" \
  '[ -f "$aim_upg_layer/.aimnas-complete-v2" ] &&
   grep -q "^NEW_V2_" "$aim_upg_layer/Maps/I14.dat" &&
   [ "$(wc -c < "$aim_upg_layer/Maps/I14_b1.dat" | tr -d " ")" -gt 600000 ] &&
   [ -f "$aim_upg_layer/Mod_Settings.Override" ] &&
   [ -f "$aim_upg_layer/TableData/Map/SamSites.xml" ] &&
   [ -f "$aim_upg_layer/TableData/Map/CreaturePlacements.xml" ] &&
   [ "$(cat "$aim_upg_layer/Maps/custom_user.dat")" = "KEEP_CUSTOM_MAP" ] &&
   [ "$(cat "$aim_upg_layer/custom_note.txt")" = "KEEP_NOTE" ]'

rm -f "$aim_upg_layer/.aimnas-complete-v2" "$aim_upg_layer/Mod_Settings.Override"
printf 'DO_NOT_TOUCH' > "$t/aim_v2/outside_sentinel.txt"
ln -s "$t/aim_v2/outside_sentinel.txt" "$aim_upg_layer/Mod_Settings.Override"
"$t/cbin/ja2n-campaign" --launch tc-aimnas --manifests "$repo/installer/manifests" \
  --game-dir "$t/aim_v2/upg" --bin-dir "$t/aim_v2/bin" --engine classic >/dev/null 2>&1
rc_aim_symlink=$?
check "AIMNAS v2 upgrade refuses symlinked targets without modifying outside sentinel file" \
  '[ "$rc_aim_symlink" != 0 ] && [ "$(cat "$t/aim_v2/outside_sentinel.txt")" = "DO_NOT_TOUCH" ] &&
   [ ! -e "$aim_upg_layer/.aimnas-complete-v2" ]'

# Leave both base sentinels present: the incomplete marker must force a retry.
base_recovery="$t/base-recovery"
mkdir -p "$base_recovery/game/Data-1.13/TableData/Items" "$base_recovery/game/Data-1.13/Scripts"
printf 'old items' > "$base_recovery/game/Data-1.13/TableData/Items/Items.xml"
printf 'old intro' > "$base_recovery/game/Data-1.13/Scripts/Intro.lua"
printf 'incomplete\n' > "$base_recovery/game/Data-1.13/.ja2n-base113-incomplete"
install_base_recovery() {
  run_c_inst --manifests "$t/base113-manifests" --lang-manifests "$t/lang" \
    --mods-dir "$t/mods_local" --binary "$t/fakebin" --original "$t/orig" \
    --prefix "$base_recovery" --base-only --offline --yes --no-shortcuts
}
JA2N_TEST_FAIL_RENAME="$base_recovery/game/Data-1.13/Ja2_Options.INI" \
  LD_PRELOAD="$rename_so${LD_PRELOAD:+:$LD_PRELOAD}" ASAN_OPTIONS="${ASAN_OPTIONS:+$ASAN_OPTIONS:}verify_asan_link_order=0" \
  install_base_recovery >"$t/l-base-recovery-fail" 2>&1
rc_base_recovery_fail=$?
check "failed shared base merge retains incomplete marker" \
  '[ "$rc_base_recovery_fail" != 0 ] &&
   [ -f "$base_recovery/game/Data-1.13/.ja2n-base113-incomplete" ] &&
   [ ! -e "$base_recovery/game/Data-1.13/Ja2_Options.INI" ]'
install_base_recovery >"$t/l-base-recovery" 2>&1
rc_base_recovery=$?
check "shared base retry repairs partial merge despite existing sentinels" \
  '[ "$rc_base_recovery" = 0 ] &&
   [ ! -e "$base_recovery/game/Data-1.13/.ja2n-base113-incomplete" ] &&
   grep -q "ALTERNATE_PROGRESS_CALCULATION" "$base_recovery/game/Data-1.13/Ja2_Options.INI" &&
   [ "$(cat "$base_recovery/game/Data-1.13/TableData/Items/Items.xml")" = "old items" ] &&
   [ "$(cat "$base_recovery/game/Data-1.13/Scripts/Intro.lua")" = "old intro" ]'

mkdir -p "$t/legion-repair/man" "$t/legion-repair/mods" "$t/legion-repair/game/Data-Legion2/scripts"
printf '%s\n' '-- fixture' > "$t/legion-repair/game/Data-Legion2/scripts/GameInit.lua"
legion_pin=$("$t/legion2_language_fixture" "$t/legion-repair/mods/languages.zip") || exit 1
set -- $legion_pin
cat > "$t/legion-repair/man/components.json" <<EOF
{"components":[{"id":"legion2-languages","name":"Dialogue fixture","archive":"languages.zip","size":$1,"sha256":"$2","root_marker":"Data-Legion2-Language","layers":["Data-Legion2-Language"]}]}
EOF
printf '{"campaigns":[]}\n' > "$t/legion-repair/man/campaigns.json"
repair_legion_languages() {
  "$t/cbin/ja2n-campaign" --install-mod legion2-languages "$t/legion-repair/mods" \
    --offline --manifests "$t/legion-repair/man" --game-dir "$t/legion-repair/game" --bin-dir "$t/pf2/bin"
}
legion_layer="$t/legion-repair/game/Data-Legion2-Language"
mkdir -p "$legion_layer"
JA2N_TEST_FAIL_RENAME="$legion_layer" \
  LD_PRELOAD="$rename_so${LD_PRELOAD:+:$LD_PRELOAD}" ASAN_OPTIONS="${ASAN_OPTIONS:+$ASAN_OPTIONS:}verify_asan_link_order=0" \
  repair_legion_languages >"$t/l-legion-repair-fail" 2>&1
rc_legion_repair_fail=$?
check "empty Legion language directory is populated and copy failure is reported" \
  '[ "$rc_legion_repair_fail" != 0 ] && [ ! -e "$legion_layer/German/NPCData/101.EDT" ]'
repair_legion_languages >"$t/l-legion-repair" 2>&1
rc_legion_repair=$?
check "incomplete Legion language directory is repaired on retry" '[ "$rc_legion_repair" = 0 ]'
for locale in English German Polish Russian; do
  for dialogue in 060 101; do
    check "Legion repair restores $locale $dialogue.EDT" \
      '[ "$(cat "$legion_layer/$locale/NPCData/$dialogue.EDT")" = "original dialogue" ]'
  done
done

# Round 2: exercise UB campaign maps in isolated mod layers.
ub_r2="$t/ub_vfs_r2"
mkdir -p "$ub_r2/man"
cat > "$ub_r2/man/campaigns.json" <<'EOF'
{"campaigns":[
  {"id":"ub-noini","name":"No INI","engine":"ja2-ub","requires_base":["ja2-ub"],"mod_layers":["Data-NoIni"],"profile_dir":"Profiles/UP_NoIni"},
  {"id":"ub-custom","name":"Custom Maps","engine":"ja2-ub","requires_base":["ja2-ub"],"mod_layers":["Data-CustomMaps"],"profile_dir":"Profiles/UP_Custom"},
  {"id":"ub-link","name":"Linked Maps","engine":"ja2-ub","requires_base":["ja2-ub"],"mod_layers":["Data-Link"],"profile_dir":"Profiles/UP_Link"}
]}
EOF
printf '{"components":[]}\n' > "$ub_r2/man/components.json"
for case_r2 in noini custom link; do
  mkdir -p "$ub_r2/$case_r2"
  cp -a "$t/pf2/game" "$ub_r2/$case_r2/game"
done
mkdir -p "$ub_r2/noini/game/Data-NoIni/Campaigns/Unfinished Business" \
  "$ub_r2/custom/game/Data-CustomMaps/Campaigns/CustomMaps" \
  "$ub_r2/link/game/Data-Link" "$ub_r2/outside_camp/Custom"
cp "$t/ub_vfs_mod/game/Data-SOG69/Campaigns/Vietnam SOG '69/D9.zip" \
  "$ub_r2/noini/game/Data-NoIni/Campaigns/Unfinished Business/D9.zip"
cp "$ub_r2/noini/game/Data-NoIni/Campaigns/Unfinished Business/D9.zip" "$ub_r2/outside_camp/Custom/D9.zip"
cp "$t/pf2/game/Data/MAPS.SLF" "$ub_r2/custom/game/Data-CustomMaps/Campaigns/CustomMaps/MAPS.SLF"
printf '[Campaigns]\nCurrent Campaign=CustomMaps\n' > "$ub_r2/custom/game/Data-CustomMaps/Campaign.ini"
printf '[Campaigns]\nCurrent Campaign=Custom\n' > "$ub_r2/link/game/Data-Link/Campaign.ini"
ln -s "$ub_r2/outside_camp" "$ub_r2/link/game/Data-Link/Campaigns"
for case_r2 in noini custom link; do
  "$t/cbin/ja2n-campaign" --prepare "ub-$case_r2" --manifests "$ub_r2/man" \
    --game-dir "$ub_r2/$case_r2/game" --bin-dir "$t/pf2/bin" >"$ub_r2/$case_r2.log" 2>&1
  case_rc=$?
  case "$case_r2" in
    noini) rc_ub_noini=$case_rc ;;
    custom) rc_ub_custom=$case_rc ;;
    link) rc_ub_link=$case_rc ;;
  esac
done
check "UB Round 2 unpacks default campaign without Campaign.ini" \
  '[ "$rc_ub_noini" = 0 ] && [ "$(cat "$ub_r2/noini/game/Data-NoIni/Campaigns/Unfinished Business/D9.dat")" = "NEW_D9" ]'
check "UB Round 2 mounts current campaign MAPS.SLF before directory" \
  '[ "$rc_ub_custom" = 0 ] && awk '\''
    { sub(/\r$/, "") }
    /^TYPE = / { type = $0 }
    $0 == "PATH = Data-CustomMaps/Campaigns/CustomMaps/MAPS.SLF" {
      lib = NR; libtype = type; getline; sub(/\r$/, ""); libmp = $0
    }
    $0 == "PATH = Data-CustomMaps/Campaigns/CustomMaps" {
      dir = NR; dirtype = type; getline; sub(/\r$/, ""); dirmp = $0
    }
    END { exit !(lib && dir > lib && libtype == "TYPE = LIBRARY" && libmp == "MOUNT_POINT = Maps" && dirtype == "TYPE = DIRECTORY" && dirmp == "MOUNT_POINT = Maps") }
  '\'' "$ub_r2/custom/game/vfs_config.ja2n-ub-custom.ini"'
check "UB Round 2 does not unpack through Campaigns symlink" \
  '[ "$rc_ub_link" = 0 ] && [ -f "$ub_r2/outside_camp/Custom/D9.zip" ] && [ ! -e "$ub_r2/outside_camp/Custom/D9.dat" ]'

# Round 2: reject unsafe Legion language repairs and retry marked directories.
legion_r2="$t/legion-r2"
for case_r2 in pin symlink retry; do
  mkdir -p "$legion_r2/$case_r2/game/Data-Legion2/scripts" "$legion_r2/$case_r2/man"
  printf '%s\n' '-- fixture' > "$legion_r2/$case_r2/game/Data-Legion2/scripts/GameInit.lua"
  cp "$t/legion-repair/man/campaigns.json" "$legion_r2/$case_r2/man/campaigns.json"
  cp "$t/legion-repair/man/components.json" "$legion_r2/$case_r2/man/components.json"
done
cat > "$legion_r2/pin/man/components.json" <<EOF
{"components":[{"id":"legion2-languages","name":"Dialogue fixture","archive":"languages.zip","size":$1,"sha256":"$2","download_archive":"","download_size":$1,"download_sha256":"$2","root_marker":"Data-Legion2-Language","layers":["Data-Legion2-Language"]}]}
EOF
mkdir -p "$legion_r2/symlink/game/Data-Legion2-Language/English" "$legion_r2/outside_npc"
ln -s "$legion_r2/outside_npc" "$legion_r2/symlink/game/Data-Legion2-Language/English/NPCData"
legion_retry_layer="$legion_r2/retry/game/Data-Legion2-Language"
for locale in English German Polish Russian; do
  mkdir -p "$legion_retry_layer/$locale/NPCData"
  for dialogue in 060 101; do
    printf 'stale dialogue\n' > "$legion_retry_layer/$locale/NPCData/$dialogue.EDT"
  done
done
printf 'incomplete\n' > "$legion_retry_layer/.ja2n-legion2-lang-incomplete"
for case_r2 in pin symlink retry; do
  "$t/cbin/ja2n-campaign" --install-mod legion2-languages "$t/legion-repair/mods" \
    --offline --manifests "$legion_r2/$case_r2/man" --game-dir "$legion_r2/$case_r2/game" \
    --bin-dir "$t/pf2/bin" >"$legion_r2/$case_r2.log" 2>&1
  case_rc=$?
  case "$case_r2" in
    pin) rc_legion_pin=$case_rc ;;
    symlink) rc_legion_symlink=$case_rc ;;
    retry) rc_legion_retry=$case_rc ;;
  esac
done
check "Legion Round 2 rejects download pins without download archive" \
  '[ "$rc_legion_pin" != 0 ] && [ ! -e "$legion_r2/pin/game/Data-Legion2-Language" ]'
check "Legion Round 2 rejects NPCData symlink during repair" \
  '[ "$rc_legion_symlink" != 0 ] && [ ! -e "$legion_r2/outside_npc/060.EDT" ]'
check "Legion Round 2 retries despite all sentinels when incomplete marker exists" \
  '[ "$rc_legion_retry" = 0 ] && [ ! -e "$legion_retry_layer/.ja2n-legion2-lang-incomplete" ] &&
   (for locale in English German Polish Russian; do
      for dialogue in 060 101; do
        [ "$(cat "$legion_retry_layer/$locale/NPCData/$dialogue.EDT")" = "original dialogue" ] || exit 1
      done
    done)'

if [ -n "$seven_zip" ]; then
  # Install the partial .7z before making the language ZIP visible to the installer.
  legion_7z="$t/legion-7z"
  mkdir -p "$legion_7z/src/Mod/Data/scripts" "$legion_7z/src/Mod/Lang/English/NPCData" \
    "$legion_7z/mods" "$legion_7z/man" "$legion_7z/game" || exit 1
  printf '%s\n' '-- fixture' > "$legion_7z/src/Mod/Data/scripts/GameInit.lua"
  printf 'partial dialogue\n' > "$legion_7z/src/Mod/Lang/English/NPCData/060.EDT"
  legion_archive="$legion_7z/mods/legion2-test.7z"
  (cd "$legion_7z/src" && "$seven_zip" a -t7z "$legion_archive" Mod >/dev/null) || exit 1
  legion_size=$(wc -c < "$legion_archive") || exit 1
  legion_sha=$(sha256sum < "$legion_archive") || exit 1
  cp "$t/legion-repair/man/campaigns.json" "$legion_7z/man/campaigns.json" || exit 1
  cat > "$legion_7z/man/components.json" <<EOF
{"components":[
  {"id":"mod-legion2","name":"Legion 2 fixture","archive":"legion2-test.7z","size":$legion_size,"sha256":"${legion_sha%% *}","archive_subpath":"Mod/Data","target_dir":"Data-Legion2","extra_subpaths":[{"src":"Mod/Lang","dst":"Data-Legion2-Language"}]},
  {"id":"legion2-languages","name":"Dialogue fixture","archive":"legion2-test-languages.zip","size":$1,"sha256":"$2","root_marker":"Data-Legion2-Language","layers":["Data-Legion2-Language"]}
]}
EOF
  install_legion_7z_mod() {
    "$t/cbin/ja2n-campaign" --install-mod "$1" "$legion_7z/mods" --offline \
      --manifests "$legion_7z/man" --game-dir "$legion_7z/game" --bin-dir "$t/pf2/bin"
  }
  legion_7z_layer="$legion_7z/game/Data-Legion2-Language"
  install_legion_7z_mod mod-legion2 > "$legion_7z/install.log" 2>&1; rc=$?
  check "Legion .7z marks the partial language layer incomplete" \
    '[ "$rc" = 0 ] && [ -f "$legion_7z/game/Data-Legion2/scripts/GameInit.lua" ] &&
     [ -f "$legion_7z_layer/.ja2n-legion2-lang-incomplete" ] &&
     [ "$(cat "$legion_7z_layer/English/NPCData/060.EDT")" = "partial dialogue" ] &&
     [ ! -e "$legion_7z_layer/German" ] && [ ! -e "$legion_7z_layer/Polish" ] && [ ! -e "$legion_7z_layer/Russian" ]'
  # A stale file distinguishes directory replacement from an in-place merge.
  printf 'stale fixture\n' > "$legion_7z_layer/English/NPCData/stale.txt"
  cp "$t/legion-repair/mods/languages.zip" "$legion_7z/mods/legion2-test-languages.zip" || exit 1
  install_legion_7z_mod legion2-languages > "$legion_7z/upgrade.log" 2>&1; rc=$?
  check "Legion language ZIP replaces the partial .7z dialogue and removes the marker" \
    '[ "$rc" = 0 ] && [ ! -e "$legion_7z_layer/.ja2n-legion2-lang-incomplete" ] &&
     [ ! -e "$legion_7z_layer/English/NPCData/stale.txt" ] &&
     (for locale in English German Polish Russian; do
        for dialogue in 060 101; do
          [ "$(cat "$legion_7z_layer/$locale/NPCData/$dialogue.EDT")" = "original dialogue" ] || exit 1
        done
      done)'

  metavira_7z="$t/metavira-7z"
  mkdir -p "$metavira_7z/src/Metavira/Maps" "$metavira_7z/src/Metavira/MapSettings" \
    "$metavira_7z/mods" "$metavira_7z/man" "$metavira_7z/game" "$metavira_7z/tools" || exit 1
  printf 'fixture map\n' > "$metavira_7z/src/Metavira/Maps/A1.dat"
  printf 'Sector\tA1\t1\t7\t7\t7\t7\t2\n' > "$metavira_7z/src/Metavira/MapSettings/StrategicMap.txt"
  metavira_archive="$metavira_7z/mods/metavira-test.7z"
  (cd "$metavira_7z/src" && "$seven_zip" a -t7z "$metavira_archive" Metavira >/dev/null) || exit 1
  metavira_size=$(wc -c < "$metavira_archive") || exit 1
  metavira_sha=$(sha256sum < "$metavira_archive") || exit 1
  printf '{"campaigns":[]}\n' > "$metavira_7z/man/campaigns.json"
  install_metavira_7z_mod() {
    cat > "$metavira_7z/man/components.json" <<EOF
{"components":[
  {"id":"mod-metavira","name":"Metavira fixture","archive":"metavira-test.7z","size":$metavira_size,"sha256":"${metavira_sha%% *}","archive_subpath":"Metavira","target_dir":"Data-Metavira","converter":"$1"}
]}
EOF
    "$t/cbin/ja2n-campaign" --install-mod mod-metavira "$metavira_7z/mods" --offline \
      --manifests "$metavira_7z/man" --game-dir "$metavira_7z/game" --bin-dir "$t/pf2/bin"
  }
  printf 'existing data\n' > "$metavira_7z/game/keep.txt"
  install_metavira_7z_mod tools/nonexistent.py > "$metavira_7z/failure.log" 2>&1; rc=$?
  check "Metavira .7z reports the missing converter and leaves the game directory intact" \
    '[ "$rc" != 0 ] && [ "$(ls -A "$metavira_7z/game")" = "keep.txt" ] &&
     [ "$(cat "$metavira_7z/game/keep.txt")" = "existing data" ] &&
     grep -Fq "requires working Python 3 and tools/nonexistent.py (or install the converted .zip archive)" "$metavira_7z/failure.log"'
  cp "$repo/tools/metavira-to-113.py" "$metavira_7z/tools/metavira-to-113.py" || exit 1
  install_metavira_7z_mod tools/metavira-to-113.py > "$metavira_7z/install.log" 2>&1; rc=$?
  metavira_layer="$metavira_7z/game/Data-Metavira"
  check "Metavira .7z installs converted map tables from the prefix converter" \
    '[ "$rc" = 0 ] && [ -d "$metavira_layer/TableData/Map" ] &&
     [ -s "$metavira_layer/TableData/Map/MovementCosts.xml" ] &&
     [ -s "$metavira_layer/TableData/Map/SectorNames.xml" ] &&
     [ ! -e "$metavira_layer/MapSettings/StrategicMap.txt" ]'
fi

iov_game="$t/iov-zip/game"
iov_zip="$t/iov-zip"
iov_subpath=Repo-abc/Data-IoV_Revised
iov_target=Data-IoV-Arsenal-Src
mkdir -p "$iov_game" "$iov_zip/man" "$iov_zip/mods" "$iov_zip/src/$iov_subpath/TableData/Items"
printf 'fixture' > "$iov_zip/src/Repo-abc/BackEnd.dll"
printf 'fixture' > "$iov_zip/src/Repo-abc/XML Editor.exe"
printf 'sibling' > "$iov_zip/src/Repo-abc/README.txt"
printf '<ITEMLIST/>' > "$iov_zip/src/$iov_subpath/TableData/Items/Items.xml"
printf 'fixture' > "$iov_zip/src/$iov_subpath/evil.exe"
printf '{"campaigns":[]}\n' > "$iov_zip/man/campaigns.json"
install_iov_zip() {
  iov_archive="$iov_zip/mods/$1.zip"
  shift
  (cd "$iov_zip/src" && zip -q "$iov_archive" "$@") || exit 1
  iov_size=$(wc -c < "$iov_archive") || exit 1
  iov_sha=$(sha256sum < "$iov_archive") || exit 1
  cat > "$iov_zip/man/components.json" <<EOF
{"components":[{"id":"mod-iov-test","name":"IoV fixture","archive":"${iov_archive##*/}","size":$iov_size,"sha256":"${iov_sha%% *}","download_layout":"zip_subpath","archive_subpath":"$iov_subpath","target_dir":"$iov_target"}]}
EOF
  "$t/cbin/ja2n-campaign" --install-mod mod-iov-test "$iov_zip/mods" --offline \
    --manifests "$iov_zip/man" --game-dir "$iov_game" --bin-dir "$t/pf2/bin"
}
check "IoV ZIP installs only the selected subtree and rejects executables inside it" \
  'install_iov_zip good Repo-abc/BackEnd.dll "Repo-abc/XML Editor.exe" Repo-abc/README.txt "$iov_subpath/TableData/Items/Items.xml" >"$iov_zip/good.log" 2>&1 &&
   [ -f "$iov_game/$iov_target/TableData/Items/Items.xml" ] &&
   [ ! -e "$iov_game/README.txt" ] && [ ! -e "$iov_game/$iov_target/README.txt" ] &&
   executables=$(find "$iov_game" \( -iname "*.exe" -o -iname "*.dll" \) -print) && [ -z "$executables" ] &&
   ! install_iov_zip bad "$iov_subpath/evil.exe" >"$iov_zip/bad.log" 2>&1 &&
   [ -f "$iov_game/$iov_target/TableData/Items/Items.xml" ] &&
   [ "$(cat "$iov_game/$iov_target/TableData/Items/Items.xml")" = "<ITEMLIST/>" ] &&
   grep -Fq "Forbidden extension: evil.exe" "$iov_zip/bad.log" &&
   evil=$(find "$iov_game" -iname evil.exe -print) && [ -z "$evil" ]'

iov_vfs_game="$t/iov-vfs/game"
iov_stock="$iov_vfs_game/Data-1.13"
iov_pool="$iov_vfs_game/Profiles/Shared/UnifiedPool"
iov_arsenal_pool="$iov_vfs_game/Profiles/Shared/IoVArsenal/Pool"
iov_drop="$iov_vfs_game/Profiles/Shared/IoVArsenal/Drops/arulco-revisited"
mkdir -p "$iov_stock/TableData/Items" "$iov_stock/Interface" "$iov_pool" \
  "$iov_arsenal_pool/TableData/Items" "$iov_arsenal_pool/Interface" \
  "$iov_drop/TableData/Inventory" "$iov_vfs_game/Data-PlusAI"
cp "$t/pf2/game/Data-PlusAI/Skills_Settings.INI" "$iov_vfs_game/Data-PlusAI/"
printf 'stock-items' > "$iov_stock/TableData/Items/Items.xml"
printf 'stock-md' > "$iov_stock/Interface/MDGUNS.sti"
printf 'stock-mercs' > "$iov_stock/TableData/MercProfiles.xml"
printf '{}' > "$iov_arsenal_pool/.iov-arsenal-v1"
printf 'iov-items' > "$iov_arsenal_pool/TableData/Items/Items.xml"
printf 'iov-md' > "$iov_arsenal_pool/Interface/MDGUNS.sti"
printf 'drop' > "$iov_drop/TableData/Inventory/EnemyGunChoices.xml"
mkdir -p "$iov_vfs_game/Profiles/UserProfile_JA2AR_AI"
printf '[JA2 Singleplayer Initial Settings]\nBACKGROUNDS = 1\nFOOD_SYSTEM = 1\n' > "$iov_vfs_game/Profiles/UserProfile_JA2AR_AI/Ja2_sp.ini"
"$t/cbin/ja2n-campaign" --prepare arulco-revisited --engine plus-ai --manifests "$repo/installer/manifests" \
  --game-dir "$iov_vfs_game" --bin-dir "$t/pf2/bin" >"$t/l-iov-prepare" 2>&1
iov_prepare_rc=$?
check "campaign preparation preserves user backgrounds and food settings" \
  '[ "$iov_prepare_rc" = 0 ] && grep -Eq "^BACKGROUNDS[[:space:]]*=[[:space:]]*1[[:space:]]*$" "$iov_vfs_game/Profiles/UserProfile_JA2AR_AI/Ja2_sp.ini" && grep -Eq "^FOOD_SYSTEM[[:space:]]*=[[:space:]]*1[[:space:]]*$" "$iov_vfs_game/Profiles/UserProfile_JA2AR_AI/Ja2_sp.ini"'
check "IoV marker preserves arsenal files while filling missing stock files" \
  '[ "$iov_prepare_rc" = 0 ] && [ "$(cat "$iov_pool/TableData/MercProfiles.xml")" = stock-mercs ] &&
   [ "$(cat "$iov_arsenal_pool/TableData/Items/Items.xml")" = iov-items ] &&
   [ "$(cat "$iov_arsenal_pool/Interface/MDGUNS.sti")" = iov-md ]'
iov_mounts_in_order() {
  awk '{ sub(/\r$/, "") }
       /^PROFILES = / { sub(/^PROFILES = /, ""); n = split($0, profiles, /, */); for (i = 1; i <= n; i++) order[profiles[i]] = i }
       /^\[LOC_layer[0-9]+\]$/ { layer = substr($0, 6, length($0) - 6) }
       $0 == "PATH = Profiles/Shared/UnifiedPool" { pool = NR; p = order[layer] }
       $0 == "PATH = Profiles/Shared/IoVArsenal/Pool" { arsenal = NR; iov = order[layer] }
       $0 == "PATH = Profiles/Shared/IoVArsenal/Drops/arulco-revisited" { drops = NR; d = order[layer] }
       $0 == "PATH = Data-PlusAI" { ai = NR; a = order[layer] }
       END { exit !(pool && pool < arsenal && arsenal < drops && drops < ai && p && p < iov && iov < d && d < a) }' \
    "$iov_vfs_game/vfs_config.ja2n-arulco-revisited.ini"
}
check "UnifiedPool, IoV arsenal pool, IoV drops, and Data-PlusAI mount in order" \
  '[ "$iov_prepare_rc" = 0 ] && iov_mounts_in_order'

cli_regress="$t/cli-regress"
mkdir -p "$cli_regress/mods"
renamed_mod="$cli_regress/mods/renamed-copy.zip"
cp "$t/mods_local/SCI-TEST.zip" "$renamed_mod" || exit 1
run_regress_install() {
  regress_man=$1 regress_prefix=$2
  shift 2
  run_c_inst --manifests "$regress_man" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
    --pkg-root "$t/pkg" --original "$t/orig" --prefix "$regress_prefix" --bindir "$cli_regress/bin" \
    --appdir "$cli_regress/apps" --offline --no-launcher --yes "$@"
}
run_regress_install "$t/manifests" "$cli_regress/renamed" --mod "sci-7609-ar=$renamed_mod" \
  >"$cli_regress/renamed.log" 2>&1; rc_renamed=$?
printf X | dd of="$renamed_mod" bs=1 count=1 conv=notrunc 2>/dev/null || exit 1
run_regress_install "$t/manifests" "$cli_regress/tampered" --mod "sci-7609-ar=$renamed_mod" \
  >"$cli_regress/tampered.log" 2>&1; rc_tampered=$?
check "--mod installs a renamed ZIP and rejects a same-size copy with the wrong SHA-256" \
  '[ "$rc_renamed" = 0 ] && [ -f "$cli_regress/renamed/game/Data-AR/x.txt" ] &&
   [ "$rc_tampered" != 0 ] && grep -Fq "Explicit mod archive mismatch for sci-7609-ar" "$cli_regress/tampered.log"'

cp -R "$t/manifests" "$cli_regress/man" || exit 1
cat > "$cli_regress/man/components.json" <<'EOF'
{"components":[
  {"id":"missing-upstream","archive":"missing-upstream.zip","permission":"upstream_direct"},
  {"id":"excluded-mod","archive":"excluded-mod.zip"}
]}
EOF
run_regress_install "$cli_regress/man" "$cli_regress/all" --all-mods --without excluded-mod \
  >"$cli_regress/all.log" 2>&1; rc_all_without=$?
check "offline --all-mods --without skips a missing upstream_direct mod" \
  '[ "$rc_all_without" = 0 ] &&
   grep -Fq "Skipping optional upstream_direct component in offline mode: missing-upstream" "$cli_regress/all.log"'

iov_fp="$cli_regress/iov-fp"
mkdir -p "$iov_fp/pkg/tools" "$iov_fp/man" "$iov_fp/mods" \
  "$iov_fp/src/Data-1.13/TableData/Inventory" "$iov_fp/src/Repo/Data-IoV_Revised/TableData/Items"
cp "$t/manifests"/base-*.json "$iov_fp/man/" || exit 1
for data in Data-1.13 Repo/Data-IoV_Revised; do
  tables="$iov_fp/src/$data/TableData"
  mkdir -p "$tables/Items" "$tables/Inventory"
  for pair in Items:ITEM Weapons:WEAPON Magazines:MAGAZINE AmmoStrings:AMMO AmmoTypes:AMMOTYPE Attachments:ATTACHMENT Armours:ARMOUR Explosives:EXPLOSIVE; do
    printf '<%sLIST/>\n' "${pair#*:}" > "$tables/Items/${pair%:*}.xml"
  done
done
tables="$iov_fp/src/Data-1.13/TableData"
printf '<ITEMLIST><ITEM><uiIndex>1</uiIndex><usItemClass>2</usItemClass><szItemName>Test</szItemName></ITEM></ITEMLIST>\n' > "$tables/Items/Items.xml"
printf '<WEAPONLIST><WEAPON><uiIndex>1</uiIndex></WEAPON></WEAPONLIST>\n' > "$tables/Items/Weapons.xml"
printf '<ENEMYGUNCHOICESLIST><ENEMYGUNCHOICES><uiIndex>0</uiIndex><ubChoices>1</ubChoices><bItemNo1>1</bItemNo1></ENEMYGUNCHOICES></ENEMYGUNCHOICESLIST>\n' > "$tables/Inventory/EnemyGunChoices.xml"
printf '<EXTRA/>\n' > "$tables/Inventory/Extra.xml"
cp "$t/mods_local/SCI-TEST.zip" "$iov_fp/mods/SCI-TEST.zip" || exit 1
(cd "$iov_fp/src" && zip -qr "$iov_fp/mods/SCI-TEST.zip" Data-1.13/TableData &&
  zip -qr "$iov_fp/mods/iov.zip" Repo/Data-IoV_Revised/TableData) || exit 1
iov_fp_sci_size=$(wc -c < "$iov_fp/mods/SCI-TEST.zip")
iov_fp_sci_sha=$(sha256sum < "$iov_fp/mods/SCI-TEST.zip")
iov_fp_size=$(wc -c < "$iov_fp/mods/iov.zip")
iov_fp_sha=$(sha256sum < "$iov_fp/mods/iov.zip")
cat > "$iov_fp/man/components.json" <<EOF
{"components":[
  {"id":"sci-7609-ar","name":"Test AR","campaign_id":"arulco-revisited","archive":"SCI-TEST.zip","size":$iov_fp_sci_size,"sha256":"${iov_fp_sci_sha%% *}","root_marker":"Data-AR","layers":["Data-1.13","Data-AR","Profiles","Ja2.ini","vfs_config.AR.ini"]},
  {"id":"mod-iov-arsenal","name":"IoV fixture","archive":"iov.zip","size":$iov_fp_size,"sha256":"${iov_fp_sha%% *}","permission":"upstream_direct","download_layout":"zip_subpath","archive_subpath":"Repo/Data-IoV_Revised","target_dir":"Data-IoV-Arsenal-Src"}
]}
EOF
cat > "$iov_fp/man/campaigns.json" <<'EOF'
{"campaigns":[{"id":"arulco-revisited","name":"Test AR","component_id":"sci-7609-ar","engine":"ja2","requires_base":["ja2-classic"],"mod_layers":["Data-AR"],"profile_dir":"Profiles/UserProfile_JA2AR","vfs_config":"vfs_config.AR.ini"}]}
EOF
mkdir -p "$iov_fp/pkg/installer/manifests" && cp "$iov_fp/man"/*.json "$iov_fp/pkg/installer/manifests/" || exit 1
run_regress_install "$iov_fp/man" "$iov_fp/prefix" --pkg-root "$iov_fp/pkg" \
  --mods-dir "$iov_fp/mods" --all-mods >"$iov_fp/install.log" 2>&1; iov_fp_install_rc=$?
iov_fp_shared="$iov_fp/prefix/game/Profiles/Shared"
iov_fp_before=$(find "$iov_fp_shared" -maxdepth 1 -type d -name 'IoVArsenal-*' -print 2>/dev/null)
iov_fp_before_count=$(printf '%s\n' "$iov_fp_before" | awk 'NF { n++ } END { print n+0 }')
check "IoV install builds one fingerprinted arsenal" \
  '[ "$iov_fp_install_rc" = 0 ] && [ -d "$iov_fp/prefix/game/Data-IoV-Arsenal-Src" ] &&
   [ -f "$iov_fp/prefix/game/Data-1.13/TableData/Inventory/Extra.xml" ] && [ "$iov_fp_before_count" = 1 ]'
PATH="$t/nopystrip" "$t/cbin/ja2n-campaign" --prepare arulco-revisited --manifests "$iov_fp/man" \
  --game-dir "$iov_fp/prefix/game" --bin-dir "$iov_fp/prefix/bin" >"$iov_fp/prepare.log" 2>&1; iov_fp_prepare_rc=$?
iov_fp_after=$(find "$iov_fp_shared" -maxdepth 1 -type d -name 'IoVArsenal-*' -print 2>/dev/null)
iov_fp_after_count=$(printf '%s\n' "$iov_fp_after" | awk 'NF { n++ } END { print n+0 }')
check "IoV campaign preparation reuses the installed fingerprinted arsenal" \
  '[ "$iov_fp_prepare_rc" = 0 ] && [ "$iov_fp_before_count" = 1 ] && [ "$iov_fp_after_count" = 1 ] &&
   [ "$iov_fp_before" = "$iov_fp_after" ] &&
   tr -d "\r" < "$iov_fp/prefix/game/vfs_config.ja2n-arulco-revisited.ini" | grep -Fxq "PATH = Profiles/Shared/${iov_fp_before##*/}/Pool"'

if [ "$iov_fp_before_count" = 1 ]; then
  mv "$iov_fp_before" "$iov_fp/saved-arsenal" || exit 1
  PATH="$t/nopystrip" "$t/cbin/ja2n-campaign" --prepare arulco-revisited --manifests "$iov_fp/man" \
    --game-dir "$iov_fp/prefix/game" --bin-dir "$iov_fp/prefix/bin" >"$iov_fp/rebuild.log" 2>&1; iov_fp_rebuild_rc=$?
  check "IoV preparation regenerates the same arsenal without Python" \
    '[ "$iov_fp_rebuild_rc" = 0 ] && diff -qr "$iov_fp/saved-arsenal" "$iov_fp_before"'
fi

printf 'keep this file\n' > "$cli_regress/renamed/keep-me.txt"
run_c_inst --uninstall --yes --prefix "$cli_regress/renamed" --bindir "$cli_regress/bin" \
  --appdir "$cli_regress/apps" >"$cli_regress/uninstall.log" 2>&1; rc_uninstall=$?
check "--uninstall --yes removes JA2 files and preserves an unrelated prefix file" \
  '[ "$rc_renamed" = 0 ] && [ "$rc_uninstall" = 0 ] && [ ! -e "$cli_regress/renamed/game" ] &&
   [ ! -e "$cli_regress/renamed/.ja2n-install.json" ] && [ ! -e "$cli_regress/renamed/bin" ] &&
   [ "$(cat "$cli_regress/renamed/keep-me.txt")" = "keep this file" ]'

if [ -n "$seven_zip" ]; then
  mv "$legion_7z/mods/legion2-test-languages.zip" "$legion_7z/" || exit 1
  rm "$legion_7z/game/Data-Legion2/scripts/GameInit.lua" || exit 1
  install_legion_7z_mod mod-legion2 >"$legion_7z/reinstall.log" 2>&1; rc_reinstall=$?
  check "reinstalling the partial Legion .7z preserves the complete language layer" \
    '[ "$rc_reinstall" = 0 ] && [ -f "$legion_7z/game/Data-Legion2/scripts/GameInit.lua" ] &&
     [ ! -e "$legion_7z_layer/.ja2n-legion2-lang-incomplete" ] &&
     (for locale in English German Polish Russian; do
        for dialogue in 060 101; do
          [ "$(cat "$legion_7z_layer/$locale/NPCData/$dialogue.EDT")" = "original dialogue" ] || exit 1
        done
      done)'
fi

# Hop between Classic and UB campaigns using the shipped manifests and one game directory.
hop_game="$t/campaign-hop/game"
hop_stock="$hop_game/Data-1.13"
hop_ub_maps="$hop_game/Data-UB/Campaigns/Unfinished Business"
hop_pool="$hop_game/Profiles/Shared/UnifiedPool/TableData"
hop_tracona="$hop_game/Profiles/UserProfile_UB_AI"
mkdir -p "$hop_game/Data" "$hop_stock/TableData/Items" "$hop_ub_maps" \
  "$hop_game/Data-AR" "$hop_game/Data-B2B" "$hop_game/Data-Tracona-Expanded" \
  "$hop_game/Data-PlusAI" "$hop_pool/Items" "$hop_tracona"
cp "$t/pf2/game/Data/"*.SLF "$hop_game/Data/"
cp "$t/pf2/game/Data-UB-GOG/Campaigns/Unfinished Business/MAPS.SLF" "$hop_ub_maps/"
cp "$t/pf2/game/Data-PlusAI/Skills_Settings.INI" "$hop_game/Data-PlusAI/"
for hop_layer in Data-AR Data-B2B Data-Tracona-Expanded; do
  printf '%s\n' "$hop_layer" > "$hop_game/$hop_layer/fixture.txt"
done
printf '[Strategic Gamestart Settings]\nDEFAULT_ARRIVAL_SECTOR_X = 9\nDEFAULT_ARRIVAL_SECTOR_Y = 1\n' > "$hop_stock/Ja2_Options.INI"
printf '[Strategic Gamestart Settings]\nDEFAULT_ARRIVAL_SECTOR_X = 7\nDEFAULT_ARRIVAL_SECTOR_Y = 8\n' > "$hop_game/Data-UB/Ja2_Options.INI"
printf '[Campaign Settings]\nMAKE_STRATEGIC_MOVEMENT_COSTS = FALSE\n' > "$hop_game/Data-UB/UB_Options.INI"
cp "$hop_game/Data-UB/UB_Options.INI" "$hop_tracona/UB_Options.ini"
printf '[JA2 Singleplayer Initial Settings]\nBACKGROUNDS = 1\nFOOD_SYSTEM = 1\n' > "$hop_tracona/Ja2_sp.ini"
printf '[Ja2 Settings]\nPLAY_INTRO = 1\nSCREEN_MODE_WINDOWED = 1\n' > "$hop_game/Ja2.ini"
printf '<BACKGROUNDS/>\n' > "$hop_stock/TableData/Backgrounds.xml"
printf '<ITEMLIST/>\n' > "$hop_stock/TableData/Items/Items.xml"
printf '<ITEMLIST><!-- existing pool --></ITEMLIST>\n' > "$hop_pool/Items/Items.xml"

hop_vfs_layers_match() {
  awk -v layers="Data Data-1.13 Data-PlusAI $hop_layers" -v profile="$hop_profile" '
    BEGIN { split(layers, names); for (i in names) expected[names[i]] = 1 }
    { sub(/\r$/, "") }
    /^PATH = Data/ {
      path = substr($0, 8)
      split(path, parts, "/")
      if (!(parts[1] in expected)) bleed = 1
      mounted[path] = 1
    }
    $0 == "PROFILE_ROOT = " profile { profile_ok = 1 }
    END {
      for (layer in expected) if (!(layer in mounted)) missing = 1
      exit (bleed || missing || !profile_ok)
    }
  ' "$hop_game/$hop_vfs"
}

hop_ub_laptop_enabled() {
  awk '
    { sub(/\r$/, "") }
    /^\[/ { laptop = ($0 == "[Laptop Settings]") }
    laptop && /^LINK_BOBBY = TRUE$/ { link = 1 }
    laptop && /^BOBBY_SITE_ACCESSED = TRUE$/ { accessed = 1 }
    END { exit !(link && accessed) }
  ' "$hop_game/$hop_profile/UB_Options.ini"
}

for hop_id in tracona-ub arulco-revisited ub-b2b ja2-113 tracona-ub; do
  case "$hop_id" in
    tracona-ub)       hop_profile=UserProfile_UB;    hop_layers="Data-UB" ;;
    arulco-revisited) hop_profile=UserProfile_JA2AR; hop_layers="Data-AR" ;;
    ub-b2b)           hop_profile=UserProfile_B2B;   hop_layers="Data-UB Data-B2B" ;;
    ja2-113)          hop_profile=UserProfile_113;   hop_layers="" ;;
  esac
  hop_profile="Profiles/${hop_profile}_AI"
  case "$hop_id" in
    tracona-ub|ub-b2b) hop_engine=ja2-ub-ai ;;
    *)                 hop_engine=ja2-ai ;;
  esac
  hop_vfs="vfs_config.ja2n-$hop_id.ini"
  "$t/cbin/ja2n-campaign" --prepare "$hop_id" --manifests "$repo/installer/manifests" \
    --game-dir "$hop_game" --bin-dir "$t/pf2/bin" --engine plus-ai --lang en > "$t/l-hop-prepare-$hop_id" 2>&1
  hop_prepare_rc=$?
  hop_launch=$("$t/cbin/ja2n-campaign" --launch "$hop_id" --dry-run --manifests "$repo/installer/manifests" \
    --game-dir "$hop_game" --bin-dir "$t/pf2/bin" --engine plus-ai --lang en 2>&1)
  hop_launch_rc=$?

  check "campaign hop $hop_id dry-run selects $hop_engine and passes the campaign ID" \
    '[ "$hop_launch_rc" = 0 ] && [ "$hop_launch" = "JA2N_NGPLUS_DISABLE=1 $t/pf2/bin/$hop_engine --campaign-id $hop_id" ]'
  check "campaign hop $hop_id updates VFS_CONFIG_INI and preserves intro and windowed settings" \
    '[ "$hop_prepare_rc" = 0 ] &&
     tr -d "\r" < "$hop_game/Ja2.ini" | grep -Fxq "VFS_CONFIG_INI = $hop_vfs" &&
     grep -Eq "^PLAY_INTRO = 1[[:space:]]*$" "$hop_game/Ja2.ini" &&
     grep -Eq "^SCREEN_MODE_WINDOWED = 1[[:space:]]*$" "$hop_game/Ja2.ini"'
  check "campaign hop $hop_id mounts its own VFS layers and profile" 'hop_vfs_layers_match'
  if [ "$hop_engine" = ja2-ub-ai ]; then
    check "campaign hop $hop_id enables both Bobby Ray flags in Laptop Settings" 'hop_ub_laptop_enabled'
  else
    check "campaign hop $hop_id leaves the Classic profile without UB_Options.ini" \
      '[ ! -e "$hop_game/$hop_profile/UB_Options.ini" ]'
  fi
  check "campaign hop $hop_id pins stock Backgrounds.xml alongside the existing Items.xml" \
    'cmp -s "$hop_stock/TableData/Backgrounds.xml" "$hop_pool/Backgrounds.xml" &&
     grep -Fxq "<ITEMLIST><!-- existing pool --></ITEMLIST>" "$hop_pool/Items/Items.xml"'
  check "campaign hop $hop_id preserves Tracona BACKGROUNDS and FOOD_SYSTEM" \
    'grep -Eq "^BACKGROUNDS = 1[[:space:]]*$" "$hop_tracona/Ja2_sp.ini" &&
     grep -Eq "^FOOD_SYSTEM = 1[[:space:]]*$" "$hop_tracona/Ja2_sp.ini"'
done

echo "installer tests: $fail failed"
[ "$fail" = 0 ]
