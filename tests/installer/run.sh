#!/bin/sh
# Synthetic installer test (BACKLOG H-1..H-9): fake base files + generated manifests + a zip "mod".
# No game data involved. Usage: tests/installer/run.sh   (exit 0 = all checks passed)
set -u
here=$(cd "$(dirname "$0")" && pwd); repo=$(cd "$here/../.." && pwd)
t=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-insttest.XXXXXX"); trap 'rm -rf "$t"' EXIT
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=$((fail + 1)); }
check() { if eval "$2"; then ok "$1"; else bad "$1"; fi; }

JA2N_TEST_INPUT_SETTINGS="$t/input-settings"
export JA2N_TEST_INPUT_SETTINGS
${CC:-cc} -std=c11 -O2 -Wall -Wextra $(pkg-config --cflags sdl2) -I"$repo/src/platform" \
    "$here/input_settings_fixture.c" "$repo/src/platform/input_settings.c" \
    -Wl,--wrap=SDL_ShowMessageBox $(pkg-config --libs sdl2) -o "$JA2N_TEST_INPUT_SETTINGS" || exit 1

python3 - "$t" <<'PY'
import hashlib, json, os, sys, zipfile
t = sys.argv[1]
def w(p, b):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(b)
orig = os.path.join(t, 'orig', 'Jagged Alliance 2 Gold')
files = []
for n in ('Ambient.slf', 'Data.slf', 'Maps.slf'):
    b = (n * 1000).encode()
    w(os.path.join(orig, 'DATA', n.upper()), b)  # upper case on purpose (Windows copies vary)
    files.append({'path': 'Data/' + n, 'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()})
w(os.path.join(orig, 'JA2.exe'), b'MZ')
md = os.path.join(t, 'manifests'); os.makedirs(md)
json.dump({'format': 'ja2n-base-manifest-1', 'edition': 'test-1', 'lang': 'en', 'files': files}, open(os.path.join(md, 'base-test.json'), 'w'))
mod = os.path.join(t, 'stage', 'SCI-TEST')
w(os.path.join(mod, 'Data-AR', 'x.txt'), b'ar')
w(os.path.join(mod, 'Data-AR', 'Music', 'big.ogg'), b'music')
w(os.path.join(mod, 'Data-AR', 'Loadscreens', 'JA2LOGO.png'), b'logo')
w(os.path.join(mod, 'Data-1.13', 'Ja2_Options.INI'), b'[Strategic Progress Settings]\r\nALTERNATE_PROGRESS_CALCULATION = FALSE\r\n')
w(os.path.join(mod, 'Profiles', 'UserProfile_JA2AR', 'Ja2_sp.ini'), b'[JA2 Singleplayer Initial Settings]\r\nDIFFICULTY_LEVEL = 1\r\n')
w(os.path.join(mod, 'Profiles', 'UserProfile_JA2AR', 'SavedGames', 'mod.sav'), b'nope')
w(os.path.join(mod, 'Ja2.ini'), b'[Ja2 Settings]\r\nVFS_CONFIG_INI = vfs_config.AR.ini\r\n')
w(os.path.join(mod, 'vfs_config.AR.ini'), b'[vfs]\r\n')
w(os.path.join(mod, 'ja2.exe'), b'MZ')
arc = os.path.join(t, 'SCI-TEST.zip')
with zipfile.ZipFile(arc, 'w') as z:
    for r, _, fs in os.walk(os.path.join(t, 'stage')):
        for f in fs:
            p = os.path.join(r, f); z.write(p, os.path.relpath(p, os.path.join(t, 'stage')))
b = open(arc, 'rb').read()
json.dump({'components': [{'id': 'sci-test', 'name': 'Test mod', 'authors': ['A', 'B'], 'urls': ['https://example.invalid/'],
    'archive': 'SCI-TEST.zip', 'size': len(b), 'sha256': hashlib.sha256(b).hexdigest(), 'default': True, 'root_marker': 'Data-AR',
    'layers': ['Data', 'Data-1.13', 'Data-AR', 'Profiles', 'Ja2.ini', 'vfs_config.AR.ini'],
    'exclude': ['Data-AR/Music/*', '*.exe', 'Profiles/*/SavedGames/*'],
    'exclude_if': {'original_title': ['Data-AR/Loadscreens/JA2LOGO*']}}]}, open(os.path.join(md, 'components.json'), 'w'))
open(os.path.join(t, 'preset'), 'w').write(
    'Profiles/UserProfile_JA2AR/Ja2_sp.ini [JA2 Singleplayer Initial Settings] DIFFICULTY_LEVEL = 3\n'
    'Data-1.13/Ja2_Options.INI [Strategic Progress Settings] ALTERNATE_PROGRESS_CALCULATION = TRUE\n'
    'Ja2.ini [Native] scale = fit\n')
os.makedirs(os.path.join(t, 'lang'))
open(os.path.join(t, 'lang', 'de.sha256'), 'w').write('lang=de\nname=Deutsch\nmarker=Data/German.slf\n- Data/German.slf\n')
PY

cat >"$t/fakebin" <<'SH'
#!/bin/sh
case "$#:${1-}" in
    1:--version) echo "ja2 test 0.0" ;;
    0:|1:--pad-mapper) printf '%s\n' "${0##*/}" "$(pwd -P)" "$@" ;;
    1:--input-settings|2:--input-settings) shift; exec "$JA2N_TEST_INPUT_SETTINGS" "$@" ;;
    *) exit 1 ;;
esac
SH
chmod +x "$t/fakebin"

I="python3 $repo/installer/lib/ja2n_install.py --manifests $t/manifests --lang-manifests $t/lang --preset $t/preset --binary $t/fakebin --bindir $t/bin --appdir $t/apps --yes"
P=$t/prefix; G=$P/game

check_pad_launcher() {
    lang=$1; game_dir=$2; desktop=$3
    action=$(sed -n '/^\[Desktop Action ControllerMapping\]$/,/^$/s/^Exec=//p' "$desktop")
    result=$(cd "$t" && sh -c "$action"); rc=$?
    expected=$(printf '%s\n' "ja2-$lang" "$game_dir" --pad-mapper)
    check "H-6a $lang: desktop action selects the profile binary and game directory" \
        'grep -q "^Actions=ControllerMapping;InputSettings;" "$desktop" && [ "$rc" = 0 ] && [ "$result" = "$expected" ]'

    command=$(sed -n '/^\[Desktop Action /q; s/^Exec=//p' "$desktop")
    result=$(cd "$t" && sh -c "$command"); rc=$?
    expected=$(printf '%s\n' "ja2-$lang" "$game_dir")
    check "H-6a $lang: normal desktop start keeps the same profile" \
        '[ "$rc" = 0 ] && [ "$result" = "$expected" ]'
}

$I --original "$t/orig" --prefix "$P" >"$t/l0" 2>&1; rc=$?
check "missing default mod -> usage error 2 with the authors listed" "[ $rc = 2 ] && grep -q 'by A, B' $t/l0"
$I --original "$t/orig" --prefix "$t/pd" --mod "sci-test=$t/SCI-TEST.zip" --input pad,keyboard --dry-run >"$t/l1" 2>&1; rc=$?
check "dry run rc 0 and writes nothing" "[ $rc = 0 ] && [ ! -e $t/pd ] && [ ! -e $t/bin ]"
cp "$t/SCI-TEST.zip" "$t/SCI=TEST.zip"
$I --original "$t/orig" --prefix "$t/pd" --mod "sci-test=$t/SCI=TEST.zip" --input keyboard --dry-run >"$t/l-mod-id" 2>&1; rc=$?
check "explicit mod ID accepts a path containing =" '[ "$rc" = 0 ]'
$I --original "$t/orig" --prefix "$t/pd" --mod "unknown=$t/SCI-TEST.zip" --input keyboard --dry-run >"$t/l-mod-unknown" 2>&1; rc=$?
check "unknown explicit mod ID reports a usage error" '[ "$rc" = 2 ] && grep -q "unknown --mod component: unknown" "$t/l-mod-unknown"'
mkdir "$t/default-manifests"
cp "$t/manifests/base-test.json" "$t/default-manifests/"
sed 's/"sci-test"/"sci-7609-ar"/' "$t/manifests/components.json" >"$t/default-manifests/components.json"
(cd "$t" && $I --manifests "$t/default-manifests" --original "$t/orig" --prefix "$t/pd" --mod "SCI=TEST.zip" --input keyboard --dry-run) >"$t/l-mod-path" 2>&1; rc=$?
check "literal relative path containing = selects the default mod ID" '[ "$rc" = 0 ]'
$I --original "$t/orig" --prefix "$P" --mod "sci-test=$t/SCI-TEST.zip" --input pad,keyboard >"$t/l2" 2>&1; rc=$?
check "install rc 0" "[ $rc = 0 ]"
check "base verified" "grep -q 'test-1: all 3 files verified' $t/l2"
check "base SLFs copied with manifest case" "[ -f $G/Data/Ambient.slf ] && [ -f $G/Data/Maps.slf ] && cmp -s $G/Data/Maps.slf '$t/orig/Jagged Alliance 2 Gold/DATA/MAPS.SLF'"
check "mod layers copied" "[ -f $G/Data-AR/x.txt ] && [ -f $G/vfs_config.AR.ini ] && [ -f $G/Data-AR/Loadscreens/JA2LOGO.png ]"
check "PlusAI overrides copied" 'cmp -s "$repo/installer/plus_ai/Ja2_Options.INI" "$G/Data-PlusAI/Ja2_Options.INI" && cmp -s "$repo/installer/plus_ai/Skills_Settings.INI" "$G/Data-PlusAI/Skills_Settings.INI"'
check "excludes honoured (music, exe, mod saves)" "[ ! -e $G/Data-AR/Music/big.ogg ] && [ ! -e $G/ja2.exe ] && [ ! -e $G/Profiles/UserProfile_JA2AR/SavedGames/mod.sav ]"
check "preset applied (CRLF kept)" "grep -q 'DIFFICULTY_LEVEL = 3' $G/Profiles/UserProfile_JA2AR/Ja2_sp.ini && grep -q \"\$(printf 'TRUE\\r')\" $G/Data-1.13/Ja2_Options.INI"
check "native options written (coop default off, CO-14)" "grep -q 'input = pad,keyboard' $G/Ja2.ini && grep -q 'adult_content = 0' $G/Ja2.ini && grep -q 'coop = 0' $G/Ja2.ini && grep -q 'scale = fit' $G/Ja2.ini"
check "launcher + desktop file with marker" "[ -x $t/bin/ja2-native-port ] && grep -q 'ja2n-install: generated' $t/apps/ja2-native-port.desktop"
check "binary installed + self-test" "[ -x $P/bin/ja2-en ] && grep -q 'self-test: ja2-en --version -> ja2 test' $t/l2"
check_pad_launcher en "$G" "$t/apps/ja2-native-port.desktop"
check "install record" "grep -q '\"edition\": \"test-1\"' $P/.ja2n-install.json"
check "VIM1S cover.png copied verbatim next to the game dir (1.0.1)" "cmp -s $P/cover.png installer/vim1s/cover.png && [ ! -e $P/launch.sh ]"

# update keeps user settings and saves, honours --original-title and --adult-content
mkdir -p $G/Profiles/UserProfile_JA2AR/SavedGames && echo mine >$G/Profiles/UserProfile_JA2AR/SavedGames/QuickSave.sav
printf 'stale\n' >"$G/Data-PlusAI/Skills_Settings.INI"
python3 - "$G/Profiles/UserProfile_JA2AR/Ja2_sp.ini" <<'PY'
import sys; p = sys.argv[1]; s = open(p, newline='').read().replace('DIFFICULTY_LEVEL = 3', 'DIFFICULTY_LEVEL = 4'); open(p, 'w', newline='').write(s)
PY
$I --original "$t/orig" --prefix "$P" --mod "sci-test=$t/SCI-TEST.zip" --input mouse --adult-content on --coop on --original-title --update >"$t/l3" 2>&1; rc=$?
check "update rc 0" "[ $rc = 0 ]"
check "update keeps the save" "grep -q mine $G/Profiles/UserProfile_JA2AR/SavedGames/QuickSave.sav"
check "update refreshes the bundled PlusAI overrides" 'cmp -s "$repo/installer/plus_ai/Skills_Settings.INI" "$G/Data-PlusAI/Skills_Settings.INI"'
check "update keeps a user-changed preset value" "grep -q 'DIFFICULTY_LEVEL = 4' $G/Profiles/UserProfile_JA2AR/Ja2_sp.ini"
check "update keeps an untouched preset value" "grep -q 'ALTERNATE_PROGRESS_CALCULATION = TRUE' $G/Data-1.13/Ja2_Options.INI && ! grep -q 'ALTERNATE_PROGRESS_CALCULATION' $t/l3"
check "--original-title drops the mod title override" "[ ! -e $G/Data-AR/Loadscreens/JA2LOGO.png ]"
check "update writes the new native options (coop on)" "grep -q 'input = mouse' $G/Ja2.ini && grep -q 'adult_content = 1' $G/Ja2.ini && grep -q 'coop = 1' $G/Ja2.ini"
check "coop on without pad input logs the CO-14 note" "grep -q 'co-op is on but pad input is disabled' $t/l3 && grep -q '\"coop\": \"on\"' $P/.ja2n-install.json"

# H-5: --input <comma-list> -> [Native] input= (subset of pad,touch,mouse,keyboard; offline ini-patch, CO-14 pattern)
$I --original "$t/orig" --prefix "$t/pi" --no-mods --no-launcher --input gamepad >"$t/li0" 2>&1; rc=$?
check "--input with an unknown device -> usage error 2, nothing installed" "[ $rc = 2 ] && grep -q 'unknown gamepad' $t/li0 && [ ! -e $t/pi/game ]"
$I --original "$t/orig" --prefix "$t/pi" --no-mods --no-launcher --input "pad, keyboard,pad" >"$t/li1" 2>&1; rc=$?
check "--input trims and dedups (pad, keyboard,pad -> input = pad,keyboard)" "[ $rc = 0 ] && grep -q 'input = pad,keyboard' $t/pi/game/Ja2.ini"
check "install record lists the chosen inputs" "python3 -c \"import json,sys; sys.exit(0 if json.load(open('$t/pi/.ja2n-install.json'))['inputs'] == ['pad', 'keyboard'] else 1)\""
"$t/bin/ja2-native-port" --input-settings keyboard
$I --original "$t/orig" --prefix "$P" --mod "sci-test=$t/SCI-TEST.zip" --input mouse --update >"$t/li2" 2>&1; rc=$?
check "--update keeps a user-changed input= (keyboard survives a --input mouse run)" "[ $rc = 0 ] && grep -q 'input = keyboard' $G/Ja2.ini && grep -q 'input = keyboard (changed by the user; preset mouse)' $t/li2"
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j
print(j.det.default_inputs(set()), j.choose_inputs("auto", {"pad"}, False), j.choose_inputs("pad,touch,mouse,keyboard", set(), False))' 2>&1)
check "preselect: nothing detected -> mouse,keyboard; pad detected -> pad; explicit full set kept" "[ \"\$r\" = \"['mouse', 'keyboard'] ['pad'] ['pad', 'touch', 'mouse', 'keyboard']\" ]"

