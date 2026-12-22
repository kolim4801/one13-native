#!/usr/bin/env python3
import argparse
from copy import deepcopy
import hashlib
from itertools import combinations
import json
import os
import re
import shutil
import statistics
import struct
import sys
import tempfile
import xml.etree.ElementTree as ET

MAX_ITEMS = 16000
MAX_ATTACHMENTS = 29999
MAX_SAMPLES = 5000
MAX_ARMY_ITEM_CHOICES = 120
ARMY_GUN_LEVELS = 11
IC_GUN = 2
IC_WEAPON_MASK = 0xFE
IC_AMMO = 1024
IC_ARMOUR = 2048
IC_EXPLOSIVE_MASK = 0x300
ITEM_REF_TAGS = ("DefaultAttachment", "BloodiedItem", "DiscardedLauncherItem", "buddyitem", "randomitem")

CAMPAIGN_THEMES = {
    "arulco-revisited": ["tropical_guerilla", "warsaw_eastern", "nato_specops"],
    "ja2-113": ["tropical_guerilla", "nato_specops"],
    "tracona-expanded": ["nato_specops", "modern_pmc", "german_euro"],
    "tracona-ub": ["nato_specops", "german_euro"],
    "ub-sog69": ["vietnam_coldwar"],
    "tc-urban-chaos": ["urban_cqb_police", "modern_pmc"],
    "tc-biohazard": ["biohazard_heavy", "urban_cqb_police"],
    "tc-metavira": ["tropical_guerilla", "vietnam_coldwar"],
    "tc-legion2": ["warsaw_eastern", "german_euro"],
    "tc-wildfire": ["tropical_guerilla", "modern_pmc"],
    "tc-deidranna-lives": ["nato_specops", "biohazard_heavy"],
    "tc-vengeance": ["modern_pmc", "warsaw_eastern"],
    "tc-night-ops": ["urban_cqb_police", "nato_specops"],
    "tc-aimnas": ["modern_pmc", "nato_specops", "asian_pacific"],
    "tc-afs": ["african_mercenary", "tropical_guerilla"],
    "tc-renegade-republic": ["african_mercenary", "warsaw_eastern"],
    "tc-arulco-vacations": ["tropical_guerilla", "urban_cqb_police"],
    "tc-bloody-grounds": ["warsaw_eastern", "biohazard_heavy"],
    "tc-fight-for-freedom": ["tropical_guerilla", "vietnam_coldwar"],
    "tc-sweet-revenge": ["urban_cqb_police", "german_euro"],
    "tc-san-amaro": ["tropical_guerilla", "african_mercenary"],
    "ub-b2b": ["german_euro", "nato_specops"],
    "ub-shady-job": ["warsaw_eastern", "urban_cqb_police"],
    "ub-sierra-gorda": ["tropical_guerilla", "modern_pmc"],
    "ub-critical-edge": ["modern_pmc", "asian_pacific"],
    "ub-hard-to-die": ["biohazard_heavy", "nato_specops"],
    "ub-rubicon": ["warsaw_eastern", "asian_pacific"],
}

CALIBRE_ALIASES = {
    ".30 carbine": ".30 car", "30 carbine": ".30 car", ".30 car": ".30 car",
    "9mm parabellum": "9x19mm", "9mm luger": "9x19mm", "9x19": "9x19mm",
    "9mm makarov": "9x18mm", "9x18": "9x18mm", ".45 auto": ".45 acp",
    "5.45x39": "5.45x39mm", "5.56x45": "5.56x45mm", "5.56 nato": "5.56x45mm",
    "7.62x39": "7.62x39mm", "7.62x51": "7.62x51mm", "7.62 nato": "7.62x51mm",
    "7.62x54r": "7.62x54mmr", ".50 browning": ".50 bmg",
    "12ga": "12 gauge", "12 ga": "12 gauge", "12-gauge": "12 gauge", "12 gauge": "12 gauge",
}
AMMOTYPE_ALIASES = {
    "fmj": "ball", "full metal jacket": "ball", "round nose fmj": "ball",
    "jhp": "hp", "hollow point": "hp", "jacketed hollow point": "hp",
    "armor piercing": "ap", "armour piercing": "ap", "armor-piercing": "ap",
    "00# buckshot": "buckshot", "00 buckshot": "buckshot", "double ought buckshot": "buckshot",
    "rifled slug": "slug", "high explosive": "he", "match grade": "match",
}
THEME_KEYWORDS = {
    "vietnam_coldwar": ("vietnam", "m16a1", "xm177", "m14", "m60", "m1 carbine", "ak47", "sks", ".30 car"),
    "warsaw_eastern": ("soviet", "russian", "ak47", "ak74", "akm", "svd", "rpk", "pkm", "makarov", "5.45x39"),
    "nato_specops": ("nato", "special forces", "m4", "hk416", "scar", "mp7", "5.56x45", "7.62x51"),
    "urban_cqb_police": ("police", "swat", "cqb", "mp5", "mp5a3", "glock17", "p90", "9x19", "12 gauge"),
    "tropical_guerilla": ("jungle", "guerrilla", "guerilla", "ak47", "akm", "sks", "fal", "7.62x39"),
    "african_mercenary": ("africa", "south african", "rhodesian", "r4", "vektor", "rooikat", "fal", "galil"),
    "biohazard_heavy": ("anti materiel", "barrett", "minigun", "rocket launcher", "grenade launcher", ".50 bmg"),
    "german_euro": ("german", "heckler koch", "g3", "g11", "g36", "g41", "mg3", "famas", "spas15"),
    "asian_pacific": ("chinese", "japanese", "korean", "norinco", "type 56", "qbu", "qbz", "howa", "5.8x42"),
    "modern_pmc": ("pmc", "contractor", "modern", "ar15", "m4", "scar", "hk416", "acr", "tavor", "deagle"),
}
SHEET_DEFS = [
    ("0", "Interface/MDGUNS.sti", "tilesets/0/smguns.sti", "gun"),
    ("1", "Interface/MDP1ITEMS.sti", "tilesets/0/SMP1ITEMS.STI", "p1item"),
    ("2", "Interface/MDP2ITEMS.STI", "tilesets/0/SMP2ITEMS.STI", "p2item"),
    ("3", "Interface/MDP3ITEMS.STI", "tilesets/0/SMP3ITEMS.STI", "p3item"),
]

def find_ci(root, rel_path):
    root_real = os.path.realpath(root)
    path = root_real
    for part in filter(None, os.fspath(rel_path).replace("\\", "/").split("/")):
        if part == "..":
            return None
        exact = os.path.join(path, part)
        if os.path.exists(exact):
            path = exact
        else:
            try:
                matches = sorted(name for name in os.listdir(path) if name.casefold() == part.casefold())
            except (FileNotFoundError, NotADirectoryError):
                return None
            if not matches:
                return None
            path = os.path.join(path, matches[0])
        if os.path.commonpath([root_real, os.path.realpath(path)]) != root_real:
            return None
    return path if os.path.exists(path) else None

def output_parent(path, out_root):
    parent = os.path.dirname(os.path.abspath(path))
    root = os.path.realpath(parent if out_root is None else out_root)
    resolved = os.path.realpath(parent)
    if os.path.islink(parent) or os.path.commonpath([root, resolved]) != root:
        raise ValueError(f"unsafe destination parent: {path!r}")
    os.makedirs(resolved, exist_ok=True)
    return resolved

