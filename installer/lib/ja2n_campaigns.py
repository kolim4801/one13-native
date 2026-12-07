"""Campaign detection, configuration, installation, and NG+ transitions."""

import configparser
from contextlib import contextmanager, nullcontext
import errno
import hashlib
import importlib.util
import json
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import stat
import subprocess
import sys
import tarfile
import tempfile
import unicodedata
from urllib.parse import unquote_to_bytes
import zipfile

from inipatch import INI_SPACE, Ini, ci_path


MANIFEST = Path(__file__).resolve().parents[1] / "manifests" / "campaigns.json"
CATALOG = MANIFEST
COMPONENTS = MANIFEST.with_name("components.json")
POOL = "Data-Unified-Pool"
HANDOFF = "Profiles/Shared/ngplus_handoff.json"
LEGACY_HANDOFF = "Profiles/Shared/campaign_handoff.ini"
MAX_EXTRACT_ENTRIES = 100000
MAX_EXTRACT_BYTES = 8 * 1024 * 1024 * 1024


def load_catalog(path=CATALOG):
    with open(path, encoding="utf-8") as stream:
        return json.load(stream)


def load_components(path=None):
    with open(COMPONENTS if path is None else path, encoding="utf-8") as stream:
        return json.load(stream)


def _component_for_campaign(components, campaign_id):
    return next((entry for entry in components["components"]
                 if entry.get("campaign_id") == campaign_id), None)


