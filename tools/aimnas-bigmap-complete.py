#!/usr/bin/env python3
"""Center JA2 maps in a larger grid and emit little-endian v7.31 maps."""

import argparse
from contextlib import contextmanager
import json
import math
import os
from pathlib import Path
import re
import shutil
import struct
import sys
import tempfile


LAYERS = ("land", "obj", "struct", "shadow", "roof", "onroof")
SECTOR = re.compile(r"[A-P](?:[1-9]|1[0-6])(?:_B[1-3])?(?:_A)?\.DAT")
MAP_FULLSOLDIER_SAVED = 0x01
MAP_WORLDITEMS_SAVED = 0x08
MAP_EDGEPOINTS_SAVED = 0x40


@contextmanager
def staged_output(destination):
    with tempfile.NamedTemporaryFile(dir=destination.parent, delete=False) as handle:
        temporary = Path(handle.name)
    try:
        yield temporary
    finally:
        temporary.unlink(missing_ok=True)


@contextmanager
def atomic_output(destination):
    with staged_output(destination) as temporary:
        yield temporary
        os.replace(temporary, destination)


@contextmanager
def sector_output(destination, radar_target, radar_source):
    if radar_target is None:
        with atomic_output(destination) as temporary:
            yield temporary
        return

    with staged_output(destination) as temporary, staged_output(radar_target) as radar_temporary:
        yield temporary
        shutil.copyfile(radar_source, radar_temporary)
        backup_dir = None
        backup = None
        try:
            if destination.exists() or destination.is_symlink():
                backup_dir = Path(tempfile.mkdtemp(dir=destination.parent))
                backup = backup_dir / destination.name
                shutil.copy2(destination, backup, follow_symlinks=False)
            os.replace(temporary, destination)
            try:
                os.replace(radar_temporary, radar_target)
            except BaseException:
                if backup is None:
                    destination.unlink()
                else:
                    try:
                        os.replace(backup, destination)
                    except OSError:
                        # Keep the original available if the filesystem prevents rollback.
                        backup_dir = None
                        raise
                raise
        finally:
            if backup_dir is not None:
                shutil.rmtree(backup_dir)


class Reader:
    def __init__(self, data, pos=0):
        self.data = data
        self.pos = pos

    def take(self, size):
        end = self.pos + size
        if size < 0 or end > len(self.data):
            raise ValueError(f"Truncated data at byte {self.pos}: need {size} bytes")
        chunk = self.data[self.pos:end]
        self.pos = end
        return chunk

    def values(self, fmt):
        return struct.unpack("<" + fmt, self.take(struct.calcsize("<" + fmt)))

    def count(self, fmt, minimum_size):
        count, = self.values(fmt)
        if not 0 <= count <= (len(self.data) - self.pos) // minimum_size:
            raise ValueError(f"Invalid record count {count} at byte {self.pos}")
        return count


def read_slf_entries(slf_path) -> dict[str, bytes]:
    """Read live DAT members, normalized to uppercase basenames."""
    with open(slf_path, "rb") as archive:
        header = Reader(archive.read(532)).take(532)
        count = struct.unpack_from("<i", header, 512)[0]
        version = struct.unpack_from("<H", header, 522)[0]
        stride = 280 if version >= 0x200 else 276
        directory = archive.seek(0, 2) - count * stride
        if count < 0 or directory < 532:
            raise ValueError("Invalid SLF directory size")
        archive.seek(directory)
        records = Reader(archive.read(count * stride)).take(count * stride)
        entries = {}
        for name, offset, size, state in struct.iter_unpack(f"<256sIIB{stride - 265}x", records):
            name = name.split(b"\0", 1)[0].replace(b"\\", b"/").rsplit(b"/", 1)[-1]
            name = name.decode("latin-1").upper()
            if state != 0 or not name.endswith(".DAT"):
                continue
            if offset < 532 or offset + size > directory:
                raise ValueError(f"SLF member {name} extends outside the payload")
            if name in entries:
                raise ValueError(f"Duplicate SLF map name: {name}")
            archive.seek(offset)
            entries[name] = Reader(archive.read(size)).take(size)
        return entries


