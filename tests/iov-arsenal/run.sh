#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
trap 'exit 1' HUP INT TERM
python3 -E -B - "$TMP" <<'PY'
import json
import shutil
import struct
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path
tmp = Path(sys.argv[1])
stock, base, iov, out, drops = (tmp / name for name in ("stock", "base", "iov", "out", "drops"))
items, sounds = "TableData/Items", "TableData/Sounds"
tony = "TableData/NPCInventory/TonyInventory.xml"
sheets = ("Interface/MDGUNS.sti", "tilesets/0/smguns.sti")
campaigns, report = tmp / "campaigns.json", tmp / "report.json"
shutil.copyfile("installer/manifests/campaigns.json", campaigns)
def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
def table(directory, file, tag, rows=(), root=None):
    xml = ET.Element(root or tag + "LIST")
    for fields in rows:
        row = ET.SubElement(xml, tag)
        if isinstance(fields, str):
            row.text = fields
        else:
            for field, value in fields.items():
                ET.SubElement(row, field).text = str(value)
    write(directory / (file + ".xml"), ET.tostring(xml))
def item(idx, name, cls, graphic, reliability=0, size=6):
    return dict(uiIndex=idx, ubClassIndex=idx, szItemName=name, szLongItemName=name,
                szBRName=name, szItemDesc=f"{name} description",
                usItemClass=cls, ubGraphicType=0, ubGraphicNum=graphic,
                bReliability=reliability, ItemSize=size, ubCoolness=4, BR_NewInventory=0)
def weapon(idx, name, kind, calibre, capacity, **overrides):
    fields = dict(uiIndex=idx, szWeaponName=name, ubWeaponType=kind,
                  ubWeaponClass={1: 1, 3: 2, 6: 3}[kind], ubCalibre=calibre,
                  ubMagSize=capacity, ubImpact=30, ubDeadliness=30, usRange=200,
                  sSound=1, sBurstSound=1, usOverheatingJamThreshold=30000,
                  usOverheatingDamageThreshold=13500, usOverheatingSingleShotTemperature=124)
    return fields | overrides
def mag(idx, calibre, capacity, ammo):
    return dict(uiIndex=idx, ubCalibre=calibre, ubMagSize=capacity, ubAmmoType=ammo)
def calibres(names):
    return [dict(uiIndex=i, AmmoCaliber=n, BRCaliber=n) for i, n in names.items()]
def choices(directory, kind, count, choice):
    table(directory, f"TableData/Inventory/Enemy{kind}Choices", f"ENEMY{kind.upper()}CHOICES",
          (dict(uiIndex=i, ubChoices=1, bItemNo1=choice) for i in range(count)))
def sti(path, palette, count, color):
    frame = bytes((0x81, 1, color, 0))
    header = bytearray(64)
    struct.pack_into("<4sIIIIHHIHBBB", header, 0, b"STCI", 2 * count, len(frame) * count,
                     0, 0x28, 1, 2, 256, count, 8, 8, 8)
    header[44] = 8
    offsets = b"".join(struct.pack("<IIhhHH", i * len(frame), len(frame), 0, 0, 1, 2)
                       for i in range(count))
    write(path, header + palette + offsets + frame * count)
palette_a = bytes(3) + bytes((16, 0, 0)) + bytes((160, 8, 8)) * 254
palette_b = bytes(3) + bytes((0, 0, 96)) * 255
stock_guns = [(1, "Glock 17", 1, 1, 17), (2, "AKM-74", 6, 2, 30)]
iov_guns = [(201, "Glock17", 1, 1, 17), (202, "AKM-74 Tactical", 6, 2, 30),
            (203, "AKM-74 Folded", 3, 31, 30), (204, "QBZ-95", 6, 31, 30),
            (205, "M16A1 Vietnam", 6, 32, 20), (206, "MP5K Police", 3, 1, 17),
            (207, "Stub Gun", 6, 31, 30)]
