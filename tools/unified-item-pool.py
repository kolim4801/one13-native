#!/usr/bin/env python3
"""Merge JA2 campaign item tables and their weapon assets."""

import argparse
from contextlib import contextmanager
from copy import deepcopy
import ctypes
import errno
import json
import os
from pathlib import Path
import shutil
import struct
import sys
import tempfile
import xml.etree.ElementTree as ET


TABLES = {
    "Items": ("ITEMLIST", "ITEM"),
    "Weapons": ("WEAPONLIST", "WEAPON"),
    "Magazines": ("MAGAZINELIST", "MAGAZINE"),
    "Armours": ("ARMOURLIST", "ARMOUR"),
    "Explosives": ("EXPLOSIVELIST", "EXPLOSIVE"),
    "AmmoTypes": ("AMMOTYPELIST", "AMMOTYPE"),
    "AmmoStrings": ("AMMOLIST", "AMMO"),
    # This engine reads AmmoStrings.xml for calibre indices.
    "Calibres": (None, "CALIBRE"),
    "Attachments": ("ATTACHMENTLIST", "ATTACHMENT"),
}
ASSETS = ((("Sounds", "Weapons"), ".wav"), (("BigItems",), ".sti"))
POOL_TRANSACTION_PREFIX = ".ja2n-pool-transaction-"
POOL_TRANSACTION_MARKER = "target.json"
IC_WEAPON_MASK = 0x0002 | 0x0004 | 0x0008 | 0x0010 | 0x0020 | 0x0040 | 0x0080
IC_EXPLOSIVE_MASK = 0x0100 | 0x0200
IC_AMMO = 0x0400
IC_ARMOUR = 0x0800
ITEM_REF_TAGS = ("DefaultAttachment", "BloodiedItem", "DiscardedLauncherItem", "buddyitem", "randomitem")


def warn(message):
    print(f"warning: {message}", file=sys.stderr)


def find_path(directory, *parts):
    for part in parts:
        if not directory.is_dir():
            return None
        matches = [entry for entry in directory.iterdir()
                   if entry.name.casefold() == part.casefold()]
        if len(matches) > 1:
            raise ValueError(f"Conflicting paths for {part} in {directory}")
        if not matches:
            return None
        directory = matches[0]
    return directory


def load_table(directory, table):
    path = find_path(directory, "TableData", "Items", f"{table}.xml")
    return read_table(path, table)


def read_table(path, table):
    if path is None:
        return None
    try:
        root = ET.parse(path).getroot()
        if table == "AmmoStrings" and root.tag in ("AMMOLIST", "AMMOSTRINGLIST"):
            root.tag = "AMMOLIST"
            for record in root.findall("AMMOSTRING"):
                record.tag = "AMMO"
        expected = TABLES[table][0]
        if expected is not None and root.tag != expected:
            raise ValueError(f"unexpected root <{root.tag}>")
    except (OSError, ET.ParseError, ValueError, LookupError) as error:
        warn(f"{path}: {error}")
        return None
    indexed(root, table)
    return root


def number(record, tag):
    value = record.findtext(tag, "").strip()
    try:
        return int(value, 16 if value.lower().startswith("0x") else 10)
    except ValueError:
        return None


def set_number(record, tag, value):
    field = record.find(tag)
    if field is None:
        field = ET.SubElement(record, tag)
    field.text = str(value)


def rows(root, table):
    if root is not None:
        yield from root.findall(TABLES[table][1])


def indexed(root, table):
    result = {}
    for pos, record in enumerate(rows(root, table)):
        index = pos if table == "AmmoStrings" else number(record, "uiIndex")
        if index is not None and index >= 0:
            if index in result:
                raise ValueError(f"{table}: duplicate uiIndex {index}")
            result[index] = record
    return result


def normalized(record, tag):
    return record.findtext(tag, "").strip().lower()


def ammo_type_key(record):
    fields = tuple(sorted(
        (child.tag, (child.text or "").strip().lower())
        for child in record
        if child.tag != "uiIndex" and (child.text or "").strip()
    ))
    return fields if fields else None


def item_key(record):
    return number(record, "usItemClass"), normalized(record, "szItemName")


def companion_key(record):
    if record is None:
        return ()
    return tuple(sorted(
        (child.tag, (child.text or "").strip().lower())
        for child in record
        if child.tag not in ("uiIndex", "szWeaponName")
    ))


