#!/usr/bin/env python3
"""Audit mod maps and optionally build a zero-conflict UB overlay."""

import argparse
import json
import math
import os
from pathlib import Path
import re
import shutil
import struct
import sys
import tempfile


PROTECTED_SURFACE = {"h7","h8","h9","h10","h10a","h11","i9","i10","i10a","i11","i12","i13","j11","j12","j13","k15","k16"}
PROTECTED_UNDERGROUND = {"i13_b1","j13_b1","j14_b1","k14_b1","k15_b1","k15_b2","l15_b2","l15_b3"}
SECTOR_RE = re.compile(r'^([a-p](?:1[0-6]|[1-9]))(_b[1-3])?(_?a\d*)?\.dat$', re.I)

# Serialized uiFlags from worlddef.cpp, in map section order.
MAP_WORLDITEMS_SAVED = 0x00000008
MAP_AMBIENTLIGHTLEVEL_SAVED = 0x00000080
MAP_WORLDLIGHTS_SAVED = 0x00000004
MAP_FULLSOLDIER_SAVED = 0x00000001
MAP_EXITGRIDS_SAVED = 0x00000010
MAP_DOORTABLE_SAVED = 0x00000020
MAP_EDGEPOINTS_SAVED = 0x00000040
MAP_NPCSCHEDULES_SAVED = 0x00000100
LEGACY_MAP_INFO_BYTES = 100
MAP_INFO_BYTES = 32
# 36-byte OLD_OBJECTTYPE_101 at offset 8, five trailing field bytes,
# then padding to the four-byte alignment of its UINT32-containing union.
LEGACY_WORLD_ITEM_BYTES = 52

UB_OPTIONS = """[Campaign Settings]
USE_ENEMY_ARMY_XMLS = TRUE
ADD_RANDOM_ENEMY_TO_SECTOR = TRUE
MAKE_STRATEGIC_MOVEMENT_COSTS = TRUE

[Laptop Settings]
LINK_BOBBY = TRUE
LINK_INSURANCE = TRUE
LINK_FUNERAL = TRUE
"""


def inspect_map_sections(stream, size, pos, flags, major, minor):
    def skip(length):
        nonlocal pos
        if length < 0 or length > size - pos:
            raise EOFError
        pos += length

    def read(length):
        start = pos
        skip(length)
        stream.seek(start)
        data = stream.read(length)
        if len(data) != length:
            raise EOFError
        return data

    def count(fmt):
        return struct.unpack(fmt, read(struct.calcsize(fmt)))[0]

    legacy_map = major < 7.0
    legacy_items = major < 6.0 or minor <= 26
    map_info_bytes = LEGACY_MAP_INFO_BYTES if legacy_map else MAP_INFO_BYTES
    if legacy_map or minor < 28:
        object_data_bytes = 16
    elif minor < 30:
        object_data_bytes = 32
    else:
        object_data_bytes = 40 if minor == 30 else 48

    def bounded_count(record_bytes):
        entries = count("<i")
        if not 0 <= entries <= (size - pos) // record_bytes:
            raise EOFError
        return entries

    def skip_object():
        pod = read(5)
        exists = any(pod[:2]) and pod[2] != 0
        for _ in range(bounded_count(object_data_bytes + 4)):
            data = read(object_data_bytes)
            for _ in range(bounded_count(9)):
                skip_object()
            # The map has no item-class field. Use the serialized bLBE marker.
            if exists and data[2] == 0xff:
                skip(16)  # LBENODE POD
                for _ in range(bounded_count(9)):
                    skip_object()

    if flags & MAP_WORLDITEMS_SAVED:
        item_count = count("<I")
        if legacy_items:
            skip(item_count * LEGACY_WORLD_ITEM_BYTES)
        else:
            world_item_bytes = 12 if legacy_map else 16
            if item_count > (size - pos) // (world_item_bytes + 9):
                raise EOFError
            for _ in range(item_count):
                skip(world_item_bytes)
                skip_object()

    if flags & MAP_AMBIENTLIGHTLEVEL_SAVED:
        skip(3)
    if flags & MAP_WORLDLIGHTS_SAVED:
        colours = count("<B")
        if colours > 3:
            return False
        skip(colours * 4)
        for _ in range(count("<H")):
            skip(24)
            skip(count("<B"))

    map_info = read(map_info_bytes)
    map_version = map_info[9 if legacy_map else 26]
    if flags & MAP_FULLSOLDIER_SAVED:
        soldiers = map_info[8] if legacy_map else struct.unpack_from("<H", map_info, 24)[0]
        basic_bytes = 52 if legacy_map else 64
        for _ in range(soldiers):
            detailed = count("<B")
            skip(basic_bytes - 1)
            if detailed:
                if legacy_items:
                    skip(1040)
                else:
                    skip(239 if legacy_map else 263)
                    slots = bounded_count(17)
                    if slots > 55:  # NUM_INV_SLOTS
                        return False
                    for _ in range(slots):
                        skip_object()
                        skip(8)  # New item count and cycle count.
    if flags & MAP_EXITGRIDS_SAVED:
        skip(count("<H") * (7 if legacy_map else 12))
    if flags & MAP_DOORTABLE_SAVED:
        skip(count("<B") * (14 if legacy_map else 12))
    def inspect_tail(arrays, fmt, width):
        if flags & MAP_EDGEPOINTS_SAVED:
            for _ in range(arrays):
                points = count(fmt)
                skip(struct.calcsize(fmt) + points * width)
        if flags & MAP_NPCSCHEDULES_SAVED:
            skip(count("<B") * (36 if legacy_map else 52))
        return pos == size

    if map_version < 17 and flags & MAP_EDGEPOINTS_SAVED:
        start = pos
        try:
            if inspect_tail(4, "<B", 2):
                return True
        except EOFError:
            pass
        pos = start
        return inspect_tail(4, "<H", 4)
    return inspect_tail(8, "<H", 2 if legacy_map else 4)