def parse_objecttype(buf, pos, maj, minv):
    """Return one upgraded OBJECTTYPE and the next input offset."""
    reader = Reader(buf, pos)
    if maj < 6.0 or minv <= 26:
        return reader.take(36), reader.pos

    size = 16
    if maj >= 7.0 and minv >= 28:
        size = {28: 32, 29: 32, 30: 40}.get(minv, 48)

    def read_object():
        pod = reader.take(5)
        count = reader.count("i", size + 4)
        result = bytearray(pod + struct.pack("<i", count))
        for _ in range(count):
            data = reader.take(size)
            result.extend(data.ljust(48, b"\0"))
            attachments = reader.count("i", 9)
            result.extend(struct.pack("<i", attachments))
            for _ in range(attachments):
                result.extend(read_object())
            if any(pod[:2]) and pod[2] and data[2] == 0xff:
                result.extend(reader.take(16))
                contents = reader.count("i", 9)
                result.extend(struct.pack("<i", contents))
                for _ in range(contents):
                    result.extend(read_object())
        return result

    try:
        result = read_object()
    except RecursionError as exc:
        raise ValueError(f"OBJECTTYPE nesting is too deep at byte {reader.pos}") from exc
    return bytes(result), reader.pos


def read_map_header(reader):
    maj, minv = reader.values("fB")
    if not math.isfinite(maj) or not 4.0 <= maj <= 7.0 or minv > 31:
        raise ValueError(f"Unsupported map version {maj}/{minv}")
    rows, cols = reader.values("ii") if maj >= 7.0 else (160, 160)
    if rows <= 0 or cols <= 0:
        raise ValueError(f"Invalid map dimensions {rows} × {cols}")
    return maj, minv, rows, cols