def attachment_key(record):
    return number(record, "attachmentIndex"), number(record, "itemIndex")


def merge_ammo(table, source, master, next_ids, base_ids, key_for):
    known = {}
    for index, record in indexed(master, table).items():
        if table == "AmmoStrings" and index == 0:
            continue
        key = key_for(record)
        if key is not None and 0 <= index <= 255:
            known.setdefault(key, index)

    remap = {}
    for old_id, record in source.items():
        if table == "AmmoStrings" and old_id == 0:
            if next(rows(master, table), None) is None:
                placeholder = deepcopy(record)
                set_number(placeholder, "uiIndex", 0)
                master.append(placeholder)
            remap[old_id] = 0
            continue
        key = key_for(record)
        if key is not None and key in known:
            new_id = known[key]
        elif table == "AmmoTypes" and key is None and old_id in base_ids and old_id <= 255:
            new_id = old_id
        else:
            new_id = next_ids[table]
            if new_id > 255:
                warn(f"{table}: skipped ID {old_id}: no available UINT8 ID (maximum 255)")
                remap[old_id] = None
                continue
            next_ids[table] += 1
            copy = deepcopy(record)
            set_number(copy, "uiIndex", new_id)
            master.append(copy)
            if key is not None:
                known[key] = new_id
        remap[old_id] = new_id
    return remap


def companion_table(item_class):
    if item_class & IC_WEAPON_MASK:
        return "Weapons"
    if item_class & IC_EXPLOSIVE_MASK:
        return "Explosives"
    if item_class == IC_AMMO:
        return "Magazines"
    if item_class == IC_ARMOUR:
        return "Armours"
    return None


def remap_field(record, tag, remap, base_ids):
    old_id = number(record, tag)
    new_id = remap.get(old_id, old_id if old_id == 0 or old_id in base_ids else None)
    if new_id is None:
        return old_id is None
    if not 0 <= new_id <= 255:
        return False
    if old_id in remap:
        set_number(record, tag, new_id)
    return True


def asset_files(directory, parts, suffix):
    path = find_path(directory, *parts)
    if path is not None and path.is_dir():
        seen = set()
        for entry in sorted(path.iterdir()):
            if entry.suffix.lower() != suffix or not entry.is_file():
                continue
            name = entry.name.casefold()
            if name in seen:
                raise ValueError(f"Conflicting asset filename: {entry}")
            seen.add(name)
            yield entry


def check_output_directory(directory, out_dir):
    root = out_dir.absolute()
    current = root
    for part in (None, *directory.absolute().relative_to(root).parts):
        if part is not None:
            current /= part
        if current.is_symlink():
            raise ValueError(f"Symlink output directory: {current}")
    if not directory.resolve().is_relative_to(root.resolve()):
        raise ValueError(f"Output directory outside pool: {directory}")


def check_output_file(path, out_dir):
    check_output_directory(path.parent, out_dir)
    if path.is_symlink():
        path.unlink()
    if not path.resolve().is_relative_to(out_dir.resolve()):
        raise ValueError(f"Output file outside pool: {path}")


@contextmanager
def atomic_output(target, out_dir):
    check_output_file(target, out_dir)
    with tempfile.NamedTemporaryFile(dir=target.parent, delete=False) as handle:
        temporary = Path(handle.name)
    try:
        yield temporary
        os.replace(temporary, target)
    finally:
        temporary.unlink(missing_ok=True)


def recover_pool(out_dir):
    if out_dir.exists() or out_dir.is_symlink() or not out_dir.parent.is_dir():
        return
    out_dir = out_dir.resolve()
    target = json.dumps(str(out_dir)).encode("ascii")
    backups = []
    for work in out_dir.parent.iterdir():
        if not work.name.startswith(POOL_TRANSACTION_PREFIX) or work.is_symlink() or not work.is_dir():
            continue
        marker = work / POOL_TRANSACTION_MARKER
        backup = work / "previous"
        if (not backup.is_symlink() and backup.is_dir()
                and not marker.is_symlink() and marker.is_file()
                and marker.read_bytes() == target):
            backups.append(backup)
    if len(backups) > 1:
        raise ValueError(f"Multiple publication backups for {out_dir}")
    if backups:
        os.replace(backups[0], out_dir)