def inspect_map_header(path, max_tileset):
    """Return whether the map has a valid header and plausible tile data."""
    try:
        with path.open("rb") as stream:
            size = os.fstat(stream.fileno()).st_size
            header = stream.read(25)
            if len(header) < 5:
                return False
            major_ver, minor = struct.unpack_from("<fB", header)
            if not math.isfinite(major_ver) or major_ver > 7.0 or minor > 31:
                return False
            if major_ver >= 7.0:
                base = 13
                if len(header) < base:
                    return False
                rows, cols = struct.unpack_from("<ii", header, 5)
                if not (16 <= rows <= 1024 and 16 <= cols <= 1024):
                    return False
            elif 4.0 <= major_ver < 7.0:
                base = 5
                rows, cols = 160, 160
            else:
                return False
            body_start = base + 12
            tiles = rows * cols
            counts_start = body_start + tiles * 2
            counts_size = tiles * 4
            counts_end = counts_start + counts_size
            if len(header) < body_start or size < counts_end:
                return False
            flags, tileset_id, soldier_size = struct.unpack_from("<IiI", header, base)
            if not 0 <= tileset_id <= min(max_tileset, 100) or not 100 <= soldier_size <= 8192:
                return False
            stream.seek(counts_start)
            counts = stream.read(counts_size)
            if len(counts) != counts_size or counts.count(0) == counts_size or counts.count(255) == counts_size:
                return False
            # Six counts are packed into four bytes. Object records have a 16-bit subindex.
            records_bytes = sum(
                2 * ((land & 0x0F) + (obj_struct >> 4) + (shadow_roof & 0x0F)
                     + (shadow_roof >> 4) + (onroof & 0x0F)) + 3 * (obj_struct & 0x0F)
                for land, obj_struct, shadow_roof, onroof in struct.iter_unpack("4B", counts)
            )
            room_bytes = tiles * (2 if minor >= 29 else 1)
            pos = counts_end + records_bytes + room_bytes
            if major_ver == 6.0 and minor <= 26:
                # Old Russian maps can have 37 extra UINT32s before the rooms.
                # Use the padded layout only if its sections validate through EOF.
                try:
                    if inspect_map_sections(stream, size, pos + 37 * 4, flags, major_ver, minor):
                        return True
                except EOFError:
                    pass
            return inspect_map_sections(stream, size, pos, flags, major_ver, minor)
    except (OSError, EOFError, RecursionError):
        return False