def _sha256_file(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        while chunk := stream.read(1024 * 1024):
            digest.update(chunk)
    return digest.hexdigest()


def _fnv1a64_file(path):
    h = 1469598103934665603
    with Path(path).open("rb") as stream:
        while chunk := stream.read(1024 * 1024):
            for byte in chunk:
                h = ((h ^ byte) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return f"{h:016x}"


def _path(root, relative):
    return Path(ci_path(root, relative))


def _is_relative_to(path, parent):
    try:
        path.relative_to(parent)
        return True
    except ValueError:
        return False


def check_destination_parent(root, dest):
    root = root.absolute()
    parent = dest.parent.absolute()
    current = root
    for part in parent.relative_to(root).parts:
        current /= part
        if part == ".." or current.is_symlink():
            raise ValueError(f"Unsafe destination parent: {current}")
    if not _is_relative_to(parent.resolve(), root.resolve()):
        raise ValueError(f"Destination outside {root}: {dest}")


def _slfs(directory):
    if not directory.is_dir():
        return []
    return sorted(
        (path for path in directory.iterdir()
         if path.is_file() and path.suffix.casefold() == ".slf"),
        key=lambda path: path.name.casefold(),
    )


def _resolve_engine_binary(bin_dir, engine, lang):
    lang = lang.lower()
    windows = os.name == "nt"
    suffix = ".exe" if windows else ""
    candidates = [_path(bin_dir, f"{engine}-{lang}{suffix}")]
    if lang == "en":
        candidates.append(_path(bin_dir, f"{engine}{suffix}"))
    return next((path for path in candidates
                 if path.is_file() and (windows or os.access(path, os.X_OK))), None)


def _parse_ini_bool(text):
    value = (text or "").strip().lower()
    if value in ("1", "true", "yes", "on"):
        return True
    if value in ("0", "false", "no", "off"):
        return False
    return None


def load_launcher_prefs(game_dir):
    prefs = {
        "last_campaign": "",
        "last_engine": "auto",
        "plus_ai_artillery": "balanced",
        "mute_unfocused": False,
        "sector_autosave": True,
        "rumble": True,
        "display_mode": "linear",
    }
    try:
        native = Ini(str(_path(game_dir, "Ja2.ini")))
        for key in ("mute_unfocused", "sector_autosave", "rumble"):
            value = _parse_ini_bool(native.get("Native", key))
            if value is not None:
                prefs[key] = value
        if _parse_ini_bool(native.get("Native", "crt")):
            prefs["display_mode"] = "crt"
        elif _parse_ini_bool(native.get("Native", "integer_scale")):
            prefs["display_mode"] = "integer"
        elif (native.get("Native", "filter") or "").strip().lower() == "nearest":
            prefs["display_mode"] = "sharp"
    except (OSError, UnicodeError):
        pass
    path = Path(game_dir) / ".ja2n-launcher.ini"
    try:
        ini = Ini(str(path))
    except (OSError, UnicodeError):
        return prefs
    last_campaign = ini.get("Launcher", "last_campaign")
    if last_campaign is not None:
        prefs["last_campaign"] = last_campaign
    engine = (ini.get("Launcher", "last_engine") or "").strip().lower()
    if engine in ("classic", "plus-ai"):
        prefs["last_engine"] = engine
    if (ini.get("Launcher", "plus_ai_artillery") or "").strip().lower() == "full":
        prefs["plus_ai_artillery"] = "full"
    for key in ("mute_unfocused", "sector_autosave", "rumble"):
        value = _parse_ini_bool(ini.get("Launcher", key))
        if value is not None:
            prefs[key] = value
    mode = (ini.get("Launcher", "display_mode") or "").strip().lower()
    if mode in ("linear", "sharp", "integer", "crt"):
        prefs["display_mode"] = mode
    return prefs


read_launcher_prefs = load_launcher_prefs


def save_launcher_prefs(game_dir, prefs):
    ini = Ini(str(Path(game_dir) / ".ja2n-launcher.ini"))
    for key in ("last_campaign", "last_engine", "plus_ai_artillery", "display_mode"):
        ini.set("Launcher", key, prefs[key])
    for key in ("mute_unfocused", "sector_autosave", "rumble"):
        ini.set("Launcher", key, "1" if prefs[key] else "0")
    ini.save()


def _display_settings(mode):
    return {"filter": "nearest" if mode in ("sharp", "integer") else "linear",
            "integer_scale": "1" if mode == "integer" else "0",
            "crt": "1" if mode == "crt" else "0"}


def _seed_native_ini_prefs(ini, prefs):
    settings = _display_settings(prefs["display_mode"])
    settings.update({key: "1" if prefs[key] else "0"
                     for key in ("mute_unfocused", "sector_autosave", "rumble")})
    for key, value in settings.items():
        ini.set("Native", key, value)


def sync_native_ini_prefs(game_dir, prefs):
    path = _path(game_dir, "Ja2.ini")
    if path.is_symlink() or not path.is_file():
        return
    ini = Ini(str(path))
    previous = ini.text()
    _seed_native_ini_prefs(ini, prefs)
    if ini.text() != previous:
        ini.save()


def _sync_native_ini_settings(game_dir, settings):
    path = _path(game_dir, "Ja2.ini")
    if path.is_symlink() or not path.is_file():
        return
    ini = Ini(str(path))
    for key, value in settings.items():
        ini.set("Native", key, value)
    ini.save()


def sync_native_ini_bool(game_dir, key, value):
    _sync_native_ini_settings(game_dir, {key: "1" if value else "0"})


def sync_native_ini_mute(game_dir, mute_unfocused):
    sync_native_ini_bool(game_dir, "mute_unfocused", mute_unfocused)


def sync_native_ini_display_mode(game_dir, display_mode):
    _sync_native_ini_settings(game_dir, _display_settings(display_mode))


def resolve_engine_variant(game_dir, bin_dir, lang, explicit_variant):
    if explicit_variant is not None:
        return explicit_variant
    pref = read_launcher_prefs(game_dir)["last_engine"]
    binaries = Path(bin_dir) if bin_dir is not None else None
    if pref == "classic":
        if binaries is None or (
                _resolve_engine_binary(binaries, "ja2", lang) is not None
                or _resolve_engine_binary(binaries, "ja2-ub", lang) is not None):
            return "classic"
        return "auto"
    if pref == "plus-ai":
        if _has_campaign_payload(_path(game_dir, "Data-PlusAI")) and (
                binaries is None
                or _resolve_engine_binary(binaries, "ja2-ai", lang) is not None
                or _resolve_engine_binary(binaries, "ja2-ub-ai", lang) is not None):
            return "plus-ai"
        return "auto"
    return "auto"


def _selected_engine(game_dir, bin_dir, engine, lang, variant):
    if variant == "classic":
        return engine
    if variant not in ("auto", "plus-ai"):
        raise ValueError(f"Invalid engine variant: {variant}")
    if engine in ("ja2", "ja2-ub"):
        ai = f"{engine}-ai"
        if variant == "plus-ai" and engine == "ja2":
            return ai
        if (_resolve_engine_binary(bin_dir, ai, lang)
                and (variant == "plus-ai" or _has_campaign_payload(_path(game_dir, "Data-PlusAI")))):
            return ai
    return engine


def _ub_base_maps(game_dir):
    ub_gog = _path(game_dir, "Data-UB-GOG")
    ub_core = ("FACES.SLF", "TILESETS.SLF")
    gog_has_core = all(_path(ub_gog, name).is_file() for name in ub_core)
    for base in (ub_gog, _path(game_dir, "Data-UB"), _path(game_dir, "Data")):
        maps = _path(base, "Campaigns/Unfinished Business/MAPS.SLF")
        if maps.is_file() and (gog_has_core or all(_path(base, name).is_file() for name in ub_core)):
            return maps
    return None


def _has_campaign_payload(layer_dir):
    directories = {"maps", "tabledata", "binarydata", "interface", "scripts",
                   "tilesets", "faces", "npcdata", "addons", "campaigns"}
    extensions = {".dat", ".xml", ".slf", ".ini", ".sti", ".lua"}
    return layer_dir.is_dir() and any(
        (entry.name.casefold() in directories and entry.is_dir()
         and any(path.is_file() for path in entry.rglob("*")))
        or (entry.suffix.casefold() in extensions and entry.is_file())
        for entry in layer_dir.iterdir()
    )


def _layer_names(campaign, layer):
    return (layer, *campaign.get("alt_required_layers", {}).get(layer, ()))


def _required_layer(root, campaign, layer):
    return next((name for name in _layer_names(campaign, layer)
                 if _has_campaign_payload(_path(root, name))), None)


def _campaign_layers(root, campaign):
    required = [_required_layer(root, campaign, layer) or layer for layer in campaign["mod_layers"]]
    return [*required, *campaign.get("optional_layers", ())]


def _missing_data(game_dir, campaign):
    data = _path(game_dir, "Data")
    bases = {
        "ja2-classic": data.is_dir() and all(_path(data, name).is_file()
                                           for name in ("Data.slf", "Maps.slf"))
        and any(_path(data, name).is_file() for name in ("Ambient.slf", "Anims.slf")),
        "ja2-ub": "ja2-ub" in campaign["requires_base"] and _ub_base_maps(game_dir) is not None,
    }
    return ([base for base in campaign["requires_base"] if not bases.get(base)]
            + [layer for layer in campaign["mod_layers"]
               if _required_layer(game_dir, campaign, layer) is None])


def detect_installed(game_dir, catalog, bin_dir=None, lang="en", engine_variant="auto"):
    binaries = Path(bin_dir) if bin_dir is not None else None
    result = []
    for campaign in catalog["campaigns"]:
        missing = _missing_data(game_dir, campaign)
        if binaries is not None:
            engine = _selected_engine(game_dir, binaries, campaign["engine"], lang, engine_variant)
            if _resolve_engine_binary(binaries, engine, lang) is None:
                missing.append(f"{engine}-{lang.lower()}")
            if engine != campaign["engine"] and not _has_campaign_payload(_path(game_dir, "Data-PlusAI")):
                missing.append("Data-PlusAI")
        result.append(dict(campaign, installed=not missing, missing=missing))
    return result


def _campaign(catalog, campaign_id):
    for campaign in catalog["campaigns"]:
        if campaign["id"] == campaign_id:
            return campaign
    raise ValueError(f"Unknown campaign: {campaign_id}")


def _load_pool_builder():
    path = Path(__file__).resolve().parents[2] / "tools" / "unified-item-pool.py"
    spec = importlib.util.spec_from_file_location("_ja2n_unified_item_pool", path)
    if spec is None or spec.loader is None:
        return None
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    try:
        spec.loader.exec_module(module)
    except (ImportError, OSError):
        sys.modules.pop(spec.name, None)
        return None
    return getattr(module, "build_superset_pool", None)


def build_unified_pool(game_dir, catalog, active_campaign=None):
    """Refresh shared items and merc tables for the campaign overlays."""
    pool_name = POOL if active_campaign is None else f"{POOL}-{active_campaign['id']}"
    root = Path(game_dir)
    pool = _path(root, pool_name)
    check_destination_parent(root, pool / "pool-manifest.json")
    master_paths = [
        f"TableData/{name}.xml"
        for name in ("MercProfiles", "AIMAvailability", "MercAvailability", "MercOpinions")
    ]
    pinned_paths = catalog["unified_pool_policy"]["pinned_paths"]
    active_layers = _campaign_layers(game_dir, active_campaign) if active_campaign is not None else []
    build_superset_pool = _load_pool_builder()
    if build_superset_pool is not None:
        base_layers = ["Data", "Data-1.13"]
        if active_campaign is not None:
            if active_campaign["engine"] == "ja2-ub":
                base_layers.extend(["Data-UB-GOG", "Data-UB", "Data-UB/AddOns/Data-UB-1.13"])
            base_layers.extend(active_layers)
        base_dirs = dict.fromkeys(_path(game_dir, layer) for layer in base_layers)
        excluded = {layer.casefold() for layer in base_layers}
        extra_groups = []
        for campaign in catalog["campaigns"]:
            if active_campaign is not None and campaign["id"] == active_campaign["id"]:
                continue
            layers = _campaign_layers(game_dir, campaign)
            paths = tuple(dict.fromkeys(
                _path(game_dir, layer) for layer in layers
                if layer.casefold() not in excluded and not layer.casefold().startswith(POOL.casefold())
            ))
            group = tuple(path for path in paths if path.is_dir())
            if group:
                extra_groups.append(group)
        build_superset_pool(
            [path for path in base_dirs if path.is_dir()],
            extra_groups,
            pool,
        )
    pool.mkdir(parents=True, exist_ok=True)
    if _path(pool, "TableData/Items/Items.xml").is_file():
        pinned_paths = [path for path in pinned_paths
                        if not path.casefold().startswith("tabledata/items/")]
    source_layers = ("Data-1.13", "Data")
    is_ub = active_campaign is not None and active_campaign["engine"] == "ja2-ub"
    for relative in dict.fromkeys([*master_paths, *pinned_paths]):
        target = _path(pool, relative)
        check_destination_parent(root, target)
        key = relative.casefold()
        is_merc_xml = key.endswith(".xml") and (
            key.startswith(("tabledata/merc", "tabledata/inventory/mercstartinggear"))
            or key == "tabledata/aimavailability.xml"
        )
        layers = ("Data-UB", *source_layers) if is_ub and is_merc_xml else source_layers
        candidates = (_path(game_dir, f"{layer}/{relative}") for layer in layers)
        source = next((path for path in candidates if path.is_file()), None)
        if source is None:
            if build_superset_pool is None or relative in pinned_paths:
                target.unlink(missing_ok=True)
            continue
        if target.exists() and not target.is_symlink() and source.samefile(target):
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        temporary = target.with_name(target.name + ".ja2n-new")
        temporary.unlink(missing_ok=True)
        try:
            try:
                os.link(source.resolve(), temporary)
            except OSError:
                shutil.copy2(source, temporary)
            os.replace(temporary, target)
        finally:
            temporary.unlink(missing_ok=True)
    return pool


def _ub_map_dirs(layer):
    # returns (fallback_below_layer, scenario_above_layer)
    campaigns = _path(layer, "Campaigns")
    if not campaigns.is_dir():
        return None, None

    def has_maps(directory):
        return any(path.is_file() and path.suffix.casefold() == ".dat"
                   for path in directory.iterdir())

    directories = [directory for directory in campaigns.iterdir() if directory.is_dir()]
    fallback = [directory for directory in directories
                if directory.name.casefold() == "unfinished business" and has_maps(directory)]
    scenarios = [directory for directory in directories
                 if directory.name.casefold() != "unfinished business" and has_maps(directory)]
    for location in (layer, layer.parent):
        config = _path(location, "Campaign.ini")
        if config.is_file():
            name = (Ini(str(config)).get("Campaigns", "Current Campaign") or "").strip('"').casefold()
            if name == "unfinished business" and len(fallback) == 1:
                return None, fallback[0]
            if name:
                scenarios = [directory for directory in scenarios
                             if directory.name.casefold() == name]
            break
    return (fallback[0] if len(fallback) == 1 else None,
            scenarios[0] if len(scenarios) == 1 else None)


def _write_vfs(config, root, mounts, profile):
    # Later profiles take precedence over earlier profiles.
    names = [f"layer{i}" for i in range(len(mounts))] + ["user"]
    lines = ["[vfs_config]", f"PROFILES = {', '.join(names)}"]
    for name, (path, kind, mount_point) in zip(names, mounts + [(profile, "DIRECTORY", "")]):
        relative = path.relative_to(root).as_posix()
        lines.extend(["", f"[PROFILE_{name}]", f"NAME = {name}"])
        if name == "user":
            lines.extend(["LOCATIONS = uprof_root", f"PROFILE_ROOT = {relative}",
                          "WRITE = true", "", "[LOC_uprof_root]", "TYPE = DIRECTORY",
                          "PATH = ", "MOUNT_POINT = "])
        else:
            lines.extend([f"LOCATIONS = {name}", "", f"[LOC_{name}]",
                          f"TYPE = {kind}", f"PATH = {relative}", f"MOUNT_POINT = {mount_point}"])
    ini = Ini(str(config))
    ini.lines = lines
    ini.trailing = True
    ini.save()


def _options_seed(root, layers, target, filename):
    for layer in reversed(layers):
        seed = _path(root, f"{layer}/{filename}")
        if seed.is_file():
            return seed
    return target


def _option_entries(ini):
    section = None
    for line in ini.lines:
        line = line.strip()
        if line.startswith("[") and "]" in line:
            section = line[1:line.index("]")].strip()
        elif section and line and not line.startswith((";", "#")):
            key, separator, value = line.partition("=")
            key = key.strip()
            if separator and key:
                yield section, key, value.strip()


def _merge_options(ini, source):
    for section, key, value in _option_entries(Ini(str(source))):
        ini.set(section, key, value)


def _remove_option(ini, section, key):
    section, key = section.lower(), key.lower()
    current = None
    kept = []
    endings = ini._endings.copy()
    if endings:
        endings[-1] = (endings[-1] or ini.nl) if ini.trailing else ""
    for line, ending in zip(ini.lines, endings):
        body = line.strip(INI_SPACE)
        if body.startswith("["):
            header = body[1:].partition("]")[0].strip(INI_SPACE)
            if header:
                current = header.lower()
                kept.append((line, ending))
                continue
        name, equal, _ = body.partition("=")
        if (current == section and equal and not body.startswith((";", "#"))
                and name.strip(INI_SPACE).lower() == key):
            continue
        kept.append((line, ending))
    ini.lines[:] = [line for line, _ in kept]
    ini._endings[:] = [ending for _, ending in kept]
    ini.trailing = not kept or bool(kept[-1][1])


def campaign_vfs_path(root, campaign_id):
    return _path(root, f"vfs_config.ja2n-{campaign_id}.ini")


def prepare_campaign(game_dir, campaign_id, catalog, bin_dir=None, lang="en",
                     engine_variant="auto", plus_ai_artillery=None):
    root = Path(game_dir).resolve()
    engine = _campaign(catalog, campaign_id)["engine"]
    with _launch_lock(root):
        selected = _selected_engine(root, Path(bin_dir) if bin_dir is not None else root,
                                    engine, lang, engine_variant)
        return _prepare_campaign(root, campaign_id, catalog, plus_ai=selected != engine,
                                 plus_ai_artillery=plus_ai_artillery)


def _prepare_campaign(root, campaign_id, catalog, *, plus_ai=False, plus_ai_artillery=None):
    prefs = read_launcher_prefs(root)
    artillery = prefs["plus_ai_artillery"] if plus_ai_artillery is None else plus_ai_artillery
    campaign = _campaign(catalog, campaign_id)
    missing = _missing_data(root, campaign)
    ai_layer = _path(root, "Data-PlusAI")
    if plus_ai and not _has_campaign_payload(ai_layer):
        missing.append("Data-PlusAI")
    if missing:
        raise ValueError(f"Cannot prepare {campaign_id}: missing required data: {', '.join(missing)}")
    is_ub = campaign["engine"] == "ja2-ub"
    data = _path(root, "Data")
    profile = _path(root, campaign["profile_dir"] + ("_AI" if plus_ai else ""))
    check_destination_parent(root, profile)
    if profile.is_symlink():
        raise ValueError(f"Unsafe campaign profile: {profile}")
    saved_games = _path(profile, "SavedGames")
    shared = _path(root, "Profiles/Shared")
    config = campaign_vfs_path(root, campaign["id"])
    ja2_ini = _path(root, "Ja2.ini")
    for target in (saved_games, shared, config, ja2_ini):
        check_destination_parent(root, target)
        if target.is_symlink():
            raise ValueError(f"Unsafe campaign destination: {target}")
    saved_games.mkdir(parents=True, exist_ok=True)
    shared.mkdir(parents=True, exist_ok=True)

    archive_dir = data
    ub_gog = _path(root, "Data-UB-GOG")
    if is_ub and all(_path(ub_gog, name).is_file() for name in ("FACES.SLF", "TILESETS.SLF")):
        archive_dir = ub_gog
    mounts = [(path, "LIBRARY", "") for path in _slfs(archive_dir)
              if not (is_ub and archive_dir == data and path.name.casefold() == "maps.slf")]
    base_archive_dirs = {data, archive_dir}
    if is_ub:
        nested_maps = _ub_base_maps(root)
        if nested_maps is not None:
            mounts.append((nested_maps, "LIBRARY", ""))
        ub_dir = _path(root, "Data-UB")
        if archive_dir != ub_dir:
            mounts.extend((path, "LIBRARY", "") for path in _slfs(ub_dir))
        base_archive_dirs.add(ub_dir)
    layers = ["Data", "Data-1.13"]
    if is_ub:
        if archive_dir == ub_gog:
            layers.append("Data-UB-GOG")
        layers.extend(["Data-UB", "Data-UB/AddOns/Data-UB-1.13"])
    overlay_layers = _campaign_layers(root, campaign)
    excluded_paths = {rel: _archive_path(rel).as_posix()
                      for rel in campaign.get("exclude_files") or ()}
    excludes = {relative.casefold() for relative in excluded_paths.values()}
    base_overrides = _path(shared, f"FilteredLayers/{campaign_id}/base_overrides")
    check_destination_parent(root, base_overrides)
    if base_overrides.is_symlink():
        raise ValueError(f"Unsafe base overrides: {base_overrides}")
    if base_overrides.exists():
        shutil.rmtree(base_overrides)
    for rel, relative in excluded_paths.items():
        for layer in ("Data-1.13", "Data"):
            source = _path(root, f"{layer}/{relative}")
            if source.is_file():
                target = _path(base_overrides, relative)
                check_destination_parent(root, target)
                target.parent.mkdir(parents=True, exist_ok=True)
                _copy_mod_file(source, target)
                break
        else:
            raise ValueError(f"Missing base replacement for excluded campaign file: {rel}")
    layers = list(dict.fromkeys([*layers, *overlay_layers]))
    for layer in layers:
        path = _path(root, layer)
        if path.is_dir():
            fallback, scenario = _ub_map_dirs(path) if is_ub and layer in overlay_layers else (None, None)
            if fallback is not None:
                mounts.append((fallback, "DIRECTORY", "Maps"))
            if path not in base_archive_dirs:
                mounts.extend((archive, "LIBRARY", "") for archive in _slfs(path))
            mounts.append((path, "DIRECTORY", ""))
            if scenario is not None:
                mounts.append((scenario, "DIRECTORY", "Maps"))
    active_pool = build_unified_pool(root, catalog, active_campaign=campaign)
    if excludes:
        _remove_excluded_files(active_pool, excludes)
    mounts.append((active_pool, "DIRECTORY", ""))
    if base_overrides.is_dir():
        mounts.append((base_overrides, "DIRECTORY", ""))
    if plus_ai:
        mounts.extend((archive, "LIBRARY", "") for archive in _slfs(ai_layer))
        mounts.append((ai_layer, "DIRECTORY", ""))
    _write_vfs(config, root, mounts, profile)

    for filename, sections in catalog["unified_gameplay_preset"].items():
        target = ja2_ini if filename == "Ja2.ini" else _path(profile, filename)
        if filename == "Ja2_Settings.INI" and target.exists():
            continue
        seed = target
        if filename == "Ja2_Options.INI" and not target.is_file():
            seed = _options_seed(root, layers, target, filename)
        ini = Ini(str(seed))
        ini.path = str(target)
        if filename == "Ja2_Options.INI" and plus_ai:
            plus_ai_ini = _path(root, "Data-PlusAI/Ja2_Options.INI")
            if plus_ai_ini.is_file():
                _merge_options(ini, plus_ai_ini)
        if filename == "Ja2.ini":
            _seed_native_ini_prefs(ini, prefs)
        for section, settings in sections.items():
            for key, value in settings.items():
                if filename == "Ja2.ini" and section == "Native" and ini.get(section, key) is not None:
                    continue
                ini.set(section, key, value)
        if filename == "Ja2.ini":
            ini.set("Ja2 Settings", "VFS_CONFIG_INI", config.relative_to(root).as_posix())
        ini.save()

    if plus_ai:
        filename = "Skills_Settings.INI"
        plus_ai_ini = _path(ai_layer, filename)
        target = _path(profile, filename)
        snapshot = _path(profile, ".ja2n-plusai-skills.ini")
        pending = _path(profile, ".ja2n-plusai-skills.pending")
        _recover_skills_update(pending, (target, snapshot))
        seed = _options_seed(root, layers, target, filename)
        campaign_ini = Ini(str(seed) if seed != target else "")
        existing = target.is_file()
        ini = Ini(str(target if existing else seed))
        previous = Ini(str(snapshot))
        defaults = Ini("")
        source = Ini(str(plus_ai_ini) if plus_ai_ini.is_file() else "")
        full = (artillery or "").strip().lower() == "full"
        source.set("Radio Operator", "RADIO_OPERATOR_ARTILLERY", "TRUE")
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY", "TRUE" if full else "FALSE")
        source.set("Radio Operator", "RADIO_OPERATOR_ARTILLERY_DISTRIBUTED_OVER_TURNS", "TRUE")
        source.set("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY", "60" if full else "240")
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS", "4" if full else "2")
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_WAVES", "3" if full else "1")
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MIN_PROGRESS", "20" if full else "50")
        seen_source = set()
        for section, key, _ in _option_entries(source):
            ident = (section.lower(), key.lower())
            if ident in seen_source:
                continue
            seen_source.add(ident)
            value = source.get(section, key)
            current = ini.get(section, key) if existing else None
            baseline = previous.get(section, key)
            if baseline is None:
                baseline = campaign_ini.get(section, key)
            if current is None or current == baseline:
                ini.set(section, key, value)
                defaults.set(section, key, value)
            elif baseline is not None:
                defaults.set(section, key, baseline)
        seen_previous = set()
        for section, key, _ in _option_entries(previous):
            ident = (section.lower(), key.lower())
            if ident in seen_previous:
                continue
            seen_previous.add(ident)
            if source.get(section, key) is not None:
                continue
            value = campaign_ini.get(section, key)
            if ini.get(section, key) == previous.get(section, key):
                if value is None:
                    _remove_option(ini, section, key)
                else:
                    ini.set(section, key, value)
        with tempfile.TemporaryDirectory(dir=profile, prefix=".ja2n-skills-") as tmp:
            staging = Path(tmp) / "pending"
            staging.mkdir()
            for destination, settings in ((target, ini), (snapshot, defaults)):
                with (staging / destination.name).open("x", encoding="latin-1", newline="") as stream:
                    stream.write(settings.text())
                    stream.flush()
                    os.fsync(stream.fileno())
            _sync_directory(staging)
            staging.rename(pending)
            _sync_directory(profile)
            _recover_skills_update(pending, (target, snapshot))

    if is_ub:
        target = _path(profile, "UB_Options.ini")
        base_layers = ("Data-UB", "Data-UB/AddOns/Data-UB-1.13")
        seed = next((path for path in (
            _path(root, f"{layer}/UB_Options.ini") for layer in reversed(base_layers)
        ) if path.is_file()), target)
        ini = Ini(str(seed))
        ini.path = str(target)
        if seed != target and target.is_file():
            _merge_options(ini, target)
        base_layer_names = {layer.casefold() for layer in base_layers}
        for layer in dict.fromkeys(overlay_layers):
            if layer.casefold() in base_layer_names:
                continue
            overlay = _path(root, f"{layer}/UB_Options.ini")
            if overlay.is_file():
                _merge_options(ini, overlay)
        if plus_ai:
            overlay = _path(ai_layer, "UB_Options.ini")
            if overlay.is_file():
                _merge_options(ini, overlay)
        for key, value in (campaign.get("ub_options_overrides") or {}).items():
            ini.set(catalog["ub_option_sections"][key], key, value)
        ini.save()
    return config


def _handoff_path(game_dir):
    override = os.environ.get("JA2N_HANDOFF_PATH")
    return Path(game_dir) / override if override else _path(game_dir, HANDOFF)


def read_handoff(game_dir):
    path = _handoff_path(game_dir)
    if not os.environ.get("JA2N_HANDOFF_PATH") and not path.exists():
        path = _path(game_dir, LEGACY_HANDOFF)
    parser = configparser.ConfigParser(interpolation=None, strict=False)
    try:
        if not parser.read(path, encoding="utf-8-sig"):
            return {}
    except (configparser.Error, UnicodeError):
        return {}
    section = next((name for name in parser.sections() if name.casefold() == "handoff"), None)
    if section is None:
        return {}
    handoff = {key: parser.get(section, key, fallback="") for key in
               ("from", "completed", "recommended_next", "ngplus_file", "run", "source")}
    handoff["ngplus_file"] = parser.get(section, "export_path", fallback=handoff["ngplus_file"])
    handoff["fresh_start"] = (
        (parser.has_option(section, "export_path") or parser.has_option(section, "ngplus_file"))
        and not handoff["ngplus_file"]
    )
    return handoff


def _parse_ngp_header(path):
    header = {}
    with Path(path).open(encoding="utf-8-sig", errors="replace") as stream:
        for line in stream:
            if not line.strip():
                continue
            if not line.startswith("#"):
                if line.rstrip("\r\n") == "format=1":
                    header["format"] = "1"
                break
            key, separator, value = line[1:].partition("=")
            if separator and key.strip() in {"campaign", "save_name", "day", "save"}:
                header[key.strip()] = value.strip()
    return header


def _has_valid_carryover_body(path):
    try:
        if not path.is_file() or _parse_ngp_header(path).get("format") != "1":
            return False
        has_items = has_merc = False
        patterns = (
            r"format=1",
            r"run=\d+",
            r"items=[0-9a-fA-F]{16}",
            r"money=-?\d+",
            r"campaign=\S.*",
            r"completed=.*",
            r"itemname id=\d+ (?:cls|class)=\d+ name=.+",
            r"merc id=\d+ status=(?:alive|dead) imp=[01] rpc=[01] "
            r"level=(?:[1-9]|10) stats=-?\d+(?:,-?\d+){10}(?:\s.*)?",
            r"item merc=\d+ slot=-?\d+ item=\d+ n=\d+ status=-?\d+ shots=-?\d+ ammo=\d+(?: attach=\S*)?",
            r"blob merc=\d+ ver=\d+ hex=(?:[0-9a-fA-F]{2})+",
        )
        with path.open(encoding="utf-8-sig", newline="") as stream:
            for line in stream:
                if not line.endswith("\n"):
                    return False
                line = line.rstrip("\r\n")
                if not line.strip() or line.startswith("#"):
                    continue
                if not any(re.fullmatch(pattern, line) for pattern in patterns):
                    return False
                has_items |= line.startswith("items=")
                has_merc |= line.startswith("merc ")
        return has_items and has_merc
    except (OSError, UnicodeError):
        return False


def _is_valid_carryover(path, *, require_save_stamp=False):
    try:
        if not _has_valid_carryover_body(path):
            return False
        header = _parse_ngp_header(path)
        parent_name = path.parent.name.casefold()
        is_save_sidecar = (path.suffix.casefold() == ".ngp"
                           and (parent_name == "savedgames" or parent_name.startswith("savedgames-")))
        if (require_save_stamp or is_save_sidecar) and "save" not in header:
            return False
        if path.suffix.casefold() == ".ngp" or "save" in header:
            save_name = path.stem.casefold()
            if not save_name.endswith(".sav"):
                save_name += ".sav"
            found_save = False
            for save_file in path.parent.iterdir():
                if save_file.name.casefold() == save_name and save_file.is_file():
                    found_save = True
                    if header.get("save", "").casefold() != _fnv1a64_file(save_file):
                        return False
            if "save" in header and not found_save:
                return False
        return True
    except OSError:
        return False


def discover_carryovers(game_dir, catalog, handoff=None):
    root = Path(game_dir)
    if handoff is None:
        handoff = read_handoff(root)
    names = {campaign["id"]: campaign["name"] for campaign in catalog["campaigns"]}
    carryovers = []
    seen = set()

    def clean_label(text):
        return " ".join("".join(
            " " if ch < "\x20" or ch == "\x7f" else ch for ch in text
        ).split())

    def candidate_header(path, *, require_save_stamp=False):
        try:
            if path.resolve() in seen or not _is_valid_carryover(
                    path, require_save_stamp=require_save_stamp):
                return None
            return _parse_ngp_header(path)
        except OSError:
            return None

    def add(kind, label, path, campaign_id="", *, header=None):
        if header is None and candidate_header(path) is None:
            return
        try:
            path = path.resolve()
        except OSError:
            return
        carryovers.append({"kind": kind, "label": clean_label(label), "path": str(path),
                           "campaign_id": campaign_id})
        seen.add(path)

    if handoff.get("ngplus_file"):
        campaign_id = handoff.get("from", "")
        cname = names.get(campaign_id, campaign_id or "Unknown campaign")
        chopper = handoff.get("source") == "chopper_extract"
        add("chopper" if chopper else "victory",
            f"{'Chopper Extract' if chopper else 'Victory'} ({cname})",
            root / handoff["ngplus_file"], campaign_id)

    profiles = {campaign["profile_dir"]: campaign["id"] for campaign in catalog["campaigns"]}
    profiles.setdefault("Profiles/UserProfile_JA2113", "ja2-113")
    profiles.update({f"{profile}_AI": campaign_id for profile, campaign_id in profiles.items()})
    for profile in _path(root, "Profiles").glob("*"):
        if profile.name.casefold().endswith("_ai"):
            profiles.setdefault(f"Profiles/{profile.name}", "")
    saves = []
    seen_dirs = set()
    for profile, campaign_id in profiles.items():
        profile_dir = _path(root, profile)
        if not profile_dir.is_dir():
            continue
        for save_dir in profile_dir.iterdir():
            if not save_dir.is_dir():
                continue
            save_name = save_dir.name.casefold()
            if save_name != "savedgames" and not save_name.startswith("savedgames-"):
                continue
            try:
                resolved_dir = save_dir.resolve()
            except OSError:
                continue
            if resolved_dir in seen_dirs:
                continue
            seen_dirs.add(resolved_dir)
            for path in save_dir.glob("*"):
                try:
                    if path.suffix.casefold() == ".ngp" and path.is_file():
                        saves.append((path.stat().st_mtime_ns, names.get(campaign_id, campaign_id),
                                      campaign_id, path))
                except OSError:
                    continue
    for _, cname, campaign_id, path in sorted(saves, reverse=True):
        header = candidate_header(path, require_save_stamp=True)
        if header is None:
            continue
        campaign_id = header.get("campaign") or campaign_id
        cname = names.get(campaign_id, cname)
        save_name = clean_label(header.get("save_name", "")) or path.stem
        day = clean_label(header.get("day", ""))
        label = f"Save: {cname} - {save_name}"
        if day:
            label += f" (Day {day})"
        label = unicodedata.normalize("NFKD", label).encode("ascii", "ignore").decode("ascii")
        add("save", label, path, campaign_id, header=header)

    add("chopper", "Chopper Extract", _path(root, "Profiles/Shared/ngplus_extract.txt"))
    add("victory", "Campaign Victory", _path(root, "Profiles/Shared/ngplus_victory.txt"))
    add("default", "Carried Squad (ngplus.txt)", _path(root, "ngplus.txt"))
    return carryovers


def status_payload(game_dir, catalog, bin_dir=None, lang="en", engine_variant="auto"):
    root = Path(game_dir)
    handoff = read_handoff(root)
    detected = detect_installed(root, catalog, bin_dir=bin_dir, lang=lang,
                                engine_variant=engine_variant)
    installed = [campaign["id"] for campaign in detected if campaign["installed"]]
    wants_tracona = handoff.get("recommended_next") == "tracona"
    preferred = ("tracona-expanded", "tracona-ub") if wants_tracona else ()
    recommended = next((name for name in (*preferred, "arulco-revisited")
                        if name in installed), installed[0] if installed else "arulco-revisited")

    completed = set(filter(None, re.split(r"[,;\s]+", handoff.get("completed", ""))))
    completion_flags = {"1", "true", "TRUE", "yes", "YES"}
    if completed & completion_flags and handoff.get("from"):
        completed.add(handoff["from"])
    completed.difference_update(completion_flags)

    ngplus_candidates = []
    if handoff.get("ngplus_file"):
        ngplus_candidates.append(root / handoff["ngplus_file"])
    if not handoff.get("fresh_start"):
        ngplus_candidates.extend(_path(root, path) for path in
                                 ("Profiles/Shared/ngplus_extract.txt",
                                  "Profiles/Shared/ngplus_victory.txt", "ngplus.txt"))
    ngplus_file = next((str(path.resolve()) for path in ngplus_candidates
                        if _is_valid_carryover(path)), "")
    carryovers = discover_carryovers(root, catalog, handoff)
    if ngplus_file:
        carryovers.sort(key=lambda entry: entry["path"] != ngplus_file)

    campaigns = []
    for campaign in detected:
        entry = {key: campaign[key] for key in
                 ("id", "name", "act", "kind", "engine", "installed", "missing")}
        entry["sectors_note"] = campaign.get("sectors_note", "")
        entry["completed"] = campaign["id"] in completed
        entry["recommended"] = campaign["id"] == recommended
        campaigns.append(entry)
    return {
        "recommended_id": recommended,
        "recommended_label": "RECOMMENDED NEXT" if wants_tracona else "RECOMMENDED",
        "handoff": handoff,
        "handoff_source": handoff.get("source", ""),
        "ngplus_file": ngplus_file,
        "carryovers": carryovers,
        "completed": sorted(completed),
        "campaigns": campaigns,
    }


def export_status_lines(game_dir, catalog, bin_dir=None, lang="en", engine_variant="auto"):
    status = status_payload(game_dir, catalog, bin_dir=bin_dir, lang=lang,
                            engine_variant=engine_variant)
    replacements = str.maketrans("\t\r\n", "   ")
    path_escapes = str.maketrans({"%": "%25", "\t": "%09", "\n": "%0A", "\r": "%0D"})

    def print_row(*fields):
        print("\t".join(str(field).translate(replacements) for field in fields))

    print_row("HEADER", status["recommended_id"], status["recommended_label"],
              status["ngplus_file"].translate(path_escapes), ",".join(status["completed"]))
    for campaign in status["campaigns"]:
        print_row("CAMPAIGN", campaign["id"], int(campaign["installed"]),
                  int(campaign["recommended"]), int(campaign["completed"]),
                  campaign["engine"], campaign["kind"], campaign["name"],
                  campaign["sectors_note"])
    for carryover in status["carryovers"]:
        print_row("CARRYOVER", carryover["kind"], carryover["label"],
                  carryover["path"].translate(path_escapes))


def _select(campaigns, unavailable, completed, recommended, recommended_next):
    if not campaigns:
        print("No installed campaigns.")
    for index, campaign in enumerate(campaigns, 1):
        campaign_id = campaign["id"]
        badges = " [DONE]" if campaign_id in completed else ""
        if campaign_id == recommended:
            badges += " [RECOMMENDED NEXT]" if recommended_next else " [RECOMMENDED]"
        sectors = next((campaign[key] for key in ("sectors", "sector_count", "start_sector")
                        if campaign.get(key) is not None), None)
        if isinstance(sectors, (list, tuple)):
            sectors = ", ".join(map(str, sectors))
        sector_info = f" — sectors: {sectors}" if sectors is not None else ""
        print(f"{index}. {campaign['name']} ({campaign_id}){badges}{sector_info}")
    if unavailable:
        print("\nOther supported total conversions (install with --install-mod <id> <archive>):")
        for campaign in unavailable:
            print(f"  {campaign['id']} — {campaign['name']}")
    if not campaigns:
        return None
    prompt = f"Campaign (number or ID, Enter for {recommended}, q to quit): "
    while True:
        try:
            answer = input(prompt).strip()
        except (EOFError, KeyboardInterrupt):
            return None
        if not answer:
            return recommended
        if answer.lower() == "q":
            return None
        if answer.isdecimal() and 1 <= int(answer) <= len(campaigns):
            return campaigns[int(answer) - 1]["id"]
        if any(campaign["id"] == answer for campaign in campaigns):
            return answer
        print("Choose a listed campaign.")


def select_campaign(game_dir, catalog, handoff=None, bin_dir=None, lang="en",
                    engine_variant="auto"):
    if handoff is None:
        handoff = read_handoff(game_dir)
    detected = detect_installed(game_dir, catalog, bin_dir=bin_dir, lang=lang,
                                engine_variant=engine_variant)
    campaigns = [campaign for campaign in detected if campaign["installed"]]
    unavailable = [campaign for campaign in detected if not campaign["installed"]]
    installed = [campaign["id"] for campaign in campaigns]
    wants_tracona = handoff.get("recommended_next") == "tracona"
    preferred = ("tracona-expanded", "tracona-ub") if wants_tracona else ()
    recommended = next((name for name in (*preferred, "arulco-revisited")
                        if name in installed), installed[0] if installed else None)
    completed = set(re.split(r"[,;\s]+", handoff.get("completed", "")))
    if completed & {"1", "true", "TRUE", "yes", "YES"}:
        completed.add(handoff.get("from", ""))
    return _select(campaigns, unavailable, completed, recommended, recommended in preferred)


def next_campaign_prompt(game_dir, catalog, bin_dir, lang="en", engine_variant="auto"):
    """Return the chosen campaign ID and its NG+ import, or None."""
    handoff = read_handoff(game_dir)
    if not handoff:
        return None
    export_path = handoff["ngplus_file"]
    if export_path and not _is_valid_carryover(Path(game_dir) / export_path):
        handoff["ngplus_file"] = ""
    choice = select_campaign(game_dir, catalog, handoff, bin_dir=bin_dir, lang=lang,
                             engine_variant=engine_variant)
    if choice is None:
        return None
    return choice, handoff["ngplus_file"] or None


def _archive_path(name):
    name = name.replace("\\", "/")
    while name.startswith("./"):
        name = name[2:]
    path = PurePosixPath(name)
    if ("\x00" in name or path.is_absolute()
            or any(":" in part or (part != "." and part.endswith((" ", ".")))
                   or re.fullmatch(r"CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9]",
                                   part.split(".", 1)[0].rstrip(" "), re.IGNORECASE)
                   for part in name.split("/"))):
        raise ValueError(f"Unsafe archive path: {name}")
    return path


def _extract(source, output, *, skip_windows=True):
    entries = total_bytes = 0

    def account(count=0, size=0):
        nonlocal entries, total_bytes
        entries += count
        total_bytes += size
        if entries > MAX_EXTRACT_ENTRIES:
            raise ValueError(f"Archive exceeds the {MAX_EXTRACT_ENTRIES} entry limit: {source}")
        if size < 0 or total_bytes > MAX_EXTRACT_BYTES:
            raise ValueError(f"Archive has an invalid size or exceeds the {MAX_EXTRACT_BYTES} byte limit: {source}")

    if zipfile.is_zipfile(source):
        with zipfile.ZipFile(source) as archive:
            account(count=len(archive.infolist()))
            for member in archive.infolist():
                account(size=member.file_size)
            for member in archive.infolist():
                path = _archive_path(member.orig_filename)
                mode = member.external_attr >> 16
                if stat.S_IFMT(mode) not in (0, stat.S_IFDIR, stat.S_IFREG):
                    raise ValueError(f"Unsupported archive entry: {path}")
                target = output / path
                if member.is_dir() or stat.S_ISDIR(mode):
                    target.mkdir(parents=True, exist_ok=True)
                    continue
                if skip_windows and path.suffix.casefold() in {".exe", ".dll"}:
                    continue
                target.parent.mkdir(parents=True, exist_ok=True)
                with archive.open(member) as stream, target.open("wb") as dest:
                    shutil.copyfileobj(stream, dest)
    elif tarfile.is_tarfile(source):
        with tarfile.open(source) as archive:
            members = []
            for member in archive:
                account(count=1, size=member.size)
                if member.isdir() and PurePosixPath(member.name) == PurePosixPath("."):
                    continue
                path = _archive_path(member.name)
                if not (member.isdir() or member.isfile()):
                    raise ValueError(f"Unsupported archive entry: {path}")
                members.append((member, path))
            for member, path in members:
                target = output / path
                if member.isdir():
                    target.mkdir(parents=True, exist_ok=True)
                    continue
                if skip_windows and path.suffix.casefold() in {".exe", ".dll"}:
                    continue
                target.parent.mkdir(parents=True, exist_ok=True)
                with archive.extractfile(member) as stream, target.open("wb") as dest:
                    shutil.copyfileobj(stream, dest)
    else:
        with source.open("rb") as stream:
            if stream.read(6) != b"7z\xbc\xaf\x27\x1c" and source.suffix.casefold() != ".7z":
                raise ValueError(f"Unsupported mod source: {source}")
        command = shutil.which("7zz") or shutil.which("7z") or shutil.which("7za")
        if not command:
            raise ValueError("Installing a .7z archive requires 7z or 7zz.")
        with tempfile.TemporaryDirectory(dir=output, prefix=".ja2n-archive-") as stage:
            stage_dir = Path(stage)
            stage_arc = stage_dir / "source.7z"
            extracted = stage_dir / "extracted"
            extracted.mkdir()
            try:
                with source.open("rb") as stream, stage_arc.open("xb") as dest:
                    while chunk := stream.read(1024 * 1024):
                        account(size=len(chunk))
                        dest.write(chunk)
                total_bytes = 0
                list_command = [command, "l", "-slt", "-ba", "--", str(stage_arc)]
                with subprocess.Popen(list_command, stdout=subprocess.PIPE, text=True) as listing:
                    try:
                        for line in listing.stdout:
                            line = line.rstrip("\r\n")
                            if line.startswith("Path = "):
                                account(count=1)
                                _archive_path(line[7:])
                            elif line.startswith("Size = "):
                                account(size=int(line[7:] or "0"))
                            if (line.startswith(("Symbolic Link = ", "Hard Link = ", "Alternate Stream = "))
                                    or re.match(r"Attributes = .*\s[lbcps][rwxstST-]{9}$", line)):
                                raise ValueError("Unsupported link or special file in 7z archive.")
                    except BaseException:
                        listing.kill()
                        raise
                    if listing.wait():
                        raise subprocess.CalledProcessError(listing.returncode, list_command)
                subprocess.run([command, "x", "-y", f"-o{extracted}", "--", str(stage_arc)],
                               stdout=subprocess.DEVNULL, check=True)
            finally:
                stage_arc.unlink(missing_ok=True)

            entries = total_bytes = 0
            pending = [extracted]
            while pending:
                for path in pending.pop().iterdir():
                    info = path.lstat()
                    if stat.S_ISDIR(info.st_mode):
                        account(count=1)
                        pending.append(path)
                    elif stat.S_ISREG(info.st_mode) and info.st_nlink == 1:
                        account(count=1, size=info.st_size)
                    else:
                        raise ValueError(f"Unsupported extracted entry: {path}")
            for path in extracted.iterdir():
                path.rename(output / path.name)


def _copy_mod_file(source, dest):
    if dest.is_symlink() or (dest.exists() and not dest.is_file()):
        raise ValueError(f"Unsafe mod destination: {dest}")
    temporary = dest.with_name(dest.name + ".ja2n-new")
    with temporary.open("xb") as stream:
        try:
            with source.open("rb") as original:
                shutil.copyfileobj(original, stream)
            stream.close()
            os.replace(temporary, dest)
        finally:
            temporary.unlink(missing_ok=True)


def _copy_mod(source, target, exclude=()):
    excludes = {path.replace("\\", "/").casefold() for path in exclude}
    for directory, folders, files in os.walk(source):
        current = Path(directory)
        relative = current.relative_to(source)
        destination = _path(target, relative.as_posix())
        for name in folders + files:
            if (current / name).is_symlink():
                raise ValueError(f"Mod contains a symbolic link: {relative / name}")
        check_destination_parent(target, destination / ".ja2n-new")
        destination.mkdir(parents=True, exist_ok=True)
        for name in files:
            if (Path(name).suffix.casefold() in {".exe", ".dll"}
                    or (relative / name).as_posix().casefold() in excludes):
                continue
            path = current / name
            if not path.is_file():
                raise ValueError(f"Unsupported mod file: {path}")
            _copy_mod_file(path, _path(destination, name))


def _remove_excluded_files(root, excludes):
    for directory, _, files in os.walk(root):
        for name in files:
            path = Path(directory) / name
            if path.relative_to(root).as_posix().casefold() in excludes:
                path.unlink()


def _commit_sci_overlay(root, staging, keep_existing):
    from ja2n_install import excluded, unambiguous_destination

    planned = []
    seen = set()
    for source in sorted(staging.rglob("*")):
        relative = source.relative_to(staging)
        folded = relative.as_posix().casefold()
        if folded in seen:
            raise ValueError(f"Ambiguous case variants in SCI staging: {relative}")
        seen.add(folded)
        if source.is_dir():
            continue
        destination = Path(unambiguous_destination(root, relative))
        check_destination_parent(root, destination)
        if destination.exists() and excluded(relative.as_posix(), keep_existing):
            continue
        if not destination.is_symlink() and destination.exists() and not destination.is_file():
            raise ValueError(f"Unsafe SCI destination: {destination}")
        planned.append((source, destination))

    backups = Path(tempfile.mkdtemp(dir=root, prefix=".ja2n-sci-backup-"))
    changes = []
    created_dirs = []
    keep_backups = False
    try:
        for _, destination in planned:
            if destination.exists() or destination.is_symlink():
                backup = backups / destination.relative_to(root)
                backup.parent.mkdir(parents=True, exist_ok=True)
                try:
                    os.link(destination, backup, follow_symlinks=False)
                except OSError:
                    shutil.copy2(destination, backup, follow_symlinks=False)
        for source, destination in planned:
            missing = []
            parent = destination.parent
            while not parent.exists():
                missing.append(parent)
                parent = parent.parent
            for directory in reversed(missing):
                directory.mkdir()
                created_dirs.append(directory)
            os.replace(source, destination)
            changes.append((destination, backups / destination.relative_to(root)))
    except BaseException:
        rollback_error = None
        for destination, backup in reversed(changes):
            try:
                if backup.exists() or backup.is_symlink():
                    os.replace(backup, destination)
                else:
                    destination.unlink()
            except OSError as exc:
                rollback_error = exc
        for directory in reversed(created_dirs):
            try:
                directory.rmdir()
            except OSError as exc:
                rollback_error = exc
        if rollback_error is not None:
            keep_backups = True
            raise OSError(f"SCI rollback failed. Backups retained in {backups}") from rollback_error
        raise
    finally:
        if not keep_backups:
            shutil.rmtree(backups)


def install_campaign_mod(game_dir, campaign_id, source_path, catalog, *, _lock_held=False,
                         components=None, strict_hash=False, dry_run=False):
    if campaign_id == "tracona-expanded":
        raise ValueError("Use --tracona-expansion PATH to audit and install Tracona sector expansions safely.")
    campaign = _campaign(catalog, campaign_id)
    primary = campaign["mod_layers"][-1]
    root = Path(game_dir).resolve()
    source = Path(source_path).resolve(strict=True)
    source_is_file = source.is_file()
    if strict_hash and not source_is_file:
        raise ValueError("--strict-hash requires a verified archive file, not a directory")
    if components is None and COMPONENTS.is_file():
        components = load_components()
    component_id = campaign.get("component_id")
    if component_id:
        comp = next((entry for entry in (components or {}).get("components", ())
                     if entry["id"] == component_id), None)
        if comp is None:
            raise ValueError(f"Unknown component for {campaign_id}: {component_id}")
    else:
        comp = (_component_for_campaign(components, campaign_id) if components is not None else None) or {}
    if component_id == "sci-7609-ar":
        from ja2n_install import Fail, copy_tree, obtain_mod

        if not source_is_file or not comp.get("sha256") or not comp.get("layers"):
            raise ValueError(f"{component_id} requires a pinned archive and a layer allowlist")
        with (nullcontext() if dry_run or _lock_held else _launch_lock(root)):
            try:
                if dry_run:
                    if ((comp.get("size") and source.stat().st_size != comp["size"])
                            or _sha256_file(source) != comp["sha256"].casefold()):
                        raise ValueError(f"Archive does not match the manifest: {source}")
                else:
                    with tempfile.TemporaryDirectory(dir=root, prefix=".ja2n-sci-") as work:
                        payload = obtain_mod(comp, str(source), work, force=False)
                        staging = Path(work) / "overlay"
                        staging.mkdir()
                        copy_tree(payload, staging, comp["layers"], comp.get("exclude", ()), resolve_case=True)
                        _commit_sci_overlay(
                            root, staging, ("Profiles/*/*.ini", "Profiles/*/SavedGames*/*", "Ja2.ini")
                        )
            except Fail as exc:
                raise ValueError(str(exc)) from exc
        return _path(root, primary)
    if strict_hash and not comp.get("sha256"):
        raise ValueError(f"--strict-hash: no pinned SHA-256 digest for {campaign_id}")
    limit = (comp.get("size") if strict_hash else None) or MAX_EXTRACT_BYTES
    if source_is_file and source.stat().st_size > limit:
        raise ValueError(f"Archive exceeds the {limit} byte limit: {source}")
    excludes = {path.replace("\\", "/").casefold() for path in
                (*(campaign.get("exclude_files") or ()), *(comp.get("exclude") or ()))}
    if source.is_dir() and _is_relative_to(root, source):
        raise ValueError(f"Mod source contains the game directory: {source}")
    with (nullcontext() if dry_run or _lock_held else _launch_lock(root)):
        layer = _required_layer(root, campaign, primary) or primary
        layer_names = {name.casefold() for name in _layer_names(campaign, primary)}
        target = _path(root, layer)
        shared_layers = {
            name.casefold()
            for other in catalog["campaigns"] if other["id"] != campaign_id
            for name in (*other.get("optional_layers", ()),
                         *(alias for required in other["mod_layers"]
                           for alias in _layer_names(other, required)))
        }
        if layer.casefold() in shared_layers:
            raise ValueError(f"{campaign_id} has no isolated mod layer ({layer} is shared).")
        unavailable_layers = shared_layers | layer_names
        extra_layers = {}
        for sub in comp.get("extra_subpaths") or ():
            if isinstance(sub, dict):
                relative = _archive_path(sub["src"])
                opt_name = sub["dst"]
            else:
                relative = _archive_path(sub)
                opt_name = Path(sub).name
            if (opt_name not in campaign.get("optional_layers", ())
                    or opt_name.casefold() in unavailable_layers):
                raise ValueError(f"{campaign_id} has no isolated optional mod layer ({opt_name}).")
            extra_layers[relative] = _path(root, opt_name)

        optional_removals = []
        if strict_hash:
            optional_removals = [
                _path(root, opt_name)
                for opt_name in campaign.get("optional_layers", ())
                if opt_name.casefold() not in unavailable_layers
            ]

        destinations = set()
        for destination in (target, *extra_layers.values()):
            check_destination_parent(root, destination)
            if destination.is_symlink() or destination.resolve() != destination:
                raise ValueError(f"Unsafe mod destination: {destination}")
            if destination.exists() and not destination.is_dir():
                raise ValueError(f"Mod destination is not a directory: {destination}")
            for directory, folders, _ in os.walk(destination):
                if any((Path(directory) / name).is_symlink() for name in folders):
                    raise ValueError(f"Mod destination contains a symbolic link: {directory}")
            if destination in destinations:
                raise ValueError(f"Duplicate mod destination: {destination}")
            destinations.add(destination)
        for destination in optional_removals:
            if destination not in destinations:
                check_destination_parent(root, destination)
                if destination.is_symlink() or destination.resolve() != destination:
                    raise ValueError(f"Unsafe mod destination: {destination}")
                if destination.exists() and not destination.is_dir():
                    raise ValueError(f"Mod destination is not a directory: {destination}")

        if dry_run:
            if strict_hash:
                expected = comp["sha256"]
                digest = _sha256_file(source)
                if digest != expected.casefold():
                    raise ValueError(f"SHA-256 mismatch for {source.name} ({campaign_id}): "
                                     f"expected {expected}, got {digest}")
            return target

        stages = {}
        backups = {}
        keep_backups = False

        def stage(destination):
            staging = Path(tempfile.mkdtemp(dir=root, prefix=f".{destination.name}.stage-"))
            stages[destination] = staging
            if not strict_hash and destination.is_dir():
                shutil.copytree(destination, staging, symlinks=True, dirs_exist_ok=True)
                if excludes:
                    _remove_excluded_files(staging, excludes)
            return staging

        try:
            staging = stage(target)
            with tempfile.TemporaryDirectory(dir=root, prefix=f".{target.name}.source-") as tmp:
                unpacked = Path(tmp) / "unpacked"
                unpacked.mkdir()
                if source_is_file:
                    staged_archive = Path(tmp) / ("source" + source.suffix)
                    sha256 = hashlib.sha256()
                    copied = 0
                    with source.open("rb") as stream, staged_archive.open("xb") as dest:
                        while chunk := stream.read(min(1024 * 1024, limit - copied + 1)):
                            copied += len(chunk)
                            if copied > limit:
                                raise ValueError(f"Archive exceeds the {limit} byte limit: {source}")
                            dest.write(chunk)
                            sha256.update(chunk)
                    digest = sha256.hexdigest()
                    if comp.get("sha256"):
                        if digest == comp["sha256"].casefold():
                            version = comp.get("version") or campaign.get("version") or "pinned version"
                            authors = ", ".join(comp.get("authors") or campaign.get("authors") or ["Unlisted"])
                            urls = comp.get("urls") or campaign.get("source_urls") or []
                            print(f"Verified {source.name} ({version}) — Authors: {authors} | "
                                  f"{next(iter(urls), 'No official URL listed')}", file=sys.stderr)
                        else:
                            message = (f"SHA-256 mismatch for {source.name} ({campaign_id}): "
                                       f"expected {comp['sha256']}, got {digest}")
                            if strict_hash:
                                raise ValueError(message)
                            print(f"Warning: {message}. Installing unverified archive.", file=sys.stderr)
                    _extract(staged_archive, unpacked)
                else:
                    _copy_mod(source, unpacked)
                payload = (_path(unpacked, _archive_path(comp["archive_subpath"]).as_posix())
                           if comp.get("archive_subpath") else None)
                use_subpath = payload is not None and payload.is_dir()
                if not use_subpath:
                    payload = unpacked
                    # Discard one packaging directory when it is the named campaign layer.
                    entries = list(unpacked.iterdir())
                    if (len(entries) == 1 and not entries[0].is_symlink() and entries[0].is_dir()
                            and entries[0].name.casefold() in layer_names):
                        payload = entries[0]
                if not _has_campaign_payload(payload):
                    raise ValueError(f"No campaign payload found in {source}")
                if converter := comp.get("converter"):
                    converter_path = Path(__file__).resolve().parents[2] / converter
                    subprocess.run([sys.executable, converter_path, "--src", payload,
                                    "--out", staging, "--force"],
                                   stdout=subprocess.DEVNULL, check=True)
                    if excludes:
                        _remove_excluded_files(staging, excludes)
                else:
                    _copy_mod(payload, staging, exclude=excludes)
                for relative, destination in extra_layers.items():
                    extra = _path(unpacked, relative.as_posix())
                    if extra.is_dir():
                        _copy_mod(extra, stage(destination), exclude=excludes)
                if use_subpath:
                    for relative in comp.get("extra_files") or ():
                        extra = _path(unpacked, _archive_path(relative).as_posix())
                        if (extra.is_file() and extra.name.casefold() not in excludes
                                and extra.suffix.casefold() not in {".exe", ".dll"}):
                            _copy_mod_file(extra, _path(staging, extra.name))
            for destination in optional_removals:
                if destination.is_dir():
                    stages.setdefault(destination, None)
            for destination, staging in stages.items():
                if destination.is_dir():
                    backup_dir = Path(tempfile.mkdtemp(dir=root, prefix=f".{destination.name}.backup-"))
                    backup = backups[destination] = backup_dir / destination.name
                    os.replace(destination, backup)
                if staging is not None:
                    os.replace(staging, destination)
        except BaseException:
            keep_backups = True
            for destination, staging in reversed(stages.items()):
                if staging is not None and not staging.exists():
                    os.replace(destination, staging)
                backup = backups.get(destination)
                if backup is not None and backup.exists():
                    os.replace(backup, destination)
            keep_backups = False
            raise
        finally:
            try:
                for staging in stages.values():
                    if staging is not None and staging.exists():
                        shutil.rmtree(staging)
            finally:
                if not keep_backups:
                    for backup in backups.values():
                        shutil.rmtree(backup.parent)
    return target


def install_all_mods(game_dir, mods_dir, catalog, *, components=None, strict_hash=True,
                     dry_run=False):
    if components is None:
        components = load_components()
    pinned = [comp for comp in components["components"]
              if comp.get("id") != "sci-7609-ar"
              and comp.get("campaign_id") not in (None, "", "tracona-expanded")
              and comp.get("sha256")]
    expected_sizes = {comp["size"] for comp in pinned if comp.get("size")}
    expected_names = {comp["archive"].casefold() for comp in pinned if comp.get("archive")}
    files = []
    for path in Path(mods_dir).iterdir():
        try:
            info = path.stat()
        except FileNotFoundError:
            continue
        if (stat.S_ISREG(info.st_mode) and info.st_size <= MAX_EXTRACT_BYTES
                and (info.st_size in expected_sizes or path.name.casefold() in expected_names)):
            files.append(path)
    files.sort(key=lambda path: (path.name.casefold(), path.name))
    by_name = {}
    for path in files:
        by_name.setdefault(path.name.casefold(), path)
    wanted = {comp["sha256"].casefold() for comp in pinned}
    by_hash = {}
    digests = {}
    for path in files:
        if not wanted:
            break
        digest = digests[path] = _sha256_file(path)
        if digest in wanted:
            by_hash[digest] = path
            wanted.remove(digest)
    root = Path(game_dir).resolve()
    marker = root / ".ja2n-installed-mods.json"
    check_destination_parent(root, marker)
    if marker.is_symlink():
        raise ValueError(f"Unsafe installed mods marker: {marker}")
    recorded = {}
    if marker.is_file():
        try:
            data = json.loads(marker.read_text(encoding="utf-8"))
            if isinstance(data, dict) and isinstance(data.get("campaigns"), dict):
                recorded = {str(key): str(val).casefold()
                            for key, val in data["campaigns"].items()
                            if isinstance(key, str) and isinstance(val, str)}
        except (OSError, ValueError):
            recorded = {}

    matched = {}
    for comp in pinned:
        campaign_id = comp["campaign_id"]
        expected = comp["sha256"].casefold()
        named = by_name.get(comp.get("archive", "").casefold())
        if named is not None:
            digest = digests.get(named) or _sha256_file(named)
            if digest != expected:
                print(f"Warning: SHA-256 mismatch for {named.name} ({campaign_id}): "
                      f"expected {expected}, got {digest}. Skipping archive.", file=sys.stderr)
        archive = by_hash.get(expected)
        if archive is None or campaign_id in matched:
            continue
        campaign = _campaign(catalog, campaign_id)
        if (recorded.get(campaign_id) == expected
                and all(_required_layer(root, campaign, layer) is not None
                        for layer in campaign["mod_layers"])):
            continue
        install_campaign_mod(game_dir, campaign_id, archive, catalog, components=components,
                             strict_hash=strict_hash, dry_run=dry_run)
        matched[campaign_id] = archive
        if not dry_run:
            recorded[campaign_id] = expected
    if matched and not dry_run:
        root.mkdir(parents=True, exist_ok=True)
        tmp_path = None
        try:
            with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", dir=root,
                                             prefix=".ja2n-installed-mods-", delete=False) as stream:
                tmp_path = Path(stream.name)
                json.dump({"campaigns": dict(sorted(recorded.items()))}, stream, indent=2)
                stream.write("\n")
                stream.flush()
                os.fsync(stream.fileno())
            os.replace(tmp_path, marker)
            tmp_path = None
            _sync_directory(root)
        finally:
            if tmp_path is not None:
                tmp_path.unlink(missing_ok=True)
    return list(matched.items()) if dry_run else list(matched)


def format_credits(catalog, components=None):
    if components is None:
        components = load_components() if COMPONENTS.is_file() else {"components": []}
    by_id = {comp.get("id"): comp for comp in components["components"] if comp.get("id")}
    lines = [
        "Jagged Alliance 2 — Sir-Tech Canada / Strategy First",
        "JA2 v1.13 — https://github.com/1dot13/source",
        "sevenfm — https://github.com/sevenfm/Ja2_AI",
        "travnik — https://github.com/travnik/Ja2_AI_travnik",
        "smeagol & tais (AIMNAS) — https://github.com/aimnas/core",
        "",
        "Campaign credits",
    ]
    for campaign in catalog["campaigns"]:
        comp = (_component_for_campaign(components, campaign["id"])
                or by_id.get(campaign.get("component_id")) or {})
        archive = f" ({comp['archive']})" if comp.get("archive") else ""
        authors = ", ".join(campaign.get("authors") or comp.get("authors") or ["Unlisted"])
        lines.append(f"{campaign['name']}{archive} — Authors: {authors}")
        urls = dict.fromkeys([*(campaign.get("source_urls") or ()), *(comp.get("urls") or ())])
        lines.extend(f"  {url}" for url in urls)
    return "\n".join(lines)


def _handoff_snapshot(path):
    try:
        with path.open("rb") as stream:
            info = os.fstat(stream.fileno())
            return info.st_ino, info.st_mtime_ns, info.st_ctime_ns, stream.read()
    except FileNotFoundError:
        return None


@contextmanager
def _launch_lock(root):
    path = root / ".ja2n-launch.lock"
    check_destination_parent(root, path)
    if path.is_symlink():
        raise ValueError(f"Unsafe launch lock: {path}")
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a+b") as stream:
        if os.name == "nt":
            import msvcrt

            stream.seek(0)
            try:
                msvcrt.locking(stream.fileno(), msvcrt.LK_NBLCK, 1)
            except OSError as exc:
                if exc.errno in (errno.EACCES, errno.EDEADLK):
                    raise ValueError("Another campaign is running or being prepared") from exc
                raise
            try:
                yield
            finally:
                stream.seek(0)
                msvcrt.locking(stream.fileno(), msvcrt.LK_UNLCK, 1)
        else:
            import fcntl

            try:
                fcntl.flock(stream.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
            except BlockingIOError as exc:
                raise ValueError("Another campaign is running or being prepared") from exc
            try:
                yield
            finally:
                fcntl.flock(stream.fileno(), fcntl.LOCK_UN)


def _sync_directory(path):
    if os.name != "nt":
        fd = os.open(path, os.O_RDONLY | os.O_DIRECTORY)
        try:
            os.fsync(fd)
        finally:
            os.close(fd)


def _recover_skills_update(pending, destinations):
    if pending.is_symlink() or (pending.exists() and not (pending.is_dir() or pending.is_file())):
        raise ValueError(f"Unsafe skills transaction: {pending}")
    if not pending.exists():
        return
    if pending.is_file():
        legacy_profile = _path(pending.parent, ".ja2n-plusai-profile.pending")
        if legacy_profile.is_symlink() or not legacy_profile.is_file():
            raise ValueError(f"Invalid legacy skills profile: {legacy_profile}")
        for staged, destination in zip((legacy_profile, pending), destinations):
            _copy_mod_file(staged, destination)
            with destination.open("rb") as stream:
                os.fsync(stream.fileno())
        _sync_directory(pending.parent)
        pending.unlink()
        _sync_directory(pending.parent)
        legacy_profile.unlink()
        return
    # Publishing the directory marks the staged pair ready. Replay consumes profile, then snapshot.
    for destination in destinations:
        staged = _path(pending, destination.name)
        if (staged.is_symlink() or destination.is_symlink()
                or (staged.exists() and not staged.is_file())):
            raise ValueError(f"Unsafe skills transaction destination: {destination}")
        if staged.is_file():
            staged.replace(destination)
            _sync_directory(pending.parent)
            _sync_directory(pending)
    pending.rmdir()
    _sync_directory(pending.parent)


@contextmanager
def _recoverable_ja2_ini(root):
    ini = _path(root, "Ja2.ini")
    backup = root / ".ja2n-ja2ini.bak"

    def restore():
        if backup.is_dir():
            # An empty backup directory records that Ja2.ini did not exist.
            ini.unlink(missing_ok=True)
            _sync_directory(root)
            backup.rmdir()
        else:
            backup.replace(ini)
        _sync_directory(root)

    if backup.is_symlink() or ini.is_symlink():
        raise ValueError(f"Unsafe Ja2.ini recovery path in {root}")
    if backup.exists():
        restore()
    if ini.exists():
        temporary = None
        try:
            with tempfile.NamedTemporaryFile(dir=root, prefix=".ja2n-ja2ini-", delete=False) as stream:
                temporary = Path(stream.name)
                with ini.open("rb") as original:
                    shutil.copyfileobj(original, stream)
                stream.flush()
                shutil.copystat(ini, temporary)
                os.fsync(stream.fileno())
            temporary.replace(backup)
        finally:
            if temporary is not None:
                temporary.unlink(missing_ok=True)
    else:
        backup.mkdir()
    _sync_directory(root)
    try:
        yield
    finally:
        restore()


def export_save_to_ngp(game_dir, bin_dir, save_path, catalog, *, campaign_id=None, lang="en",
                       dry_run=False):
    root = Path(game_dir).resolve()
    src = Path(save_path).resolve(strict=True)
    if src.suffix.casefold() in {".ngp", ".txt"}:
        if not _is_valid_carryover(src):
            raise ValueError(f"Invalid or stale carry-over file: {src}")
        return src

    name = src.name.casefold()
    if name in {"autosave.sav", "autosave1.sav", "autosave2.sav"}:
        raise ValueError("AutoSave slots cannot be exported directly by slot number; save to QuickSave or a numbered SaveGame slot (or pass an exported .ngp file)")

    if name == "quicksave.sav":
        slot = 0
    else:
        match = re.fullmatch(r"savegame(0[1-9]|10)\.sav", name)
        if not match:
            raise ValueError(f"Cannot determine save slot from {src.name}; pass a .ngp file or save once in-game")
        slot = int(match.group(1))

    out = Path(str(src) + ".ngp")
    sidecars = (out, src.with_suffix(".ngp"))
    names = {path.name.casefold() for path in sidecars}
    variants = (path for path in sorted(src.parent.iterdir())
                if path.name.casefold() in names and path not in sidecars)
    stamp = None
    for candidate in (*sidecars, *variants):
        if not _is_valid_carryover(candidate):
            continue
        header = _parse_ngp_header(candidate)
        if src.suffix.casefold() == ".sav" or "save" in header:
            if stamp is None:
                stamp = _fnv1a64_file(src)
            if header.get("save", "").casefold() != stamp:
                continue
        return candidate

    save_dir = src.parent.resolve()
    lang_code = lang.lower()
    expected_folder = "SavedGames" if not lang_code or lang_code == "en" else f"SavedGames-{lang_code}"
    def profile_saves(campaign, plus_ai):
        profile = campaign["profile_dir"] + ("_AI" if plus_ai else "")
        return _path(_path(root, profile), expected_folder).resolve()

    if campaign_id is None:
        campaign_id = next(
            (campaign["id"] for campaign in catalog["campaigns"]
             if any(save_dir == profile_saves(campaign, plus_ai) for plus_ai in (False, True))),
            None,
        )
    campaign = _campaign(catalog, campaign_id) if campaign_id is not None else None
    plus_ai = campaign is not None and save_dir == profile_saves(campaign, True)
    if campaign is None or (not plus_ai and save_dir != profile_saves(campaign, False)):
        raise ValueError("Savegame must reside inside the campaign profile's SavedGames directory (or pass an exported .ngp file)")

    if sum(path.name.casefold() == name and path.is_file() for path in save_dir.iterdir()) > 1:
        raise ValueError(f"Ambiguous case-variant save files for slot: {src.name}")

    if dry_run:
        return out
    engine = campaign["engine"] + ("-ai" if plus_ai else "")
    binary = _resolve_engine_binary(Path(bin_dir), engine, lang)
    if binary is None:
        raise FileNotFoundError(f"No executable engine binary for {campaign_id} ({lang}) in {bin_dir}")
    with _launch_lock(root), _recoverable_ja2_ini(root):
        _prepare_campaign(root, campaign_id, catalog, plus_ai=plus_ai)
        with tempfile.NamedTemporaryFile(dir=out.parent, suffix=".ngp", delete=False) as stream:
            tmp_out = Path(stream.name)
        stamped_tmp = None
        try:
            tmp_out.unlink()
            command = [str(binary.resolve()), "--campaign-id", campaign_id,
                       "--ngplus-export", str(slot), str(tmp_out)]
            save_hash = _fnv1a64_file(src)
            result = subprocess.run(command, cwd=root)
            if _fnv1a64_file(src) != save_hash:
                raise ValueError("Savegame changed while exporting")
            if result.returncode:
                raise ValueError(f"Could not export savegame {src.name} to {out} (engine exit status {result.returncode})")
            if not _has_valid_carryover_body(tmp_out):
                raise ValueError(f"Engine did not write a valid NG+ export for {src.name}")
            body = tmp_out.read_bytes()
            if body.startswith(b"\xef\xbb\xbf"):
                body = body[3:]
            header = f"# save={save_hash}\n# campaign={campaign_id}\n# save_name={src.stem}\n"
            with tempfile.NamedTemporaryFile(dir=out.parent, suffix=".ngp", delete=False) as stream:
                stamped_tmp = Path(stream.name)
                stream.write(header.encode("utf-8") + body)
            if (not _has_valid_carryover_body(stamped_tmp)
                    or _parse_ngp_header(stamped_tmp).get("save") != save_hash):
                raise ValueError(f"Invalid stamped NG+ export for {src.name}")
            os.replace(stamped_tmp, out)
        finally:
            if stamped_tmp is not None:
                stamped_tmp.unlink(missing_ok=True)
            tmp_out.unlink(missing_ok=True)
    return out


def launch_campaign(game_dir, bin_dir, campaign_id, catalog, ngplus_file=None,
                    lang="en", dry_run=False, on_engine_run=None, engine_variant="auto",
                    engine_args=()):
    """Prepare and run campaigns until the player declines the next handoff."""
    root = Path(game_dir).resolve()
    binaries = Path(bin_dir).resolve()
    if not re.fullmatch(r"[a-zA-Z0-9][a-zA-Z0-9_-]*", lang):
        raise ValueError(f"Invalid language: {lang}")
    if ngplus_file:
        ngplus_file = str(Path(ngplus_file).resolve())
    windows = os.name == "nt"
    executable_suffix = ".exe" if windows else ""
    lang_code = lang.lower()
    while True:
        campaign = _campaign(catalog, campaign_id)
        engine = _selected_engine(root, binaries, campaign["engine"], lang, engine_variant)
        plus_ai = engine != campaign["engine"]
        binary_path = _resolve_engine_binary(binaries, engine, lang)
        if binary_path is None:
            binary_path = binaries / f"{engine}-{lang_code}{executable_suffix}"
        command = [str(binary_path), "--campaign-id", campaign_id]
        if ngplus_file:
            command.extend(["--ngplus-import", str(ngplus_file)])
        command.extend(engine_args)
        handoff = _handoff_path(root)
        env = dict(os.environ, JA2N_CAMPAIGN_ID=campaign_id,
                   JA2N_HANDOFF_PATH=str(handoff), JA2N_CAMPAIGN_HANDOFF=str(handoff))
        if dry_run:
            return command
        if ngplus_file and not _is_valid_carryover(Path(ngplus_file)):
            raise ValueError(f"Selected carry-over is stale or invalid: {ngplus_file}")
        if not binary_path.is_file():
            raise FileNotFoundError(f"Engine binary not found: {binary_path}")
        if not windows and not os.access(binary_path, os.X_OK):
            raise FileNotFoundError(f"No executable engine binary for {campaign_id}: {binary_path}")
        with _launch_lock(root):
            with _recoverable_ja2_ini(root):
                _prepare_campaign(root, campaign_id, catalog, plus_ai=plus_ai)
                before = _handoff_snapshot(handoff)
                marker = env.get("JA2N_LAUNCHED_MARKER")
                if marker:
                    Path(marker).touch()
                result = subprocess.run(command, cwd=root, env=env)
                if on_engine_run is not None:
                    on_engine_run()
            after = _handoff_snapshot(handoff)
        rc = result.returncode
        if rc or after is None or after == before:
            break
        gui = binaries / f"ja2-campaign-gui{executable_suffix}"
        if gui.is_file():
            gui_command = [str(gui), "--game-dir", str(root),
                           "--bin-dir", str(binaries), "--lang", lang, "--engine", engine_variant,
                           "--select-handoff"]
            try:
                gui_result = subprocess.run(gui_command, capture_output=True, text=True)
            except (FileNotFoundError, PermissionError):
                pass
            else:
                if gui_result.returncode not in (75, 126, 127):
                    rc = gui_result.returncode
                    campaign_choice, separator, raw_ngp = gui_result.stdout.rstrip("\r\n").partition("\t")
                    if rc or not campaign_choice.strip():
                        break
                    campaign_id = campaign_choice.strip()
                    raw_ngp, _, chosen_variant = raw_ngp.partition("\t")
                    if chosen_variant in ("plus-ai", "classic"):
                        engine_variant = chosen_variant
                    if separator:
                        ngplus_file = None
                        if raw_ngp not in ("", "OFF"):
                            resolved_path = (root / os.fsdecode(unquote_to_bytes(raw_ngp))).resolve()
                            if not _is_valid_carryover(resolved_path):
                                raise ValueError(f"Selected carry-over is stale or invalid: {resolved_path}")
                            ngplus_file = str(resolved_path)
                    else:
                        handoff_export = read_handoff(root).get("ngplus_file")
                        handoff_path = root / handoff_export if handoff_export else None
                        ngplus_file = (str(handoff_path) if handoff_path is not None
                                       and _is_valid_carryover(handoff_path) else None)
                    continue
        transition = next_campaign_prompt(root, catalog, bin_dir=binaries, lang=lang,
                                          engine_variant=engine_variant)
        if transition is None:
            break
        campaign_id, ngplus_file = transition
        if ngplus_file:
            ngplus_file = str(root / ngplus_file)
    return rc