# H-6b: exercise the desktop action against a profile the installer has already assembled.
sed -i 's/^input = keyboard/input = keyboard  ; keep this comment/' "$G/Ja2.ini"
printf '[Other]\r\ninput = ignore-me\r\nlabel = caf\351' >>"$G/Ja2.ini"
cp "$G/Ja2.ini" "$t/input-before.ini"
sed 's/^input = keyboard/input = pad,touch,keyboard/' "$t/input-before.ini" >"$t/input-expected.ini"
action=$(sed -n '/^\[Desktop Action InputSettings\]$/,/^$/s/^Exec=//p' "$t/apps/ja2-native-port.desktop")
(cd "$t" && sh -c "$action" </dev/null); rc=$?
result=$("$t/bin/ja2-native-port" --input-settings --show); read_rc=$?
check "H-6b: desktop action preselects stored devices, saves the selection, and launcher reads it back" \
    '[ -n "$action" ] && [ "$rc" = 0 ] && [ "$read_rc" = 0 ] && [ "$result" = pad,touch,keyboard ]'
check "H-6b: preserves all other INI bytes including CRLF, Latin-1 and comments" \
    'cmp -s "$G/Ja2.ini" "$t/input-expected.ini"'
JA2N_TEST_CANCEL_INPUT=1 sh -c "$action" </dev/null; cancel_rc=$?
"$t/bin/ja2-native-port" --input-settings trackball >"$t/l-input-invalid" 2>&1; invalid_rc=$?
check "H-6b: cancel and invalid input leave the profile alone" \
    '[ "$cancel_rc" = 0 ] && [ "$invalid_rc" = 2 ] && cmp -s "$G/Ja2.ini" "$t/input-expected.ini"'

# H-2: audit the REAL default preset against docs/settings-inventory.md (18 components) and the engine reader.
# Guards three silent-failure modes: a dropped rule (inventory setting no longer applied), a typo'd section
# (inipatch appends it, the engine never reads it) and a broken apply (CRLF lost, alignment mangled).
python3 - "$t" "$repo" >"$t/lh2" 2>&1 <<'PY'
import os, re, sys
t, repo = sys.argv[1], sys.argv[2]
sys.path.insert(0, os.path.join(repo, 'installer', 'lib'))
import inipatch

entries = inipatch.parse_preset(os.path.join(repo, 'installer/preset/default.ini-patch'))
if len(entries) != 27:
    print('H-2 FAIL: expected 27 preset rules, got %d (update the audit if the preset changed on purpose)' % len(entries)); sys.exit(1)

# 1. every section the preset writes must exist as a literal string in the engine source ([Native]: platform)
src = {}
for base, _, fs in os.walk(os.path.join(repo, 'src')):
    for f in fs:
        if f.endswith(('.cpp', '.c', '.h')):
            p = os.path.join(base, f)
            if os.path.getsize(p) < 2_000_000:
                src[p] = open(p, encoding='latin-1').read()
blob = '\n'.join(src.values())
for sec in sorted({e[1] for e in entries}):
    needle = '[Native]' if sec == 'Native' else '"%s"' % sec
    where = 'src/platform' if sec == 'Native' else 'src/'
    hits = [p for p, s in src.items() if needle in s and (sec == 'Native') == ('/platform/' in p)]
    if not hits:
        print('H-2 FAIL: preset section [%s] not found as %r in %s (typo -> engine never reads it)' % (sec, needle, where)); sys.exit(1)

# 2. every INI-relevant setting of the inventory's active configuration maps to a preset rule
#    (inventory prose token -> preset key; 'volumes 65' -> the three volume keys, fit/linear -> [Native])
inv = open(os.path.join(repo, 'docs/settings-inventory.md'), encoding='utf-8').read()
have = {(e[1], e[2].lower()) for e in entries}
mapping = [  # (token in settings-inventory.md, section, preset key)
    ('VFS_CONFIG_INI=', 'Ja2 Settings', 'VFS_CONFIG_INI'), ('SCREEN_RESOLUTION=', 'Ja2 Settings', 'SCREEN_RESOLUTION'),
    ('SCREEN_MODE_WINDOWED=', 'Ja2 Settings', 'SCREEN_MODE_WINDOWED'), ('PLAY_INTRO=', 'Ja2 Settings', 'PLAY_INTRO'),
    ('MERGE_INI_FILES=', 'Ja2 Settings', 'MERGE_INI_FILES'),
    ('DIFFICULTY=', 'JA2 Singleplayer Initial Settings', 'DIFFICULTY_LEVEL'),
    ('SKILL_TRAITS=', 'JA2 Singleplayer Initial Settings', 'SKILL_TRAITS'),
    ('INVENTORY_ATTACHMENTS=', 'JA2 Singleplayer Initial Settings', 'INVENTORY_ATTACHMENTS'),
    ('SQUAD_SIZE=', 'JA2 Singleplayer Initial Settings', 'SQUAD_SIZE'),
    ('IMPROVED_INTERRUPT_SYSTEM=', 'JA2 Singleplayer Initial Settings', 'IMPROVED_INTERRUPT_SYSTEM'),
    ('BACKGROUNDS=', 'JA2 Singleplayer Initial Settings', 'BACKGROUNDS'), ('USE_NCTH=', 'JA2 Singleplayer Initial Settings', 'USE_NCTH'),
    ('INVENTORY_USE_AP=', 'JA2 Singleplayer Initial Settings', 'INVENTORY_USE_AP'),
    ('AVAILABLE_ARSENAL=', 'JA2 Singleplayer Initial Settings', 'AVAILABLE_ARSENAL'),
    ('GAME_STYLE=', 'JA2 Singleplayer Initial Settings', 'GAME_STYLE'),
    ('BR quality', 'JA2 Singleplayer Initial Settings', 'BOBBY_RAY_QUALITY'),
    ('quantity', 'JA2 Singleplayer Initial Settings', 'BOBBY_RAY_QUANTITY'),
    ('ALTERNATE_PROGRESS_CALCULATION=', 'Strategic Progress Settings', 'ALTERNATE_PROGRESS_CALCULATION'),
    ('SUPPRESSION_EFFECTIVENESS=', 'Tactical Suppression Fire Settings', 'SUPPRESSION_EFFECTIVENESS'),
    ('SHOW_MISSES=', 'JA2 Game Settings', 'TOPTION_SHOW_MISSES'),
    ('SPACE_SELECTS_NEXT_SQUAD=', 'JA2 Game Settings', 'TOPTION_SPACE_SELECTS_NEXT_SQUAD'),
    ('USE_AUTO_SAVE=', 'JA2 Game Settings', 'TOPTION_USE_AUTO_SAVE'),
    ('volumes 65', 'JA2 Game Settings', 'UBMUSICVOLUMESETTING'), ('volumes 65', 'JA2 Game Settings', 'UBSOUNDEFFECTSVOLUME'),
    ('volumes 65', 'JA2 Game Settings', 'UBSPEECHVOLUME'),
    ('-S fit', 'Native', 'SCALE'), ('-F linear', 'Native', 'FILTER'),
]
for token, sec, key in mapping:
    if token not in inv:
        print('H-2 FAIL: inventory token %r vanished from docs/settings-inventory.md (mapping is stale)' % token); sys.exit(1)
    if (sec, key.lower()) not in have:
        print('H-2 FAIL: inventory setting %r has no preset rule [%s] %s' % (token, sec, key)); sys.exit(1)

# 3. the preset applies in full to a synthetic game dir: values land, CRLF kept, in-place replace keeps the
#    original key spelling/alignment, missing keys append into their section, [Native] appends as a section
g = os.path.join(t, 'h2', 'game')
def w(rel, text):
    p = os.path.join(g, rel); os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='latin-1', newline='').write(text)
w('Ja2.ini', '[Ja2 Settings]\r\nVFS_CONFIG_INI   =  vfs_config.ini\r\nSCREEN_RESOLUTION = 1\r\nPLAY_INTRO = 1\r\n')
w('Data-1.13/Ja2_Options.INI', '[Strategic Progress Settings]\r\nALTERNATE_PROGRESS_CALCULATION = TRUE\r\n')
w('Profiles/UserProfile_JA2AR/Ja2_sp.ini', '[JA2 Singleplayer Initial Settings]\r\ndifficulty_level = 4\r\nSQUAD_SIZE = 10\r\n')
w('Profiles/UserProfile_JA2AR/Ja2_Settings.INI', '[JA2 Game Settings]\r\nubMusicVolumeSetting= 20\r\nTOPTION_SHOW_MISSES = FALSE\r\n')
state, changes = inipatch.apply(g, entries)
if len(changes) != 27:
    print('H-2 FAIL: expected 27 changes on first apply, got %d' % len(changes)); sys.exit(1)
for rel, sec, key, val in entries:  # re-read: every rule's value is where the engine will read it
    if inipatch.Ini(inipatch.ci_path(g, rel)).get(sec, key) != val:
        print('H-2 FAIL: %s [%s] %s did not land as %r' % (rel, sec, key, val)); sys.exit(1)
for rel in ('Ja2.ini', 'Data-1.13/Ja2_Options.INI', 'Profiles/UserProfile_JA2AR/Ja2_sp.ini', 'Profiles/UserProfile_JA2AR/Ja2_Settings.INI'):
    txt = open(inipatch.ci_path(g, rel), encoding='latin-1', newline='').read()
    if txt.count('\n') != txt.count('\r\n'):
        print('H-2 FAIL: %s lost its CRLF line endings' % rel); sys.exit(1)
txt = open(os.path.join(g, 'Ja2.ini'), encoding='latin-1', newline='').read()
if 'VFS_CONFIG_INI   = vfs_config.AR.ini' not in txt or 'difficulty_level = 1' not in \
   open(os.path.join(g, 'Profiles/UserProfile_JA2AR/Ja2_sp.ini'), encoding='latin-1', newline='').read():
    print('H-2 FAIL: in-place replace mangled the original key spelling/alignment'); sys.exit(1)
if not re.search(r'^\[Native\]\r?$', txt, re.M) or 'scale = fit' not in txt or 'filter = linear' not in txt:
    print('H-2 FAIL: [Native] section with scale/filter not appended to Ja2.ini'); sys.exit(1)
state2, changes2 = inipatch.apply(g, entries, state, update=True)
if changes2:
    print('H-2 FAIL: --update re-applied %d unchanged rules' % len(changes2)); sys.exit(1)
print('H-2 audit ok: 27 rules, sections verified in src, %d inventory settings covered, apply/idempotent/CRLF clean'
      % len(mapping))
PY
rc=$?
check "H-2: real preset complete vs settings-inventory, sections exist in engine src, applies CRLF-safe" "[ $rc = 0 ] && grep -q 'H-2 audit ok' $t/lh2"

# a foreign launcher is never overwritten
echo '#!/bin/sh' >$t/bin/other && $I --original "$t/orig" --prefix "$t/p2" --no-mods --name other --input keyboard >"$t/l4" 2>&1; rc=$?
check "--no-mods install rc 0, foreign launcher kept" "[ $rc = 0 ] && [ \"\$(cat $t/bin/other)\" = '#!/bin/sh' ] && grep -q 'keep ' $t/l4 && [ -f $t/p2/game/Data/Data.slf ]"
check "H-6: foreign launcher has no controller or input action" \
    '[ -f "$t/apps/other.desktop" ] && ! grep -Eq "ControllerMapping|InputSettings" "$t/apps/other.desktop"'

# tampered base file / tampered archive
cp -r "$t/orig" "$t/orig2" && printf X >>"$t/orig2/Jagged Alliance 2 Gold/DATA/DATA.SLF"
$I --original "$t/orig2" --prefix "$t/p3" --no-mods >"$t/l5" 2>&1; rc=$?
check "tampered base file -> exit 4, nothing installed" "[ $rc = 4 ] && grep -q 'mismatch: Data/Data.slf' $t/l5 && [ ! -e $t/p3/game ]"
cp "$t/SCI-TEST.zip" "$t/bad.zip" && printf X >>"$t/bad.zip"
$I --original "$t/orig" --prefix "$t/p4" --mod "sci-test=$t/bad.zip" >"$t/l6" 2>&1; rc=$?
check "tampered mod archive -> exit 4" "[ $rc = 4 ]"

# D-042: a GOG Wildfire folder is redirected to its Classic DLC; Wildfire without the DLC is refused
W="$t/wf/Jagged Alliance 2 Wildfire"; mkdir -p "$W/Data" && printf MZ >"$W/WF6.exe" && printf wf >"$W/Data/Maps.slf"
cp -r "$W" "$t/wfnodlc"
mkdir -p "$W/Jagged Alliance 2 Classic" && cp -r "$t/orig/Jagged Alliance 2 Gold/DATA" "$W/Jagged Alliance 2 Classic/Data"
$I --original "$t/wf" --prefix "$t/p5" --no-mods --no-launcher >"$t/l8" 2>&1; rc=$?
check "Wildfire folder -> Classic DLC used as base" "[ $rc = 0 ] && grep -q 'using its Classic DLC as the base game' $t/l8 && grep -q 'test-1: all 3 files verified' $t/l8 && cmp -s $t/p5/game/Data/Maps.slf '$t/orig/Jagged Alliance 2 Gold/DATA/MAPS.SLF'"
$I --original "$t/wfnodlc" --prefix "$t/p6" --no-mods --no-launcher >"$t/l9" 2>&1; rc=$?
check "Wildfire without Classic DLC -> exit 2 with the DLC hint, nothing installed" "[ $rc = 2 ] && grep -q 'without its Classic DLC' $t/l9 && [ ! -e $t/p6/game ]"
mkdir -p "$t/wfnodlc/jagged alliance 2 classic/data"   # DLC folder present but no SLFs (aborted download)
$I --original "$t/wfnodlc" --prefix "$t/p6" --no-mods --no-launcher >"$t/l10" 2>&1; rc=$?
check "Wildfire with an empty Classic DLC folder -> exit 2 with the DLC hint" "[ $rc = 2 ] && grep -q 'without its Classic DLC' $t/l10 && [ ! -e $t/p6/game ]"
mkdir -p "$t/h/GOG Games" && cp -r "$t/wfnodlc" "$t/h/GOG Games/Jagged Alliance 2 Wildfire"
HOME="$t/h" $I --prefix "$t/p6" --no-mods --no-launcher >"$t/l11" 2>&1; rc=$?
check "auto-detect: only a DLC-less Wildfire -> its DLC hint, not the generic one" "[ $rc = 2 ] && grep -q 'without its Classic DLC' $t/l11 && ! grep -q 'point --original' $t/l11"

# uninstall
$I --prefix "$P" --uninstall >"$t/l7" 2>&1; rc=$?
check "uninstall removes prefix + our launcher" "[ $rc = 0 ] && [ ! -e $P ] && [ ! -e $t/bin/ja2-native-port ] && [ -e $t/bin/other ]"

# GOG German Classic ships Data/GERMAN.SLF (upper/mixed case): language detection must not depend on case
mkdir -p "$t/de/DATA" && printf GERMANDATA >"$t/de/DATA/german.slf" && printf ANIMS >"$t/de/DATA/Anims.slf"
ln -s "$t/nonexistent" "$t/de/DATA/RUSSIAN.SLF"   # a dangling link must count as absent, not crash
mkdir -p "$t/lang-up" && python3 - "$t" <<'PY'
import hashlib, sys
t = sys.argv[1]; h = lambda b: hashlib.sha256(b).hexdigest()
open(t + '/lang-up/de.sha256', 'w').write('lang=de\nmarker=Data/GERMAN.SLF\n%s Data/German.slf\n%s data/ANIMS.SLF\n' % (h(b'GERMANDATA'), h(b'ANIMS')))
open(t + '/lang-up/ru.sha256', 'w').write('lang=ru\nmarker=Data/Russian.slf\n- Data/Russian.slf\n')
PY
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j; print(sorted(j.classify_langs(sys.argv[1], sys.argv[2]).items()))' "$t/de" "$t/lang-up" 2>&1)
check "language marker + files match case-insensitively (GERMAN.SLF)" "[ \"\$r\" = \"[('de', 'verified'), ('ru', 'absent')]\" ]"