def atomic_write_bytes(path, data, *, out_root=None):
    parent = output_parent(path, out_root)
    tmp = tempfile.NamedTemporaryFile(dir=parent, delete=False)
    try:
        with tmp:
            tmp.write(data)
        os.replace(tmp.name, os.path.join(parent, os.path.basename(path)))
    except BaseException:
        os.unlink(tmp.name)
        raise

def atomic_copy_file(src, dst, out_root):
    parent = output_parent(dst, out_root)
    dst = os.path.join(parent, os.path.basename(dst))
    with open(src, "rb") as source:
        tmp = tempfile.NamedTemporaryFile(dir=parent, delete=False)
        try:
            with tmp:
                shutil.copyfileobj(source, tmp)
            os.replace(tmp.name, dst)
        except BaseException:
            os.unlink(tmp.name)
            raise

def atomic_write_xml(path, root, *, out_root=None):
    ET.indent(root, space="  ")
    atomic_write_bytes(path, ET.tostring(root, encoding="utf-8", xml_declaration=True) + b"\n", out_root=out_root)

def read_int(el, tag, default=0):
    try:
        value = el.findtext(tag, "").strip()
        return int(value, 16 if value.lower().startswith("0x") else 10)
    except ValueError:
        return default

def set_text(el, tag, val):
    child = el.find(tag)
    if child is None:
        child = ET.SubElement(el, tag)
    child.text = str(val)

def canon_name(s, *, model_only=True):
    s = re.sub(r"\(\s*(?:[<>]|high\s+rpm|burst|auto)\s*\)", " ", s.lower())
    s = re.sub(r"\bw\s*(?:/.*|\.\s*(?:fold\s*stock|folding\s+stock)\b)", " ", s)
    s = re.sub(r"\bdesert[\W_]*eagle\b", "deagle", s)
    s = re.sub(r"\b(?:unfolded|folded|foldstock|folding|extended|stock|camo|tan|od|blk|fde|black|olive|desert|silenced)\b", " ", s)
    s = re.sub(r"[^a-z0-9]+", " ", s).strip()
    if model_only:
        s = re.sub(r"^(?:fn|hk|h k|colt|cz|sig sauer|sig(?! sauer\b)|steyr|"
                   r"remington|ruger|s w|barrett|benelli|mossberg|izhmash) (?=[a-z])", "", s)
        s = re.sub(r"(?<=[a-z]) (?=\d)", "", s)
    s = re.sub(r"\b(glock|g|spas|p|cz|beretta|ak|mp) (?=\d)", r"\1", s)
    s = re.sub(r"\b(mp5) (?=a3\b)", r"\1", s)
    s = re.sub(r"\b(?:fa mas|f a m a s|f al|f a l)\b", lambda m: m[0].replace(" ", ""), s)
    s = re.sub(r" tactical$", "", s)
    return "beretta92" if s == "beretta92f" else s

def canon_calibre(s):
    key = " ".join(s.lower().replace("×", "x").split())
    key = re.sub(r"(?<=\d)\s*x\s*(?=\d)|(?<=\d)\s+(?=mm\b)", lambda m: m[0].strip(), key)
    return CALIBRE_ALIASES.get(key, key)

def canon_ammotype(s):
    key = " ".join(s.lower().split())
    return AMMOTYPE_ALIASES.get(key, key)

def parse_stci_indexed(path):
    with open(path, "rb") as stream:
        blob = stream.read()
    header = bytearray(blob[:64])
    if len(header) != 64 or header[:4] != b"STCI":
        raise ValueError(f"{path}: invalid STCI header")
    comp_sz, _, flags, _, _, nc, nsub = struct.unpack_from("<IIIHHIH", header, 8)
    if flags & 0x3C != 0x28 or header[44] != 8 or not 1 <= nc <= 256:
        raise ValueError(f"{path}: expected 8-bit indexed ETRLE STCI")
    table = 64 + nc * 3
    pixels = table + nsub * 16
    app_sz = struct.unpack_from("<I", header, 48)[0]
    app_offset = pixels + comp_sz
    if app_offset + app_sz > len(blob):
        raise ValueError(f"{path}: truncated STCI sections")
    subimages = []
    for idx in range(nsub):
        offset, size, x, y, h, w = struct.unpack_from("<IIhhHH", blob, table + idx * 16)
        if offset + size > comp_sz:
            raise ValueError(f"{path}: subimage {idx} extends beyond ETRLE data")
        subimages.append(dict(off_x=x, off_y=y, h=h, w=w, data=blob[pixels + offset:pixels + offset + size]))
    return dict(header=header, palette=blob[64:table], subimages=subimages, flags=flags, nc=nc,
                app_data=blob[app_offset:app_offset + app_sz])

def build_palette_lut(src_pal, dst_pal):
    if len(src_pal) != 768 or len(dst_pal) != 768:
        raise ValueError("palette remapping requires two 256-color RGB palettes")
    src = list(struct.iter_unpack("BBB", src_pal))
    dst = list(struct.iter_unpack("BBB", dst_pal))
    return [0] + [min(range(1, 256), key=lambda i: sum((a - b) ** 2 for a, b in zip(rgb, dst[i])))
                  for rgb in src[1:]]

def remap_etrle(data, lut):
    result = bytearray(data)
    pos = 0
    while pos < len(data):
        run = data[pos]
        pos += 1
        if run and not run & 0x80:
            end = pos + run
            if end > len(data):
                raise ValueError("truncated ETRLE literal run")
            result[pos:end] = bytes(lut[pixel] for pixel in data[pos:end])
            pos = end
    return bytes(result)

