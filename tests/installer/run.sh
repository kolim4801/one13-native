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
sh "$repo/scripts/build-installer-c.sh" --target "linux-$(uname -m)" --version 1.5.2 --out "$t/cbin" || exit 1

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
check "ja2n-install --version prints 1.5.2" 'echo "$v" | grep -q "1.5.2"'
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
PROFS=$(grep -h "^PROFILE_ROOT" "$t/pf2/game/vfs_config.ja2n-"*.ini | sort -u | wc -l)
check "3 prepared campaigns have 3 distinct PROFILE_ROOTs, active Ja2.ini VFS, and UB Ja2_Options.INI overrides" \
  '[ "$PROFS" = "3" ] && grep -q "VFS_CONFIG_INI = vfs_config.ja2n-ub-b2b.ini" "$t/pf2/game/Ja2.ini" && grep -q "USE_ENEMY_ARMY_XMLS = TRUE" "$t/pf2/game/Profiles/UserProfile_B2B_AI/Ja2_Options.INI" && grep -q "Data-UB-GOG/FACES.SLF" "$t/pf2/game/vfs_config.ja2n-ub-b2b.ini" && grep -q "Data/GERMAN.SLF" "$t/pf2/game/vfs_config.ja2n-ub-b2b.ini"'

EN_SAVES=$("$t/cbin/ja2n-campaign" --lang en --status-tsv --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" | awk -F'\t' '$1=="arulco-revisited"{print $5}')
DE_SAVES=$("$t/cbin/ja2n-campaign" --lang de --status-tsv --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" | awk -F'\t' '$1=="arulco-revisited"{print $5}')
check "per-language save counts isolate SavedGames (2) vs SavedGames-de (1)" '[ "$EN_SAVES" = "2" ] && [ "$DE_SAVES" = "1" ]'

cat > "$t/pf2/bin/ja2-ai" <<'SH'
#!/bin/sh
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
HANDOFF_DUMP=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --auto-launch --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" --script "dump;quit" 2>&1)
check "Chopper Extract handoff reopens selector with next campaign pre-selected" \
  'echo "$HANDOFF_DUMP" | grep -q "DUMP .*id=ub-b2b"'

# 11. Four distinct display mode previews & full scripted button clicks
for m in linear sharp integer crt; do
  SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --display-mode "$m" --screenshot "$t/disp_$m.bmp" --exit-after-ms 250 \
    --manifests "$t/manifests2" --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" >/dev/null 2>&1
done
UNIQ_SHOTS=$(sha256sum "$t/disp_"*.bmp | awk '{print $1}' | sort -u | wc -l)
check "4 display modes produce 4 distinct non-empty BMP screenshots" '[ "$UNIQ_SHOTS" = "4" ] && [ -s "$t/disp_crt.bmp" ]'

SCRIPT_OUT=$(SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --launcher --game-dir "$t/pf2/game" --bin-dir "$t/pf2/bin" --manifests "$t/manifests2" \
  --script "click:418,12;key:esc;click:536,12;click:74,516;click:286,516;click:766,516;click:286,456;click:432,456;click:592,456;click:764,456;click:652,8;click:36,544;click:258,544;click:452,544;click:646,544;click:120,98;click:386,584;dump;click:826,584" 2>&1)
check "scripted every-button click test updates startup, engine, and CRT display mode" \
  'echo "$SCRIPT_OUT" | grep -q "id=ja2-classic startup=ja2-classic engine=classic display=crt ready=3"'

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

check "ja2n-campaign --version reports 1.5.x" \
  '"$t/cbin/ja2n-campaign" --version | grep -q "^ja2n-campaign 1\.5\."'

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

mkdir -p "$t/ub_only_orig/Data" "$t/ub_only_orig/Campaigns/Unfinished Business"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/FACES.SLF" "$t/ub_only_orig/Data/"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/DATA.SLF" "$t/ub_only_orig/Data/"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/MAPS.SLF" "$t/ub_only_orig/Campaigns/Unfinished Business/"
"$t/cbin/ja2n-install" --yes --no-shortcuts --no-selftest --base-only --original "$t/ub_only_orig" --prefix "$t/cross_c" --pkg-root "$t/pkg" --manifests "$t/manifests" --lang-manifests "$repo/manifests/lang" --bin-dir "$t/pf2/bin" >/dev/null 2>&1
RC_CC=$?
"$t/cbin/ja2n-install" --yes --no-shortcuts --no-selftest --base-only --original "$t/orig/Jagged Alliance 2 Gold" --ub-original "$t/orig/Jagged Alliance 2 Gold" --prefix "$t/cross_u" --pkg-root "$t/pkg" --manifests "$t/manifests" --lang-manifests "$repo/manifests/lang" --bin-dir "$t/pf2/bin" >/dev/null 2>&1
RC_CU=$?
check "cross-rejection between Classic and UB installation sources" '[ "$RC_CC" != 0 ] && [ "$RC_CU" != 0 ]'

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

check "fresh default display mode is crt and launch persists crt=1 to ini" \
  'echo "$CRT_DEF_OUT" | grep -q "display=crt" && grep -q "display_mode = crt" "$t/crt_def/game/.ja2n-launcher.ini" && grep -q "crt = 1" "$t/crt_def/game/Ja2.ini" && grep -q "filter = linear" "$t/crt_def/game/Ja2.ini" && grep -q "integer_scale = 0" "$t/crt_def/game/Ja2.ini"'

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
  SDL_VIDEODRIVER=dummy "$t/cbin/ja2-campaign-gui" --display-mode "$m" --screenshot "$t/gdisp_$m.bmp" --exit-after-ms 250 \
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
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pupd" --ar --update --no-launcher --yes >"$t/l-updok" 2>&1; rc_uo=$?
check "--update success preserves user INIs across re-install" \
  '[ "$rc_uo" = 0 ] && grep -q "keep = 42" "$t/pupd/game/Ja2.ini" && grep -q "CUSTOM_SENTINEL = KEEP_ME" "$t/pupd/game/Data-1.13/Ja2_Options.INI"'

# --mod campaign id resolution & malformed --mod rejection
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --mods-dir "$t/mods_local" --original "$t/orig" --prefix "$t/pcampm" --mod arulco-revisited --no-launcher --yes >"$t/l-cm" 2>&1; rc_cm=$?
run_c_inst --manifests "$t/manifests" --lang-manifests "$t/lang" --preset "$t/preset" --binary "$t/fakebin" \
  --original "$t/orig" --prefix "$t/pbadm2" --mod =bad --no-launcher --yes >"$t/l-bm2" 2>&1; rc_bm2=$?
check "--mod resolves campaign id and rejects malformed =bad (exit 2)" \
  '[ "$rc_cm" = 0 ] && [ -f "$t/pcampm/game/Data-AR/x.txt" ] && [ "$rc_bm2" = 2 ]'

# Auto-detect skips installed port dirs
mkdir -p "$t/det_home/Games/port_inst/game/Data"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/"*.SLF "$t/det_home/Games/port_inst/game/Data/"
printf '{"version":"1.5.2"}\n' > "$t/det_home/Games/port_inst/.ja2n-install.json"
DET_SKIP=$(HOME="$t/det_home" "$t/cbin/ja2n-install" --detect 2>&1)
check "--detect skips installed JA2 Native Port directory" \
  '! echo "$DET_SKIP" | grep -q "port_inst"'

# --base-only auto-launch picks installed ja2-classic & launcher reloads prefs after Shift+F11 exit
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
  'echo "$DE_AUTO_OUT" | grep -q "ready=2" && echo "$DE_DRY" | grep -q "^$t/de_auto/bin/ja2-de --campaign-id arulco-revisited" && echo "$REL_CLI_OUT" | grep -q -- "--ngplus-import $t/pf2/carry.ngp" && echo "$REL_CLI_OUT" | grep -q "^$t/pf2/bin/ja2-ai " && echo "$TR_OUT" | grep -q "id=tracona-expanded"'

if command -v 7z >/dev/null 2>&1 || command -v 7zz >/dev/null 2>&1 || command -v 7za >/dev/null 2>&1; then
  mkdir -p "$t/s7z/JA2 Test7z/Data/Maps" "$t/s7z/JA2 Test7z/Data-Gfx" "$t/mods_7z" "$t/man7z"
  cp "$t/manifests"/base-*.json "$t/man7z/"
  printf 'mapdata' > "$t/s7z/JA2 Test7z/Data/Maps/s1.dat"
  printf 'gfx' > "$t/s7z/JA2 Test7z/Data-Gfx/icon.sti"
  printf '[Campaign]\nName = Test7z\n' > "$t/s7z/JA2 Test7z/Campaign.ini"
  (cd "$t/s7z" && 7z a -t7z "$t/mods_7z/mod7z.7z" . >/dev/null)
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

  # Round 3 B1+B3: .7z symlink trap fails closed, and local .7z matched_sha is NOT overwritten by download_sha256
  mkdir -p "$t/s7z_sym/JA2 Test7z/Data/Maps" "$t/man7z_sha"
  printf 'mapdata' > "$t/s7z_sym/JA2 Test7z/Data/Maps/s1.dat"
  ln -s /etc/hosts "$t/s7z_sym/JA2 Test7z/Campaign.ini"
  (cd "$t/s7z_sym" && 7z a -t7z -snl "$t/mods_7z/mod7z_sym.7z" . >/dev/null)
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

echo "installer tests: $fail failed"
[ "$fail" = 0 ]