# French: no unique file, identified by the hash of ja2.exe (marker_sha256)
printf FREXE >"$t/de/ja2.exe"
python3 - "$t" <<'PY'
import hashlib, sys
t = sys.argv[1]; h = lambda b: hashlib.sha256(b).hexdigest()
open(t + '/lang-up/fr.sha256', 'w').write('lang=fr\nmarker=JA2.EXE  # comment\nmarker_sha256=%s\n%s Data/anims.slf\n' % (h(b'FREXE').upper(), h(b'ANIMS')))
PY
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j; print(j.classify_langs(sys.argv[1], sys.argv[2])["fr"])' "$t/de" "$t/lang-up" 2>&1)
printf ENEXE >"$t/de/ja2.exe"
r2=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j; print(j.classify_langs(sys.argv[1], sys.argv[2])["fr"])' "$t/de" "$t/lang-up" 2>&1)
check "French set found by its ja2.exe hash, another ja2.exe -> absent" "[ \"\$r\" = verified ] && [ \"\$r2\" = absent ]"

# Russian GOG installer unpacks flat (no "Jagged Alliance 2 Classic" folder): --gog-installer still finds Data
mkdir -p "$t/ibin" && cat >"$t/ibin/innoextract" <<'SH'
#!/bin/sh
while [ $# -gt 1 ]; do [ "$1" = --output-dir ] && out=$2; shift; done
mkdir -p "$out/Data/npc_speech" && cp "$TESTSRC"/* "$out/Data/" && printf RUWAV >"$out/Data/npc_speech/073_000.WAV" && printf X >"$out/ja2.exe"
SH
chmod +x "$t/ibin/innoextract" && printf MZ >"$t/setup_ru.exe"
python3 - "$t" <<'PY'
import hashlib, sys
t = sys.argv[1]; h = lambda b: hashlib.sha256(b).hexdigest()
open(t + '/lang-ru.sha256', 'w').write('lang=ru\nmarker=Data/RUSSIAN.SLF\n%s Data/russian.slf\n%s Data/npc_speech/073_000.wav\n%s Data/Maps.slf\n' % (h(b'RUSDATA'), h(b'RUWAV'), h(b'RUMAPS')))
PY
mkdir -p "$t/lang-ru" && mv "$t/lang-ru.sha256" "$t/lang-ru/ru.sha256" && cp -r "$t/orig/Jagged Alliance 2 Gold/DATA" "$t/rusrc" && printf RUSDATA >"$t/rusrc/RUSSIAN.SLF" && printf RUMAPS >"$t/rusrc/MAPS.SLF"
PATH="$t/ibin:$PATH" TESTSRC="$t/rusrc" $I --gog-installer "$t/setup_ru.exe" --lang-manifests "$t/lang-ru" --lang ru --prefix "$t/p7" --no-mods --no-launcher >"$t/l12" 2>&1; rc=$?
check "flat Russian GOG installer: Data found, ru verified incl. a loose npc_speech file" "[ $rc = 0 ] && grep -q 'ru=verified' $t/l12 && ! grep -q 'Classic DLC' $t/l12"
# a language pack replaces base files: they verify against the language set and the set's own files are installed
check "language-replaced base file verifies, RUSSIAN.SLF + loose override installed" "grep -q 'test-1: all 3 files verified' $t/l12 && grep -q '2 ru language file' $t/l12 && [ \"\$(cat $t/p7/game/Data/Maps.slf)\" = RUMAPS ] && ls $t/p7/game/Data | grep -qix russian.slf && [ "$(find $t/p7/game/Data -iname 073_000.wav | wc -l)" = 1 ]"
PATH="$t/ibin:$PATH" TESTSRC="$t/rusrc" $I --gog-installer "$t/setup_ru.exe" --lang-manifests "$t/lang-ru" --lang en --prefix "$t/p8" --no-mods --no-launcher --dry-run >"$t/l13" 2>&1; rc=$?
check "--lang en over a Russian pack: the replaced base file is a mismatch (exit 4)" "[ $rc = 4 ] && grep -q 'mismatch: Data/Maps.slf' $t/l13"
PATH="$t/ibin:$PATH" TESTSRC="$t/rusrc" $I --gog-installer "$t/setup_ru.exe" --link --lang-manifests "$t/lang-ru" --prefix "$t/p8" --no-mods --dry-run >"$t/l14" 2>&1; rc=$?
check "--link with --gog-installer -> usage error (the unpacked copy is temporary)" "[ $rc = 2 ] && grep -q 'kept original' $t/l14"
mkdir -p "$t/cd/Data/Tilesets/0" "$t/lang-uc"
printf 'lang=ru\nmarker=Data/x\n%s Data/x\n' "$(printf X | sha256sum | cut -c1-64 | tr a-f A-F)" >"$t/lang-uc/ru.sha256" && printf X >"$t/cd/Data/x"
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j; t = sys.argv[1]; print(j.ci_dst(t + "/cd", "Data/tilesets/0/a.sti")[len(t):], j.classify_langs(t + "/cd", t + "/lang-uc")["ru"])' "$t" 2>&1)
check "lang file lands in the existing Data/Tilesets (no case twin); upper-case hashes accepted" "[ \"\$r\" = '/cd/Data/Tilesets/0/a.sti verified' ]"

# H-8-Follow-up: an explicit --lang <L> whose set classify_langs does not verify is refused up front
# (absent/unverified/mismatch) instead of silently skipping the <L> files and letting the H-8 binary gate fail later
$I --original "$t/orig" --prefix "$t/pl1" --no-mods --no-launcher --lang de >"$t/lc1" 2>&1; rc=$?
check "--lang de with de absent -> exit 4 with the H-8 hint and --force/--lang en advice, nothing installed" "[ $rc = 4 ] && grep -q 'language de is absent' $t/lc1 && grep -q 'refuses to start' $t/lc1 && grep -q -- '--force' $t/lc1 && [ ! -e $t/pl1/game ]"
$I --original "$t/orig" --prefix "$t/pl2" --no-mods --no-launcher --lang de --force >"$t/lc2" 2>&1; rc=$?
check "--force overrides: warning logged, de binary installed, no German.slf snuck in" "[ $rc = 0 ] && grep -q 'warning: --lang de' $t/lc2 && [ -x $t/pl2/bin/ja2-de ] && ! ls $t/pl2/game/Data | grep -qix german.slf"
mkdir -p "$t/ru-orig/Data/npc_speech" "$t/lang-ru2"
cp "$t/rusrc"/* "$t/ru-orig/Data/" && printf RUWAV >"$t/ru-orig/Data/npc_speech/073_000.wav"
sed 's/073_000/999_000/' "$t/lang-ru/ru.sha256" >"$t/lang-ru2/ru.sha256"   # one hashed file of the set is missing
$I --original "$t/ru-orig" --lang-manifests "$t/lang-ru2" --no-mods --no-launcher --lang ru --prefix "$t/pl3" >"$t/lc3" 2>&1; rc=$?
check "--lang ru with an incomplete set (unverified) -> exit 4, nothing installed" "[ $rc = 4 ] && grep -q 'language ru is unverified' $t/lc3 && [ ! -e $t/pl3/game ]"
rm -rf "$t/ru-mm" && cp -r "$t/ru-orig" "$t/ru-mm" && printf XXRUSDATA >"$t/ru-mm/Data/RUSSIAN.SLF"
$I --original "$t/ru-mm" --lang-manifests "$t/lang-ru" --no-mods --no-launcher --lang ru --prefix "$t/pl4" >"$t/lc4" 2>&1; rc=$?
check "--lang ru with a deviating pack (mismatch) -> exit 4, nothing installed" "[ $rc = 4 ] && grep -q 'language ru is mismatch' $t/lc4 && [ ! -e $t/pl4/game ]"
ru_prefix="$t/RU profile's"
$I --original "$t/ru-orig" --lang-manifests "$t/lang-ru" --no-mods --name pad-ru --bindir "$t/RU bin" \
    --lang ru --prefix "$ru_prefix" >"$t/lc5" 2>&1; rc=$?
check "control: --lang ru with ru verified installs the set, no warning" \
    '[ "$rc" = 0 ] && ! grep -q "warning: --lang" "$t/lc5" && ls "$ru_prefix/game/Data" | grep -qix russian.slf'
check_pad_launcher ru "$ru_prefix/game" "$t/apps/pad-ru.desktop"

# H-11a: one launcher dispatches to two verified installations with independent game trees.
${CC:-cc} -std=c11 -O2 -Wall -Wextra "$here/launcher_fixture.c" -o "$t/launcher-stub" || exit 1
en_launch_prefix="$t/EN profile"
ru_launch_prefix="$t/RU launch profile's"
launcher=$t/bin/language-test
desktop=$t/apps/language-test.desktop
JA2N_TEST_LAUNCH_LOG="$t/launcher-invocation"
export JA2N_TEST_LAUNCH_LOG

expect_launch() {
    label=$1; selected_prefix=$2; selected_lang=$3; shift 3
    rm -f "$JA2N_TEST_LAUNCH_LOG"
    (cd "$t" && "$@") >"$t/launch-output" 2>&1; rc=$?
    expected=$(printf '%s\n' "$selected_prefix/bin/ja2-$selected_lang" "$selected_prefix/game")
    check "$label" '[ "$rc" = 0 ] && [ "$(sed -n "1,2p" "$JA2N_TEST_LAUNCH_LOG")" = "$expected" ]'
}

expect_rejected_language() {
    rejected_lang=$1; reason=$2
    rm -f "$JA2N_TEST_LAUNCH_LOG"
    "$launcher" --lang "$rejected_lang" >"$t/launch-output" 2>&1; rc=$?
    check "H-11a: $rejected_lang rejected before exec ($reason)" \
        '[ "$rc" = 4 ] && [ ! -e "$JA2N_TEST_LAUNCH_LOG" ] && grep -Fq "language $rejected_lang unavailable: $reason" "$t/launch-output"'
}

$I --original "$t/orig" --lang-manifests "$t/lang-ru" --prefix "$en_launch_prefix" --lang en \
    --name language-test --binary "$t/launcher-stub" --no-mods >"$t/l-launch-en" 2>&1; rc=$?
check "H-11a: EN verified and offered; absent RU hidden" \
    '[ "$rc" = 0 ] && grep -q "test-1: all 3 files verified" "$t/l-launch-en" && grep -Fxq "Actions=ControllerMapping;InputSettings;LanguageEN;" "$desktop"'
expect_rejected_language ru "install this language"

$I --original "$t/ru-orig" --lang-manifests "$t/lang-ru" --prefix "$ru_launch_prefix" --lang ru \
    --name language-test --binary "$t/launcher-stub" --no-mods >"$t/l-launch-ru" 2>&1; rc=$?
check "H-11a: RU verified and both languages offered" \
    '[ "$rc" = 0 ] && grep -q "test-1: all 3 files verified" "$t/l-launch-ru" && grep -q "ru=verified" "$t/l-launch-ru" &&
     grep -Fxq "Actions=ControllerMapping;InputSettings;LanguageEN;LanguageRU;" "$desktop"'
for code in en ru; do
    case "$code" in
        en) action_id=EN; selected=$en_launch_prefix ;;
        ru) action_id=RU; selected=$ru_launch_prefix ;;
    esac
    action=$(sed -n "/^\[Desktop Action Language$action_id\]$/,/^$/s/^Exec=//p" "$desktop")
    expect_launch "H-11a: $code desktop action selects its executable and game directory" "$selected" "$code" sh -c "$action"
    expect_launch "H-11a: --lang $code selects its executable and game directory" "$selected" "$code" "$launcher" --lang "$code" "engine argument"
    check "H-11a: --lang $code forwards the engine argument" '[ "$(sed -n "3,\$p" "$JA2N_TEST_LAUNCH_LOG")" = "engine argument" ]'
done
expect_launch "H-11a: normal launch defaults to the latest installation" "$ru_launch_prefix" ru "$launcher"

ru_archive=$(find "$ru_launch_prefix/game/Data" -maxdepth 1 -iname russian.slf)
mv "$ru_archive" "$t/held-language.slf"
expect_rejected_language ru "missing or unreadable Data/"
mv "$t/held-language.slf" "$ru_archive"
chmod a-x "$ru_launch_prefix/bin/ja2-ru"
expect_rejected_language ru "missing executable"
chmod a+x "$ru_launch_prefix/bin/ja2-ru"

$I --original "$t/orig" --lang-manifests "$t/lang-ru" --lang en --prefix "$ru_launch_prefix" \
    --no-mods --no-launcher --update --binary /bin/false >"$t/l-launch-failed-update" 2>&1; rc=$?
check "H-11a: failed in-place language switch fails its self-test" '[ "$rc" = 1 ]'
expect_rejected_language ru "install or repair this language"
expect_launch "H-11a: failed switch leaves the separate EN profile usable" "$en_launch_prefix" en "$launcher" --lang en

$I --uninstall --prefix "$ru_launch_prefix" --name language-test >"$t/l-launch-uninstall" 2>&1; rc=$?
check "H-11a: uninstall removes only the RU choice" \
    '[ "$rc" = 0 ] && [ ! -e "$ru_launch_prefix" ] && grep -Fxq "Actions=ControllerMapping;InputSettings;LanguageEN;" "$desktop"'
expect_rejected_language ru "install this language"
expect_launch "H-11a: EN stays usable after uninstalling RU" "$en_launch_prefix" en "$launcher"

cat >"$launcher" <<SH
#!/bin/sh
# ja2n-install: generated (JA2 Native Port launcher; re-run the installer to change it)
# Unofficial fan project; needs your own copy of Jagged Alliance 2.
cd "$en_launch_prefix/game" || exit 1
exec "$en_launch_prefix/bin/ja2-en" "\$@"
SH
rm "$en_launch_prefix/.ja2n-launch-lang"
$I --original "$t/ru-orig" --lang-manifests "$t/lang-ru" --prefix "$ru_launch_prefix" --lang ru \
    --name language-test --binary "$t/launcher-stub" --no-mods >"$t/l-launch-legacy" 2>&1; rc=$?
check "H-11a: new install also preserves the previous single-language registration" \
    '[ "$rc" = 0 ] && grep -Fxq "Actions=ControllerMapping;InputSettings;LanguageEN;LanguageRU;" "$desktop"'
expect_launch "H-11a: EN starts through the upgraded launcher" "$en_launch_prefix" en "$launcher" --lang en
unset JA2N_TEST_LAUNCH_LOG

# H-10a: switch an installed RU pack to a separately verified EN source.
mkdir -p "$t/lang-switch" "$t/en-switch/Data/npc_speech"
cp "$t/lang-ru/ru.sha256" "$t/lang-switch/ru.sha256"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/"* "$t/en-switch/Data/"
printf ENWAV >"$t/en-switch/Data/npc_speech/074_000.wav"
printf ENWAV >"$t/en-switch/Data/npc_speech/075_000.wav"
printf RUWAV >"$t/ru-orig/Data/npc_speech/074_000.wav"
printf RUWAV >"$t/ru-orig/Data/npc_speech/075_000.wav"
{
    printf 'lang=en\nmarker=Data/Maps.slf\n%s Data/Maps.slf\n' \
        "$(sha256sum <"$t/en-switch/Data/MAPS.SLF" | cut -d' ' -f1)"
    printf '%s Data/npc_speech/074_000.wav\n' "$(printf ENWAV | sha256sum | cut -d' ' -f1)"
} >"$t/lang-switch/en.sha256"
for n in 074 075; do
    printf '%s Data/NPC_SPEECH/%s_000.WAV\n' "$(printf RUWAV | sha256sum | cut -d' ' -f1)" "$n"
done >>"$t/lang-switch/ru.sha256"
mkdir -p "$t/lang-switch-new"
cp "$t/lang-switch/en.sha256" "$t/lang-switch-new/"
mkdir -p "$t/lang-switch-mod"
sed '/074_000.wav/d' "$t/lang-switch/en.sha256" >"$t/lang-switch-mod/en.sha256"
printf '#!/bin/sh\nexit 1\n' >"$t/badbin"
for receipt in current legacy modded; do
    PS=$t/ps-$receipt; GS=$PS/game
    set -- --no-mods
    if [ "$receipt" = modded ]; then
        set -- --mod "sci-test=$t/SCI-TEST.zip"
    fi
    $I --original "$t/ru-orig" --lang-manifests "$t/lang-switch" --lang ru --prefix "$PS" \
        "$@" --no-launcher >"$t/ls-ru-$receipt" 2>&1; rc=$?
    check "H-10a $receipt: RU archive and loose speech installed" \
        "[ $rc = 0 ] && grep -q 'ru=verified' $t/ls-ru-$receipt && [ -n \"\$(find $GS/Data -iname russian.slf)\" ] && [ -f $GS/Data/npc_speech/073_000.wav ]"
    speech_dir=$(find "$GS/Data" -iname 075_000.wav -exec dirname {} \;)
    custom_file=$(find "$speech_dir" -iname 075_000.wav)
    printf CUSTOM >"$custom_file"
    printf RUWAV >"$speech_dir/custom.wav"
    mkdir -p "$GS/Profiles/UserProfile_JA2AR/SavedGames-ru"
    printf SAVE >"$GS/Profiles/UserProfile_JA2AR/SavedGames-ru/QuickSave.sav"
    switch_manifests=$t/lang-switch-new  # the recorded hashes survive loss of the old manifest
    if [ "$receipt" = legacy ]; then
        printf '{"lang": "ru", "mods": []}\n' >"$PS/.ja2n-install.json"
        printf CUSTOMSLF >"$GS/Data/RUSSIAN.SLF"
        switch_manifests=$t/lang-switch
    elif [ "$receipt" = modded ]; then
        switch_manifests=$t/lang-switch-mod  # EN speech comes from the loose base copy
    else
        $I --original "$t/en-switch" --lang-manifests "$switch_manifests" --lang en --prefix "$PS" \
            "$@" --no-launcher --update --binary "$t/badbin" >"$t/ls-failed" 2>&1; rc=$?
        check "H-10a: failed self-test keeps obsolete RU files and the old receipt for retry" \
            "[ $rc = 1 ] && [ -f $GS/Data/RUSSIAN.SLF ] && [ -f $GS/Data/npc_speech/073_000.wav ] && grep -q '\"lang\": \"ru\"' $PS/.ja2n-install.json"
    fi
    $I --original "$t/en-switch" --lang-manifests "$switch_manifests" --lang en --prefix "$PS" \
        "$@" --no-launcher --update --dry-run >"$t/ls-dry-$receipt" 2>&1; rc=$?
    check "H-10a $receipt: dry run reports obsolete speech and retains files" \
        "[ $rc = 0 ] && grep -qi 'remove .*073_000.wav' $t/ls-dry-$receipt && [ -f $GS/Data/npc_speech/073_000.wav ] && grep -q '\"lang\": \"ru\"' $PS/.ja2n-install.json"
    $I --original "$t/en-switch" --lang-manifests "$switch_manifests" --lang en --prefix "$PS" \
        "$@" --no-launcher --update >"$t/ls-en-$receipt" 2>&1; rc=$?
    check "H-10a $receipt: EN base and shared speech path, obsolete RU speech removed" \
        "[ $rc = 0 ] && grep -q 'en=verified' $t/ls-en-$receipt && grep -q '\"lang\": \"en\"' $PS/.ja2n-install.json && [ -x $PS/bin/ja2-en ] && cmp -s $GS/Data/Maps.slf $t/en-switch/Data/MAPS.SLF && [ \"\$(find $GS/Data -iname 074_000.wav -exec cat {} \\;)\" = ENWAV ] && [ ! -e $GS/Data/npc_speech/073_000.wav ]"
    check "H-10a $receipt: modified and unmanaged loose speech and RU save survive" \
        "[ \"\$(find $GS/Data -iname 075_000.wav -exec cat {} \\;)\" = CUSTOM ] && [ \"\$(cat $speech_dir/custom.wav)\" = RUWAV ] && [ \"\$(cat $GS/Profiles/UserProfile_JA2AR/SavedGames-ru/QuickSave.sav)\" = SAVE ]"
done
check "H-10a: matching RU archive removed and modified RU archive retained" \
    "[ ! -e $t/ps-current/game/Data/RUSSIAN.SLF ] && [ \"\$(cat $t/ps-legacy/game/Data/RUSSIAN.SLF)\" = CUSTOMSLF ]"

# H-10b: two verified packs in the same original, with shared and exclusive files.
mixed=$t/mixed/Data
mkdir -p "$mixed/NPC_Speech" "$mixed/Tilecache" "$t/lang-mixed" "$t/manifests-mixed"
cp "$t/orig/Jagged Alliance 2 Gold/DATA/"* "$mixed/"
printf BASE >"$mixed/Tilecache/BaseOnly.jsd"
printf SHARED >"$mixed/NPC_Speech/Shared.wav"
printf UNMANAGED >"$mixed/NPC_Speech/Unmanaged.wav"
printf GERMAN >"$mixed/GERMAN.SLF"
printf RUSSIAN >"$mixed/RUSSIAN.SLF"
printf DE >"$mixed/NPC_Speech/de.WAV"
printf RU >"$mixed/NPC_Speech/ru.WAV"
sed '1s|^{|{"optional": ["Data/Tilecache/BaseOnly.jsd"], |' "$t/manifests/base-test.json" >"$t/manifests-mixed/base-test.json"
for lang in de ru; do
    case "$lang" in
        de) archive=GERMAN.SLF; base_asset=AMBIENT.SLF ;;
        ru) archive=RUSSIAN.SLF; base_asset=Tilecache/BaseOnly.jsd ;;
    esac
    {
        printf 'lang=%s\nmarker=data/%s\n' "$lang" "$archive"
        for rel in "$archive" "$base_asset" "NPC_Speech/$lang.WAV" NPC_Speech/Shared.wav; do
            lower=$(printf '%s' "$rel" | tr '[:upper:]' '[:lower:]')
            printf '%s data/%s\n' "$(sha256sum <"$mixed/$rel" | cut -d' ' -f1)" "$lower"
        done
    } >"$t/lang-mixed/$lang.sha256"
done
for lang in de ru auto; do
    pm=$t/pm-$lang; data=$pm/game/Data
    $I --original "$t/mixed" --manifests "$t/manifests-mixed" --lang-manifests "$t/lang-mixed" \
        --lang "$lang" --prefix "$pm" --no-mods --no-launcher >"$t/lm-$lang" 2>&1; rc=$?
    check "H-10b $lang: both packs and base verified, required and optional base files kept" \
        "[ $rc = 0 ] && grep -q 'de=verified ru=verified' $t/lm-$lang && grep -q 'test-1: all 3 files verified' $t/lm-$lang && cmp -s $mixed/AMBIENT.SLF $data/Ambient.slf && cmp -s $mixed/Tilecache/BaseOnly.jsd $data/Tilecache/BaseOnly.jsd && cmp -s $mixed/NPC_Speech/Unmanaged.wav $data/NPC_Speech/Unmanaged.wav"
    case "$lang" in
        de) selected=GERMAN.SLF; skipped=RUSSIAN.SLF; other=ru ;;
        ru) selected=RUSSIAN.SLF; skipped=GERMAN.SLF; other=de ;;
        auto)
            check "H-10b auto: fallback selects EN and omits both packs' exclusive files" \
                "[ -x $pm/bin/ja2-en ] && [ -z \"\$(find $data -type f \( -iname german.slf -o -iname russian.slf -o -iname de.wav -o -iname ru.wav \))\" ]"
            continue ;;
    esac
    check "H-10b $lang: selected archive, selected speech and shared speech kept byte-for-byte" \
        "[ -x $pm/bin/ja2-$lang ] && cmp -s $mixed/$selected $data/$selected && cmp -s $mixed/NPC_Speech/$lang.WAV $data/NPC_Speech/$lang.WAV && cmp -s $mixed/NPC_Speech/Shared.wav $data/NPC_Speech/Shared.wav"
    check "H-10b $lang: deselected archive and speech omitted" \
        "[ -z \"\$(find $data -type f \( -iname $skipped -o -iname $other.wav \))\" ]"
done

# H-10d: use the same mixed original with a mod that overrides loose base speech.
mod=$t/stage/SCI-TEST
mkdir -p "$mod/Data/npc_speech"
printf MOD >"$mod/Data/npc_speech/unmanaged.WAV"
cp "$t/manifests/components.json" "$t/manifests-mixed/"
for lang in de ru; do
    case "$lang" in
        de) selected=GERMAN.SLF; skipped=RUSSIAN.SLF; other=ru ;;
        ru) selected=RUSSIAN.SLF; skipped=GERMAN.SLF; other=de ;;
    esac
    pm=$t/pm-mod-$lang; data=$pm/game/Data
    $I --original "$t/mixed" --manifests "$t/manifests-mixed" --lang-manifests "$t/lang-mixed" \
        --lang "$lang" --prefix "$pm" --mod "sci-test=$mod" --no-launcher >"$t/lm-mod-$lang" 2>&1; rc=$?
    check "H-10d $lang: mod installed, both packs and base verified, required and optional base files kept" \
        '[ "$rc" = 0 ] && [ -f "$pm/game/Data-AR/x.txt" ] && grep -q "de=verified ru=verified" "$t/lm-mod-$lang" &&
         grep -q "test-1: all 3 files verified" "$t/lm-mod-$lang" &&
         cmp -s "$mixed/AMBIENT.SLF" "$data/Ambient.slf" &&
         cmp -s "$mixed/Tilecache/BaseOnly.jsd" "$(find "$data" -ipath "*/tilecache/baseonly.jsd")"'
    check "H-10d $lang: selected archive, selected speech and shared speech match the source" \
        '[ -x "$pm/bin/ja2-$lang" ] && cmp -s "$mixed/$selected" "$(find "$data" -iname "$selected")" &&
         cmp -s "$mixed/NPC_Speech/$lang.WAV" "$data/npc_speech/$lang.wav" &&
         cmp -s "$mixed/NPC_Speech/Shared.wav" "$data/npc_speech/shared.wav"'
    check "H-10d $lang: deselected archive and speech omitted" \
        '[ -z "$(find "$data" \( -iname "$skipped" -o -iname "$other.wav" \))" ]'
    check "H-10d $lang: mod speech wins over the case-insensitive loose original path" \
        '[ "$(find "$data" -type f -iname unmanaged.wav -exec cat {} +)" = MOD ] &&
         [ ! -e "$data/NPC_Speech" ]'
done

printf EXTRA >>"$mixed/DATA.SLF"
data=$t/pm-force/game/Data
$I --original "$t/mixed" --manifests "$t/manifests-mixed" --lang-manifests "$t/lang-mixed" \
    --lang en --prefix "$t/pm-force" --no-mods --no-launcher --force >"$t/lm-force" 2>&1; rc=$?
check "H-10b --force: archive fallback keeps shared base files and skips the deselected packs" \
    "[ $rc = 0 ] && grep -q 'continuing with unverified base files' $t/lm-force && cmp -s $mixed/AMBIENT.SLF $data/AMBIENT.SLF && cmp -s $mixed/Tilecache/BaseOnly.jsd $data/Tilecache/BaseOnly.jsd && [ -z \"\$(find $data -type f \( -iname german.slf -o -iname russian.slf -o -iname de.wav -o -iname ru.wav \))\" ]"

# H-10c: a flat RU overlay in the Wildfire root, beside the English Classic DLC.
wildfire=$W/Data
classic="$W/Jagged Alliance 2 Classic/Data"
mkdir -p "$wildfire/NPC_Speech" "$classic/NPC_Speech" "$t/lang-wildfire"
printf RUARCHIVE >"$wildfire/RUSSIAN.SLF"
printf RUMAPS >"$wildfire/Maps.slf"
printf RUSPEECH >"$wildfire/NPC_Speech/073_000.WAV"
printf WFDATA >"$wildfire/Data.slf"
printf WFARCHIVE >"$wildfire/WildfireOnly.slf"
printf WFSPEECH >"$wildfire/NPC_Speech/wildfire.wav"
printf CLASSICSPEECH >"$classic/NPC_Speech/classic.wav"
{
    printf 'lang=ru\nmarker=Data/Russian.slf\n'
    for rel in RUSSIAN.SLF Maps.slf NPC_Speech/073_000.WAV; do
        printf '%s Data/%s\n' "$(sha256sum <"$wildfire/$rel" | cut -d' ' -f1)" "$rel"
    done
} >"$t/lang-wildfire/ru.sha256"
pw=$t/p-wildfire-ru; data=$pw/game/Data
$I --original "$W" --lang-manifests "$t/lang-wildfire" --lang ru --prefix "$pw" \
    --no-mods --no-launcher >"$t/l-wildfire-ru" 2>&1; rc=$?
check "H-10c: Wildfire root RU pack and Classic DLC verified" \
    '[ "$rc" = 0 ] && grep -q "ru=verified" "$t/l-wildfire-ru" && grep -q "test-1: all 3 files verified" "$t/l-wildfire-ru" && [ -x "$pw/bin/ja2-ru" ]'
check "H-10c: verified RU archive, replacement maps and loose speech installed byte-for-byte" \
    'cmp -s "$wildfire/RUSSIAN.SLF" "$data/RUSSIAN.SLF" && cmp -s "$wildfire/Maps.slf" "$data/Maps.slf" && cmp -s "$wildfire/NPC_Speech/073_000.WAV" "$data/NPC_Speech/073_000.WAV"'
check "H-10c: Classic DLC archive and loose files kept, foreign Wildfire archive and speech excluded" \
    'cmp -s "$classic/DATA.SLF" "$data/Data.slf" && cmp -s "$classic/NPC_Speech/classic.wav" "$data/NPC_Speech/classic.wav" &&
     [ -z "$(find "$pw/game" \( -iname WildfireOnly.slf -o -iname wildfire.wav \))" ]'

# H-10e: discover the same fixture through the GOG Games search path.
gog_home=$t/h-wildfire
gog_root="$gog_home/GOG Games/${W##*/}"
mkdir -p "${gog_root%/*}" && cp -R "$W" "$gog_root" || exit 1
for lang in auto en; do
    pw=$t/p-wildfire-detect-$lang; data=$pw/game/Data; log=$t/l-wildfire-detect-$lang
    HOME="$gog_home" $I --lang-manifests "$t/lang-wildfire" --lang "$lang" --prefix "$pw" \
        --no-mods --no-launcher >"$log" 2>&1; rc=$?
    check "H-10e $lang: Classic DLC discovered and RU pack verified" \
        '[ "$rc" = 0 ] && grep -Fq "found an install at $gog_root/Jagged Alliance 2 Classic (the Classic DLC of a Wildfire install, D-042)" "$log" &&
         grep -Fq "test-1: all 3 files verified" "$log" && grep -Fq "ru=verified" "$log"'
    case "$lang" in
        auto)
            check "H-10e auto: selects Wildfire RU and copies its archive, maps and speech" \
                '[ -x "$pw/bin/ja2-ru" ] && grep -Fq "language ru: using verified pack at $gog_root (" "$log" &&
                 cmp -s "$wildfire/RUSSIAN.SLF" "$data/RUSSIAN.SLF" && cmp -s "$wildfire/Maps.slf" "$data/Maps.slf" &&
                 cmp -s "$wildfire/NPC_Speech/073_000.WAV" "$data/NPC_Speech/073_000.WAV"'
            ;;
        en)
            check "H-10e en: keeps Classic maps and omits the RU archive and speech" \
                '[ -x "$pw/bin/ja2-en" ] && cmp -s "$classic/MAPS.SLF" "$data/Maps.slf" &&
                 [ -z "$(find "$data" \( -iname Russian.slf -o -iname 073_000.wav \))" ]'
            ;;
    esac