def exchange_directories(stage, out_dir) -> bool:
    renameat2 = getattr(ctypes.CDLL(None, use_errno=True), "renameat2", None)
    if renameat2 is None:
        return False
    renameat2.argtypes = (ctypes.c_int, ctypes.c_char_p, ctypes.c_int,
                          ctypes.c_char_p, ctypes.c_uint)
    renameat2.restype = ctypes.c_int
    at_fdcwd, rename_exchange = -100, 2
    if renameat2(at_fdcwd, os.fsencode(stage), at_fdcwd, os.fsencode(out_dir),
                 rename_exchange) != 0:
        error = ctypes.get_errno()
        if error in (errno.ENOSYS, errno.EINVAL, errno.EOPNOTSUPP,
                     getattr(errno, "ENOTSUP", errno.EOPNOTSUPP)):
            return False
        raise OSError(error, os.strerror(error), str(out_dir))
    return True


@contextmanager
def staged_pool(out_dir):
    out_dir = out_dir.resolve()
    out_dir.parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix=POOL_TRANSACTION_PREFIX, dir=out_dir.parent))
    stage = work / "pool"
    backup = work / "previous"
    published = False
    try:
        (work / POOL_TRANSACTION_MARKER).write_bytes(json.dumps(str(out_dir)).encode("ascii"))
        if out_dir.exists():
            shutil.copytree(out_dir, stage, symlinks=True)
        else:
            stage.mkdir()
        yield stage
        if out_dir.exists() and sys.platform == "linux" and exchange_directories(stage, out_dir):
            published = True
            return
        if out_dir.exists():
            os.replace(out_dir, backup)
        try:
            os.replace(stage, out_dir)
        except BaseException:
            if backup.exists():
                os.replace(backup, out_dir)
            raise
        published = True
    finally:
        if published or not backup.exists():
            shutil.rmtree(work)


def slf_member_paths(archive):
    with archive.open("rb") as stream:
        header = stream.read(532)
        if len(header) != 532:
            raise ValueError(f"Truncated SLF header: {archive}")
        count = struct.unpack_from("<i", header, 512)[0]
        version = struct.unpack_from("<H", header, 522)[0]
        version = (version >> 8) or version  # Also accept major versions encoded as 0xMM00.
        stride = 276 if version <= 1 else 280
        prefix = header[256:512].split(b"\0", 1)[0].decode("latin-1").replace("\\", "/").strip("/")
        start = stream.seek(0, os.SEEK_END) - count * stride
        if count < 0 or start < len(header):
            raise ValueError(f"Invalid SLF directory: {archive}")
        stream.seek(start)
        for _ in range(count):
            entry = stream.read(stride)
            if len(entry) != stride:
                raise ValueError(f"Truncated SLF directory: {archive}")
            name = entry[:256].split(b"\0", 1)[0].decode("latin-1").replace("\\", "/").lstrip("/")
            if name and entry[264] == 0:  # FILE_OK
                yield (f"{prefix}/{name}" if prefix else name).casefold()


def copy_assets(base_dirs, extra_dirs, out_dir, previous_assets):
    copied = []
    archive_dirs = set(base_dirs)
    for directory in base_dirs:
        if directory.name.casefold() in {"data", "data-ub"}:
            for name in ("Data", "Data-UB"):
                sibling = find_path(directory.parent, name)
                if sibling is not None:
                    archive_dirs.add(sibling)
    archived = {
        member
        for directory in sorted(archive_dirs)
        for archive in asset_files(directory, (), ".slf")
        for member in slf_member_paths(archive)
    }
    for parts, suffix in ASSETS:
        prefix = "/".join(parts).casefold()
        reserved = {
            entry.name.casefold()
            for directory in base_dirs
            for entry in asset_files(directory, parts, suffix)
        }
        target = out_dir
        for part in parts:
            target = find_path(target, part) or target / part
        check_output_directory(target, out_dir)
        if target.is_dir():
            for entry in target.iterdir():
                if entry.suffix.lower() == suffix and (entry.is_symlink() or entry.is_file()):
                    name = entry.name.casefold()
                    if (previous_assets is None  # Legacy pool without asset ownership records.
                            or entry.relative_to(out_dir).as_posix().casefold() in previous_assets
                            or name in reserved or f"{prefix}/{name}" in archived):
                        check_output_file(entry, out_dir)
                        entry.unlink(missing_ok=True)
        for directory in extra_dirs:
            for entry in asset_files(directory, parts, suffix):
                name = entry.name.casefold()
                if name in reserved or f"{prefix}/{name}" in archived or entry.is_symlink():
                    continue
                dst = find_path(target, entry.name) or target / entry.name
                target.mkdir(parents=True, exist_ok=True)
                with atomic_output(dst, out_dir) as temporary:
                    shutil.copyfile(entry, temporary, follow_symlinks=False)
                reserved.add(name)
                copied.append(dst.relative_to(out_dir).as_posix())
    return copied


