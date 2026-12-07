#!/bin/sh
# Synthetic test for tools/wildfire-check.py and tools/ja2-inventory.py (D-042). Fake SLF libraries, no game data.
# Usage: tests/wildfire-check/run.sh   (exit 0 = all checks passed)
set -u
here=$(cd "$(dirname "$0")" && pwd); repo=$(cd "$here/../.." && pwd)
t=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-wfcheck.XXXXXX") || exit 1
trap 'rm -rf "$t"' EXIT
fail=0
check() { label=$1; shift; if "$@"; then echo "ok   $label"; else echo "FAIL $label"; fail=$((fail + 1)); fi; }

python3 - "$t" <<'PY'
import os, struct, sys
t = sys.argv[1]
def slf(path, prefix, entries, version=0x200):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    hdr = (b'lib'.ljust(256, b'\0') + prefix.encode().ljust(256, b'\0')
           + struct.pack('<i6xH8x', len(entries), version))
    body, tab, off = b'', b'', len(hdr)
    for name, data in entries:
        tab += (name.encode().ljust(256, b'\0') + struct.pack('<II', off + len(body), len(data))
                + b'\0' * (16 if version == 0x200 else 12))
        body += data
    open(path, 'wb').write(hdr + body + tab)
def w(p, b):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(b)
V = {'a1.dat': b'vanilla a1', 'b2.dat': b'vanilla b2'}
slf(t + '/classic/Data/Maps.slf', 'Maps\\', list(V.items()), version=0)
slf(t + '/wf/Data/Maps.slf', 'Maps\\', [('A1.DAT', b'wildfire a1'), ('b2.dat', b'vanilla b2'),
    ('f8_b1.dat', b'wf f8 basement'), ('d4_b1.dat', b'wf d4 basement'), ('c3_a.dat', b'wf c3 alt')])
slf(t + '/wf/Data/Sounds.slf', 'Sounds\\', [('Weapons\\new.wav', b'same bytes'), ('Weapons\\mine.wav', b'unique'),
    ('Weapons\\used.wav', b'used one'), ('Weapons\\burst 3.wav', b'burst three'), ('Weapons\\old.wav', b'overridden'),
    ('Weapons\\used.wa', b'only a prefix')])
slf(t + '/wf/Data/Tilesets.slf', 'Tilesets\\', [('0\\grass.sti', b'wf grass'), ('0\\rock.sti', b'wf rock')])
slf(t + '/ar/Data/Maps.slf', 'Maps\\', list(V.items()))
w(t + '/ar/Data-AR/Maps/A1.dat', b'ar a1')
w(t + '/ar/Data-AR/Sounds/other.wav', b'same bytes')
w(t + '/ar/Data-AR/Scripts/initunderground.lua', b'local sectorList = { "D4-1", "H3-1" }\n-- e.g. "F8-1" in a comment\n--[[ "F8-1" ]]\n')
w(t + '/ar/Data-1.13/TableData/Items/BurstSounds.xml', b'<SOUND>Sounds\\Weapons\\burst %d.wav</SOUND>\n<!-- Sounds\\Weapons\\mine.wav -->\n')
w(t + '/ar/Data-1.13/TableData/Items/Old.xml', b'<s>Sounds\\Weapons\\old.wav</s>\n')
w(t + '/ar/Data-AR/TableData/Items/Old.xml', b'<s>nothing</s>\n')
w(t + '/ar/Data-1.13/Ja2Set.dat.xml', b'<TILESET index="0"><FILE>grass.sti</FILE></TILESET>'
  b'<TILESET index="5"><FILE>grass.sti</FILE></TILESET><TILESET index="6"><FILE>rock.sti</FILE></TILESET>\n')
w(t + '/ar/Data-1.13/TileSets/6/rock.sti', b'ar own rock')
slf(t + '/ar/Data/Override.slf', 'Override\\', [('x.txt', b'from the library')])
w(t + '/ar/Data/Override/x.txt', b'loose wins')
w(t + '/ar/Data/quoted\t"name".txt', b'quoted path')
w(t + '/ar/Data-1.13/TableData/Map/AltSectors.xml', b'<ROW y="C"> 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 </ROW>\n')
w(t + '/ar/Data-1.13/TableData/Items/Weapons.xml', b'<sound>Sounds\\Weapons\\used.wav</sound>\n')
PY

wildfire_check() {
    python3 "$repo/tools/wildfire-check.py" --wildfire "$t/wf/Data" --classic "$t/classic/Data" \
        --ar "$t/ar/Data" --ar "$t/ar/Data-1.13" --ar "$t/ar/Data-AR" "$@"
}
tab=$(printf '\t')
python3 "$repo/tools/ja2-inventory.py" "$t/wf/Data" >"$t/inv" 2>&1; rc=$?
check "inventory succeeds" test "$rc" = 0
check "inventory lists SLF entries with lower-case virtual paths" grep -Fq "Data:maps.slf${tab}maps/a1.dat${tab}11${tab}" "$t/inv"
check "inventory lists SLF sound entries" grep -Fq 'sounds/weapons/new.wav' "$t/inv"
python3 "$repo/tools/ja2-inventory.py" "$t/classic/Data" >"$t/inv-v1" 2>&1; rc=$?
check "SLF v1 inventory succeeds" test "$rc" = 0
for map in a1 b2; do
    check "SLF v1 inventory lists $map" grep -Fq "Data:maps.slf${tab}maps/$map.dat${tab}10${tab}" "$t/inv-v1"