for directory, guns, palette, mags, extra in (
    (stock, stock_guns, palette_a, [(101, 1, 17, 0), (102, 2, 30, 0)], []),
    (iov, iov_guns, palette_b, [(301, 31, 30, 6), (302, 32, 20, 6)],
     [dict(item(401, "NAS-only sight", 0x10000000, 7), Attachment=1),
      dict(item(402, "Classic sight", 0x10000000, 8), Attachment=1)]),
):
    table(directory, f"{items}/Items", "ITEM",
          [dict(item(idx, name, 2, graphic, 10 if idx == 204 else 0, 55 if idx == 204 else 6),
                **({204: dict(szBRName="", szItemDesc="Real bullpup rifle.", szBRDesc="Not for sale through BR."),
                    205: dict(szBRName="", szItemDesc="Classic jungle rifle.", szBRDesc="."),
                    207: dict(szBRName="", szItemDesc=".", szBRDesc=".")}.get(idx, {})))
           for graphic, (idx, name, *_) in enumerate(guns, 1)]
          + [item(idx, {1: "9x19mm", 2: "5.45x39mm", 31: "5.8x42mm", 32: "5.56x45mm"}[cal]
                  + f" {cap}rd", 1024, 0) for idx, cal, cap, _ in mags] + extra)
    table(directory, f"{items}/Weapons", "WEAPON",
          [weapon(*gun, HeavyWeapon=1, usOverheatingJamThreshold=6000, sSound=2, sBurstSound=2)
           if gun[0] == 204 else weapon(*gun) for gun in guns])
    table(directory, f"{items}/Magazines", "MAGAZINE", [mag(*row) for row in mags])
    for name, tag in (("Armours", "ARMOUR"), ("Explosives", "EXPLOSIVE")):
        table(directory, f"{items}/{name}", tag)
    for sheet in sheets:
        sti(directory / sheet, palette, len(guns) + len(extra) + 1, 7)
    for idx in range(1, (2 if directory == stock else len(guns) + len(extra) + 1)):
        sti(directory / f"BigItems/gun{idx:02d}.sti", palette, 1, 7)
stock_cal = {0: "", 1: "9x19mm", 2: "5.45x39mm"}
for directory, cal, ammo in ((stock, stock_cal, {0: "Ball", 1: "HP", 2: "AP"}),
                             (iov, stock_cal | {31: "5.8x42mm", 32: "5.56x45mm"}, {6: "FMJ"})):
    table(directory, f"{items}/AmmoStrings", "AMMO", calibres(cal))
    table(directory, f"{items}/AmmoTypes", "AMMOTYPE", [dict(uiIndex=i, name=n) for i, n in ammo.items()])
    table(directory, f"{items}/Attachments", "ATTACHMENT", [] if directory == stock else
          [dict(attachmentIndex=i, itemIndex=204, NASOnly=nas, APCost=5) for i, nas in ((401, 1), (402, 0))])
    table(directory, f"{items}/Item_Transformations", "TRANSFORM",
          [] if directory == stock else [dict(usItem=202, usResult1=203)], "TRANSFORMATIONS_LIST")
for name, original, added in (("Sounds", r"SOUNDS\stock.wav", r"SOUNDS\qbz.ogg"),
                              ("BurstSounds", r"SOUNDS\stock burst %d.wav", r"SOUNDS\missing %d.wav")):
    table(stock, f"{sounds}/{name}", "SOUND", ["NOSOUND", original])
    table(iov, f"{sounds}/{name}", "SOUND", ["NOSOUND", original, added])
    write(stock / original.replace("\\", "/").replace("%d", "3"), b"stock sample")
write(iov / "SOUNDS/qbz.ogg", b"OggS synthetic sample")
table(stock, tony[:-4], "INVENTORY", [dict(uiIndex=0, sItemIndex=1, ubOptimalNumber=1)])
shutil.copytree(stock, base)
choices(base, "Gun", 11, 1)
choices(base, "Item", 21, 101)
write(stock / "BigItems/gun01.sti", b"stock BigItem")
write(base / "BigItems/GUN99.STI", b"base BigItem")