def sector_key(match):
    base, depth, alternate = match.groups()
    base = base.lower()
    suffix = (depth or "").lower() + (alternate or "").lower().lstrip("_")
    return base, base + suffix, bool(depth)


def mod_maps(mod):
    if mod.is_symlink():
        return
    children = sorted(mod.iterdir(), key=lambda path: path.name)
    directories = {}
    for path in children:
        name = path.name.casefold()
        if name in {"maps", "radarmaps"} and not path.is_symlink() and path.is_dir():
            if name in directories:
                raise ValueError(f"Conflicting directories: {directories[name]} and {path}")
            directories[name] = path
    radar_dir = directories.get("radarmaps")
    radars = {}
    if radar_dir is not None and not radar_dir.is_symlink():
        for path in sorted(radar_dir.iterdir(), key=lambda path: path.name):
            if path.is_symlink():
                continue
            if path.suffix.lower() == ".sti" and path.is_file():
                key = path.stem.lower()
                if key in radars:
                    raise ValueError(f"Conflicting radar files: {radars[key]} and {path}")
                radars[key] = path

    maps_dir = directories.get("maps", mod)
    if maps_dir.is_symlink():
        return
    for path in sorted(maps_dir.iterdir(), key=lambda path: path.name):
        if path.is_symlink():
            continue
        match = SECTOR_RE.fullmatch(path.name)
        if match is None or not path.is_file():
            continue
        base, key, underground = sector_key(match)
        radar = radars.get(path.stem.lower()) or radars.get(key)
        if radar is None and match.group(3):
            radar = radars.get(base + (match.group(2) or "").lower()
                               + "_" + match.group(3).lower().lstrip("_"))
        yield path, base, key, underground, radar


def slf_sectors(archive):
    with archive.open("rb") as stream:
        header = stream.read(532)
        if len(header) != 532:
            raise ValueError(f"Truncated SLF header: {archive}")
        count = struct.unpack_from("<i", header, 512)[0]
        version = struct.unpack_from("<H", header, 522)[0]
        stride = 280 if version >= 0x200 else 276
        start = stream.seek(0, os.SEEK_END) - count * stride
        if count < 0 or start < len(header):
            raise ValueError(f"Invalid SLF directory: {archive}")
        stream.seek(start)
        for _ in range(count):
            entry = stream.read(stride)
            if len(entry) != stride:
                raise ValueError(f"Truncated SLF directory: {archive}")
            if entry[264] != 0:  # FILE_OK
                continue
            name = entry[:256].split(b"\0", 1)[0].decode("latin-1").replace("\\", "/")
            match = SECTOR_RE.fullmatch(name.rsplit("/", 1)[-1])
            if match:
                offset, length = struct.unpack_from("<II", entry, 256)
                if not length or offset < len(header) or offset + length > start:
                    raise ValueError(f"Invalid SLF map data: {archive}: {name}")
                _, key, underground = sector_key(match)
                yield key, underground


def collect_protected(directory):
    if directory.is_symlink():
        return
    for _, _, key, underground, _ in mod_maps(directory):
        yield key, underground
    for archive in directory.rglob("*"):
        if archive.suffix.casefold() == ".slf" and archive.is_file():
            yield from slf_sectors(archive)