def parse_map(data: bytes) -> dict:
    reader = Reader(data)
    maj, minv, rows, cols = read_map_header(reader)
    wide = maj >= 7.0
    flags, tileset, soldier_size = reader.values("IiI")
    area = rows * cols
    if area > (len(data) - reader.pos) // 6:
        raise ValueError(f"Truncated tile data for {rows} × {cols} map")
    heights = reader.values(f"{area}h")
    combines = reader.take(4 * area)
    counts = (
        [value & 15 for value in combines[0::4]],
        [value & 15 for value in combines[1::4]],
        [value >> 4 for value in combines[1::4]],
        [value & 15 for value in combines[2::4]],
        [value >> 4 for value in combines[2::4]],
        [value & 15 for value in combines[3::4]],
    )
    streams = {
        layer: [reader.take(width * count) for count in layer_counts]
        for layer, width, layer_counts in zip(LAYERS, (2, 3, 2, 2, 2, 2), counts)
    }
    if maj == 6.0 and minv < 27:
        reader.take(37 * 4)
    modern_object = maj >= 6.0 and minv > 26
    rooms = reader.values(f"{area}{'H' if minv >= 29 else 'B'}")

    def read_object():
        raw, reader.pos = parse_objecttype(data, reader.pos, maj, minv)
        return raw

    items = []
    if flags & MAP_WORLDITEMS_SAVED:
        pod_size = 16 if wide else 12 if modern_object else 52
        for _ in range(reader.count("I", pod_size)):
            pod = reader.take(pod_size)
            items.append((pod, read_object() if wide or modern_object else b""))
    ambient = reader.take(3) if flags & 0x80 else b""
    light_colors = b""
    lights = []
    if flags & 0x04:
        count, = reader.values("B")
        light_colors = bytes([count]) + reader.take(4 * count)
        for _ in range(reader.count("H", 25)):
            sprite = reader.take(24)
            length, = reader.values("B")
            lights.append((sprite, bytes([length]) + reader.take(length)))

    map_info = reader.take(32 if wide else 100)
    individuals = struct.unpack_from("<H", map_info, 24)[0] if wide else map_info[8]
    map_version = map_info[26 if wide else 9]

    soldiers = []
    if flags & MAP_FULLSOLDIER_SAVED:
        basic_size = 64 if wide else 52
        if individuals > (len(data) - reader.pos) // basic_size:
            raise ValueError(f"ubNumIndividuals={individuals} exceeds the available placement data")
        for _ in range(individuals):
            basic = reader.take(basic_size)
            detailed = b""
            inventory = []
            if basic[0]:
                detailed = reader.take(263 if wide else 239 if modern_object else 1040)
                if wide or modern_object:
                    for _ in range(reader.count("i", 17 if modern_object else 44)):
                        inventory.append((read_object(), reader.take(8)))
            soldiers.append((basic, detailed, inventory))

    def records(flag, count_format, record_size):
        if not flags & flag:
            return []
        return [reader.take(record_size)
                for _ in range(reader.count(count_format, record_size))]

    exits = records(0x10, "H", 12 if wide else 7)
    doors = records(0x20, "B", 12 if wide else 14)

    def read_tail(array_count, count_format, width):
        edgepoints = []
        if flags & MAP_EDGEPOINTS_SAVED:
            for _ in range(array_count):
                size, middle = reader.values(count_format)
                edgepoints.append((middle, reader.take(size * width)))
        schedules = records(0x100, "B", 52 if wide else 36)
        if reader.pos != len(data):
            raise ValueError(f"{len(data) - reader.pos} remaining bytes")
        return edgepoints, schedules

    if map_version < 17 and flags & MAP_EDGEPOINTS_SAVED:
        tail_start = reader.pos
        try:
            edgepoints, schedules = read_tail(4, "BB", 2)
        except ValueError:
            # The 1.13 loader's old-map branch uses 16-bit counts and 32-bit gridnos.
            reader.pos = tail_start
            edgepoints, schedules = read_tail(4, "HH", 4)
    else:
        edgepoints, schedules = read_tail(8, "HH", 4 if wide else 2)
    return dict(
        maj=maj, minv=minv, rows=rows, cols=cols, flags=flags, tileset=tileset,
        soldier_size=soldier_size, heights=heights, combines=combines, rooms=rooms,
        items=items, ambient=ambient, light_colors=light_colors, lights=lights,
        map_info=map_info, soldiers=soldiers, exits=exits, doors=doors,
        edgepoints=edgepoints, schedules=schedules, **streams,
    )


def reflected_tile(index, length):
    """Mirror an outside coordinate repeatedly within the nearest four tiles."""
    if 0 <= index < length:
        return index
    band = min(4, length)
    distance = -index - 1 if index < 0 else index - length
    phase = distance % (2 * band)
    offset = min(phase, 2 * band - 1 - phase)
    return offset if index < 0 else length - 1 - offset


def legacy_object(raw):
    item, count = struct.unpack_from("<HB", raw)
    if count > 8:
        raise ValueError(f"Invalid legacy object stack size {count}")
    result = bytearray(struct.pack("<HB2xi", item, count, count))
    if count:
        result.extend(struct.pack("<16s32xi", raw[4:20], 0))
    for status in raw[5:4 + count]:
        result.extend(struct.pack("<B47xi", status, 0))
    return result