done

printf TAMPERED >"$wildfire/NPC_Speech/073_000.WAV"
$I --original "$W" --lang-manifests "$t/lang-wildfire" --lang ru --prefix "$t/p-wildfire-bad" \
    --no-mods --no-launcher >"$t/l-wildfire-bad" 2>&1; rc=$?
check "H-10c: tampered Wildfire root RU speech rejected before installation" \
    '[ "$rc" = 4 ] && grep -q "ru=mismatch" "$t/l-wildfire-bad" && [ ! -e "$t/p-wildfire-bad/game" ]'

# H-14-Vis-F2: --lang ru over a mod, out of the box. The mod's own Data layer (mod casing) must not
# shadow the verified set (a), scripts/<Lang>.undergroundsectornames.lua aliases must exist in every
# mod Script layer (b), the GOG language slf's missing MP title text gets its loose alias (c), and
# vfs_config mounts the language slf as a library, prepended to PROFILE_SlfLibs (d, F3 pattern).
python3 - "$t" <<'PY'
import hashlib, os, struct, sys, zipfile
t = sys.argv[1]
h = lambda b: hashlib.sha256(b).hexdigest()

def w(p, b):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(b)

def mk_slf(entries, version):  # minimal SLF with the REAL 532-byte LIBHEADER layout (slf_test.cpp)
    # sLibName[256] sPathToLibrary[256] iEntries u32 iUsed u32 iSort u16 iVersion u16 fSubdirs u8 pad[3] iReserved u32
    hdr = b'russian\\'.ljust(512, b'\x00') + struct.pack('<iiHH', len(entries), len(entries), 0, version) + b'\x00' * 8
    stride = 280 if version >= 0x200 else 276  # v1 276 / v2.0 280 with trailing CRC32 (H-14-Vis-F1)
    blob, dire, off = b'', b'', len(hdr)
    for name, data in entries:
        e = struct.pack('<256sIIB', name.encode(), off, len(data), 0)  # state 0 = FILE_OK
        dire += e + b'\x00' * (stride - len(e))
        blob += data; off += len(data)
    return hdr + blob + dire

