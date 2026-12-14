#!/usr/bin/env python3
"""Convert a local JA2 Metavira installation into a JA2 1.13 overlay."""

import argparse
import json
import os
from pathlib import Path
import re
import shutil
import xml.etree.ElementTree as ET


TERRAIN = dict(enumerate((
    'TOWN', 'ROAD', 'PLAINS', 'SAND', 'SPARSE', 'DENSE', 'SWAMP', 'WATER',
    'HILLS', 'GROUNDBARRIER', 'NS_RIVER', 'EW_RIVER', 'EDGEOFWORLD', 'TROPICS',
)))
MEDIA_DIRS = (
    'Radarmaps', 'Loadscreens',
    'npc_speech', 'SPEECH', 'Sounds', 'Music', 'Battlesnds',
)
SECTOR = re.compile(r'[A-P](?:[1-9]|1[0-6])')
BLOCKED_TERRAIN = {'EDGEOFWORLD', 'GROUNDBARRIER'}
DOCK_CONNECTIONS = {'A1': (1, 2), 'A2': (2, 3), 'B1': (0, 1), 'B2': (0, 3)}


def find_child(parent, name):
    matches = [path for path in parent.iterdir()
               if path.name.casefold() == name.casefold()]
    if len(matches) > 1:
        raise ValueError(f'ambiguous name {name!r} in {parent}')
    return next(iter(matches), None)


def read_lines(path):
    data = path.read_bytes()
    try:
        return data.decode('utf-8-sig').splitlines()
    except UnicodeDecodeError:
        return data.decode('cp1252').splitlines()


def read_rows(path, marker, column_count, tsv=False):
    for number, line in enumerate(read_lines(path), 1):
        line = line.strip()
        if not line or line.casefold().startswith('rem'):
            continue
        fields = [field.strip() for field in line.split('\t')] if tsv else line.split()
        tag = fields[0].casefold()
        if not (tag.startswith(marker) if tsv else tag == marker):
            continue
        if len(fields) >= 2 and fields[1].casefold() == 'yx':
            continue
        if len(fields) < column_count or not SECTOR.fullmatch(fields[1].upper()):
            raise ValueError(f'{path}:{number}: invalid {marker} row')
        try:
            values = tuple(map(int, fields[2:column_count]))
        except ValueError as exc:
            raise ValueError(f'{path}:{number}: invalid {marker} value') from exc
        yield number, fields[1].upper(), values


def read_traversal(path):
    sectors = {}
    for _, sector, (rating, *codes) in read_rows(path, 'sector', 8, tsv=True):
        terrain = [TERRAIN.get(code, 'SPARSE') for code in codes]
        for index in DOCK_CONNECTIONS.get(sector, ()):
            if terrain[index] in BLOCKED_TERRAIN:
                terrain[index] = 'WATER'
        sectors[sector] = (rating, terrain)
    return sectors


def read_garrisons(path):
    garrisons = {}
    if path is not None:
        for number, sector, counts in read_rows(path, 'static', 5):
            if min(counts) < 0:
                raise ValueError(f'{path}:{number}: negative garrison count')
            garrisons[sector] = counts
    return garrisons


def add_fields(element, fields):
    for tag, value in fields:
        ET.SubElement(element, tag).text = str(value)


def write_xml(path, root):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('wb') as stream:
        stream.write(b'<?xml version="1.0" encoding="utf-8"?>\n')
        ET.ElementTree(root).write(stream, encoding='utf-8', xml_declaration=False,
                                   short_empty_elements=False)
        stream.write(b'\n')


def write_map_tables(out, traversal, map_sectors):
    movement = ET.Element('StrategicMovementCosts')
    sector_traversal = ET.SubElement(movement, 'SectorTraversal')
    names = ET.Element('SECTOR_NAMES')
    directions = ('North', 'East', 'South', 'West', 'Here')
    for row in 'ABCDEFGHIJKLMNOP':
        for col in range(1, 17):
            sector = f'{row}{col}'
            entry = ET.SubElement(sector_traversal, 'Sector', y=row, x=str(col))
            rating, terrain = traversal.get(sector, (0, ['EDGEOFWORLD'] * 5))
            add_fields(entry, [('TravelRating', rating), *zip(directions, terrain)])
            if sector not in traversal:
                add_fields(entry, [('BadSector', 1)])

            island = 'B' <= row <= 'G' and 2 <= col <= 11 and sector in map_sectors
            if sector == 'A1':
                name = 'Metavira Landing'
            elif island:
                name = f'Metavira Sector {sector}'
            elif row <= 'H' and col <= 12:
                name = 'Metavira Coast'
            else:
                name = 'Ocean'
            add_fields(ET.SubElement(names, 'SECTOR'), (
                ('SectorGrid', sector),
                ('szUnexploredName', name),
                ('szDetailedUnexploredName', name),
                ('szExploredName', name),
                ('szDetailedExploredName', name),
                ('sWaterType', 1 if island else 2),
                ('usNaturalDirt', 200),
            ))
    write_xml(out / 'MovementCosts.xml', movement)
    write_xml(out / 'SectorNames.xml', names)