def resize_map(data: bytes, target_rows=360, target_cols=360) -> bytes:
    parsed = parse_map(data)
    rows, cols = parsed["rows"], parsed["cols"]
    wide = parsed["maj"] >= 7.0
    modern_object = parsed["maj"] >= 6.0 and parsed["minv"] > 26
    if target_rows <= 0 or target_cols <= 0:
        raise ValueError("Target dimensions must be positive")
    if rows >= target_rows and cols >= target_cols and wide and parsed["minv"] >= 31:
        return data
    if target_rows < rows or target_cols < cols:
        raise ValueError(f"Target {target_rows} × {target_cols} would crop {rows} × {cols}")
    if not wide and any(detailed for _, detailed, _ in parsed["soldiers"]):
        raise ValueError(
            "Legacy detailed soldier conversion requires insertion grid, patrol, "
            "and field layout offsets, plus legacy inventory offsets for 1040-byte records"
        )

    dr = (target_rows - rows) // 2
    dc = (target_cols - cols) // 2
    area = target_rows * target_cols
    if area > 0x7fffffff:
        raise ValueError("Target grid exceeds signed 32-bit grid numbers")

    def trn(grid):
        if 0 <= grid < rows * cols:
            r, c = divmod(grid, cols)
            return (r + dr) * target_cols + c + dc
        return grid

    def translate(record, offsets):
        result = bytearray(record)
        for offset in offsets:
            grid, = struct.unpack_from("<i", result, offset)
            struct.pack_into("<i", result, offset, trn(grid))
        return result

    flags = parsed["flags"] & ~MAP_EDGEPOINTS_SAVED
    out = bytearray(struct.pack(
        "<fBiiIiI", 7.0, 31, target_rows, target_cols, flags,
        parsed["tileset"], parsed["soldier_size"],
    ))
    heights = bytearray(2 * area)
    combines = bytearray(4 * area)
    rooms = bytearray(2 * area)
    streams = [bytearray() for _ in LAYERS]
    source_streams = [parsed[layer] for layer in LAYERS]
    source_columns = [reflected_tile(c - dc, cols) for c in range(target_cols)]
    for R in range(target_rows):
        r = R - dr
        source_row = reflected_tile(r, rows) * cols
        for C, sc in enumerate(source_columns):
            tile = R * target_cols + C
            source = source_row + sc
            struct.pack_into("<h", heights, 2 * tile, parsed["heights"][source])
            if 0 <= r < rows and dc <= C < dc + cols:
                combines[4 * tile:4 * tile + 4] = parsed["combines"][4 * source:4 * source + 4]
                struct.pack_into("<H", rooms, 2 * tile, parsed["rooms"][source])
                for stream, chunks in zip(streams, source_streams):
                    stream.extend(chunks[source])
            else:
                combines[4 * tile] = parsed["combines"][4 * source] & 15
                streams[0].extend(source_streams[0][source])
    out.extend(heights)
    out.extend(combines)
    for stream in streams:
        out.extend(stream)
    out.extend(rooms)

    if flags & MAP_WORLDITEMS_SAVED:
        out.extend(struct.pack("<I", len(parsed["items"])))
        for pod, obj in parsed["items"]:
            if not wide:
                grid, = struct.unpack_from("<h", pod, 2)
                if modern_object:
                    tail = pod[4:11] + b"\xff"
                else:
                    obj = legacy_object(pod[8:44])
                    tail = pod[4:5] + b"\0" + pod[44:49] + b"\xff"
                pod = struct.pack("<B3xi", pod[0], grid) + tail
            elif not modern_object:
                obj = legacy_object(obj)
            out.extend(translate(pod, (4,)))
            out.extend(obj)

    out.extend(parsed["ambient"])
    if flags & 0x04:
        out.extend(parsed["light_colors"])
        out.extend(struct.pack("<H", len(parsed["lights"])))
        for sprite, name in parsed["lights"]:
            x, y, old_x, old_y = struct.unpack_from("<4h", sprite)
            out.extend(struct.pack("<4h", x + dc, y + dr, old_x + dc, old_y + dr))
            out.extend(sprite[8:])
            out.extend(name)

    info = parsed["map_info"]
    if not wide:
        directions = struct.unpack_from("<4h", info)
        center, isolated = struct.unpack_from("<2h", info, 12)
        info = struct.pack("<6iH3B3x", *directions, center, isolated, *info[8:12])
    out.extend(translate(info, range(0, 24, 4)))

    for basic, detailed, inventory in parsed["soldiers"]:
        if not wide:
            grid, = struct.unpack_from("<h", basic, 2)
            patrol = struct.unpack_from("<10h", basic, 12)
            prefix = basic[:2] + b"\0\0" + struct.pack("<i", grid) + basic[4:12]
            basic = prefix + struct.pack("<10i", *patrol) + basic[32:40]
        out.extend(translate(basic, (4, *range(16, 56, 4))))
        if detailed:
            out.extend(translate(detailed, (12, *range(184, 224, 4))))
            out.extend(struct.pack("<i", len(inventory)))
            for obj, metadata in inventory:
                out.extend(obj if modern_object else legacy_object(obj))
                out.extend(metadata)

    if flags & 0x10:
        out.extend(struct.pack("<H", len(parsed["exits"])))
        for record in parsed["exits"]:
            if not wide:
                grid, destination, x, y, z = struct.unpack("<hH3B", record)
                record = struct.pack("<ii3Bx", grid, destination, x, y, z)
            out.extend(translate(record, (0,)))
    if flags & 0x20:
        out.extend(bytes([len(parsed["doors"])]))
        for record in parsed["doors"]:
            if not wide:
                grid, = struct.unpack_from("<h", record)
                record = struct.pack("<i", grid) + record[2:10]
            out.extend(translate(record, (0,)))
    if flags & 0x100:
        out.extend(bytes([len(parsed["schedules"])]))
        for record in parsed["schedules"]:
            if not wide:
                grids = struct.unpack_from("<8H", record, 12)
                record = record[:12] + struct.pack("<8i", *grids) + record[28:]
            out.extend(translate(record, range(12, 44, 4)))

    result = bytes(out)
    parse_map(result)
    return result