done
wildfire_check --out "$t/out.tsv" >"$t/log" 2>&1; rc=$?
st() { awk -F'\t' -v p="$1" '$4==p{print $1" "$2}' "$t/out.tsv"; }
check "rc 0" test "$rc" = 0
check "vanilla-identical file is not listed" test -z "$(st maps/b2.dat)"
check "changed map colliding with AR -> ar-has-path" test "$(st maps/a1.dat)" = 'wf-changed ar-has-path'
check "same bytes under another AR path -> duplicate" test "$(st sounds/weapons/new.wav)" = 'wf-new ar-has-same-bytes'
check "basement with an AR sector -> candidate" test "$(st maps/d4_b1.dat)" = 'wf-new ar-free/used'
check "candidate logged" grep -Fq 'candidate: maps/d4_b1.dat' "$t/log"
check "alternate map with AltSectors 0 -> inert" test "$(st maps/c3_a.dat)" = 'wf-new ar-free/inert'
check "full-path reference -> candidate" test "$(st sounds/weapons/used.wav)" = 'wf-new ar-free/used'
check "underground key only in Lua comments -> still inert" test "$(st maps/f8_b1.dat)" = 'wf-new ar-free/inert'
check "XML comment is no reference" test "$(st sounds/weapons/mine.wav)" = 'wf-new ar-free/inert'
check "%d pattern (BurstSounds) -> candidate" test "$(st 'sounds/weapons/burst 3.wav')" = 'wf-new ar-free/used'
check "reference only in an overridden lower-layer table -> inert" test "$(st sounds/weapons/old.wav)" = 'wf-new ar-free/inert'
check "path-boundary: used.wav reference does not count for used.wa" test "$(st sounds/weapons/used.wa)" = 'wf-new ar-free/inert'
check "tileset 0 fallback file used by a tileset without its own copy -> candidate" test "$(st tilesets/0/grass.sti)" = 'wf-new ar-free/used'
check "tileset 0 file every listing tileset has itself -> inert" test "$(st tilesets/0/rock.sti)" = 'wf-new ar-free/inert'
check "summary line" grep -Fq 'MERGE candidates (ar-free and referenced): 4' "$t/log"
python3 "$repo/tools/ja2-inventory.py" "$t/ar/Data" "$t/ar/Data-1.13" "$t/ar/Data-AR" >"$t/arinv" &&
    wildfire_check --ar-inventory "$t/arinv" >"$t/log2" 2>&1; rc=$?
check "versioned --ar-inventory succeeds" test "$rc" = 0
check "--ar-inventory gives the same result" grep -Fq 'MERGE candidates (ar-free and referenced): 4' "$t/log2"
check "inventory declares the quoted format" grep -Fq "# layer${tab}path${tab}size${tab}sha256${tab}format=csv1" "$t/arinv"
check "inventory quotes tabs and quotes in paths" grep -Fq '"quoted'"$tab"'""name"".txt"' "$t/arinv"
check "inventory: a loose file comes after the SLF entry of the same path" test \
    "$(grep -F "${tab}override/x.txt${tab}" "$t/arinv" | cut -f1 | tr '\n' ' ')" = 'Data:override.slf Data '
printf '# layer\tpath\tsize\tsha256\nData\t"legacy".txt\t0\t%064d\n' 0 >"$t/legacy.tsv"
wildfire_check --ar-inventory "$t/legacy.tsv" >"$t/log5" 2>&1; rc=$?
check "legacy inventory accepts literal quotes" test "$rc" = 0
check "the --ar-inventory content is used (AR collisions vanish)" test \
    "$(grep -c 'ar-has-path' "$t/log5")" = 0
wildfire_check --ar-inventory "$t/missing.tsv" >"$t/log6" 2>&1; rc=$?
check "missing --ar-inventory file -> exit 2" test "$rc" = 2
printf '# layer\tpath\tsize\tsha256\nData\tmaps/a1.dat\tbad\tbad\n' >"$t/malformed.tsv"
wildfire_check --ar-inventory "$t/malformed.tsv" >"$t/log7" 2>&1; rc=$?
check "malformed inventory -> exit 2" test "$rc" = 2
check "malformed inventory reports its filename and row" grep -Fq "$t/malformed.tsv: row 2: invalid size" "$t/log7"
wildfire_check --ar "$t/nope" >"$t/log3" 2>&1; rc=$?
check "missing dir -> exit 2" test "$rc" = 2
printf 'x' >"$t/bad.slf"; mkdir -p "$t/b" && mv "$t/bad.slf" "$t/b/"
python3 "$repo/tools/ja2-inventory.py" "$t/b" >"$t/log4" 2>&1; rc=$?
check "broken SLF returns an error" test "$rc" != 0
check "broken SLF reports truncation" grep -Fq 'too short' "$t/log4"

[ "$fail" = 0 ] && echo "wildfire-check tests: all passed" || { echo "wildfire-check tests: $fail failed"; cat "$t/log"; }
exit "$fail"