def clamp_population(counts):
    total = sum(counts)
    if total <= 32:
        return counts
    scaled = [divmod(count * 32, total) for count in counts]
    population = [quotient for quotient, _ in scaled]
    by_remainder = sorted(range(3), key=lambda index: -scaled[index][1])
    for index in by_remainder[:32 - sum(population)]:
        population[index] += 1
    return population


def build_patrols(traversal):
    island = {sector: terrain for sector, (_, terrain) in traversal.items()
              if 'B' <= sector[0] <= 'G' and 2 <= int(sector[1:]) <= 11
              and terrain[4] not in BLOCKED_TERRAIN}
    routes = []
    for sector in sorted(island):
        row, col = ord(sector[0]), int(sector[1:])
        for dy, dx, forward, reverse in ((0, 1, 1, 3), (1, 0, 2, 0)):
            route = (sector,)
            for step in range(1, 4):
                next_sector = f'{chr(row + dy * step)}{col + dx * step}'
                if (next_sector not in island
                        or island[route[-1]][forward] in BLOCKED_TERRAIN
                        or island[next_sector][reverse] in BLOCKED_TERRAIN):
                    break
                route += (next_sector,)
                routes.append(route)
    if not routes:
        return []
    routes.sort(key=len, reverse=True)
    return [routes[index % len(routes)] for index in range(min(8, max(6, len(routes))))]


def write_army_tables(out, garrisons, patrols):
    compositions = ET.Element('COMPOSITION_INFO')
    groups = ET.Element('GARRISON_INFO')
    indices = {}
    ordered = sorted(garrisons.items(), key=lambda item: -sum(item[1][:2]))
    for sector, counts in ordered:
        if len(groups) == 255:  # Strategic AI reserves ID 255 for NO_GARRISON.
            break
        if not any(counts):
            continue
        if counts not in indices:
            if len(indices) == 60:
                continue
            index = indices[counts] = len(indices)
            troops, elites, admins = clamp_population(counts)
            total = troops + elites + admins
            elite_pct = round(100 * elites / max(1, total - admins))
            add_fields(ET.SubElement(compositions, 'COMPOSITION'), (
                ('Index', index),
                ('Priority', 50),
                ('ElitePercentage', elite_pct),
                ('TroopPercentage', 100 - elite_pct),
                ('AdminPercentage', round(100 * admins / total)),
                ('DesiredPopulation', total),
                ('StartPopulation', total),
            ))
        add_fields(ET.SubElement(groups, 'GARRISON'), (
            ('Sector', sector), ('Composition', indices[counts]),
        ))
    write_xml(out / 'ArmyComposition.xml', compositions)
    write_xml(out / 'GarrisonGroups.xml', groups)
    patrol_info = ET.Element('PATROL_INFO')
    for route in patrols:
        patrol = ET.SubElement(patrol_info, 'PATROL')
        add_fields(patrol, [('Size', 6), ('Priority', 50)])
        waypoints = ET.SubElement(patrol, 'Waypoints')
        add_fields(waypoints, ((f'Sector{index}', sector) for index, sector in
                              enumerate(route + (0,) * (4 - len(route)), 1)))
    write_xml(out / 'PatrolGroups.xml', patrol_info)
    return len(compositions), len(groups)


def copy_files(paths, destination):
    destination.mkdir(parents=True, exist_ok=True)
    paths = list(paths)
    check_unique_names(destination, (path.name for path in paths))
    for path in paths:
        shutil.copy2(path, destination / path.name)


def check_unique_names(directory, names):
    seen = set()
    for name in names:
        key = name.casefold()
        if key in seen:
            raise ValueError(f'case-insensitive filename collision in {directory}: {name}')
        seen.add(key)


def ignore_symlinks(directory, names):
    ignored = {name for name in names if (Path(directory) / name).is_symlink()}
    check_unique_names(directory, (name for name in names if name not in ignored))
    return ignored


def copy_richards_story(src, out, binary):
    if binary is None or not binary.is_dir() or binary.is_symlink():
        return
    profiles = find_child(binary, 'Prof21m.dat')
    if profiles is None or not profiles.is_file() or profiles.is_symlink():
        return

    size = 716
    data = profiles.read_bytes()
    if len(data) != 170 * size:
        return
    records = []
    assets = []
    for profile, nickname in ((136, 'Jack'), (137, 'Brenda')):
        record = data[profile * size:(profile + 1) * size]
        expected = (nickname + '\0').encode('utf-16-le')
        if not record[60:].startswith(expected):
            return
        records.append(record)
        for directory, name in (
            ('NPCData', f'{profile:03d}.NPC'),
            ('NPCData', f'{profile:03d}.EDT'),
            ('Faces', f'{profile}.sti'),
            ('Faces', f'b{profile}.sti'),
        ):
            folder = find_child(src, directory)
            if folder is None or not folder.is_dir() or folder.is_symlink():
                return
            asset = find_child(folder, name)
            if asset is None or not asset.is_file() or asset.is_symlink():
                return
            if name.endswith('.NPC') and asset.stat().st_size != 50 * 32:
                return
            assets.append((asset, out / directory / name))

    for asset, target in assets:
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(asset, target)
    (out / 'binarydata' / 'MetaviraStoryProfiles.dat').write_bytes(b''.join(records))