def map_files(directory, suffix=".DAT"):
    if not directory.is_dir():
        raise ValueError(f"Map directory does not exist: {directory}")
    files = {}
    for path in sorted(directory.iterdir()):
        if not path.is_file() or path.suffix.upper() != suffix:
            continue
        name = path.name.upper()
        if name in files:
            raise ValueError(f"Conflicting filenames: {files[name]} and {path}")
        files[name] = path
    return files


def audit(path, limit):
    if path.is_dir():
        maps = sorted(map_files(path).items())
    elif path.suffix.upper() == ".SLF":
        maps = sorted(read_slf_entries(path).items())
    else:
        maps = [(path.name, path)]
    failed = False
    for name, source in maps[:limit]:
        try:
            parsed = parse_map(source.read_bytes() if isinstance(source, Path) else source)
            print(f"{name}\t{parsed['rows']}x{parsed['cols']}\t"
                  f"v{parsed['maj']:.2f}/{parsed['minv']}\tflags=0x{parsed['flags']:x}")
        except (OSError, ValueError, struct.error) as exc:
            print(f"{name}: {exc}", file=sys.stderr)
            failed = True
    return int(failed)


def output_subdir(root, name):
    matches = [path for path in root.iterdir()
               if path.name.casefold() == name.casefold()] if root.is_dir() else []
    if len(matches) > 1:
        raise ValueError(f"Conflicting {name} directories in {root}")
    return matches[0] if matches else root / name