ru_slf = mk_slf([(r'russian\titletext_russian.sti', b'TITLETEXT_RU'), (r'russian\other.sti', b'XXXXXXXXX')], 0x200)
w(t + '/v1.slf', mk_slf([(r'russian\plain.sti', b'V1OK')], 0x100))
orig = os.path.join(t, 'ru2', 'Jagged Alliance 2 Gold', 'DATA')
for n in ('Ambient.slf', 'Data.slf', 'Maps.slf'):  # the English base files the base manifest verifies
    w(orig + '/' + n.upper(), open(os.path.join(t, 'orig', 'Jagged Alliance 2 Gold', 'DATA', n.upper()), 'rb').read())
w(orig + '/FONTS.SLF', mk_slf([(r'fonts\LARGEFONT1.STI', b'BUKA-LARGE'), (r'fonts\smallfont1.sti', b'BUKA-SMALL')], 0x100))  # F9(e): a REAL v1 SLF, the set's font library
w(orig + '/RUSSIAN.SLF', ru_slf)
w(orig + '/npc_speech/073_000.wav', b'RUWAV')
os.makedirs(t + '/lang-ru3', exist_ok=True)
open(t + '/lang-ru3/ru.sha256', 'w').write('lang=ru\nmarker=Data/RUSSIAN.SLF\n%s Data/RUSSIAN.SLF\n%s Data/FONTS.SLF\n%s Data/npc_speech/073_000.wav\n'
    % (h(ru_slf), h(open(orig + '/FONTS.SLF', 'rb').read()), h(b'RUWAV')))
with zipfile.ZipFile(t + '/SCI-RU.zip', 'w') as z:
    z.writestr('SCI-TEST/Data-AR/x.txt', 'ar')                                   # root marker
    z.writestr('SCI-TEST/Data/Fonts.slf', 'MODFONTS-EN')                         # (a) mod twin, other case
    z.writestr('SCI-TEST/Data/Fonts/LARGEFONT1.STI', 'SCI-LARGE')                # (e) F9: loose twin, name in the set's FONTS.SLF -> deleted
    z.writestr('SCI-TEST/Data/Fonts/smallfont1.sti', 'SCI-SMALL')                # (e) F9: loose twin, other case -> deleted
    z.writestr('SCI-TEST/Data/Fonts/MODONLY.STI', 'SCI-MODONLY')                 # (e) F9: mod-only font, no SLF entry -> stays loose
    z.writestr('SCI-TEST/Data/npc_speech/073_000.WAV', 'ENWAV')                  # (a) loose twin, other case
    z.writestr('SCI-TEST/Data/Scripts/undergroundsectornames.lua', '-- plain')
    z.writestr('SCI-TEST/Data/Scripts/russian.undergroundsectornames.lua', '-- wrong case twin')  # must not suppress the exact-case alias
    z.writestr('SCI-TEST/Data-1.13/Scripts/undergroundsectornames.lua', '-- plain 113')
    # the mod ships vfs_config.ini; the preset switches Ja2.ini to vfs_config.AR.ini AFTER assembly ->
    # the fixups must run after the preset, or the language library never mounts (round-3 gate finding)
    z.writestr('SCI-TEST/Ja2.ini', '[Ja2 Settings]\r\nVFS_CONFIG_INI = vfs_config.ini\r\n')
    z.writestr('SCI-TEST/vfs_config.ini', '[vfs]\r\n')
    z.writestr('SCI-TEST/vfs_config.AR.ini', '[PROFILE_SlfLibs]\r\nLOCATIONS = Fonts\r\n[LOC_Fonts]\r\nPATH = Data/Fonts.slf\r\n')
open(t + '/preset-f2', 'w').write(open(t + '/preset').read() + 'Ja2.ini [Ja2 Settings] VFS_CONFIG_INI = vfs_config.AR.ini\n')
PY
$I --original "$t/ru2" --lang-manifests "$t/lang-ru3" --lang ru --prefix "$t/pf2" --mod "sci-test=$t/SCI-RU.zip" --no-launcher --input keyboard --force --preset "$t/preset-f2" >"$t/lf1" 2>&1; rc=$?
GF=$t/pf2/game
setsum=$(md5sum < "$t/ru2/Jagged Alliance 2 Gold/DATA/FONTS.SLF" | cut -d' ' -f1)  # spaced path: compare via md5, not cmp
check "F2 install rc 0, ru verified, fixups logged" "[ $rc = 0 ] && grep -q 'ru=verified' $t/lf1 && grep -q 'H-14-Vis-F2' $t/lf1"
check "F2(a): the verified set overwrites the mod's case-split twins (Fonts.slf, 073_000.WAV)" \
  "fl=\$(find $GF -iname fonts.slf); [ \"\$(printf '%s\n' \"\$fl\" | wc -l)\" = 1 ] && [ \"\$(md5sum < \$fl | cut -d' ' -f1)\" = $setsum ] && [ \"\$(cat $GF/Data/npc_speech/073_000.WAV)\" = RUWAV ] && [ \"\$(find $GF -iname 073_000.wav | wc -l)\" = 1 ]"
check "F9(e): loose Fonts twins the set's FONTS.SLF carries are DELETED (library wins); mod-only font stays, serving library carries the set's bytes" \
  "[ ! -e $GF/Data/Fonts/LARGEFONT1.STI ] && [ ! -e $GF/Data/Fonts/smallfont1.sti ] && [ \"\$(find $GF -iname 'largefont1.sti' -o -iname 'smallfont1.sti' | wc -l)\" = 0 ] && [ \"\$(cat $GF/Data/Fonts/MODONLY.STI)\" = SCI-MODONLY ] && [ \"\$(md5sum < \$fl | cut -d' ' -f1)\" = $setsum ]"
check "F2(b): Russian.undergroundsectornames.lua alias in every mod Script layer, exact case, = plain file" \
  "[ -f $GF/Data/Scripts/Russian.undergroundsectornames.lua ] && [ -f $GF/Data-1.13/Scripts/Russian.undergroundsectornames.lua ] && cmp -s $GF/Data/Scripts/Russian.undergroundsectornames.lua $GF/Data/Scripts/undergroundsectornames.lua && cmp -s $GF/Data-1.13/Scripts/Russian.undergroundsectornames.lua $GF/Data-1.13/Scripts/undergroundsectornames.lua && [ \"\$(find $GF -iname 'russian.undergroundsectornames.lua' | wc -l)\" = 3 ]"
check "F2(c): MP title alias Data/RUSSIAN/TITLETEXT_MP_RUSSIAN.STI extracted from the language slf" \
  "[ \"\$(cat $GF/Data/RUSSIAN/TITLETEXT_MP_RUSSIAN.STI)\" = TITLETEXT_RU ]"
check "F2(d): vfs_config mounts RUSSIAN.SLF as a library, prepended to PROFILE_SlfLibs" \
  "grep -q 'LOCATIONS = Russian, Fonts' $GF/vfs_config.AR.ini && grep -q 'PATH = Data/RUSSIAN.SLF' $GF/vfs_config.AR.ini && grep -q 'VFS_PATH = Russian.slf' $GF/vfs_config.AR.ini && grep -q 'OPTIONAL = True' $GF/vfs_config.AR.ini"
$I --original "$t/ru2" --lang-manifests "$t/lang-ru3" --lang ru --prefix "$t/pf2" --mod "sci-test=$t/SCI-RU.zip" --no-launcher --input keyboard --force --preset "$t/preset-f2" --update >"$t/lf2" 2>&1; rc=$?
check "F2 re-install (--update) stays idempotent: aliases not doubled, LOC_Russian not re-prepended" \
  "[ $rc = 0 ] && [ \"\$(find $GF -iname 'russian.undergroundsectornames.lua' | wc -l)\" = 3 ] && [ \"\$(grep -c Russian $GF/vfs_config.AR.ini)\" -gt 1 ] && [ \"\$(grep 'LOCATIONS = ' $GF/vfs_config.AR.ini | grep -c Russian)\" = 1 ]"
check "F9(e) idempotent: font twins stay gone on --update, mod-only font exactly once" \
  "[ \"\$(find $GF -iname 'largefont1.sti' -o -iname 'smallfont1.sti' | wc -l)\" = 0 ] && [ \"\$(find $GF -iname 'modonly.sti' | wc -l)\" = 1 ]"
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j
print(j.slf_extract(sys.argv[1], "plain.sti"), j.slf_extract(sys.argv[2], "titletext_mp_russian.sti"), j.slf_extract(sys.argv[2], "titletext_russian.sti"))' "$t/v1.slf" "$GF/Data/RUSSIAN.SLF" 2>&1)
check "slf_extract: v1 276-stride archive reads; v2 MP variant absent, non-MP present" "[ \"\$r\" = \"b'V1OK' None b'TITLETEXT_RU'\" ]"
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j; print(sorted(j.slf_names(sys.argv[1])))' "$GF/Data/Fonts.slf" 2>&1)
check "F9 slf_names: v1 archive lists its FILE_OK basenames lower-cased" "[ \"\$r\" = \"['largefont1.sti', 'smallfont1.sti']\" ]"

# v6.1 custom I.M.P. package: all 40 portraits incl. PortraitId 220 (shipped since 1.0.0), 7 STI per portrait
ids=$(grep -o '<PortraitId>[0-9]*</PortraitId>' "$repo/installer/custom_imp_faces/IMPPortraits_snippet.xml" | grep -o '[0-9]*' | sort -u)
n=$(printf '%s\n' "$ids" | grep -c .)
sti=$(find "$repo/installer/custom_imp_faces/IMPFaces" -type f -name '*.sti' | wc -l | tr -d ' ')
n220=$(find "$repo/installer/custom_imp_faces" -name '220.sti' | wc -l | tr -d ' ')
check "custom IMP v6.1: 280 STI, 40 snippet ids incl. 220 (7 files)" "[ \"$n\" = 40 ] && printf '%s\n' \"$ids\" | grep -qx 220 && [ \"$sti\" = 280 ] && [ \"$n220\" = 7 ]"
# $G is uninstalled earlier; the Russian profile still has Data/IMPFaces.
inst_sti=$(find "$ru_prefix/game/Data/IMPFaces" -type f -name '*.sti' | wc -l | tr -d ' ')
check "installer copies 40 faces into Data/IMPFaces incl. portrait 220" \
    'grep -q "imp-faces: installed 40 custom" "$t/l2" && [ "$inst_sti" -ge 280 ] && [ -f "$ru_prefix/game/Data/IMPFaces/BigFaces/220.sti" ] && grep -q "<PortraitId>220</PortraitId>" "$ru_prefix/game/Data/TableData/IMPPortraits.xml"'

# 1.0.1: loose base Data files (GOG keeps Data/Tilecache/*.sti, ShadeTables, Intro/*.SMK ... outside the .slf archives).
# They must land in game/Data; a mod file of the same path (any case) wins; junk and other languages' files stay out.
LO="$t/loose/Jagged Alliance 2 Gold"; cp -r "$t/orig" "$t/loose"
mkdir -p "$LO/DATA/TILECACHE" "$LO/DATA/ShadeTables" "$LO/DATA/Intro" "$LO/DATA/npc_speech"
printf HELI >"$LO/DATA/TILECACHE/HELI_SH.STI" && printf DIST >"$LO/DATA/ShadeTables/RGBDist.dat"
printf SMK >"$LO/DATA/Intro/PRAGUE.SMK" && printf BASEX >"$LO/DATA/X.TXT"
printf JUNK >"$LO/DATA/goggame-1207658696.ico" && printf JUNK >"$LO/DATA/webcache.zip" && printf JUNK >"$LO/DATA/._Maps.slf"
printf RUWAV >"$LO/DATA/npc_speech/073_000.WAV"   # also listed in the ru set: still the user's own loose file, installed
mkdir -p "$t/lang-lo" && printf 'lang=ru\nmarker=Data/Russian.slf\n%s Data/npc_speech/073_000.wav\n' "$(printf RUWAV | sha256sum | cut -c1-64)" >"$t/lang-lo/ru.sha256"
python3 - "$t" <<'PY'
import os, sys, zipfile
t = sys.argv[1]; arc = os.path.join(t, 'SCI-LOOSE.zip')
with zipfile.ZipFile(arc, 'w') as z:
    z.writestr('SCI-TEST/Data-AR/x.txt', 'ar')
    z.writestr('SCI-TEST/Data/x.txt', 'MODX')                    # same path as the loose base X.TXT, other case
    z.writestr('SCI-TEST/Data/TileCache/gen_blow.sti', 'MODBLOW')  # existing mod dir in another case
    z.writestr('SCI-TEST/Ja2.ini', '[Ja2 Settings]\r\n')