def resolve_master_tables(base_dirs):
    """Resolve the highest active item bundle with complete class references."""
    loaded = {}

    def table_at(directory, table):
        key = directory, table
        if key not in loaded:
            loaded[key] = load_table(directory, table)
        return loaded[key]

    for directory in reversed(base_dirs):
        items = table_at(directory, "Items")
        if items is None:
            continue
        if not indexed(items, "Items"):
            warn(f"{directory}: skipping item bundle layer: Items.xml has no indexed items")
            continue

        required = {table: set() for table in ("Weapons", "Magazines", "Armours", "Explosives")}
        for item in rows(items, "Items"):
            table = companion_table(number(item, "usItemClass") or 0)
            if table is not None:
                required[table].add(number(item, "ubClassIndex"))

        master = {"Items": items}
        for table in TABLES:
            if table == "Items":
                continue
            indices = required.get(table)
            for layer in reversed(base_dirs):
                root = table_at(layer, table)
                if root is None:
                    continue
                missing = indices - indexed(root, table).keys() if indices else set()
                if missing:
                    warn(f"{layer}: skipping {table}.xml override: missing "
                         f"{len(missing)} ubClassIndex reference(s) from {directory}/Items.xml")
                    continue
                master[table] = root
                break
            if indices and table not in master:
                warn(f"{directory}: skipping item bundle: no compatible {table}.xml")
                break
        else:
            return master
    return {}