subprocess.run([sys.executable, "tools/iov-arsenal-merge.py", "--stock-dir", str(stock),
                "--base-data-dir", str(base), "--iov-dir", str(iov), "--out-dir", str(out),
                "--drops-out", str(drops), "--campaigns-json", str(campaigns),
                "--report", str(report)], check=True)
def xml(file, directory=out):
    return ET.parse(directory / file).getroot()
def num(row, tag):
    return int(row.findtext(tag))
results = json.loads(report.read_text())
assert results["duplicate_weapons"] == 0
assert results["excluded_placeholder_items"] >= 1
merged = {row.findtext("szItemName"): row for row in xml(f"{items}/Items.xml")}
assert not {"Glock17", "AKM-74 Tactical", "AKM-74 Folded"} & merged.keys()
assert "Stub Gun" not in merged
qbz = merged["QBZ-95"]
assert qbz.findtext("szBRName") == "QBZ-95"
assert qbz.findtext("szBRDesc") == "Real bullpup rifle."
assert merged["M16A1 Vietnam"].findtext("szBRDesc") == "Classic jungle rifle."
qbz_id = num(qbz, "uiIndex")
weapons = xml(f"{items}/Weapons.xml")
assert not weapons.findall(".//HeavyWeapon")
by_id = {num(row, "uiIndex"): row for row in weapons}
gun = by_id[qbz_id]
assert num(gun, "HeavyGun") == 1
for name in ("QBZ-95", "M16A1 Vietnam", "MP5K Police"):
    row = merged[name]
    assert -4 <= num(row, "bReliability") <= 4
    assert num(by_id[num(row, "uiIndex")], "usOverheatingJamThreshold") >= 4000
    size = num(row, "ItemSize")
    assert 0 <= size <= 34 or size == 99
calibre = next(int(row.findtext("uiIndex", str(i))) for i, row in enumerate(xml(f"{items}/AmmoStrings.xml"))
               if row.findtext("AmmoCaliber") == "5.8x42mm")
mag_id = num(merged["5.8x42mm 30rd"], "ubClassIndex")
qbz_mag = xml(f"{items}/Magazines.xml").find(f"MAGAZINE[uiIndex='{mag_id}']")
assert calibre not in (0, 1, 2, 31) and num(gun, "ubCalibre") == num(qbz_mag, "ubCalibre") == calibre
assert num(qbz_mag, "ubAmmoType") == 0 and num(qbz_mag, "ubMagSize") == 30
assert "NAS-only sight" not in merged and merged["Classic sight"].find("NASOnly") is None
attachments = xml(f"{items}/Attachments.xml")
classic_id = num(merged["Classic sight"], "uiIndex")
assert len(attachments) == 1 and not attachments.findall(".//NASOnly")
assert any(num(row, "attachmentIndex") == classic_id and num(row, "itemIndex") == qbz_id for row in attachments)
graphic = num(qbz, "ubGraphicNum")
for sheet in sheets:
    blob = (out / sheet).read_bytes()
    size, _, flags, _, _, colors, frames = struct.unpack_from("<IIIHHIH", blob, 8)
    assert blob[:4] == b"STCI" and blob[44] == 8 and flags == 0x28 and colors == 256
    assert blob[64:832] == palette_a
    first = struct.unpack_from("<H", (stock / sheet).read_bytes(), 28)[0]
    start = 832 + frames * 16
    assert first <= graphic < frames and start + size <= len(blob)
    for i in range(first, frames):
        offset, length, _, _, h, w = struct.unpack_from("<IIhhHH", blob, 832 + 16 * i)
        assert (h, w, length) == (1, 2, 4) and offset + length <= size
        assert blob[start + offset:start + offset + length] == bytes((0x81, 1, 1, 0))