PY
$I --original "$t/loose" --prefix "$t/pl6" --lang-manifests "$t/lang-lo" --mod "sci-test=$t/SCI-LOOSE.zip" --force --no-launcher >"$t/ll1" 2>&1; rc=$?
LG=$t/pl6/game/Data
check "loose base files installed (Tilecache, ShadeTables, Intro) into the mod's existing dir case" "[ $rc = 0 ] && [ \"\$(cat $LG/TileCache/HELI_SH.STI)\" = HELI ] && [ ! -e $LG/TILECACHE ] && [ -f $LG/ShadeTables/RGBDist.dat ] && [ -f $LG/Intro/PRAGUE.SMK ] && grep -q '4 loose file' $t/ll1"
check "mod file wins over a loose base file of the same path in another case" "[ \"\$(cat $LG/x.txt)\" = MODX ] && [ ! -e $LG/X.TXT ] && [ \"\$(cat $LG/TileCache/gen_blow.sti)\" = MODBLOW ]"
check "junk (goggame*, webcache.zip, ._*) skipped; a loose file that a language set also lists is installed" "! ls $LG | grep -qi -e goggame -e webcache -e '^\\._' && [ -f $LG/npc_speech/073_000.WAV ]"
$I --original "$t/loose" --prefix "$t/pl6" --lang-manifests "$t/lang-lo" --mod "sci-test=$t/SCI-LOOSE.zip" --force --no-launcher --update >"$t/ll2" 2>&1; rc=$?
check "re-install (update) keeps a single copy, no case twins" "[ $rc = 0 ] && [ \"\$(find $LG -iname heli_sh.sti | wc -l)\" = 1 ] && [ \"\$(find $LG -iname x.txt | wc -l)\" = 1 ]"
r=$(cd "$repo/installer/lib" && python3 -B -c 'import sys, ja2n_install as j; print(j.copy_loose_base(sys.argv[1], sys.argv[2], dry=True))' "$LO" "$t/nowhere" 2>&1)
check "copy_loose_base dry run counts files without writing" "[ \"\$r\" = 5 ] && [ ! -e $t/nowhere ]"

# 1.0.1: dependency preflight -- a .7z mod archive without any 7-Zip tool fails up front with install hints (exit 3)
mkdir -p "$t/no7z" && for b in python3 sh; do ln -sf "$(command -v $b)" "$t/no7z/$b"; done
printf '7z' >"$t/fake.7z"
PATH="$t/no7z" python3 "$repo/installer/lib/ja2n_install.py" --manifests "$t/manifests" --lang-manifests "$t/lang" --binary "$t/fakebin" --original "$t/orig" --prefix "$t/pl7" --mod "sci-test=$t/fake.7z" --no-launcher --yes >"$t/ld1" 2>&1; rc=$?
check "missing 7-Zip for a .7z mod -> exit 3 with install hint, before any copy" "[ $rc = 3 ] && grep -q 'no 7-Zip tool' $t/ld1 && grep -q 'apt install 7zip' $t/ld1 && [ ! -e $t/pl7/game ]"
PATH="$t/no7z" python3 "$repo/installer/lib/ja2n_install.py" --manifests "$t/manifests" --lang-manifests "$t/lang" --gog-installer "$t/fake.7z" --prefix "$t/pl8" --no-mods --yes >"$t/ld2" 2>&1; rc=$?
check "--gog-installer without innoextract -> exit 3 with install hint" "[ $rc = 3 ] && grep -q 'needs innoextract' $t/ld2 && [ ! -e $t/pl8/game ]"
mkdir -p "$t/nopy" && ln -sf "$(command -v dirname)" "$t/nopy/dirname"
r=$(PATH="$t/nopy" /bin/sh "$repo/installer/ja2n-install" --help 2>&1); rc=$?
check "ja2n-install without python3 -> exit 3 naming python3" "[ $rc = 3 ] && printf '%s' \"\$r\" | grep -q 'python3 (3.8 or newer) is required'"

PYTHONPATH="$repo/installer/lib" python3 -B - "$t" <<'PY'
import configparser
import struct
import sys
from pathlib import Path

import ja2n_campaigns as campaigns

root = Path(sys.argv[1]) / "campaign-fixtures"
catalog = campaigns.load_catalog()


def fixture(name):
    path = root / name
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.suffix.lower() == ".slf":
        path.write_bytes(struct.pack("<256s256siiHH8x", path.name.encode(), b"", 0, 0, 0, 0x100))
    else:
        path.touch()


def mounts(campaign_id):
    config = configparser.ConfigParser(interpolation=None)
    config.read(campaigns.prepare_campaign(root, campaign_id, catalog), encoding="latin-1")
    profiles = config["vfs_config"]["PROFILES"].split(", ")
    return [(loc["PATH"], loc["TYPE"], loc["MOUNT_POINT"])
            for loc in (config[f"LOC_{name}"] for name in profiles[:-1])]


fixture("Data/DATA.SLF")
fixture("Data/AMBIENT.SLF")
fixture("Data/MAPS.SLF")
fixture("Data-1.13/Ja2_Options.INI")
for campaign_id, primary, alias in (
    ("tc-vengeance", "Data-Vengeance", "Data-VR"),
    ("tc-renegade-republic", "Data-renegade", "Data-RR"),
):
    for layer in (alias, primary):
        fixture(f"{layer}/Maps/A1.dat")
        status = next(item for item in campaigns.detect_installed(root, catalog)
                      if item["id"] == campaign_id)
        assert status["installed"], status["missing"]
        locations = mounts(campaign_id)
        assert (layer, "DIRECTORY", "") in locations
        assert sum(path in (primary, alias) for path, _, _ in locations) == 1

fixture("Data-NightOps/mApS.SlF")
fixture("Data-NightOps/BIGITEMS.SLF")
fixture("Data-NightOps/RADARMAPS.SLF")
locations = mounts("tc-night-ops")
vanilla = locations.index(("Data/MAPS.SLF", "LIBRARY", ""))
loose = locations.index(("Data-NightOps", "DIRECTORY", ""))
for archive in ("mApS.SlF", "BIGITEMS.SLF", "RADARMAPS.SLF"):
    assert vanilla < locations.index((f"Data-NightOps/{archive}", "LIBRARY", "")) < loose

fallback = "Data-SOG69/cAmPaIgNs/unfinished business"
own = "Data-SOG69/cAmPaIgNs/Vietnam SOG '69"
other = "Data-SOG69/cAmPaIgNs/Second Scenario"
fixture(f"{fallback}/A1.dat")
fixture(f"{own}/A1.DAT")
fixture("Data-SOG69/Maps/A1.dat")
fixture("Data-SOG69/cAmPaIgNs/Extras/README.txt")


def check_ub_maps(scenario=None):
    locations = mounts("ub-sog69")
    fallback_mount = (fallback, "DIRECTORY", "Maps")
    expected = [fallback_mount]
    if scenario is not None:
        expected.append((scenario, "DIRECTORY", "Maps"))
    assert [entry for entry in locations if entry[2] == "Maps"] == expected
    assert locations.index(fallback_mount) < locations.index(("Data-SOG69", "DIRECTORY", ""))


ub_status = next(item for item in campaigns.detect_installed(root, catalog, bin_dir=root)
                 if item["id"] == "ub-sog69")
assert not ub_status["installed"]
assert set(ub_status["missing"]) == {"ja2-ub", "Data-UB", "ja2-ub-en"}, ub_status["missing"]
try:
    mounts("ub-sog69")
except ValueError as exc:
    assert str(exc) == "Cannot prepare ub-sog69: missing required data: ja2-ub, Data-UB"
else:
    raise AssertionError("ub-sog69 preparation accepted missing UB base data")

fixture("Data-UB/FACES.SLF")
fixture("Data-UB/TILESETS.SLF")
fixture("Data-UB/Campaigns/Unfinished Business/MAPS.SLF")
ub_status = next(item for item in campaigns.detect_installed(root, catalog, bin_dir=root)
                 if item["id"] == "ub-sog69")
assert not ub_status["installed"] and ub_status["missing"] == ["ja2-ub-en"], ub_status["missing"]
fixture("ja2-ub")
(root / "ja2-ub").chmod(0o755)
ub_status = next(item for item in campaigns.detect_installed(root, catalog, bin_dir=root)
                 if item["id"] == "ub-sog69")
assert ub_status["installed"], ub_status["missing"]

check_ub_maps(own)
fixture(f"{other}/A1.dat")
check_ub_maps()
parent_config = root / "Campaign.ini"
parent_config.write_text("[CAMPAIGNS]\ncurrent campaign = second scenario\n", encoding="ascii")
check_ub_maps(other)
layer_config = root / "Data-SOG69/cAmPaIgN.iNi"
layer_config.write_text("[Campaigns]\nCurrent Campaign = vietnam sog '69\n", encoding="ascii")
check_ub_maps(own)
layer_config.write_text("[Campaigns]\nCurrent Campaign = absent scenario\n", encoding="ascii")
check_ub_maps()
PY
rc=$?
check "campaign aliases, mod archive priority, and case-insensitive UB map overlays" "[ $rc = 0 ]"

# v1.3.1 bug-audit regression suite: launcher_core_hpp, ja2n_install, ja2n_campaigns/ja2n-campaign, vim1s launch
cat >"$t/launcher_core_test.cpp" <<'CPP'
#include "ja2_launcher_core.hpp"
#include <cassert>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = ja2n_launcher::fs;

static std::string read_text(const fs::path& p) {
    return ja2n_launcher::detail::read_file(p);
}

static void write_text(const fs::path& p, const std::string& s) {
    fs::create_directories(p.parent_path());
    std::ofstream f(p, std::ios::binary);
    f << s;
    assert(bool(f));
}

