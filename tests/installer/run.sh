#!/bin/sh
# Pure C11 installer & campaign launcher test suite (ZERO Python/7-Zip at runtime).
# Usage: tests/installer/run.sh   (exit 0 = all checks passed)
set -u
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
t=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-insttest.XXXXXX")
http_pid=""
cleanup() {
  [ -n "$http_pid" ] && kill "$http_pid" 2>/dev/null || true
  rm -rf "$t"
}
trap cleanup EXIT

fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=$((fail + 1)); }
check() { if eval "$2"; then ok "$1"; else bad "$1"; fi; }

# 0. Compile input_settings fixture + all 4 pure C11 installer/launcher binaries
JA2N_TEST_INPUT_SETTINGS="$t/input-settings"
export JA2N_TEST_INPUT_SETTINGS
${CC:-cc} -std=c11 -O2 -Wall -Wextra $(pkg-config --cflags sdl2) -I"$repo/src/platform" \
  "$here/input_settings_fixture.c" "$repo/src/platform/input_settings.c" \
  -Wl,--wrap=SDL_ShowMessageBox $(pkg-config --libs sdl2) -o "$JA2N_TEST_INPUT_SETTINGS" || exit 1

mkdir -p "$t/cbin"
sh "$repo/scripts/build-installer-c.sh" --target "linux-$(uname -m)" --version 1.5.1 --out "$t/cbin" || exit 1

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

json.dump({'components': [{
    'id': 'sci-7609-ar', 'name': 'Test AR 1.4 Mod', 'campaign_id': 'arulco-revisited',
    'authors': ['Author One', 'Author Two'], 'urls': ['https://example.invalid/'],
    'archive': 'SCI-TEST.zip', 'download_archive': 'SCI-TEST.zip',
    'download_url': 'https://goodoldgames.dev/media/ja2-mods/SCI-TEST.zip',
    'size': len(ab), 'sha256': asha, 'download_size': len(ab), 'download_sha256': asha,
    'default': True, 'root_marker': 'Data-AR',
    'layers': ['Data-1.13', 'Data-AR', 'Profiles', 'Ja2.ini', 'vfs_config.AR.ini']
}]}, open(os.path.join(md, 'components.json'), 'w'))

json.dump({'campaigns': [{
    'id': 'arulco-revisited', 'name': 'Arulco Revisited 1.4 (Test)',
    'authors': ['Author One', 'Author Two'], 'version': '1.4', 'component_id': 'sci-7609-ar',
    'engine': 'ja2', 'requires_base': ['ja2-classic'], 'mod_layers': ['Data-AR'],
    'profile_dir': 'Profiles/UserProfile_JA2AR', 'vfs_config': 'vfs_config.AR.ini'
}]}, open(os.path.join(md, 'campaigns.json'), 'w'))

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
PY

cat >"$t/fakebin" <<'SH'
#!/bin/sh
case "$#:${1-}" in
  1:--version) echo "ja2 test 1.5.1" ;;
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
check "ja2n-install --version prints 1.5.1" 'echo "$v" | grep -q "1.5.1"'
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
check "CREDITS.md copied and launcher executable created" '[ -f "$P/CREDITS.md" ] && [ -x "$t/bin/ja2-native-port" ]'
check "safe lib symlink preserved and unsafe symlink rejected" '[ -L "$P/lib/libSDL3.dylib" ] && [ "$(readlink "$P/lib/libSDL3.dylib")" = "libSDL3.0.dylib" ] && [ ! -e "$P/lib/bad.dylib" ] && [ ! -L "$P/lib/bad.dylib" ]'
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
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" \
  --original "$t/wf" --prefix "$t/pwf" --no-mods --no-launcher --yes >"$t/l-wf" 2>&1; rc=$?
check "Wildfire folder redirects to Classic DLC cleanly" '[ "$rc" = 0 ] && [ -f "$t/pwf/game/Data/DATA.SLF" ]'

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
mkdir -p "$t/bb_run/ja2-native-port-1.5.1-linux-x86_64"
printf '#!/bin/sh\necho STUB_LIGHT_RUN_OK\n' > "$t/bb_run/ja2-native-port-1.5.1-linux-x86_64/install"
chmod 0755 "$t/bb_run/ja2-native-port-1.5.1-linux-x86_64/install"
(cd "$t/bb_run" && tar czf "ja2-native-port-1.5.1-linux-x86_64.tar.gz" "ja2-native-port-1.5.1-linux-x86_64")
sh scripts/make-run.sh "$t/bb_run/ja2-native-port-1.5.1-linux-x86_64.tar.gz" --out "$t/bb_out"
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
    BB_OUT=$(PATH="$t/bb_bin:$PATH" JA2N_IGNORE_ARCH=1 sh "$t/bb_out/ja2-native-port-1.5.1-linux-x86_64-light.run" --cli 2>&1); rc=$?
    check "make-run.sh -light.run unpacks with gzip -dc without tar -z (BusyBox)" '[ "$rc" = 0 ] && [ -f "$t/bb_out/ja2-native-port-1.5.1-linux-x86_64-light.run.sha256" ] && echo "$BB_OUT" | grep -q "STUB_LIGHT_RUN_OK"'

echo "installer tests: $fail failed"
[ "$fail" = 0 ]