assert (out / f"BigItems/gun{graphic:02d}.sti").read_bytes() == (iov / "BigItems/gun04.sti").read_bytes()
assert (out / "BigItems/gun01.sti").read_bytes() == b"stock BigItem"
assert (out / "BigItems/GUN99.STI").read_bytes() == b"base BigItem"
samples, bursts = (xml(f"{sounds}/{name}.xml").findall("SOUND") for name in ("Sounds", "BurstSounds"))
assert len(samples) < 5000 and len(bursts) < 5000
sample, burst = num(gun, "sSound"), num(gun, "sBurstSound")
assert 2 <= sample < len(samples) and 0 <= burst < len(bursts)
sample_path = samples[sample].text.replace("\\", "/").lower()
assert sample_path.endswith(".ogg")
assert any(p.relative_to(out).as_posix().lower() == sample_path and p.read_bytes() == b"OggS synthetic sample"
           for p in out.rglob("*") if p.is_file())
assert bursts[burst].text in ("NOSOUND", r"SOUNDS\stock burst %d.wav")
assert not any("missing" in (row.text or "").lower() for row in bursts)
assert num(qbz, "BR_NewInventory") > 0
assert qbz_id in {num(row, "sItemIndex") for row in xml(tony).findall("INVENTORY")}
ids = {row["id"] for row in json.loads(campaigns.read_text())["campaigns"]}
assert len(ids) == 27 and ids <= {path.name for path in drops.iterdir() if path.is_dir()}
gun_sets = {}
for campaign in ids:
    directory = drops / campaign
    for kind, tiers in (("Gun", 11), ("Item", 21)):
        rows = list(directory.rglob(f"Enemy{kind}Choices.xml"))
        assert len(rows) == 1, (campaign, kind)
        choices_by_tier = {num(row, "uiIndex"): row for row in ET.parse(rows[0]).getroot()}
        assert choices_by_tier.keys() == set(range(tiers)), (campaign, kind)
        for tier, row in choices_by_tier.items():
            count = num(row, "ubChoices")
            assert (1 if kind == "Gun" else 0) <= count <= 120, (campaign, kind, tier)
            if tier == 0:
                assert num(row, "bItemNo1") == (1 if kind == "Gun" else 101), (campaign, kind)
            if kind == "Gun":
                guns = {num(row, f"bItemNo{i}") for i in range(1, count + 1)}
                assert guns and guns <= by_id.keys(), (campaign, tier)
                gun_sets.setdefault(campaign, set()).update(guns)
assert gun_sets["ub-sog69"] != gun_sets["tc-urban-chaos"]
json.loads((out / ".iov-arsenal-v1").read_text())
PY
# Cross-check native output against the legacy development reference.
cc -std=c11 -O2 -Wall -Wextra -Werror -Iinstaller/c tests/iov-arsenal/merge.c \
   installer/c/ja2c_iov.c installer/c/ja2c_fs.c installer/c/ja2c_hash.c \
   installer/c/ja2c_dir.c installer/c/ja2c_json.c -lexpat -lm -o "$TMP/merge"
merge() {
  "$TMP/merge" "$TMP/stock" "$TMP/iov" "$TMP/base" "$TMP/campaigns.json" "$TMP/native/Pool" "$TMP/native/Drops"
}
merge
diff -qr "$TMP/drops" "$TMP/native/Drops"
diff -qr -x .iov-arsenal-v1 "$TMP/out" "$TMP/native/Pool"
jq -S . "$TMP/report.json" >"$TMP/expected"
jq -S . "$TMP/native/Pool/.iov-arsenal-v1" >"$TMP/actual"
diff -u "$TMP/expected" "$TMP/actual"
if merge 2>/dev/null; then echo "accepted existing output" >&2; exit 1; fi
mv "$TMP/native" "$TMP/complete"
printf '%s\n' '{"campaigns":[{"id":"../unsafe"}]}' >"$TMP/campaigns.json"
if merge 2>/dev/null; then echo "accepted unsafe campaign ID" >&2; exit 1; fi
test ! -e "$TMP/native/Pool/.iov-arsenal-v1"
echo "iov-arsenal tests: 0 failed"