int main(int argc, char** argv) {
    assert(argc >= 2);
    const std::string mode = argv[1];
    if (mode == "dropin") {
        assert(argc == 5);
        const auto res = ja2n_launcher::install_dropin_mods(argv[2], argv[3], argv[4]);
        assert(res.ok);
        assert(res.installed == 0);
        assert(res.message.find("Warning:") != std::string::npos);
        assert(res.message.find("SHA-256 mismatch") != std::string::npos);
        return 0;
    }
    if (mode == "read_runtime_prefs") {
        assert(argc == 3);
        const auto prefs = ja2n_launcher::load_launcher_prefs(argv[2]);
        assert(prefs.display_mode == "crt");
        assert(!prefs.sector_autosave);
        assert(prefs.rumble);
        return 0;
    }
    if (mode == "sync_prefs") {
        assert(argc == 3);
        const fs::path base(argv[2]);
        const fs::path missing_dir = base / "missing";
        fs::create_directories(missing_dir);
        ja2n_launcher::LauncherPrefs prefs;
        prefs.mute_unfocused = true;
        prefs.sector_autosave = false;
        prefs.rumble = false;
        prefs.display_mode = "integer";
        ja2n_launcher::sync_native_ini_prefs(missing_dir, prefs);
        ja2n_launcher::sync_native_ini_mute(missing_dir, true);
        ja2n_launcher::sync_native_ini_bool(missing_dir, "rumble", false);
        ja2n_launcher::sync_native_ini_display_mode(missing_dir, "crt");
        assert(!fs::exists(missing_dir / "Ja2.ini"));

        const fs::path sym_dir = base / "symlink";
        fs::create_directories(sym_dir);
        write_text(sym_dir / "real.ini", "[Native]\nmute_unfocused = 0\n");
        fs::create_symlink(sym_dir / "real.ini", sym_dir / "Ja2.ini");
        ja2n_launcher::sync_native_ini_prefs(sym_dir, prefs);
        ja2n_launcher::sync_native_ini_mute(sym_dir, true);
        ja2n_launcher::sync_native_ini_bool(sym_dir, "rumble", false);
        ja2n_launcher::sync_native_ini_display_mode(sym_dir, "crt");
        assert(read_text(sym_dir / "real.ini") == "[Native]\nmute_unfocused = 0\n");

        const fs::path reg_dir = base / "regular";
        write_text(reg_dir / "Ja2.ini", "[Native]\r\nmute_unfocused = 0\r\nsector_autosave = 0\r\n");
        ja2n_launcher::sync_native_ini_mute(reg_dir, true);
        const ja2n_launcher::IniFile updated(reg_dir / "Ja2.ini");
        assert(updated.get("Native", "mute_unfocused") == std::string("1"));
        assert(updated.get("Native", "sector_autosave") == std::string("0"));

        // Launcher choices overwrite conflicting Native keys in every display mode.
        for (const std::string mode : {"linear", "sharp", "integer", "crt"}) {
            prefs.display_mode = mode;
            prefs.sector_autosave = mode == "linear" || mode == "integer";
            prefs.rumble = !prefs.sector_autosave;
            ja2n_launcher::save_launcher_prefs(reg_dir, prefs);
            const auto loaded = ja2n_launcher::load_launcher_prefs(reg_dir);
            assert(loaded.display_mode == mode);
            assert(loaded.sector_autosave == prefs.sector_autosave);
            assert(loaded.rumble == prefs.rumble);
            write_text(reg_dir / "Ja2.ini", "[Native]\nmute_unfocused = 0\nsector_autosave = " +
                std::string(prefs.sector_autosave ? "0" : "1") + "\nrumble = " +
                std::string(prefs.rumble ? "0" : "1") + "\nfilter = " +
                std::string(mode == "sharp" || mode == "integer" ? "linear" : "nearest") +
                "\ninteger_scale = " + (mode == "integer" ? "0" : "1") +
                "\ncrt = " + (mode == "crt" ? "0" : "1") + "\n");
            ja2n_launcher::sync_native_ini_prefs(reg_dir, prefs);
            const ja2n_launcher::IniFile synced(reg_dir / "Ja2.ini");
            assert(synced.get("Native", "mute_unfocused") == std::string("1"));
            assert(synced.get("Native", "sector_autosave") == std::string(prefs.sector_autosave ? "1" : "0"));
            assert(synced.get("Native", "rumble") == std::string(prefs.rumble ? "1" : "0"));
            assert(synced.get("Native", "filter") == std::string(mode == "sharp" || mode == "integer" ? "nearest" : "linear"));
            assert(synced.get("Native", "integer_scale") == std::string(mode == "integer" ? "1" : "0"));
            assert(synced.get("Native", "crt") == std::string(mode == "crt" ? "1" : "0"));
            const auto unchanged_time = fs::last_write_time(reg_dir / "Ja2.ini") - std::chrono::seconds(10);
            fs::last_write_time(reg_dir / "Ja2.ini", unchanged_time);
            ja2n_launcher::sync_native_ini_display_mode(reg_dir, mode);
            assert(fs::last_write_time(reg_dir / "Ja2.ini") == unchanged_time);
            ja2n_launcher::sync_native_ini_bool(reg_dir, "sector_autosave", prefs.sector_autosave);
            ja2n_launcher::sync_native_ini_bool(reg_dir, "rumble", prefs.rumble);
            const ja2n_launcher::IniFile native(reg_dir / "Ja2.ini");
            assert(native.get("Native", "filter") == std::string(mode == "sharp" || mode == "integer" ? "nearest" : "linear"));
            assert(native.get("Native", "integer_scale") == std::string(mode == "integer" ? "1" : "0"));
            assert(native.get("Native", "crt") == std::string(mode == "crt" ? "1" : "0"));
            assert(native.get("Native", "sector_autosave") == std::string(prefs.sector_autosave ? "1" : "0"));
            assert(native.get("Native", "rumble") == std::string(prefs.rumble ? "1" : "0"));
            const auto before = read_text(reg_dir / "Ja2.ini");
            ja2n_launcher::sync_native_ini_prefs(reg_dir, prefs);
            assert(read_text(reg_dir / "Ja2.ini") == before);
            fs::remove(reg_dir / ".ja2n-launcher.ini");
            const auto fallback = ja2n_launcher::load_launcher_prefs(reg_dir);
            assert(fallback.display_mode == mode);
            assert(fallback.sector_autosave == prefs.sector_autosave);
            assert(fallback.rumble == prefs.rumble);
        }
        // Leave a C++-written preference file for the Python interoperability checks.
        ja2n_launcher::save_launcher_prefs(reg_dir, prefs);
        const fs::path seed_dir = base / "seed";
        write_text(seed_dir / "Ja2.ini", "[Native]\n");
        ja2n_launcher::sync_native_ini_prefs(seed_dir, prefs);
        const ja2n_launcher::IniFile seeded(seed_dir / "Ja2.ini");
        assert(seeded.get("Native", "mute_unfocused") == std::string("1"));
        assert(seeded.get("Native", "sector_autosave") == std::string("0"));
        assert(seeded.get("Native", "rumble") == std::string("1"));
        assert(seeded.get("Native", "filter") == std::string("linear"));
        assert(seeded.get("Native", "integer_scale") == std::string("0"));
        assert(seeded.get("Native", "crt") == std::string("1"));
        return 0;
    }
    if (mode == "artillery_and_de") {
        assert(argc == 5);
        const fs::path root(argv[2]);
        const fs::path bin(argv[3]);
        const fs::path manifest(argv[4]);
        const auto catalog = ja2n_launcher::load_catalog(root, bin, manifest);
        const fs::path profile_skills = root / "Profiles/UserProfile_JA2AR_AI/Skills_Settings.INI";

        // Preparation honors explicit prefs, saved launcher choices, then Native fallbacks.
        ja2n_launcher::LauncherPrefs launch_prefs;
        launch_prefs.mute_unfocused = true;
        launch_prefs.sector_autosave = false;
        launch_prefs.rumble = false;
        launch_prefs.display_mode = "integer";
        for (int source = 0; source < 3; ++source) {
            write_text(root / "Ja2.ini", source == 2
                ? "[Native]\nmute_unfocused = 1\nsector_autosave = 0\nrumble = 0\nfilter = nearest\ninteger_scale = 1\ncrt = 0\n"
                : "[Native]\nmute_unfocused = 0\nsector_autosave = 1\nrumble = 1\nfilter = linear\ninteger_scale = 0\ncrt = 1\n");
            fs::remove(root / ".ja2n-launcher.ini");
            if (source == 1) ja2n_launcher::save_launcher_prefs(root, launch_prefs);
            ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "full",
                                           source == 0 ? &launch_prefs : nullptr);
            const ja2n_launcher::IniFile prepared(root / "Ja2.ini");
            assert(prepared.get("Native", "mute_unfocused") == std::string("1"));
            assert(prepared.get("Native", "sector_autosave") == std::string("0"));
            assert(prepared.get("Native", "rumble") == std::string("0"));
            assert(prepared.get("Native", "filter") == std::string("nearest"));
            assert(prepared.get("Native", "integer_scale") == std::string("1"));
            assert(prepared.get("Native", "crt") == std::string("0"));
        }

        // 1. Full sets mortars = 4 (not 5).
        ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "full");
        {
            const ja2n_launcher::IniFile skills(profile_skills);
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == std::string("4"));
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY") == std::string("TRUE"));
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY") == std::string("60"));
        }

        // 2. Missing Data-PlusAI/Skills_Settings.INI still writes the 7 artillery keys.
        const fs::path ai_skills = root / "Data-PlusAI/Skills_Settings.INI";
        fs::remove(ai_skills);
        fs::remove(profile_skills);
        fs::remove(root / "Profiles/UserProfile_JA2AR_AI/.ja2n-plusai-skills.ini");
        ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "balanced");
        {
            ja2n_launcher::IniFile skills(profile_skills);
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == std::string("2"));
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY") == std::string("FALSE"));
            skills.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS", "3");
            skills.save();
        }
        // User custom mortar=3 survives Balanced -> Full -> Balanced while frequency transitions 240->60->240.
        ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "full");
        {
            const ja2n_launcher::IniFile skills(profile_skills);
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == std::string("3"));
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY") == std::string("60"));
        }
        ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "balanced");
        {
            const ja2n_launcher::IniFile skills(profile_skills);
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == std::string("3"));
            assert(skills.get("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY") == std::string("240"));
        }

        // 3. Key retirement when Data-PlusAI/Skills_Settings.INI is removed.
        write_text(ai_skills, "[Custom]\r\nEXTRA_AI_OPT = 77\r\n");
        ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "balanced");
        assert(ja2n_launcher::IniFile(profile_skills).get("Custom", "EXTRA_AI_OPT") == std::string("77"));
        fs::remove(ai_skills);
        ja2n_launcher::prepare_campaign(root, "arulco-revisited", catalog, true, "balanced");
        assert(!ja2n_launcher::IniFile(profile_skills).get("Custom", "EXTRA_AI_OPT").has_value());

        // 4. Localized SavedGames-de count + stamped vs unstamped .ngp discovery.
        const fs::path de_dir = root / "Profiles/UserProfile_JA2AR_AI/SavedGames-de";
        const fs::path sav = de_dir / "SaveGame01.sav";
        write_text(sav, "SAVE-DE");
        const auto stamp = ja2n_launcher::detail::save_stamp(sav);
        assert(!stamp.empty());
        const std::string body =
            "format=1\n"
            "campaign=arulco-revisited\n"
            "completed=\n"
            "run=1\n"
            "items=0000000000000000\n"
            "money=12000\n"
            "merc id=0 status=alive imp=0 rpc=0 level=1 stats=80,80,80,80,80,80,80,80,80,80,80\n";
        write_text(de_dir / "SaveGame01.sav.ngp",
                   "# save=" + stamp + "\n# campaign=arulco-revisited\n# save_name=DeRun\n# day=2\n" + body);
        write_text(de_dir / "Unstamped.sav.ngp", "# campaign=arulco-revisited\n" + body);
        assert(ja2n_launcher::count_campaign_saves(root, "Profiles/UserProfile_JA2AR", true, "de") == 1);
        const auto status = ja2n_launcher::load_status(root, bin, "de", manifest);
        bool saw_ar = false;
        for (const auto& c : status.campaigns)
            if (c.id == "arulco-revisited") { assert(c.save_count == 1); saw_ar = true; }
        assert(saw_ar);
        bool saw_stamped = false, saw_unstamped = false;
        for (const auto& co : status.carryovers) {
            if (co.path.find("SaveGame01.sav.ngp") != std::string::npos) saw_stamped = true;
            if (co.path.find("Unstamped.sav.ngp") != std::string::npos) saw_unstamped = true;
        }
        assert(saw_stamped && !saw_unstamped);

        // 4b. Cross-language discovery: SavedGames-de sidecar appears under lang="en" too.
        const auto en_status = ja2n_launcher::load_status(root, bin, "en", manifest);
        bool saw_de_under_en = false;
        for (const auto& co : en_status.carryovers) {
            if (co.path.find("SaveGame01.sav.ngp") != std::string::npos) saw_de_under_en = true;
        }
        assert(saw_de_under_en);
        return 0;
    }
    if (mode == "trailing_slash_dropin") {
        assert(argc == 3);
        const fs::path prefix(argv[2]);
        assert(ja2n_launcher::fs::current_path() == ja2n_launcher::detail::normalized_dir(prefix / "game"));
        const std::string trailing_bin = (prefix / "bin").u8string() + "/";
        const auto res = ja2n_launcher::install_dropin_mods(".", trailing_bin, {});
        assert(res.ok);
        assert(res.installed == 1);
        return 0;
    }
    return 2;
}
CPP
${CXX:-c++} -std=c++17 -O1 -I"$repo/installer" "$t/launcher_core_test.cpp" -pthread -o "$t/core_test" >"$t/cbuild.log" 2>&1
check "launcher_core_test harness builds" "[ $? = 0 ]"

# 1a. C++ install_dropin_mods captures stderr SHA-256 mismatch without counting as installed
mkdir -p "$t/dropin-warn/Mods"
printf 'not-a-real-archive\n' >"$t/dropin-warn/Mods/uc_ub_113.7z"
"$t/core_test" dropin "$t/dropin-warn" "$t/bin" "$repo/installer/ja2n-campaign" >"$t/cdropin" 2>&1
check "C++ install_dropin_mods surfaces SHA-256 mismatch warning without incrementing count" "[ $? = 0 ]"

# 1c. C++ install_dropin_mods handles game_dir="." and trailing-slash bin_dir
mkdir -p "$t/dropin-slash/Mods" "$t/dropin-slash/bin" "$t/dropin-slash/game" "$t/dropin-slash/installer"
printf 'zip' >"$t/dropin-slash/Mods/custom_uc.zip"
cat >"$t/dropin-slash/installer/ja2n-campaign" <<'PY'
#!/usr/bin/env python3
print("tc-urban-chaos")
PY
chmod +x "$t/dropin-slash/installer/ja2n-campaign"
(cd "$t/dropin-slash/game" && "$t/core_test" trailing_slash_dropin "$t/dropin-slash") >"$t/cslash" 2>&1
check "C++ install_dropin_mods resolves prefix/Mods and prefix/installer with game_dir='.' and trailing slash" "[ $? = 0 ]"

# 4. C++ sync_native_ini_prefs / sync_native_ini_mute missing/symlink/preserve checks
"$t/core_test" sync_prefs "$t/sync-prefs" >"$t/csync" 2>&1
check "C++ runtime prefs round-trip, Native fallback/seeding, explicit sync, missing/symlink guards" "[ $? = 0 ]"

# 6 & 7 (C++ side): Artillery mortars=4, missing Skills_Settings.INI, custom override, retirement, SavedGames-de
mkdir -p "$t/cpp-artillery/Data" "$t/cpp-artillery/Data-1.13" "$t/cpp-artillery/Data-AR" "$t/cpp-artillery/Data-PlusAI"
for f in DATA.SLF MAPS.SLF AMBIENT.SLF; do printf '%s' "$f" >"$t/cpp-artillery/Data/$f"; done
printf '[Strategic Progress Settings]\r\n' >"$t/cpp-artillery/Data-1.13/Ja2_Options.INI"
printf '[Ja2]\r\n' >"$t/cpp-artillery/Data-AR/ar.ini"
printf '[Ja2 Options]\r\n' >"$t/cpp-artillery/Data-PlusAI/Ja2_Options.INI"
printf '[Radio Operator]\r\nRADIO_OPERATOR_SAM_ARTILLERY_MORTARS = 2\r\n' >"$t/cpp-artillery/Data-PlusAI/Skills_Settings.INI"
printf '#!/bin/sh\nexit 0\n' >"$t/cpp-artillery/ja2-ai-de" && chmod +x "$t/cpp-artillery/ja2-ai-de"
"$t/core_test" artillery_and_de "$t/cpp-artillery" "$t/cpp-artillery" "$repo/installer/manifests/campaigns.json" >"$t/cartcpp" 2>&1
check "C++ artillery mortars=4, missing Skills_Settings, custom override, retirement, SavedGames-de" "[ $? = 0 ]"

# 1b, 2, 5, 6 (Python), 7 (Python)
PYTHONPATH="$repo/installer/lib" python3 -B - "$t" "$repo" <<'PY'
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import zipfile

t = Path(sys.argv[1])
repo = Path(sys.argv[2])
sys.path.insert(0, str(repo / "installer" / "lib"))

from inipatch import Ini
import ja2n_campaigns as campaigns
import ja2n_install as install

catalog = campaigns.load_catalog()

# Slice 1D: read C++ preferences and overwrite conflicting Native keys in all display modes.
cpp_prefs = campaigns.load_launcher_prefs(t / "sync-prefs/regular")
assert cpp_prefs["display_mode"] == "crt"
assert cpp_prefs["sector_autosave"] is False and cpp_prefs["rumble"] is True
runtime_root = t / "python-runtime-prefs"
runtime_root.mkdir()
native_path = runtime_root / "Ja2.ini"
native_path.write_text("[Native]\nmute_unfocused = 0\nsector_autosave = 0\n", encoding="ascii")
campaigns.sync_native_ini_mute(runtime_root, True)
assert Ini(str(native_path)).get("Native", "sector_autosave") == "0"
for mode, filtering, integer, crt in (("linear", "linear", "0", "0"),
                                      ("sharp", "nearest", "0", "0"),
                                      ("integer", "nearest", "1", "0"),
                                      ("crt", "linear", "0", "1")):
    prefs = campaigns.load_launcher_prefs(runtime_root)
    prefs.update(display_mode=mode, sector_autosave=mode in ("linear", "integer"),
                 rumble=mode in ("sharp", "crt"))
    campaigns.save_launcher_prefs(runtime_root, prefs)
    assert campaigns.read_launcher_prefs(runtime_root) == prefs
    native_path.write_text("[Native]\n" + "\n".join(
        f"{key} = {value}" for key, value in (
            ("mute_unfocused", "0"),
            ("sector_autosave", "0" if prefs["sector_autosave"] else "1"),
            ("rumble", "0" if prefs["rumble"] else "1"),
            ("filter", "linear" if filtering == "nearest" else "nearest"),
            ("integer_scale", "0" if integer == "1" else "1"),
            ("crt", "0" if crt == "1" else "1"))) + "\n", encoding="ascii")
    campaigns.sync_native_ini_prefs(runtime_root, prefs)
    native = Ini(str(native_path))
    for key, value in (("filter", filtering), ("integer_scale", integer), ("crt", crt),
                       ("mute_unfocused", "1"),
                       ("sector_autosave", "1" if prefs["sector_autosave"] else "0"),
                       ("rumble", "1" if prefs["rumble"] else "0")):
        assert native.get("Native", key) == value, (mode, key)
    campaigns.sync_native_ini_display_mode(runtime_root, mode)
    for key in ("sector_autosave", "rumble"):
        campaigns.sync_native_ini_bool(runtime_root, key, prefs[key])
    native = Ini(str(native_path))
    for key, value in (("filter", filtering), ("integer_scale", integer), ("crt", crt),
                       ("sector_autosave", "1" if prefs["sector_autosave"] else "0"),
                       ("rumble", "1" if prefs["rumble"] else "0")):
        assert native.get("Native", key) == value, (mode, key)
    before = native_path.read_bytes()
    campaigns.sync_native_ini_prefs(runtime_root, prefs)
    assert native_path.read_bytes() == before
    (runtime_root / ".ja2n-launcher.ini").unlink()
    fallback = campaigns.load_launcher_prefs(runtime_root)
    assert fallback == prefs
    native_path.write_text("[Native]\n", encoding="ascii")
    campaigns.sync_native_ini_prefs(runtime_root, prefs)
    assert campaigns.load_launcher_prefs(runtime_root) == prefs
campaigns.save_launcher_prefs(runtime_root, prefs)
for name in ("missing", "symlink"):
    guarded_root = t / "sync-prefs" / name
    before = (guarded_root / "real.ini").read_bytes() if name == "symlink" else None
    campaigns.sync_native_ini_prefs(guarded_root, prefs)
    campaigns.sync_native_ini_mute(guarded_root, True)
    campaigns.sync_native_ini_bool(guarded_root, "rumble", False)
    campaigns.sync_native_ini_display_mode(guarded_root, "integer")
    if before is None:
        assert not (guarded_root / "Ja2.ini").exists()
    else:
        assert (guarded_root / "real.ini").read_bytes() == before

# 1b. Python install_all_mods idempotency + layer-removal re-install
g_idem = t / "mod-idem-game"
for rel in ("Data/Data.slf", "Data/Maps.slf", "Data/Ambient.slf", "Data-1.13/Ja2_Options.INI"):
    p = g_idem / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text("base", encoding="ascii")
mods_dir = t / "mod-idem-src"
mods_dir.mkdir(parents=True, exist_ok=True)
arc = mods_dir / "custom_uc.zip"
with zipfile.ZipFile(arc, "w") as zf:
    zf.writestr("Data-UC/Maps/A1.dat", "ucmap")