def batch(args):
    existing = map_files(args.existing_dir)
    loose = map_files(args.source_dir)
    archived = read_slf_entries(args.maps_slf) if args.maps_slf else {}
    overrides = map_files(args.override_dir) if args.override_dir else {}
    radar = {}
    if args.override_dir:
        radar_dirs = [path for path in args.override_dir.iterdir()
                      if path.is_dir() and path.name.casefold() == "radarmaps"]
        if len(radar_dirs) > 1:
            raise ValueError(f"Conflicting Radarmaps directories in {args.override_dir}")
        if radar_dirs:
            radar = map_files(radar_dirs[0], ".STI")
    maps_out = output_subdir(args.out_dir, "Maps")
    maps_out.mkdir(parents=True, exist_ok=True)
    output_maps = map_files(maps_out)
    radar_out = output_subdir(args.out_dir, "Radarmaps")
    output_radars = map_files(radar_out, ".STI") if radar_out.exists() else {}
    results = dict(copied_overrides=[], expanded=[], skipped_existing=[], errors=[])

    for name in sorted(loose.keys() | archived.keys() | overrides.keys()):
        if not SECTOR.fullmatch(name):
            continue
        stem = name[:-4]
        destination = output_maps.get(name, maps_out / (stem + ".dat"))
        try:
            if name in existing:
                try:
                    parsed = parse_map(existing[name].read_bytes())
                except (ValueError, struct.error):
                    parsed = None
                if parsed and parsed["rows"] >= args.rows and parsed["cols"] >= args.cols:
                    results["skipped_existing"].append(stem)
                    continue
            radar_name = stem + ".STI"
            radar_source = radar.get(radar_name)
            radar_target = None
            if radar_source is not None:
                radar_out.mkdir(exist_ok=True)
                target = output_radars.get(radar_name, radar_out / radar_name)
                if not target.exists() or not target.samefile(radar_source):
                    radar_target = target
            if name in overrides:
                if not destination.exists() or not destination.samefile(overrides[name]):
                    with sector_output(destination, radar_target, radar_source) as temporary:
                        shutil.copyfile(overrides[name], temporary)
                elif radar_target is not None:
                    with atomic_output(radar_target) as temporary:
                        shutil.copyfile(radar_source, temporary)
                results["copied_overrides"].append(stem)
            else:
                data = loose[name].read_bytes() if name in loose else archived[name]
                resized = resize_map(data, args.rows, args.cols)
                with sector_output(destination, radar_target, radar_source) as temporary:
                    temporary.write_bytes(resized)
                results["expanded"].append(stem)
        except (OSError, ValueError, struct.error) as exc:
            results["errors"].append({"sector": stem, "error": str(exc)})

    report = {"counts": {key: len(value) for key, value in results.items()}, **results}
    report_path = args.out_dir / "aimnas-complete-report.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(report_path)
    return int(bool(results["errors"]))


def nonnegative_int(value):
    number = int(value)
    if number < 0:
        raise argparse.ArgumentTypeError("must be nonnegative")
    return number


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    subcommands = parser.add_subparsers(dest="command", required=True)
    audit_parser = subcommands.add_parser("audit", help="inspect DAT files or an SLF")
    audit_parser.add_argument("path", type=Path)
    audit_parser.add_argument("--limit", type=nonnegative_int)

    resize_parser = subcommands.add_parser("resize", help="resize one DAT file")
    resize_parser.add_argument("src", type=Path)
    resize_parser.add_argument("dst", type=Path)

    batch_parser = subcommands.add_parser("batch", help="fill missing large-map sectors")
    batch_parser.add_argument("--existing-dir", type=Path, required=True)
    batch_parser.add_argument("--source-dir", type=Path, required=True)
    batch_parser.add_argument("--maps-slf", type=Path)
    batch_parser.add_argument("--override-dir", type=Path)
    batch_parser.add_argument("--out-dir", type=Path, required=True)
    for command in (resize_parser, batch_parser):
        command.add_argument("--rows", type=nonnegative_int, default=360)
        command.add_argument("--cols", type=nonnegative_int, default=360)

    args = parser.parse_args()
    if args.command != "audit" and (args.rows == 0 or args.cols == 0):
        parser.error("--rows and --cols must be positive")
    try:
        if args.command == "audit":
            return audit(args.path, args.limit)
        if args.command == "resize":
            result = resize_map(args.src.read_bytes(), args.rows, args.cols)
            with atomic_output(args.dst) as temporary:
                temporary.write_bytes(result)
            return 0
        return batch(args)
    except (OSError, ValueError, struct.error) as exc:
        parser.exit(1, f"{parser.prog}: {exc}\n")


if __name__ == "__main__":
    sys.exit(main())