def encode_stci_indexed(stci):
    header = bytearray(stci["header"])
    palette = stci["palette"]
    if len(header) != 64 or len(palette) != stci["nc"] * 3:
        raise ValueError("invalid STCI header or palette size")
    table, pixels = bytearray(), bytearray()
    subimages = stci["subimages"]
    for sub in subimages:
        data = sub["data"]
        table.extend(struct.pack("<IIhhHH", len(pixels), len(data), sub["off_x"], sub["off_y"], sub["h"], sub["w"]))
        pixels.extend(data)
    if subimages:
        struct.pack_into("<I", header, 4, sum(sub["w"] * sub["h"] for sub in subimages))
    struct.pack_into("<I", header, 8, len(pixels))
    struct.pack_into("<IH", header, 24, stci["nc"], len(subimages))
    app_data = stci["app_data"]
    old_nsub = struct.unpack_from("<H", stci["header"], 28)[0]
    if app_data and 0 < old_nsub < len(subimages) and len(app_data) % old_nsub == 0:
        app_data += bytes((len(app_data) // old_nsub) * (len(subimages) - old_nsub))
    struct.pack_into("<I", header, 48, len(app_data))
    return header + palette + table + pixels + app_data

def bigitem_name(prefix, idx):
    return f"{prefix}{idx:02d}.sti"

def classify_gun_themes(name, desc, calibre_name):
    text = " ".join((canon_name(name, model_only=False), canon_name(desc, model_only=False), canon_calibre(calibre_name)))
    themes = [theme for theme, words in THEME_KEYWORDS.items()
              if any(re.search(r"(?<!\w)" + re.escape(word) + r"(?:mm)?(?!\w)", text) for word in words)]
    return themes or ["tropical_guerilla", "modern_pmc"]

def clamp(v, lo, hi):
    return max(lo, min(v, hi))

# --- PART 2A: merge pipeline ---

class XmlRows(dict):
    def __init__(self, root, row_tag):
        super().__init__((read_int(row, "uiIndex", -1), row) for row in root.findall(row_tag))
        self.root = root


def load_xml_rows(root_dir, rel, row_tag, default_root, *, required=False):
    path = find_ci(root_dir, rel)
    if required and not (path and os.path.isfile(path)):
        raise FileNotFoundError(os.path.join(root_dir, rel))
    root = ET.parse(path).getroot() if path else ET.Element(default_root)
    if required and root.tag != default_root:
        raise ValueError(f"{path}: expected {default_root} root")
    rows = XmlRows(root, row_tag)
    rows.pop(-1, None)
    return root, rows, max(rows, default=-1)


def build_id_map_by_name(stock_rows, iov_rows, name_tag, norm_fn, max_limit):
    stock_root = getattr(stock_rows, "root", None)
    if stock_root is not None:
        merged = deepcopy(stock_root)  # Keep Stock children in file order.
    else:
        sample = next(iter(stock_rows.values()), next(iter(iov_rows.values()), None))
        merged = ET.Element(sample.tag + "LIST" if sample is not None else "LIST")
        merged.extend(deepcopy(row) for row in stock_rows.values())
    max_id = max(stock_rows, default=-1)
    by_name = {norm_fn(row.findtext(name_tag, "")): idx
               for idx, row in reversed(list(stock_rows.items()))}
    id_map = {}
    for idx, row in sorted(iov_rows.items()):
        name = norm_fn(row.findtext(name_tag, ""))
        if name and name in by_name:
            id_map[idx] = by_name[name]
        elif max_id + 1 < max_limit:
            max_id += 1
            added = deepcopy(row)
            set_text(added, "uiIndex", max_id)
            merged.append(added)
            id_map[idx] = max_id
            if name:
                by_name[name] = max_id
    return merged, id_map, max_id


def merge_sounds(stock_dir, iov_dir, base_dir, out_dir, rel, is_burst, report, *, written_dests=None):
    def parts(path):
        return [part for part in re.split(r"[/\\]+", path.strip()) if part and part != "."]

    def sound_path(path):
        names = parts(path or "")
        if names and names[0].casefold() == "sounds":
            names.pop(0)
        return "\\".join(["Sounds", *names]) if names else ""

    def sample_paths(path, burst):
        if burst and "%d" in path:
            return [path.replace("%d", str(i)) for i in range(1, 21)]
        return [path] if path else []

    def has_stock_sample(variant):
        return any((source := find_ci(root, variant)) and os.path.isfile(source)
                   for root in (stock_dir, base_dir))

    def stock_sample_dests(rows, burst):
        return {variant.casefold() for row in rows
                for variant in sample_paths(sound_path(row.text), burst)
                if has_stock_sample(variant)}

    rel = os.path.join("TableData", "Sounds", parts(os.fspath(rel))[-1])
    stock_path = find_ci(stock_dir, rel) or find_ci(base_dir, rel)
    iov_path = find_ci(iov_dir, rel)
    merged = ET.parse(stock_path).getroot() if stock_path else ET.Element("SOUNDLIST")
    stock_rows = merged.findall("SOUND")
    stock_dests = stock_sample_dests(stock_rows, is_burst)
    if written_dests is None:
        written_dests = set()
    if not written_dests:
        # Both sound tables can reference files in the same directory.
        other_name = "Sounds.xml" if is_burst else "BurstSounds.xml"
        other_rel = os.path.join("TableData", "Sounds", other_name)
        other_path = find_ci(stock_dir, other_rel) or find_ci(base_dir, other_rel)
        if other_path:
            written_dests.update(stock_sample_dests(ET.parse(other_path).getroot().findall("SOUND"), not is_burst))
    written_dests.update(stock_dests)
    indices = {}
    for idx, row in enumerate(stock_rows[:MAX_SAMPLES]):
        key = sound_path(row.text).casefold()
        if key:
            indices.setdefault(key, idx)
    fallback = next((idx for key, idx in indices.items()
                     if any(path in stock_dests for path in sample_paths(key, is_burst))),
                    next(iter(indices.values()), 0))
    count, sound_map = len(stock_rows), {}
    copies = []
    iov_rows = ET.parse(iov_path).getroot().findall("SOUND") if iov_path else []
    for idx, row in enumerate(iov_rows):
        path = sound_path(row.text)
        key = path.casefold()
        match = indices.get(key)
        variants = sample_paths(path, is_burst)
        stock_match = match is not None and any(variant.casefold() in stock_dests for variant in variants)
        burst_pattern = is_burst and "%d" in path
        if stock_match and not burst_pattern:
            sound_map[idx] = match
            continue
        existing = {n: source for n, variant in enumerate(variants, 1)
                    if (source := find_ci(iov_dir, variant)) and os.path.isfile(source)}
        if existing and (match is not None or count < MAX_SAMPLES):
            for n, variant in enumerate(variants, 1):
                if n > 9 and (stock_match or n not in existing):
                    continue
                dest_key = variant.casefold()
                if dest_key in written_dests or (match is not None and burst_pattern and has_stock_sample(variant)):
                    continue
                source = existing[min(existing, key=lambda x: abs(x - n))]
                dest = os.path.join(out_dir, *parts(variant))
                copies.append((source, dest))
                written_dests.add(dest_key)
        if stock_match or (match is not None and existing):
            sound_map[idx] = match
        elif existing and count < MAX_SAMPLES:
            ET.SubElement(merged, "SOUND").text = path
            sound_map[idx] = indices[key] = count
            count += 1
        else:
            sound_map[idx] = fallback
            report["sound_fallbacks"] = report.get("sound_fallbacks", 0) + 1
    dest = os.path.join(out_dir, rel)
    return sound_map, count, fallback, (copies, merged, dest)


OVERHEAT_DEFAULTS = {
    "usOverheatingJamThreshold": (30000, (4000, 60000)),
    "usOverheatingDamageThreshold": (13500, (2100, 65535)),
    "usOverheatingSingleShotTemperature": (124, (40, 4000)),
}


def overheat_value(weapon, tag):
    try:
        return float(weapon.findtext(tag, "0"))
    except ValueError:
        return 0


def compute_overheat_stats(weapons_dict):
    by_type, overall = {}, {tag: [] for tag in OVERHEAT_DEFAULTS}
    for weapon in weapons_dict.values():
        values = by_type.setdefault(read_int(weapon, "ubWeaponType"), {})
        for tag in OVERHEAT_DEFAULTS:
            value = overheat_value(weapon, tag)
            if 0 < value < float("inf"):
                values.setdefault(tag, []).append(value)
                overall[tag].append(value)
    return (
        {kind: {tag: statistics.median(v) for tag, v in values.items()} for kind, values in by_type.items()},
        {kind: {tag: (min(v), max(v)) for tag, v in values.items()} for kind, values in by_type.items()},
        {tag: statistics.median(v) for tag, v in overall.items() if v},
        {tag: (min(v), max(v)) for tag, v in overall.items() if v},
    )


def normalize_item_and_weapon(item_el, weap_el, wstats_stock, wstats_iov, cal_map,
                              snd_map, brst_map, fallback_snd, fallback_brst, new_id):
    for tag in ("fAllowClimbing", "sBackpackWeightModifier"):
        for child in item_el.findall(tag):
            item_el.remove(child)
    for el in (item_el, weap_el):
        if el is not None and (heavy := el.find("HeavyWeapon")) is not None:
            heavy.tag = "HeavyGun"
    reliability = read_int(item_el, "bReliability")
    set_text(item_el, "bReliability", clamp(round((reliability - 3.0) * 4.0 / 7.0), -4, 4))
    set_text(item_el, "bRepairEase", clamp(read_int(item_el, "bRepairEase"), -4, 4))
    size = read_int(item_el, "ItemSize")
    if size < 0:
        set_text(item_el, "ItemSize", 0)
    elif 34 < size < 99:
        set_text(item_el, "ItemSize", round(1 + (min(size, 74) - 35) * 33 / 39))
    elif size > 99:
        set_text(item_el, "ItemSize", 34)
    cool = clamp(read_int(item_el, "ubCoolness"), 1, 10)
    for tag, value in (("BigGunList", 1), ("NotInEditor", 0), ("ubCoolness", cool),
                       ("usPrice", max(read_int(item_el, "usPrice"), 100, cool * 250)),
                       ("ubClassIndex", new_id)):
        set_text(item_el, tag, value)
    for tag in ("BR_NewInventory", "BR_UsedInventory", "BR_ROF"):
        set_text(item_el, tag, max(1, read_int(item_el, tag)))
    if weap_el is None:
        return
    kind = read_int(weap_el, "ubWeaponType")
    stock_meds, stock_bounds, global_meds, global_bounds = wstats_stock
    iov_meds, _, iov_global_meds, _ = wstats_iov
    for tag, (median, bounds) in OVERHEAT_DEFAULTS.items():
        stock_med = stock_meds.get(kind, {}).get(tag, global_meds.get(tag, median))
        lo, hi = stock_bounds.get(kind, {}).get(tag, global_bounds.get(tag, bounds))
        iov_med = iov_meds.get(kind, {}).get(tag, iov_global_meds.get(tag, median))
        value = overheat_value(weap_el, tag)
        if not 0 < value < float("inf"):
            value = iov_med
        set_text(weap_el, tag, round(clamp(value * stock_med / iov_med, lo, hi)))
    calibre = read_int(weap_el, "ubCalibre")
    set_text(weap_el, "ubCalibre", cal_map.get(calibre, calibre))
    for tags, mapping, fallback in (
        (("sSound", "sReloadSound", "sLocknLoadSound", "SilencedSound"), snd_map, fallback_snd),
        (("sBurstSound", "sSilencedBurstSound"), brst_map, fallback_brst),
    ):
        for tag in tags:
            if weap_el.find(tag) is not None:
                raw = read_int(weap_el, tag)
                set_text(weap_el, tag, mapping.get(raw, fallback) if raw else 0)


def append_stci_assets(stock_dir, iov_dir, base_dir, out_dir, item_els, report):
    items = list(item_els)
    sheets, copies = [], []
    for sheet_key, md_rel, sm_rel, big_prefix in SHEET_DEFS:
        sheet_items = [item for item in items if read_int(item, "ubGraphicType") == int(sheet_key)]
        rels = (md_rel, sm_rel)
        stock_paths = [find_ci(stock_dir, rel) or find_ci(base_dir, rel) for rel in rels]
        iov_paths = [find_ci(iov_dir, rel) for rel in rels]
        stock = [parse_stci_indexed(path) if path else None for path in stock_paths]
        iov = [parse_stci_indexed(path) if path else None for path in iov_paths]
        if not all(stock + iov):
            for item in sheet_items:
                set_text(item, "ubGraphicNum", "0")
                report["warnings"].append(
                    f"Item {read_int(item, 'uiIndex')}: missing STCI sheet for graphic type {sheet_key}; using frame 0")
            continue
        luts = [build_palette_lut(src["palette"], dst["palette"]) for src, dst in zip(iov, stock)]
        frames = [sheet["subimages"] for sheet in stock]
        original = [len(images) for images in frames]
        added = {}
        for item in sheet_items:
            graphic_tags = ("ubGraphicNum",)
            if item.find("ubGraphicIndex") is not None:
                graphic_tags += ("ubGraphicIndex",)
            gfx = read_int(item, "ubGraphicNum", read_int(item, "ubGraphicIndex", -1))
            if not all(0 <= gfx < len(sheet["subimages"]) for sheet in iov):
                for tag in graphic_tags:
                    set_text(item, tag, 0)
                report["warnings"].append(
                    f"Item {read_int(item, 'uiIndex')}: IoV graphic index {gfx} out of range for type {sheet_key}; using frame 0")
                continue
            if gfx not in added:
                idx = max(map(len, frames))
                if idx >= 65535:
                    for tag in graphic_tags:
                        set_text(item, tag, 0)
                    report["warnings"].append(
                        f"Item {read_int(item, 'uiIndex')}: STCI sheet for graphic type {sheet_key} is full; using frame 0")
                    continue
                rel = "BigItems/" + bigitem_name(big_prefix, gfx)
                default = "BigItems/" + bigitem_name(big_prefix, 0)
                big = next((path for root, name in ((iov_dir, rel),
                                                    (stock_dir, default), (base_dir, default))
                            if (path := find_ci(root, name)) and not os.path.islink(os.path.dirname(path))
                            and not os.path.islink(path) and os.path.isfile(path)), None)
                if big is None:
                    for tag in graphic_tags:
                        set_text(item, tag, 0)
                    report["warnings"].append(
                        f"Item {read_int(item, 'uiIndex')}: missing BigItems graphic {rel}; using frame 0")
                    continue
                dest = os.path.join(out_dir, "BigItems", bigitem_name(big_prefix, idx))
                copies.append((big, dest))
                # Align the new indices while preserving every existing frame index.
                blank = dict(off_x=0, off_y=0, h=1, w=1, data=b"\x81\x00")
                for images, sheet, lut in zip(frames, iov, luts):
                    images.extend([blank] * (idx - len(images)))
                    sub = sheet["subimages"][gfx]
                    images.append(dict(sub, data=remap_etrle(sub["data"], lut)))
                added[gfx] = idx
            for tag in graphic_tags:
                set_text(item, tag, added[gfx])
        if added:
            for rel, sheet in zip(rels, stock):
                dest = os.path.join(out_dir, rel)
                sheets.append((dest, encode_stci_indexed(sheet)))
        report.setdefault("sheets", {})[sheet_key] = {
            "stock_md": original[0], "stock_sm": original[1], "appended": len(added),
            "merged_md": len(frames[0]), "merged_sm": len(frames[1]),
        }
    stock_copies = []
    bigitem_dests = {os.path.basename(dest).lower() for _, dest in copies}
    for root in dict.fromkeys((stock_dir, base_dir)):
        bigitems = find_ci(root, "BigItems")
        if not bigitems or os.path.islink(bigitems) or not os.path.isdir(bigitems):
            continue
        for name in sorted(os.listdir(bigitems)):
            key = name.lower()
            if not key.endswith(".sti") or key in bigitem_dests:
                continue
            source = os.path.join(bigitems, name)
            if os.path.islink(source) or not os.path.isfile(source):
                continue
            stock_copies.append((source, os.path.join(out_dir, "BigItems", name)))
            bigitem_dests.add(key)
    return sheets, stock_copies + copies

def collect_excluded_transforms(iov_dir):
    path = find_ci(iov_dir, "TableData/Items/Item_Transformations.xml")
    if not path:
        return set()
    return {result for row in ET.parse(path).getroot().findall("TRANSFORM")
            for slot in range(1, 11) if (result := read_int(row, f"usResult{slot}")) > 0}


def merge_merchants(stock_dir, base_dir, out_dir, added_by_cat):
    groups = [(("Tony",), ("guns", "mags", "attachments")),
              (("Devin",), ("explosives",)),
              (("Franz", "Keith", "Jake", "Betty", "Perko"), ("armours", "attachments"))]
    directory = "TableData/NPCInventory"
    outputs = []
    for merchants, categories in groups:
        for merchant in merchants:
            rel = f"{directory}/{merchant}Inventory.xml"
            path = find_ci(stock_dir, rel) or (base_dir and find_ci(base_dir, rel))
            if not path:
                continue
            root = ET.parse(path).getroot()
            rows = XmlRows(root, "INVENTORY")
            existing = {read_int(row, "sItemIndex") for row in root.findall("INVENTORY")}
            free = (index for index in range(MAX_ITEMS) if index not in rows)
            for category in categories:
                for item_id in added_by_cat.get(category, ()):
                    if not 0 < item_id < MAX_ITEMS or item_id in existing:
                        continue
                    index = next(free, None)
                    if index is None:
                        break
                    row = ET.SubElement(root, "INVENTORY")
                    set_text(row, "uiIndex", index)
                    set_text(row, "sItemIndex", item_id)
                    set_text(row, "ubOptimalNumber", 3 if category == "mags" else 1)
                    existing.add(item_id)
            outputs.append((os.path.join(out_dir, rel), root, out_dir))
    return outputs


def build_inventory_xml(root_tag, row_tag, rows):
    root = ET.Element(root_tag)
    limit = MAX_ARMY_ITEM_CHOICES
    for index, name, choices in rows:
        row = ET.SubElement(root, row_tag)
        set_text(row, "uiIndex", index)
        set_text(row, "name", name)
        set_text(row, "ubChoices", min(len(choices), limit))
        for slot in range(limit):
            set_text(row, f"bItemNo{slot + 1}", choices[slot] if slot < len(choices) else 0)
    return root


def campaign_ids_from_json(campaigns):
    if not isinstance(campaigns, dict) or not isinstance(campaigns.get("campaigns"), list):
        raise ValueError("campaigns JSON must contain a campaigns list")
    campaign_ids = ["default"]
    seen = set()
    for campaign in campaigns["campaigns"]:
        cid = campaign.get("id") if isinstance(campaign, dict) else None
        if not isinstance(cid, str) or not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9_-]*", cid):
            raise ValueError(f"unsafe campaign id: {cid!r}")
        key = cid.casefold()
        if key == "default":
            raise ValueError(f"reserved campaign id: {cid!r}")
        if key in seen:
            raise ValueError(f"duplicate campaign id: {cid!r}")
        seen.add(key)
        campaign_ids.append(cid)
    return campaign_ids


def prepare_campaign_drops(stock_dir, base_dir, out_dir, drops_out, campaigns_json, accepted_guns,
                           valid_gun_ids, ammo_types_ids, added_by_cat, report):
    if not isinstance(campaigns_json, dict):
        with open(campaigns_json, encoding="utf-8") as source:
            campaigns_json = json.load(source)
    campaign_ids = campaign_ids_from_json(campaigns_json)
    directory, limit = "TableData/Inventory", MAX_ARMY_ITEM_CHOICES
    gun_tag, item_tag = "ENEMYGUNCHOICES", "ENEMYITEMCHOICES"
    gun_files = ["EnemyGunChoices.xml"] + [
        f"GunChoices_{side}_{rank}.xml" for side, ranks in
        (("Enemy", ("Admin", "Regular", "Elite")), ("Militia", ("Green", "Regular", "Elite")))
        for rank in ranks]

    def stock_rows(filename, tag):
        rows = load_xml_rows(stock_dir, f"{directory}/{filename}", tag, tag + "LIST")[1]
        if not rows and base_dir and base_dir != stock_dir:
            rows = load_xml_rows(base_dir, f"{directory}/{filename}", tag, tag + "LIST")[1]
        return rows

    def gun_ids_from_row(row):
        return [item_id for slot in range(1, clamp(read_int(row, "ubChoices"), 0, limit) + 1)
                if 0 < (item_id := read_int(row, f"bItemNo{slot}")) < MAX_ITEMS and item_id in valid_gun_ids]

    stock_guns = [{i: (row.findtext("name") or "", gun_ids_from_row(row))
                   for i, row in stock_rows(filename, gun_tag).items()} for filename in gun_files]
    stock_items = stock_rows("EnemyItemChoices.xml", item_tag)
    item_categories = {1: "armours", 3: "explosives", 17: "attachments"}
    item_rows = []
    for i in sorted(stock_items.keys() | set(range(21))):
        row = stock_items.get(i, ET.Element(item_tag))
        choices = [item_id for slot in range(1, clamp(read_int(row, "ubChoices"), 0, limit) + 1)
                   if 0 <= (item_id := read_int(row, f"bItemNo{slot}", -2)) < MAX_ITEMS]
        if i == 19:
            choices = ammo_types_ids[:limit]
        elif i in item_categories:
            choices.extend(item_id for item_id in dict.fromkeys(added_by_cat.get(item_categories[i], ()))
                           if item_id not in choices)
        item_rows.append((i, row.findtext("name") or "", choices[:limit]))

    default_themes = ["tropical_guerilla", "modern_pmc"]
    campaign_report = report.setdefault("campaigns", {})
    signatures = set()
    outputs = []
    for cid in campaign_ids:
        themes = CAMPAIGN_THEMES.get(cid, default_themes)
        themed = sorted((g for g in accepted_guns if 0 < g["id"] < MAX_ITEMS
                         and set(themes).intersection(g["themes"])),
                        key=lambda g: hashlib.sha256(f"{cid}:{g['id']}".encode()).digest())
        tiers = [[] for _ in range(ARMY_GUN_LEVELS)]
        for gun in themed:
            tiers[clamp(gun["coolness"] - 1, 0, ARMY_GUN_LEVELS - 1)].append(gun["id"])
        # A stock tier can always make room for up to 40 imported guns.
        eligible = {gun_id for tier in tiers for gun_id in tier[:40]}
        pool = [gun["id"] for gun in themed if gun["id"] in eligible]
        size = min(len(pool), max(12, len(pool) - 6))
        signature = frozenset(next((choice for n in range(size, 0, -1) for choice in combinations(pool, n)
                                    if frozenset(choice) not in signatures), pool[:size]))
        if cid != "default":
            if signature in signatures:
                report.setdefault("warnings", []).append(f"No unused themed weapon subset for {cid}")
            signatures.add(signature)
        tiers = [[gun_id for gun_id in tier if gun_id in signature] for tier in tiers]
        themed = [gun for gun in themed if gun["id"] in signature]
        out_root = out_dir if cid == "default" else drops_out
        dest = os.path.join(out_dir if cid == "default" else os.path.join(drops_out, cid), directory)
        used_new, tier_counts = set(), []
        for filename, rows in zip(gun_files, stock_guns):
            rows = rows or stock_guns[0]
            fallback = ([themed[0]["id"]] if themed else rows.get(0, ("", []))[1]
                        or stock_guns[0].get(0, ("", []))[1]
                        or next((ids for table in stock_guns for _, ids in table.values() if ids), []))
            if not fallback:
                raise ValueError(f"No legal gun choices for {cid}")
            output = []
            for tier, additions in enumerate(tiers):
                name, original = rows.get(tier, ("", []))
                new = [item_id for item_id in dict.fromkeys(additions) if item_id not in original]
                if len(original) + len(new) > limit:
                    original = original[:limit - min(len(new), 40)]
                new = new[:limit - len(original)]
                choices = original + new or fallback[:1]
                used_new.update(new or (choices if not original and themed else ()))
                output.append((tier, name, choices))
            root = build_inventory_xml(gun_tag + "LIST", gun_tag, output)
            outputs.append((os.path.join(dest, filename), root, out_root))
            if filename == gun_files[0]:
                tier_counts = [len(choices) for _, _, choices in output]
        root = build_inventory_xml(item_tag + "LIST", item_tag, item_rows)
        outputs.append((os.path.join(dest, "EnemyItemChoices.xml"), root, out_root))
        if cid != "default":
            campaign_report[cid] = {"themes": themes, "added_guns": len(used_new),
                                    "tiers": tier_counts, "unique_gun_ids": sorted(used_new)}
    return outputs


def main():
    parser = argparse.ArgumentParser(description="Merge the Classic-compatible IoV arsenal into Stock.")
    for option in ("stock-dir", "iov-dir", "out-dir", "drops-out", "campaigns-json"):
        parser.add_argument("--" + option, required=True)
    parser.add_argument("--base-data-dir", default="")
    parser.add_argument("--report", default="")
    args = parser.parse_args()
    for option in ("stock_dir", "iov_dir", "out_dir", "drops_out", "campaigns_json"):
        if not getattr(args, option):
            parser.error(f"--{option.replace('_', '-')} must not be empty")
    stock, iov, out, drops_out = map(os.path.realpath, (args.stock_dir, args.iov_dir, args.out_dir, args.drops_out))
    base = os.path.realpath(args.base_data_dir) if args.base_data_dir else stock
    inputs = (stock, iov, base)
    for path, others in ((out, (*inputs, drops_out)), (drops_out, inputs)):
        for other in others:
            if os.path.commonpath((path, other)) in (path, other):
                raise ValueError(f"overlapping directories: {path!r} and {other!r}")
    if args.report:
        args.report = os.path.realpath(args.report)
        for path in (*inputs, out, drops_out, os.path.realpath(args.campaigns_json)):
            if os.path.commonpath((args.report, path)) == path:
                raise ValueError(f"report path {args.report!r} overlaps {path!r}")
    directory = "TableData/Items"
    for path in inputs:
        if not os.path.isdir(path):
            parser.error(f"input directory does not exist: {path!r}")
    for path in (out, drops_out):
        if os.path.exists(path) and not os.path.isdir(path):
            parser.error(f"output path is not a directory: {path!r}")
    if args.report and os.path.isdir(args.report):
        parser.error(f"report path is a directory: {args.report!r}")
    marker = os.path.join(out, ".iov-arsenal-v1")
    with open(args.campaigns_json, encoding="utf-8") as source:
        campaigns = json.load(source)
    campaign_ids_from_json(campaigns)
    tags = dict(Items="ITEM", Weapons="WEAPON", Magazines="MAGAZINE", AmmoStrings="AMMO",
                AmmoTypes="AMMOTYPE", Attachments="ATTACHMENT", Armours="ARMOUR", Explosives="EXPLOSIVE")
    tables = [{key: load_xml_rows(path, f"{directory}/{key}.xml", tag, tag + "LIST", required=True)
               for key, tag in tags.items()} for path in (stock, iov)]
    for path in (os.path.abspath(args.out_dir), marker):
        if os.path.islink(path):
            raise ValueError(f"symlink output path: {path!r}")
    ([roots, src_roots], [rows, src]) = ([{key: value[i] for key, value in table.items()}
                                         for table in tables] for i in (0, 1))
    # Classic assigns Stock calibre IDs by row position when it loads AmmoStrings.
    rows["AmmoStrings"].clear()
    rows["AmmoStrings"].update(enumerate(roots["AmmoStrings"].findall("AMMO")))
    src["AmmoStrings"].update((read_int(row, "uiIndex", i), row)
                              for i, row in enumerate(src_roots["AmmoStrings"].findall("AMMO")))
    cal_root, cal_map, _ = build_id_map_by_name(
        rows["AmmoStrings"], {i: row for i, row in src["AmmoStrings"].items() if i}, "AmmoCaliber", canon_calibre, 256)
    at_root, at_map, _ = build_id_map_by_name(rows["AmmoTypes"], src["AmmoTypes"], "name", canon_ammotype, 256)
    roots.update(AmmoStrings=cal_root, AmmoTypes=at_root)
    calibres = dict(enumerate(cal_root.findall("AMMO")))
    ammo_types = XmlRows(at_root, "AMMOTYPE")
    ammo_types_ids = sorted(ammo_types.keys() & range(256))
    ball_ids = [i for i in ammo_types_ids if canon_ammotype(ammo_types[i].findtext("name", "")) == "ball"]
    for i in ball_ids:
        if not read_int(ammo_types[i], "standardIssue"):
            set_text(ammo_types[i], "standardIssue", 1)
    standard_ammo = {i for i in ammo_types_ids if read_int(ammo_types[i], "standardIssue")}
    report = dict(sound_fallbacks=0, sheets={}, campaigns={}, warnings=[])
    written_dests = set()
    snd, report["sound_count"], fallback_snd, sound_output = merge_sounds(
        stock, iov, base, out, "TableData/Sounds/Sounds.xml", is_burst=False, report=report,
        written_dests=written_dests)
    burst, report["burst_sound_count"], fallback_burst, burst_output = merge_sounds(
        stock, iov, base, out, "TableData/Sounds/BurstSounds.xml", is_burst=True, report=report,
        written_dests=written_dests)
    wstats = (compute_overheat_stats(rows["Weapons"]), compute_overheat_stats(src["Weapons"]))
    excluded = collect_excluded_transforms(iov)
    excluded_transform_guns = 0
    excluded_placeholder_ids = set()
    items, weapons = rows["Items"], rows["Weapons"]
    items_root, weapons_root = roots["Items"], roots["Weapons"]
    stock_items_max, stock_weapons_max = (tables[0][table][2] for table in ("Items", "Weapons"))
    stock_weapons_ids = set(weapons)
    next_item_id = max(stock_items_max, stock_weapons_max) + 1
    added_item_els, added_guns, iov_item_map = [], [], {}
    added = {cat: [] for cat in ("guns", "mags", "attachments", "armours", "explosives", "misc")}

    def item_name(item):
        return canon_name(item.findtext("szItemName", ""))

    def class_row(table, i, item):
        return table.get(read_int(item, "ubClassIndex", i))

    def skip_placeholder(i, item):
        if ((item.findtext("szItemDesc") or "").strip() in ("", ".")
                and (item.findtext("szBRDesc") or "").strip() in ("", ".")
                and (item.findtext("szBRName") or "").strip() in ("", ".")):
            excluded_placeholder_ids.add(i)
            return True
        return False

    def add_item(source, category, companion=None, class_id=None):
        nonlocal next_item_id
        item = deepcopy(source)
        normalize_item_and_weapon(item, companion, *wstats, cal_map, snd, burst,
                                  fallback_snd, fallback_burst, next_item_id)
        br_name, long_name, short_name, br_desc, item_desc = (
            (item.findtext(tag) or "").strip()
            for tag in ("szBRName", "szLongItemName", "szItemName", "szBRDesc", "szItemDesc")
        )
        fallback_name = long_name if long_name not in ("", ".") else short_name
        if br_name in ("", "."):
            set_text(item, "szBRName", fallback_name)
        if br_desc in ("", ".") or "not for sale" in br_desc.lower() or "not buyable" in br_desc.lower():
            set_text(item, "szBRDesc", item_desc if item_desc not in ("", ".") else fallback_name)
        set_text(item, "uiIndex", next_item_id)
        if class_id is not None:
            set_text(item, "ubClassIndex", class_id)
        items_root.append(item)
        added_item_els.append(item)
        added[category].append(next_item_id)
        next_item_id += 1
        return item

    mag_tags = ("ubCalibre", "ubMagSize", "ubAmmoType", "ubMagType")
    stock_mags = {}
    for i, item in items.items():
        if i > 0 and read_int(item, "usItemClass") == IC_AMMO and read_int(item, "ubCoolness") > 0:
            mag = class_row(rows["Magazines"], i, item)
            if mag is not None:
                stock_mags[tuple(read_int(mag, tag) for tag in mag_tags)] = i
    available_std = {key[:2] for key in stock_mags if key[2] in standard_ammo and key[3] < 2}
    mag_slots = [i for i in reversed(range(MAX_ITEMS)) if i not in rows["Magazines"]]
    stock_item_names = {item_name(item): i for i, item in items.items() if i > 0}
    seen_gun_names = set()
    for i, item in items.items():
        weapon = class_row(weapons, i, item)
        if read_int(item, "usItemClass") & IC_WEAPON_MASK and weapon is not None and (name := item_name(item)):
            seen_gun_names.add(name)

    needed, missing = set(), set()
    guns_needing_ammo = []
    for iov_id, item in sorted(src["Items"].items()):
        weapon = class_row(src["Weapons"], iov_id, item)
        name = item.findtext("szItemName", "").strip()
        if not read_int(item, "usItemClass") & IC_WEAPON_MASK or weapon is None or name.lower() in ("", "nothing", "nada"):
            continue
        if iov_id in excluded:
            excluded_transform_guns += 1
            continue
        if skip_placeholder(iov_id, item):
            continue
        orig_cal = read_int(weapon, "ubCalibre")
        if orig_cal > 0 and orig_cal not in cal_map:
            report["warnings"].append(f"Skipping IoV gun {iov_id} ({name}): unmapped calibre {orig_cal}")
            continue
        cname, mcal = canon_name(name), cal_map.get(orig_cal, 0)
        if cname in seen_gun_names:
            continue
        pair = (mcal, read_int(weapon, "ubMagSize"))
        reserve = missing | ({pair} if mcal > 0 and pair not in available_std else set())
        if next_item_id + len(reserve) >= MAX_ITEMS or len(reserve) > len(mag_slots):
            continue
        new_id, weapon = next_item_id, deepcopy(weapon)
        assert new_id not in stock_weapons_ids
        gun_item = add_item(item, "guns", weapon)
        set_text(weapon, "uiIndex", new_id)
        set_text(weapon, "ubCalibre", mcal)
        weapons_root.append(weapon)
        iov_item_map[iov_id] = new_id
        seen_gun_names.add(cname)
        calibre_name = calibres[mcal].findtext("AmmoCaliber", "") if mcal in calibres else ""
        gun = dict(id=new_id, coolness=read_int(gun_item, "ubCoolness"),
                   themes=classify_gun_themes(name, item.findtext("szItemDesc", ""), calibre_name))
        added_guns.append(gun)
        if mcal > 0:
            guns_needing_ammo.append((pair, iov_id, gun_item, weapon, gun))
            needed.add(pair)
            missing = reserve

    def add_mag(item, mag, key):
        mag, class_id = deepcopy(mag), mag_slots.pop()
        new_item = add_item(item, "mags", class_id=class_id)
        for tag, value in zip(("BR_NewInventory", "BR_UsedInventory", "BigGunList", "SciFi", "NewInv",
                               "AttachmentSystem", "ItemSize"), (6, 0, 0, 0, 0, 0, clamp(read_int(new_item, "ItemSize"), 0, 34))):
            set_text(new_item, tag, value)
        for tag, value in zip(("uiIndex", *mag_tags), (class_id, *key)):
            set_text(mag, tag, value)
        roots["Magazines"].append(mag)
        stock_mags[key] = added["mags"][-1]
        if key[2] in standard_ammo and key[3] < 2:
            missing.discard(key[:2])

    templates = {}
    for i, item in sorted(src["Items"].items()):
        if read_int(item, "usItemClass") != IC_AMMO or (mag := class_row(src["Magazines"], i, item)) is None:
            continue
        cal, size, ammo, kind = (read_int(mag, tag) for tag in mag_tags)
        pair, ammo = (cal_map.get(cal, 0), size), at_map.get(ammo)
        if pair not in needed or skip_placeholder(i, item):
            continue
        if kind < 2:
            templates.setdefault(pair, (item, mag))
        key = (*pair, ammo, kind)
        reserve = len(missing) - (pair in missing and ammo in standard_ammo and kind < 2)
        if ammo in ammo_types_ids and 0 <= kind <= 3:
            if key not in stock_mags and next_item_id + reserve < MAX_ITEMS and len(mag_slots) > reserve:
                add_mag(item, mag, key)
            if key in stock_mags:
                iov_item_map[i] = stock_mags[key]
    ball = next(iter(ball_ids), min(standard_ammo, default=None))
    if ball is None:
        for pair, iov_id, gun_item, weapon, gun in guns_needing_ammo:
            if pair not in missing:
                continue
            items_root.remove(gun_item)
            weapons_root.remove(weapon)
            added["guns"].remove(gun["id"])
            added_guns.remove(gun)
            added_item_els.remove(gun_item)
            del iov_item_map[iov_id]
            report["warnings"].append(
                f"Removing IoV gun {iov_id} ({gun_item.findtext('szItemName', '')}): "
                f"no standard-issue magazine or ammo type for calibre {pair[0]}, size {pair[1]}")
        missing.clear()
    for pair in sorted(missing):
        fallback = ET.Element("ITEM")
        set_text(fallback, "usItemClass", IC_AMMO)
        item, mag = templates.get(pair, (fallback, ET.Element("MAGAZINE")))
        add_mag(item, mag, (*pair, ball, 0))
        ammo_name = "Ball" if ball in ball_ids else ammo_types[ball].findtext("name", "")
        name = f'{calibres[pair[0]].findtext("AmmoCaliber", "")} {pair[1]}rd {ammo_name}'.strip()
        for tag in ("szItemName", "szLongItemName", "szBRName"):
            set_text(added_item_els[-1], tag, name)

    item_names = stock_item_names | {item_name(item): read_int(item, "uiIndex") for item in added_item_els}
    for table, category, mask in (("Armours", "armours", IC_ARMOUR), ("Explosives", "explosives", IC_EXPLOSIVE_MASK)):
        slots = (i for i in range(MAX_ITEMS) if i not in rows[table])
        for i, item in sorted(src["Items"].items()):
            cname = item_name(item)
            record = class_row(src[table], i, item)
            if next_item_id >= MAX_ITEMS or not read_int(item, "usItemClass") & mask or not cname or cname in item_names or record is None:
                continue
            if skip_placeholder(i, item):
                continue
            class_id = next(slots, None)
            if class_id is None:
                break
            record = deepcopy(record)
            for child in record.findall("bIndoorModifier"):
                record.remove(child)
            set_text(record, "uiIndex", class_id)
            roots[table].append(record)
            iov_item_map[i] = item_names[cname] = next_item_id
            add_item(item, category, class_id=class_id)

    attachments = roots["Attachments"]
    pair_tags = ("attachmentIndex", "itemIndex")
    pairs = {tuple(read_int(row, tag) for tag in pair_tags) for row in attachments.findall("ATTACHMENT")}
    for row in src_roots["Attachments"].findall("ATTACHMENT"):
        if len(attachments) + 1 >= MAX_ATTACHMENTS:
            break
        if row.findtext("NASOnly", "0").strip() != "0":
            continue
        att, target = (read_int(row, tag, -1) for tag in pair_tags)
        source, target_item = src["Items"].get(att), src["Items"].get(target)
        if source is None or target_item is None or att in excluded or target in excluded:
            continue
        cname = item_name(source)
        dest = iov_item_map.get(target, item_names.get(item_name(target_item)))
        att_id = iov_item_map.get(att, item_names.get(cname))
        if not dest:
            continue
        if att_id is None:
            if not cname or next_item_id >= MAX_ITEMS or read_int(source, "usItemClass") & (
                    IC_WEAPON_MASK | IC_AMMO | IC_ARMOUR | IC_EXPLOSIVE_MASK):
                continue
            if skip_placeholder(att, source):
                continue
            att_id = iov_item_map[att] = item_names[cname] = next_item_id
            add_item(source, "attachments")
        if (att_id, dest) not in pairs:
            record = deepcopy(row)
            for child in record.findall("NASOnly"):
                record.remove(child)
            for tag, value in zip(pair_tags, (att_id, dest)):
                set_text(record, tag, value)
            attachments.append(record)
            pairs.add((att_id, dest))

    for item in added_item_els:
        for tag in ITEM_REF_TAGS:
            for el in list(item.findall(tag)):
                try:
                    old_id = int(el.text or "")
                except ValueError:
                    old_id = 0
                if old_id <= 0:
                    item.remove(el)
                    continue

                new_id = iov_item_map.get(old_id)
                if new_id is None and old_id in src["Items"] and old_id not in excluded:
                    name = item_name(src["Items"][old_id])
                    if name:
                        new_id = item_names.get(name)
                if type(new_id) is int and 0 < new_id < MAX_ITEMS:
                    el.text = str(new_id)
                else:
                    item.remove(el)

    sheets, bigitem_copies = append_stci_assets(stock, iov, base, out, added_item_els, report)
    merged_weapons = XmlRows(weapons_root, "WEAPON")
    valid_gun_ids = {idx for idx, item in XmlRows(items_root, "ITEM").items()
                     if read_int(item, "usItemClass") == IC_GUN and class_row(merged_weapons, idx, item) is not None}
    tony_added = dict(added, guns=[item_id for item_id in added["guns"] if item_id in valid_gun_ids])
    merchants = merge_merchants(stock, base, out, tony_added)
    accepted_guns = [gun for gun in added_guns if gun["id"] in valid_gun_ids]
    drops = prepare_campaign_drops(stock, base, out, drops_out, campaigns, accepted_guns, valid_gun_ids,
                                  ammo_types_ids, added, report)

    stock_gun_names = [item_name(item) for i, item in items.items()
                       if read_int(item, "usItemClass") & IC_WEAPON_MASK and class_row(weapons, i, item) is not None
                       and item.findtext("szItemName", "").strip().lower() not in ("", "nothing", "nada")]
    stock_gun_name_set = set(stock_gun_names)
    added_gun_ids = set(added["guns"])
    added_gun_items = [item for item in added_item_els if read_int(item, "uiIndex") in added_gun_ids]
    added_gun_names = [item_name(item) for item in added_gun_items]
    reliability = [read_int(item, "bReliability") for item in added_gun_items]
    sizes = [size for item in added_item_els if (size := read_int(item, "ItemSize")) != 99]
    report.update({f"added_{category}": len(ids) for category, ids in added.items()})
    report.update(stock_items=len(items), total_items=len(items_root.findall("ITEM")),
                  total_attachments=len(attachments.findall("ATTACHMENT")),
                  duplicate_weapons=len(added_gun_names) - len(set(added_gun_names) - stock_gun_name_set),
                  stock_duplicate_weapons=len(stock_gun_names) - len(stock_gun_name_set),
                  excluded_transform_guns=excluded_transform_guns,
                  excluded_placeholder_items=len(excluded_placeholder_ids),
                  reliability_range=[min(reliability, default=0), max(reliability, default=0)],
                  itemsize_max=max(sizes, default=0), iov_gun_ids=added["guns"])
    data = (json.dumps(report, indent=2, sort_keys=True) + "\n").encode()
    sound_copies = sound_output[0] + burst_output[0]
    # Check that every pending copy source can be opened before invalidating the marker.
    for source, _ in sound_copies + bigitem_copies:
        with open(source, "rb"):
            pass

    if os.path.exists(marker):
        os.unlink(marker)
    for source, dest in sound_copies:
        atomic_copy_file(source, dest, out)
    for _, root, dest in (sound_output, burst_output):
        atomic_write_xml(dest, root, out_root=out)
    for dest, sheet_data in sheets:
        atomic_write_bytes(dest, sheet_data, out_root=out)
    for source, dest in bigitem_copies:
        atomic_copy_file(source, dest, out)
    for key, root in roots.items():
        atomic_write_xml(os.path.join(out, directory, key + ".xml"), root, out_root=out)
    for dest, root, out_root in merchants + drops:
        atomic_write_xml(dest, root, out_root=out_root)
    if args.report:
        atomic_write_bytes(args.report, data)
    atomic_write_bytes(marker, data, out_root=out)


if __name__ == "__main__":
    main()