def build_superset_pool(base_dirs, extra_layers, out_dir, manifest_path=None):
    """Build the merged pool and return the manifest written to disk."""
    base_dirs = [Path(directory) for directory in base_dirs]
    extra_groups = [
        tuple(Path(directory) for directory in
              (group.split(",") if isinstance(group, str)
               else (group,) if isinstance(group, os.PathLike) else group))
        for group in extra_layers
    ]
    out_dir = Path(out_dir)
    manifest_path = (
        Path(manifest_path) if manifest_path is not None
        else out_dir / "pool-manifest.json"
    )
    check_output_directory(out_dir, out_dir)
    recover_pool(out_dir)
    table_data = find_path(out_dir, "TableData") or out_dir / "TableData"
    output_tables = find_path(table_data, "Items") or table_data / "Items"
    check_output_directory(output_tables, out_dir)
    check_output_directory(manifest_path.parent, out_dir)
    out_dir = out_dir.resolve()
    output_tables = output_tables.resolve()
    manifest_path = manifest_path.parent.resolve() / manifest_path.name

    master = resolve_master_tables(base_dirs)
    valid_tables = set(master)
    for table, (root_tag, _) in TABLES.items():
        if table not in master:
            master[table] = ET.Element(root_tag or table)

    base_ids = {
        table: set(indexed(root, table))
        for table, root in master.items() if table != "Attachments"
    }
    next_ids = {
        table: max(ids, default=0) + 1 for table, ids in base_ids.items()
    }
    base_item_max = max(base_ids["Items"], default=0)
    base_companions = {
        table: indexed(master[table], table)
        for table in ("Weapons", "Magazines", "Armours", "Explosives")
    }
    item_ids = {}
    for index, record in indexed(master["Items"], "Items").items():
        item_class, name = item_key(record)
        table = companion_table(item_class or 0)
        companion = base_companions.get(table, {}).get(number(record, "ubClassIndex"))
        item_ids.setdefault((item_class, name, companion_key(companion)), index)
    attachment_pairs = {
        attachment_key(record) for record in rows(master["Attachments"], "Attachments")
    }
    counted_tables = ("Items", "Weapons", "Magazines", "Armours", "Explosives", "Attachments")
    base_counts = {table: sum(1 for _ in rows(master[table], table))
                   for table in counted_tables}
    remaps = {}

    prev_assigned = {}
    previous_assets = set()
    if not manifest_path.is_symlink() and manifest_path.is_file():
        with manifest_path.open(encoding="utf-8") as handle:
            old_manifest = json.load(handle)
        prev_assigned = old_manifest.get("assigned_items", {})
        previous_assets = ({path.casefold() for path in old_manifest["copied_assets"]}
                           if "copied_assets" in old_manifest else None)
    assigned_items = {
        k: v for k, v in prev_assigned.items()
        if isinstance(v, int) and base_item_max < v < 16000
    }
    taken_ids = set(base_ids["Items"]) | set(base_ids["Weapons"])
    used_ids = taken_ids | set(assigned_items.values())

    for group in extra_groups:
        directory = ",".join(map(str, group))
        source_ids = {table: {} for table in TABLES if table != "Attachments"}
        source_attachments = {}
        for layer in group:
            for table in TABLES:
                if table == "Calibres":
                    continue
                root = load_table(layer, table)
                if root is None:
                    continue
                if table == "Attachments":
                    pairs = {}
                    for record in rows(root, table):
                        pair = attachment_key(record)
                        if None not in pair:
                            pairs.setdefault(pair, record)
                    source_attachments.update(pairs)
                else:
                    source_ids[table].update(indexed(root, table))
        calibre_map = merge_ammo(
            "AmmoStrings", source_ids["AmmoStrings"],
            master["AmmoStrings"],
            next_ids, base_ids["AmmoStrings"],
            lambda record: normalized(record, "AmmoCaliber") or None,
        )
        ammo_type_map = merge_ammo(
            "AmmoTypes", source_ids["AmmoTypes"],
            master["AmmoTypes"],
            next_ids, base_ids["AmmoTypes"], ammo_type_key,
        )

        item_remap = {}
        # A dropped ID must never fall back to an unrelated base item.
        dropped = set()
        limit_drops = 0
        added_items = []
        for old_id, record in source_ids["Items"].items():
            item_class, name = item_key(record)
            if old_id <= 0 or item_class is None or item_class <= 0 or not name:
                if old_id > 0:
                    dropped.add(old_id)
                continue
            table = companion_table(item_class)
            class_index = number(record, "ubClassIndex")
            companion = None
            from_mod = False
            if table is not None:
                companion = source_ids[table].get(class_index)
                from_mod = companion is not None
                if not from_mod:
                    companion = base_companions[table].get(class_index)
                if companion is None:
                    dropped.add(old_id)
                    warn(f"{directory}: skipped item {old_id}: missing {table} record for ubClassIndex {class_index}")
                    continue
                companion = deepcopy(companion)
            if from_mod and (
                    (table in ("Weapons", "Magazines")
                     and not remap_field(companion, "ubCalibre", calibre_map, base_ids["AmmoStrings"]))
                    or (table == "Magazines"
                        and not remap_field(companion, "ubAmmoType", ammo_type_map, base_ids["AmmoTypes"]))):
                dropped.add(old_id)
                warn(f"{directory}: skipped item {old_id}: calibre or ammo type exceeds available UINT8 IDs")
                continue
            key = (item_class, name, companion_key(companion))
            if key in item_ids:
                item_remap[old_id] = item_ids[key]
                continue
            legacy_slot = f"{item_class}:{name}"
            slot_key = json.dumps(key, separators=(",", ":"), ensure_ascii=False) if companion is not None else legacy_slot
            if slot_key != legacy_slot and slot_key not in assigned_items and legacy_slot in assigned_items:
                assigned_items[slot_key] = assigned_items.pop(legacy_slot)
            if slot_key in assigned_items and assigned_items[slot_key] not in taken_ids:
                new_id = assigned_items[slot_key]
            else:
                while next_ids["Items"] in used_ids:
                    next_ids["Items"] += 1
                new_id = next_ids["Items"]
                if new_id >= 16000:
                    dropped.add(old_id)
                    limit_drops += 1
                    continue
                next_ids["Items"] += 1
                assigned_items[slot_key] = new_id
                used_ids.add(new_id)
            taken_ids.add(new_id)
            item_ids[key] = item_remap[old_id] = new_id
            item = deepcopy(record)
            set_number(item, "uiIndex", new_id)

            if companion is not None:
                if table == "Weapons":
                    new_class_index = new_id
                else:
                    new_class_index = next_ids[table]
                    next_ids[table] += 1
                set_number(companion, "uiIndex", new_class_index)
                set_number(item, "ubClassIndex", new_class_index)
                master[table].append(companion)
            master["Items"].append(item)
            added_items.append(item)

        if limit_drops:
            warn(f"{directory}: skipped {limit_drops} items at the 16000 item limit")
        remaps[directory] = {
            "items": item_remap,
            "calibres": {old: new for old, new in calibre_map.items() if new is not None},
            "ammo_types": {old: new for old, new in ammo_type_map.items() if new is not None},
        }

        references = {index: index for index in base_ids["Items"]} | dict.fromkeys(dropped) | item_remap
        for item in added_items:
            for child in list(item):
                if child.tag not in ITEM_REF_TAGS:
                    continue
                text = (child.text or "").strip()
                try:
                    val = int(text, 16 if text.lower().startswith("0x") else 10)
                except ValueError:
                    continue
                if val <= 0:
                    continue
                mapped = references.get(val)
                if mapped is None:
                    item.remove(child)
                elif mapped != val:
                    child.text = str(mapped)

        for original, record in source_attachments.items():
            if any(index is None or index < 0 for index in original):
                continue
            pair = tuple(references.get(index) for index in original)
            if None in pair:
                continue
            if pair in attachment_pairs:
                continue
            attachment = deepcopy(record)
            set_number(attachment, "attachmentIndex", pair[0])
            set_number(attachment, "itemIndex", pair[1])
            master["Attachments"].append(attachment)
            attachment_pairs.add(pair)

    with staged_pool(out_dir) as stage:
        output_tables = stage / output_tables.relative_to(out_dir)
        manifest_path = stage / manifest_path.relative_to(out_dir)
        output_tables.mkdir(parents=True, exist_ok=True)
        for table, root in master.items():
            filename = f"{table}.xml"
            target = find_path(output_tables, filename) or output_tables / filename
            if table not in valid_tables and len(root) == 0:
                check_output_file(target, stage)
                target.unlink(missing_ok=True)
                continue
            tree = ET.ElementTree(root)
            ET.indent(tree, space="  ")
            with atomic_output(target, stage) as temporary:
                tree.write(temporary, encoding="utf-8", xml_declaration=True)

        extra_dirs = [layer for group in extra_groups for layer in reversed(group)]
        copied_assets = copy_assets(base_dirs, extra_dirs, stage, previous_assets)
        manifest = {"base_item_count": base_counts["Items"]}
        for table in counted_tables:
            total = sum(1 for _ in rows(master[table], table))
            manifest[f"added_{table.lower()}"] = total - base_counts[table]
        manifest["total_items"] = manifest["base_item_count"] + manifest["added_items"]
        manifest["remaps"] = remaps
        manifest["assigned_items"] = assigned_items
        manifest["copied_assets"] = copied_assets
        manifest_path.parent.mkdir(parents=True, exist_ok=True)
        with atomic_output(manifest_path, stage) as temporary:
            with temporary.open("w", encoding="utf-8") as handle:
                json.dump(manifest, handle, indent=2, ensure_ascii=False)
                handle.write("\n")
    return manifest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", action="append", default=[], metavar="DIR",
                        help="base data directory, in low-to-high precedence order")
    parser.add_argument("--extra-layer", "--extra-mod", action="append", default=[],
                        metavar="DIR[,DIR...]",
                        help="one campaign's data layers, in low-to-high precedence order")
    parser.add_argument("--out", required=True, metavar="DIR")
    parser.add_argument("--manifest", metavar="JSON_PATH")
    args = parser.parse_args()
    manifest = build_superset_pool(args.base, args.extra_layer, args.out, args.manifest)
    print(f"{manifest['total_items']} items (+{manifest['added_items']}), "
          f"{manifest['added_weapons']} new weapons, "
          f"{manifest['added_attachments']} new attachments")
    return 0


if __name__ == "__main__":
    sys.exit(main())