def copy_assets(src, out, maps):
    copy_files(maps, out / 'Maps')
    for name in MEDIA_DIRS:
        directory = find_child(src, name)
        if directory is not None and directory.is_dir() and not directory.is_symlink():
            shutil.copytree(directory, out / name, ignore=ignore_symlinks)
    interface = find_child(src, 'Interface')
    if interface is not None and interface.is_dir() and not interface.is_symlink():
        copy_files((path for path in interface.iterdir()
                    if path.is_file() and not path.is_symlink()
                    and path.name.casefold() in {'b_map.pcx', 'b_map.sti'}), out / 'Interface')
    binary = find_child(src, 'binarydata')
    if binary is not None and binary.is_dir() and not binary.is_symlink():
        copy_files((path for path in binary.iterdir()
                    if path.is_file() and not path.is_symlink()
                    and path.suffix.casefold() == '.edt'), out / 'binarydata')
    copy_richards_story(src, out, binary)


def convert(src, out, force):
    src = src.resolve(strict=True)
    if not src.is_dir():
        raise ValueError(f'source is not a directory: {src}')
    if out.is_symlink():
        raise ValueError(f'output is a symbolic link: {out}')
    out = out.resolve()
    if src == out or src in out.parents or out in src.parents:
        raise ValueError('source and output directories must not overlap')
    if out.exists() and (not force or not out.is_dir()):
        raise ValueError(f'output exists: {out} (use --force to replace a directory)')

    maps_dir = find_child(src, 'Maps')
    settings = find_child(src, 'MapSettings')
    if maps_dir is None or not maps_dir.is_dir():
        raise ValueError(f'missing Maps directory in {src}')
    strategic = (find_child(settings, 'StrategicMap.txt')
                 if settings is not None and settings.is_dir() else None)
    if strategic is None or not strategic.is_file():
        raise ValueError(f'missing MapSettings/StrategicMap.txt in {src}')
    traversal = read_traversal(strategic)
    patrols = build_patrols(traversal)
    garrisons = read_garrisons(find_child(settings, 'EnemyComposition.txt'))
    maps = sorted(path for path in maps_dir.iterdir()
                  if path.is_file() and not path.is_symlink()
                  and path.suffix.casefold() == '.dat')
    map_sectors = {path.stem.upper() for path in maps}

    temp = out.with_name(f'{out.name}.tmp.{os.getpid()}')
    backup = out.with_name(f'{out.name}.old.{os.getpid()}')
    temp.mkdir(parents=True)
    try:
        copy_assets(src, temp, maps)
        write_map_tables(temp / 'TableData' / 'Map', traversal, map_sectors)
        composition_count, garrison_count = write_army_tables(
            temp / 'TableData' / 'Army', garrisons, patrols)
        (temp / 'Ja2_Options.INI').write_text(
            '[Strategic Gamestart Settings]\n'
            'DEFAULT_ARRIVAL_SECTOR_X = 1\n'
            'DEFAULT_ARRIVAL_SECTOR_Y = 1\n', encoding='utf-8',
        )
        replace = out.exists() or out.is_symlink()
        if replace:
            if not force or out.is_symlink() or not out.is_dir():
                raise ValueError(f'cannot replace output: {out}')
            if backup.exists() or backup.is_symlink():
                raise ValueError(f'backup already exists: {backup}')
            out.rename(backup)
        try:
            temp.rename(out)
        except BaseException:
            if replace:
                backup.rename(out)
            raise
        if replace:
            shutil.rmtree(backup)
    finally:
        if temp.exists():
            shutil.rmtree(temp)
    return dict(maps=len(maps), sectors=len(traversal),
                compositions=composition_count, garrisons=garrison_count,
                patrols=len(patrols))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--src', type=Path, required=True, help='local Metavira directory')
    parser.add_argument('--out', type=Path, required=True, help='destination overlay directory')
    parser.add_argument('--force', action='store_true', help='replace an existing output directory')
    args = parser.parse_args()
    try:
        summary = convert(args.src, args.out, args.force)
    except (OSError, ValueError) as exc:
        parser.exit(1, f'{parser.prog}: {exc}\n')
    print(json.dumps(summary, separators=(',', ':')))


if __name__ == '__main__':
    main()