arc_bytes = arc.read_bytes()
custom_components = {
    "components": [{
        "id": "mod-urban-chaos",
        "campaign_id": "tc-urban-chaos",
        "archive": "custom_uc.zip",
        "size": len(arc_bytes),
        "sha256": hashlib.sha256(arc_bytes).hexdigest(),
        "root_marker": "Data-UC",
        "layers": ["Data-UC"],
    }]
}
first = campaigns.install_all_mods(g_idem, mods_dir, catalog, components=custom_components)
assert first == ["tc-urban-chaos"] and (g_idem / "Data-UC/Maps/A1.dat").is_file(), first
assert (g_idem / ".ja2n-installed-mods.json").is_file()
second = campaigns.install_all_mods(g_idem, mods_dir, catalog, components=custom_components)
assert second == [], f"expected idempotent second scan, got {second}"
shutil.rmtree(g_idem / "Data-UC")
third = campaigns.install_all_mods(g_idem, mods_dir, catalog, components=custom_components)
assert third == ["tc-urban-chaos"] and (g_idem / "Data-UC/Maps/A1.dat").is_file(), third

# 1c. Converter subprocess (tools/metavira-to-113.py) must not leak JSON summary to stdout
mv_src = t / "mod-mv-src"
mv_src.mkdir(parents=True, exist_ok=True)
mv_arc = mv_src / "custom_mv.zip"
with zipfile.ZipFile(mv_arc, "w") as zf:
    zf.writestr("JA2 Metavira v1.07b ENG/Metavira/Maps/A1.dat", "m")
    zf.writestr("JA2 Metavira v1.07b ENG/Metavira/MapSettings/StrategicMap.txt", "Sector\tA1\t0\t0\t0\t0\t0\t0\n")
mv_proc = subprocess.run(
    [
        sys.executable,
        "-c",
        (
            "import hashlib, json, pathlib, sys; "
            "sys.path.insert(0, sys.argv[1]); "
            "import ja2n_campaigns as c; "
            "arc = pathlib.Path(sys.argv[3]); "
            "raw = arc.read_bytes(); "
            "comps = {'components': [{'id': 'mod-metavira', 'campaign_id': 'tc-metavira', 'archive': arc.name, "
            "'size': len(raw), 'sha256': hashlib.sha256(raw).hexdigest(), "
            "'archive_subpath': 'JA2 Metavira v1.07b ENG/Metavira', 'converter': 'tools/metavira-to-113.py', "
            "'root_marker': 'Data-Metavira', 'layers': ['Data-Metavira']}]}; "
            "res = c.install_all_mods(sys.argv[2], arc.parent, c.load_catalog(), components=comps, strict_hash=False); "
            "print('\\n'.join(res))"
        ),
        str(repo / "installer/lib"),
        str(g_idem),
        str(mv_arc),
    ],
    capture_output=True,
    text=True,
    check=True,
)
assert mv_proc.stdout.strip().splitlines() == ["tc-metavira"], repr(mv_proc.stdout)
assert (g_idem / "Data-Metavira/Maps/A1.dat").is_file()

# 2. ja2n_install.install_campaign_tools copies ja2-ai*, controllerdb, handles in-place, reuses prefix/bin UB
tools_src = t / "inst-tools-src"
tools_src.mkdir()
for name in ("ja2-ai-en", "ja2-ai", "ja2-ub-en", "ja2-ub", "ja2-campaign-gui"):
    f = tools_src / name
    f.write_text("#!/bin/sh\nexit 0\n", encoding="ascii")
    f.chmod(0o755)
tools_prefix = t / "inst-tools-prefix"
install.install_campaign_tools(str(tools_prefix), str(tools_src), False)
for name in ("ja2-ai-en", "ja2-ai", "ja2-ub-en", "ja2-ub", "ja2-campaign-gui"):
    dst = tools_prefix / "bin" / name
    assert dst.is_file() and os.access(dst, os.X_OK), dst
assert (tools_prefix / "installer/gamecontrollerdb.txt").read_bytes() == (
    repo / "installer/gamecontrollerdb.txt").read_bytes()
install.install_campaign_tools(str(tools_prefix), str(tools_prefix / "bin"), False)

reuse_prefix = t / "reuse-ub-prefix"
reuse_ub = reuse_prefix / "bin/ja2-ub-en"
reuse_ub.parent.mkdir(parents=True)
reuse_ub.write_text("KEEP-EXISTING-UB", encoding="ascii")
reuse_ub.chmod(0o755)
reuse_base = t / "reuse-ub-src/ja2-en"
reuse_base.parent.mkdir(parents=True)
reuse_base.write_text("BASE-BIN", encoding="ascii")
reuse_base.chmod(0o755)
install.build_or_take_binary(
    argparse.Namespace(binary=str(reuse_base), build=False, no_build=False),
    str(reuse_prefix), "en", False, build_ub=True, ub_required=True)
assert reuse_ub.read_text(encoding="ascii") == "KEEP-EXISTING-UB"
assert (reuse_prefix / "bin/ja2-en").read_text(encoding="ascii") == "BASE-BIN"

# 5. ja2n-campaign --engine preference vs explicit override vs fallback
pref_dir = t / "eng-pref"
for rel in ("Data/Data.slf", "Data/Maps.slf", "Data/Ambient.slf",
            "Data-1.13/Ja2_Options.INI", "Data-AR/ar.ini",
            "Data-PlusAI/Ja2_Options.INI", "Data-PlusAI/Skills_Settings.INI"):
    p = pref_dir / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text("[x]\n", encoding="ascii")
for name in ("ja2-en", "ja2-ai-en"):
    b = pref_dir / name
    b.write_text("#!/bin/sh\nexit 0\n", encoding="ascii")
    b.chmod(0o755)
(pref_dir / ".ja2n-launcher.ini").write_text("[Launcher]\nlast_engine = classic\n", encoding="ascii")

def run_cli(*args):
    res = subprocess.run(
        [sys.executable, str(repo / "installer/ja2n-campaign"), "--game-dir", str(pref_dir),
         "--bin-dir", str(pref_dir), *args],
        capture_output=True, text=True, check=True)
    return res.stdout.strip()

assert "ja2-en " in run_cli("--play", "arulco-revisited", "--dry-run")
assert "ja2-ai-en " in run_cli("--engine", "auto", "--play", "arulco-revisited", "--dry-run")
(pref_dir / "ja2-en").unlink()
assert "ja2-ai-en " in run_cli("--play", "arulco-revisited", "--dry-run")
(pref_dir / "ja2-en").write_text("#!/bin/sh\nexit 0\n", encoding="ascii")
(pref_dir / "ja2-en").chmod(0o755)
(pref_dir / ".ja2n-launcher.ini").write_text("[Launcher]\nlast_engine = plus-ai\n", encoding="ascii")
shutil.rmtree(pref_dir / "Data-PlusAI")
assert "ja2-en " in run_cli("--play", "arulco-revisited", "--dry-run")

# 6. Python PlusAI artillery parity, missing Skills_Settings.INI, custom override, key retirement
py_art = t / "py-artillery"
for rel in ("Data/Data.slf", "Data/Maps.slf", "Data/Ambient.slf",
            "Data-1.13/Ja2_Options.INI", "Data-AR/ar.ini",
            "Data-PlusAI/Ja2_Options.INI", "Data-PlusAI/Skills_Settings.INI"):
    p = py_art / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    if p.suffix.lower() == ".slf":
        p.write_bytes(struct.pack("<256s256siiHH8x", p.name.encode(), b"", 0, 0, 0, 0x100))
    else:
        p.write_text("[Radio Operator]\r\nRADIO_OPERATOR_SAM_ARTILLERY_MORTARS = 2\r\n", encoding="latin-1")
for name in ("ja2-ai-en",):
    b = py_art / name
    b.write_text("#!/bin/sh\nexit 0\n", encoding="ascii")
    b.chmod(0o755)
(py_art / ".ja2n-launcher.ini").write_text("[Launcher]\nplus_ai_artillery = full\n", encoding="ascii")
subprocess.run(
    [sys.executable, str(repo / "installer/ja2n-campaign"), "--game-dir", str(py_art),
     "--bin-dir", str(py_art), "--prepare", "arulco-revisited"], check=True, stdout=subprocess.DEVNULL)
py_skills = py_art / "Profiles/UserProfile_JA2AR_AI/Skills_Settings.INI"
assert Ini(str(py_skills)).get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == "4"
for saved in (True, False):
    native_values = {"mute_unfocused": "1", "sector_autosave": "0", "rumble": "0",
                     "filter": "nearest", "integer_scale": "1", "crt": "0"}
    initial = {"mute_unfocused": "0", "sector_autosave": "1", "rumble": "1",
               "filter": "linear", "integer_scale": "0", "crt": "1"} if saved else native_values
    (py_art / "Ja2.ini").write_text("[Native]\n" + "\n".join(
        f"{key} = {value}" for key, value in initial.items()) + "\n", encoding="ascii")
    if saved:
        launch_prefs = campaigns.load_launcher_prefs(py_art)
        launch_prefs.update(mute_unfocused=True, sector_autosave=False, rumble=False,
                            display_mode="integer")
        campaigns.save_launcher_prefs(py_art, launch_prefs)
    else:
        (py_art / ".ja2n-launcher.ini").unlink()
    campaigns.prepare_campaign(py_art, "arulco-revisited", catalog, bin_dir=py_art,
                               plus_ai_artillery="full")
    prepared = Ini(str(py_art / "Ja2.ini"))
    for key, value in native_values.items():
        assert prepared.get("Native", key) == value, (saved, key)
(py_art / "Data-PlusAI/Skills_Settings.INI").unlink()
py_skills.unlink()
(py_art / "Profiles/UserProfile_JA2AR_AI/.ja2n-plusai-skills.ini").unlink()
(py_art / ".ja2n-launcher.ini").write_text("[Launcher]\nplus_ai_artillery = balanced\n", encoding="ascii")
campaigns.prepare_campaign(py_art, "arulco-revisited", catalog, bin_dir=py_art)
ini = Ini(str(py_skills))
assert ini.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == "2"
ini.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS", "3")
ini.save()
(py_art / ".ja2n-launcher.ini").write_text("[Launcher]\nplus_ai_artillery = full\n", encoding="ascii")
campaigns.prepare_campaign(py_art, "arulco-revisited", catalog, bin_dir=py_art)
ini = Ini(str(py_skills))
assert ini.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == "3"
assert ini.get("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY") == "60"
(py_art / ".ja2n-launcher.ini").write_text("[Launcher]\nplus_ai_artillery = balanced\n", encoding="ascii")
campaigns.prepare_campaign(py_art, "arulco-revisited", catalog, bin_dir=py_art)
ini = Ini(str(py_skills))
assert ini.get("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS") == "3"
assert ini.get("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY") == "240"

(py_art / "Data-PlusAI/Skills_Settings.INI").write_text("[Custom]\r\nEXTRA_AI_OPT = 77\r\n", encoding="latin-1")
campaigns.prepare_campaign(py_art, "arulco-revisited", catalog, bin_dir=py_art)
assert Ini(str(py_skills)).get("Custom", "EXTRA_AI_OPT") == "77"
(py_art / "Data-PlusAI/Skills_Settings.INI").unlink()
campaigns.prepare_campaign(py_art, "arulco-revisited", catalog, bin_dir=py_art)
assert Ini(str(py_skills)).get("Custom", "EXTRA_AI_OPT") is None

# 7. Python SavedGames-de carryover discovery + export_save_to_ngp
cpp_art = t / "cpp-artillery"
carried = campaigns.discover_carryovers(cpp_art, catalog)
paths = [entry["path"] for entry in carried]
assert any("SaveGame01.sav.ngp" in p for p in paths), paths
assert not any("Unstamped.sav.ngp" in p for p in paths), paths
sav2 = cpp_art / "Profiles/UserProfile_JA2AR_AI/SavedGames-de/SaveGame02.sav"
sav2.write_bytes(b"DE2")
out2 = campaigns.export_save_to_ngp(cpp_art, cpp_art, sav2, catalog, lang="de", dry_run=True)
assert out2 == Path(str(sav2) + ".ngp"), out2
try:
    campaigns.export_save_to_ngp(cpp_art, cpp_art, sav2, catalog, lang="en", dry_run=True)
except ValueError:
    pass
else:
    raise AssertionError("export_save_to_ngp accepted SavedGames-de with lang=en")
PY
rc=$?
check "Python install_all_mods, ja2n_install, engine prefs, artillery parity, SavedGames-de" "[ $rc = 0 ]"
"$t/core_test" read_runtime_prefs "$t/python-runtime-prefs" >"$t/cpythonprefs" 2>&1
check "C++ reads Python display/autosave/rumble preferences" "[ $? = 0 ]"

# 3. VIM1S launch.sh.in: controller DB preference and immediate exit-status preservation
mkdir -p "$t/vim1s/bin" "$t/vim1s/stubbin" "$t/vim1s/run" "$t/vim1s/save" "$t/vim1s/game"
cat >"$t/vim1s/stubbin/awk" <<'SH'
#!/bin/sh
exit 0
SH
cat >"$t/vim1s/stubbin/mount" <<'SH'
#!/bin/sh
exit 0
SH
cat >"$t/vim1s/stubbin/umount" <<'SH'
#!/bin/sh
exit 0
SH
chmod +x "$t/vim1s/stubbin/awk" "$t/vim1s/stubbin/mount" "$t/vim1s/stubbin/umount"
cat >"$t/vim1s/bin/ja2-en" <<'SH'
#!/bin/sh
printf '%s\n' "${SDL_GAMECONTROLLERCONFIG_FILE-}" >"$TEST_ENV_OUT"
exit "${TEST_EXIT_RC:-0}"
SH
chmod +x "$t/vim1s/bin/ja2-en"
python3 -B - "$repo/installer/vim1s/launch.sh.in" "$t/vim1s/launch.sh" "$t/vim1s" <<'PY'
import sys
from pathlib import Path
text = Path(sys.argv[1]).read_text(encoding="utf-8")
d = sys.argv[3]
text = text.replace("@LANG@", "en")
text = text.replace("WORK=/run/ja2-overlay-work", f"WORK={d}/work")
text = text.replace("RUN_DIR=/run/ja2-game", f"RUN_DIR={d}/run")
text = text.replace("/etc/asound.conf", f"{d}/asound.conf")
text = text.replace("/usr/share/alsa", f"{d}/alsa")
text = text.replace('/mnt/programs/lib/aarch64-linux-gnu/ld-linux-aarch64.so.1 --library-path "$LD_LIBRARY_PATH" \\\n    ', "")
Path(sys.argv[2]).write_text(text, encoding="utf-8")
PY
chmod +x "$t/vim1s/launch.sh"
printf 'fallback\n' >"$t/vim1s/gamecontrollerdb.txt"
PATH="$t/vim1s/stubbin:$PATH" VIM1S_SAVE_DIR="$t/vim1s/save" TEST_ENV_OUT="$t/vim1s/env1" TEST_EXIT_RC=0 \
  "$t/vim1s/launch.sh" >/dev/null 2>&1; rc1=$?
mkdir -p "$t/vim1s/installer" && printf 'preferred\n' >"$t/vim1s/installer/gamecontrollerdb.txt"
PATH="$t/vim1s/stubbin:$PATH" VIM1S_SAVE_DIR="$t/vim1s/save" TEST_ENV_OUT="$t/vim1s/env2" TEST_EXIT_RC=42 \
  "$t/vim1s/launch.sh" >/dev/null 2>&1; rc2=$?
check "VIM1S launch.sh prefers installer/gamecontrollerdb.txt and preserves immediate rc=42" \
  '[ "$rc1" = 0 ] && [ "$(cat "$t/vim1s/env1")" = "$t/vim1s/gamecontrollerdb.txt" ] && [ "$rc2" = 42 ] && [ "$(cat "$t/vim1s/env2")" = "$t/vim1s/installer/gamecontrollerdb.txt" ]'

[ $fail = 0 ] && echo "installer tests: all passed" || { echo "installer tests: $fail failed"; for f in $t/l*; do echo "--- $f"; cat "$f"; done; }
exit $fail