def audit(mods, max_tileset, protect_dirs=()):
    maps = [item for mod in mods for item in mod_maps(mod)]
    protected_surface = set(PROTECTED_SURFACE)
    protected = protected_surface | PROTECTED_UNDERGROUND
    for directory in protect_dirs:
        for key, underground in collect_protected(directory):
            protected.add(key)
            if not underground:
                protected_surface.add(key)
    accepted_surface = set()
    claimed = set()
    accepted = []
    report = dict.fromkeys((
        "accepted_surface", "accepted_underground", "skipped_protected",
        "skipped_duplicate", "skipped_orphan", "skipped_bad_header",
        "total_tracona_surface",
    ), 0)
    report["entries"] = []

    for path, base, key, underground, radar in sorted(maps, key=lambda item: item[3]):
        if key in protected:
            status, count = "SKIP_PROTECTED_CORE", "skipped_protected"
        elif not inspect_map_header(path, max_tileset):
            status, count = "SKIP_BAD_HEADER", "skipped_bad_header"
        elif key in claimed:
            status, count = "SKIP_CONFLICT_DUPLICATE", "skipped_duplicate"
        elif underground and base not in protected_surface and base not in accepted_surface:
            status, count = "SKIP_ORPHAN_UNDERGROUND", "skipped_orphan"
        else:
            status = "ACCEPT_ZERO_CONFLICT"
            count = "accepted_underground" if underground else "accepted_surface"
            claimed.add(key)
            accepted.append((path, radar))
            if not underground and not SECTOR_RE.fullmatch(path.name).group(3):
                accepted_surface.add(base)

        report[count] += 1
        report["entries"].append({"path": str(path), "sector": key, "status": status})

    report["total_tracona_surface"] = len(PROTECTED_SURFACE | accepted_surface)
    return report, accepted


def build_overlay(out_dir, accepted):
    names = ("Maps", "Radarmaps", "UB_Options.ini")
    for directory in (out_dir, out_dir / "Maps", out_dir / "Radarmaps"):
        if directory.is_symlink():
            raise ValueError(f"Overlay directory is a symlink: {directory}")
    out_dir.parent.mkdir(parents=True, exist_ok=True)
    temp = Path(tempfile.mkdtemp(prefix=f".{out_dir.name}-", dir=out_dir.parent))
    keep_backup = False
    try:
        staging = temp / "overlay"
        maps_dir = staging / "Maps"
        radar_dir = staging / "Radarmaps"
        maps_dir.mkdir(parents=True)
        radar_dir.mkdir()
        for path, radar in accepted:
            base, depth, alternate = SECTOR_RE.fullmatch(path.name).groups()
            stem = (base + (depth or "") +
                    ("_" + alternate.lstrip("_") if alternate else "")).upper()
            for src, dst in ((path, maps_dir / (stem + ".DAT")),
                             (radar, radar_dir / (stem + ".STI"))):
                if src is None:
                    continue
                if src.is_symlink() or any(parent.is_symlink() for parent in src.parents):
                    raise ValueError(f"Overlay source is a symlink: {src}")
                shutil.copyfile(src, dst, follow_symlinks=False)
        (staging / "UB_Options.ini").write_text(UB_OPTIONS, encoding="utf-8")

        if not out_dir.exists():
            staging.rename(out_dir)
            return

        # Keep unrelated overlay files in place and restore replaced entries if publication fails.
        backups = temp / "previous"
        backups.mkdir()
        replaced = []
        published = []
        try:
            existing = list(out_dir.iterdir())
            for name in names:
                target = out_dir / name
                for previous in existing:
                    if previous.name.casefold() == name.casefold():
                        previous.rename(backups / previous.name)
                        replaced.append(previous.name)
                (staging / name).rename(target)
                published.append(name)
        except BaseException:
            keep_backup = True
            for name in reversed(published):
                (out_dir / name).rename(staging / name)
            for name in reversed(replaced):
                (backups / name).rename(out_dir / name)
            keep_backup = False
            raise
    finally:
        if keep_backup:
            print(f"Overlay rollback failed. Backup preserved at {backups.absolute()}", file=sys.stderr)
        else:
            shutil.rmtree(temp)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mod", type=Path, action="append", required=True, metavar="DIR")
    parser.add_argument("--protect-dir", action="append", default=[], type=Path, metavar="DIR")
    parser.add_argument("--build-overlay", type=Path, metavar="OUT_DIR")
    parser.add_argument("--report", type=Path, metavar="JSON_PATH")
    parser.add_argument("--max-tileset", type=int, default=100)
    args = parser.parse_args()

    report, accepted = audit(args.mod, args.max_tileset, args.protect_dir)
    if args.build_overlay is not None:
        build_overlay(args.build_overlay, accepted)
    if args.report is not None:
        args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    print(" ".join(f"{key}={value}" for key, value in report.items() if key != "entries"))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
