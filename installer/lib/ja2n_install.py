#!/usr/bin/env python3
"""JA2 Native Port installer core (PLAN 7, BACKLOG H-1..H-9, D-010, D-033, D-040). Own code, stdlib only.

Flow: detect -> locate the user's original files -> verify hashes -> mods (default ON) -> build or take a
prebuilt binary -> assemble game/ -> preset -> launcher -> self-test. Run through installer/ja2n-install.
Nothing here contains or downloads game or mod data: the base game always comes from the user's own copy;
mods come from archives or folders the user supplies (fetch mode stays off until LEGAL Q5/Q9 are answered).
"""
import argparse, fnmatch, glob, hashlib, json, os, re, shutil, stat, struct, subprocess, sys, tempfile, time, urllib.error, urllib.request, zipfile
from contextlib import ExitStack, nullcontext
from pathlib import Path
from urllib.parse import urlsplit
from shlex import quote, split

HERE = os.path.dirname(os.path.abspath(__file__))
INST = os.path.dirname(HERE)            # installer/
REPO = os.path.dirname(INST)            # source tree root (or the unpacked release tarball)
sys.path.insert(0, HERE)
import detect as det        # noqa: E402
import inipatch             # noqa: E402

LANGS = ('en', 'de', 'fr', 'pl', 'ru')
INPUTS = ('pad', 'touch', 'mouse', 'keyboard')
MARK = '# ja2n-install: generated'  # first lines of files we own (launcher, .desktop); others are never overwritten
EXIT_OK, EXIT_FAIL, EXIT_USAGE, EXIT_DEPS, EXIT_VERIFY = 0, 1, 2, 3, 4


class Fail(Exception):
    def __init__(self, msg, code=EXIT_FAIL):
        super().__init__(msg)
        self.code = code


class Log:
    def __init__(self):
        self.lines, self.path = [], None

    def __call__(self, *a):
        s = ' '.join(str(x) for x in a)
        print(s, flush=True)
        self.lines.append(s)
        if self.path:
            with open(self.path, 'a', encoding='utf-8') as f:
                f.write(s + '\n')

    def to(self, path):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'w', encoding='utf-8') as f:
            f.write('\n'.join(self.lines) + '\n')
        self.path = path


log = Log()


# ---------- hashing / case-insensitive paths ----------
def sha256(path, bufsize=1 << 20):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(bufsize), b''):
            h.update(b)
    return h.hexdigest()


def ci(root, rel):
    """Case-insensitive lookup of rel below root; None if absent (Windows data mixes case)."""
    cur = root
    for part in rel.replace('\\', '/').split('/'):
        if not part:
            continue
        p = os.path.join(cur, part)
        if os.path.exists(p):
            cur = p
            continue
        try:
            hit = [e for e in os.listdir(cur) if e.lower() == part.lower() and os.path.exists(os.path.join(cur, e))]
        except OSError:
            return None
        if not hit:
            return None
        cur = os.path.join(cur, sorted(hit)[0])
    return cur


# ---------- manifests ----------
def load_json(p):
    with open(p, encoding='utf-8') as f:
        return json.load(f)


def base_manifests(mdir):
    return [load_json(p) for p in sorted(glob.glob(os.path.join(mdir, 'base-*.json')))]


def verify_base(orig, mdir, quick=False, overlay=None):
    """Return (edition_or_None, report lines). Tries every base manifest; sizes first, then SHA-256. `overlay`
    (lower-case paths of the chosen, verified language set, H-10): a GOG language pack replaces some base files;
    such a file counts as OK, classify_langs has hashed it against the set."""
    best, overlay = None, overlay or {}
    for m in base_manifests(mdir):
        miss, bad, ok = [], [], 0
        for f in m['files']:
            p = ci(orig, f['path'])
            if not p or not os.path.isfile(p):
                miss.append(f['path'])
            elif f['path'].lower() in overlay:  # classify_langs already hashed this file of a verified set
                ok += 1
            elif os.path.getsize(p) != f['size']:
                bad.append('%s (size %d, expected %d)' % (f['path'], os.path.getsize(p), f['size']))
            elif not quick and sha256(p) != f['sha256']:
                bad.append('%s (SHA-256 differs)' % f['path'])
            else:
                ok += 1
        res = (m, miss, bad, ok)
        if not miss and not bad:
            return m, ['%s: all %d files verified%s' % (m['edition'], ok, ' (sizes only)' if quick else '')]
        if best is None or ok > best[3]:
            best = res
    if best is None:
        return None, ['no base manifest in %s' % mdir]
    m, miss, bad, ok = best
    rep = ['closest known edition %s: %d of %d files OK' % (m['edition'], ok, len(m['files']))]
    rep += ['  missing: ' + x for x in miss] + ['  mismatch: ' + x for x in bad]
    return None, rep


def lang_manifests(ldir):
    out = []
    for p in sorted(glob.glob(os.path.join(ldir, '*.sha256'))):
        m = {'files': [], 'path': p}
        with open(p, encoding='utf-8') as f:
            for l in f:
                l = l.split('#', 1)[0].strip()
                if not l:
                    continue
                if '=' in l and ' ' not in l.split('=', 1)[0]:
                    k, v = l.split('=', 1)
                    m[k.strip()] = v.strip()
                else:
                    h, _, rel = l.partition(' ')
                    m['files'].append((h.lower(), rel.strip()))
        out.append(m)
    return out


def classify_langs(data_root, ldir):
    """Same rules as tools/ja2n-langcheck: absent / unverified / mismatch / verified per language set."""
    res = {}
    for m in lang_manifests(ldir):
        lang = m.get('lang', os.path.basename(m['path']).split('.')[0])
        mk = ci(data_root, m.get('marker', ''))
        if not mk or not os.path.isfile(mk) or (m.get('marker_sha256') and sha256(mk) != m['marker_sha256'].lower()):
            res[lang] = 'absent'  # no marker, or (marker_sha256, e.g. fr: ja2.exe) another language build
            continue
        st = 'verified'
        for h, rel in m['files']:
            p = ci(data_root, rel)
            if not p or not os.path.isfile(p):
                st = 'unverified' if st == 'verified' else st
            elif h == '-':
                st = 'unverified' if st == 'verified' else st
            elif sha256(p) != h:
                st = 'mismatch'
        if not any(h != '-' for h, _ in m['files']):
            st = 'unverified' if st == 'verified' else st  # nothing hashed (same rule as ja2n_lang.cpp)
        res[lang] = st
    return res


def ci_dst(root, rel):
    """Destination below root that reuses existing directories of any case (Data/tilesets -> an existing
    Data/Tilesets), so no case-split twin directory hides files from the runtime lookup (ja2_ci_path)."""
    cur, parts = root, [x for x in rel.replace('\\', '/').split('/') if x]
    for i, part in enumerate(parts):
        hit = ci(cur, part)
        if not hit or (i < len(parts) - 1 and not os.path.isdir(hit)):
            return os.path.join(cur, *parts[i:])
        cur = hit
    return cur


def lang_files(ldir, langs, only=None):
    """{lower-case path: (sha256, path)} of the verified language sets (or only of language `only`)."""
    out = {}
    for m in lang_manifests(ldir):
        lang = m.get('lang', os.path.basename(m['path']).split('.')[0])
        if langs.get(lang) == 'verified' and only in (None, lang):
            out.update((rel.lower(), (h, rel)) for h, rel in m['files'] if h != '-')
    return out


def previous_language_files(record, game, ldir, mdir, lang):
    """Use the install receipt, or resolve manifest paths in a pre-H-10a install."""
    old = record.get('lang')
    if old not in LANGS or old == lang or not os.path.isdir(game):
        return {}
    if 'language_files' in record:
        files = record['language_files']
        return files if isinstance(files, dict) else {}

    layers = {'data'}
    components = os.path.join(mdir, 'components.json')
    if record.get('mods') and os.path.isfile(components):
        for component in load_json(components)['components']:
            if component['id'] in record['mods']:
                layers.update(layer.lower() for layer in (component.get('layers') or [])
                              if layer.lower().startswith('data'))
    files = {}
    layer_paths = [os.path.join(game, name) for name in sorted(os.listdir(game)) if name.lower() in layers]
    for low, (digest, _) in lang_files(ldir, {old: 'verified'}, old).items():
        if not low.startswith('data/'):
            continue
        # Older installers can leave Windows case variants at more than one path.
        paths = layer_paths
        for part in low.split('/')[1:]:
            paths = [os.path.join(path, name) for path in paths
                     if os.path.isdir(path) and not os.path.islink(path)
                     for name in os.listdir(path) if name.lower() == part]
        files.update((os.path.relpath(path, game), digest) for path in paths)
    return files


def installed_hash(game, rel):
    """Read a data file's hash without traversing linked directories under game/."""
    path = os.path.join(os.path.realpath(game), rel)
    parent = os.path.dirname(path)
    try:
        if os.path.realpath(parent) == parent and os.path.isfile(path):
            return sha256(path)
    except OSError:
        pass
    return None


def slf_extract(slf_path, name):
    """Read the first FILE_OK entry whose path equals `name` or ends '/<name>' (case-insensitive) from
    an SLF archive. Dir entry stride is version-dependent (v1 276, v2.0 280 with trailing CRC32), the
    same rule the engine uses since H-14-Vis-F1. Returns the bytes or None."""
    try:
        with open(slf_path, 'rb') as f:
            hdr = f.read(524)
            if len(hdr) < 524:
                return None
            # LIBHEADER: sLibName[256] sPathToLibrary[256] iEntries u32 iUsed u32 iSort u16 iVersion u16 ...
            num_entries = struct.unpack('<i', hdr[512:516])[0]
            version = struct.unpack('<H', hdr[522:524])[0]
            version = (version >> 8) or version  # Also accept major versions encoded as 0xMM00.
            stride = 276 if version <= 1 else 280
            f.seek(0, os.SEEK_END)
            fsize = f.tell()
            dir_start = fsize - num_entries * stride
            if num_entries <= 0 or dir_start < 532:
                return None
            f.seek(dir_start)
            want = name.replace('\\', '/').lower()
            for _ in range(num_entries):
                e = f.read(stride)
                if len(e) < stride:
                    break
                ename = e[:256].split(b'\x00', 1)[0].decode('latin-1', errors='ignore').replace('\\', '/').lower()
                off, length, state = struct.unpack('<IIB', e[256:265])
                if state != 0:  # FILE_OLD / FILE_DELETED
                    continue
                if (ename == want or ename.endswith('/' + want)) and 0 <= length <= dir_start - off and off >= 0:
                    f.seek(off)
                    data = f.read(length)
                    if len(data) == length:  # a short read means a malformed entry: no alias from garbage
                        return data
    except OSError:
        pass
    return None


def slf_names(slf_path):
    """Lower-cased basenames of every FILE_OK entry in an SLF (same header/stride rules as
    slf_extract, H-14-Vis-F1). H-14-Vis-F9: the font-twin deletion needs the name set of the
    set's FONTS.SLF; returns an empty set for a missing/malformed archive (fixup skips then)."""
    out = set()
    try:
        with open(slf_path, 'rb') as f:
            hdr = f.read(524)
            if len(hdr) < 524:
                return out
            num_entries = struct.unpack('<i', hdr[512:516])[0]
            version = struct.unpack('<H', hdr[522:524])[0]
            version = (version >> 8) or version  # Also accept major versions encoded as 0xMM00.
            stride = 276 if version <= 1 else 280
            f.seek(0, os.SEEK_END)
            dir_start = f.tell() - num_entries * stride
            if num_entries <= 0 or dir_start < 532:
                return out
            f.seek(dir_start)
            for _ in range(num_entries):
                e = f.read(stride)
                if len(e) < stride:
                    break
                ename = e[:256].split(b'\x00', 1)[0].decode('latin-1', errors='ignore').replace('\\', '/')
                if ename and struct.unpack('<IIB', e[256:265])[2] == 0:  # FILE_OK
                    out.add(ename.rsplit('/', 1)[-1].lower())
    except OSError:
        pass
    return out


def apply_lang_mod_fixups(game, orig, lf, lang, layer_names, dry, link, installed, protected):
    """H-14-Vis-F2: make --lang <L> work out of the box on top of a mod (verified on the RU/AR install,
    HANDOVER 2026-11-17). The mod tree alone boots English/garbled because
    (a) its Data layers carry their own English copies of the language set's files in the mod's casing
        (Fonts.slf next to the set's FONTS.SLF): on a case-sensitive fs both exist and vfs_config's PATH
        opens the mod's casing -> re-apply the verified set over every case-insensitive twin, keep the
        twin's name (vfs_config references it),
    (b) UndergroundInit LoadScript asks scripts/<Lang>.undergroundsectornames.lua: alias the plain
        script under that exact name in every mod Script layer that has the plain file,
    (c) the MainMenu title text asks the language's virtual dir for titletext_mp_<lang>.sti and the GOG
        language packs ship no MP variant inside the language slf -> extract titletext_<lang>.sti from
        the slf as the loose alias Data/<LANG>/TITLETEXT_MP_<LANG>.STI,
    (d) the language slf must mount as a library (F3): prepend <Lang> to PROFILE_SlfLibs LOCATIONS and
        add the LOC_<Lang> section (TYPE=LIBRARY, PATH=Data/<LANG>.SLF) to the vfs_config Ja2.ini names.
    (e) H-14-Vis-F9: DELETE the mod's loose Data/Fonts twins whose names the set's FONTS.SLF carries
        so the FONTS<name>.sti lookups fall through to the library and the set's (Buka) fonts win -
        the engine's Buka glyph-order remap (H-14-Vis-F7/F9) renders them correctly; mod-only fonts
        stay. Runs before (a), which re-applies loose set font entries such a set may also ship.
    (c)/(d) need the set's own <LanguageName>.slf; sets without one (fr: French text in the replaced
    base files, English voices) get (a)+(b) only. Returns the number of actions taken."""
    lname = {'de': 'German', 'fr': 'French', 'pl': 'Polish', 'ru': 'Russian'}.get(lang)
    if lname is None or not lf:
        return 0
    slf_rel = next((rel for low, (_, rel) in lf.items()
                    if low.endswith('.slf') and os.path.splitext(os.path.basename(low))[0] == lname.lower()), None)
    dname = os.path.splitext(os.path.basename(slf_rel.replace('\\', '/')))[0] if slf_rel else ''  # RUSSIAN
    layers = [d for d in (ci(game, l) for l in layer_names) if d and os.path.isdir(d)]
    acts = 0
    # (e) H-14-Vis-F9: the set's FONTS.SLF must win the FONTS\<name>.sti lookups on default installs.
    # The engine asks every font as FONTS<name>.sti through the VFS and the mod's loose 1.13 SCI
    # twins in Data/Fonts shadow the library (H-14-Vis-F8b: 19/20 fonts served loose, Cyrillic
    # CP1251-through-latin). The Buka glyph-order remap (H-14-Vis-F7/F9) renders the library fonts
    # correctly, so the twins are DELETED now - F5's overwrite was right in shape but reverted in F6
    # because the remap did not exist yet (the Buka glyphs rendered as soup through the 1.13 order).
    # Only files the set's FONTS.SLF actually carries go: mod-only fonts keep their loose entry.
    # Runs BEFORE (a): a set that also ships loose Data/Fonts entries gets those re-applied by (a)
    # afterwards (loose set files beating the library is the intended order for such sets).
    fonts_slf = next((ci(orig, rel) for low, (_, rel) in lf.items()
                      if os.path.basename(rel.replace('\\', '/')).lower() == 'fonts.slf'), None)
    if fonts_slf and os.path.isfile(fonts_slf):
        names = slf_names(fonts_slf)
        if names:
            for d in layers:
                fdir = ci(d, 'Fonts')
                if not fdir or not os.path.isdir(fdir):
                    continue
                for twin in os.listdir(fdir):
                    dst = os.path.join(fdir, twin)
                    if (os.path.isfile(dst) and twin.lower() in names
                            and os.path.relpath(dst, game).lower() not in protected):
                        acts += 1
                        if not dry:
                            os.unlink(dst)
    # (a) the verified set wins over every case-insensitive twin in the mod's Data layers
    for _, (h, rel) in sorted(lf.items()):
        if not rel.lower().startswith('data/'):
            continue
        src, rest = ci(orig, rel), rel.replace('\\', '/').split('/', 1)[1]
        if not src:
            continue
        sub, _, fn = rest.rpartition('/')
        sub = sub or '.'
        for d in layers:
            dd = d if sub == '.' else ci(d, sub)
            if not dd or not os.path.isdir(dd):
                continue
            for twin in os.listdir(dd):  # EVERY case twin must carry the set's content
                if twin.lower() != fn.lower():
                    continue
                dst = os.path.join(dd, twin)
                dest_rel = os.path.relpath(dst, game)
                if not os.path.isfile(dst) or dest_rel.lower() in protected:
                    continue
                acts += 1
                if dry:
                    continue
                if link:
                    if os.path.lexists(dst):
                        os.unlink(dst)
                    os.symlink(src, dst)
                else:
                    shutil.copyfile(src, dst + '.ja2n-tmp')
                    os.replace(dst + '.ja2n-tmp', dst)
                installed[dest_rel] = h
    # (b) scripts/<Lang>.undergroundsectornames.lua alias of the plain script. The existence check is
    # EXACT-case on purpose: a differently-cased twin (russian.…lua) must not suppress the alias the
    # engine asks for verbatim
    alias = lname + '.undergroundsectornames.lua'
    for d in layers:
        sdir, plain = ci(d, 'Scripts'), None
        if sdir and os.path.isdir(sdir):
            plain = ci(sdir, 'undergroundsectornames.lua')
        if plain and os.path.isfile(plain) and not os.path.isfile(os.path.join(sdir, alias)):
            acts += 1
            if not dry:
                shutil.copyfile(plain, os.path.join(sdir, alias))
    slf = ci(game, slf_rel) if slf_rel else None
    # (c) Data/<LANG>/TITLETEXT_MP_<LANG>.STI alias: extracted from the language slf, only when the slf
    # itself carries no MP variant and no loose alias exists anywhere yet
    if slf and not slf_extract(slf, 'titletext_mp_%s.sti' % lname.lower()):
        dstdir = ci_dst(game, 'Data/' + dname)
        mp = 'TITLETEXT_MP_' + dname + '.STI'
        if not ci(dstdir, mp):
            data = slf_extract(slf, 'titletext_%s.sti' % lname.lower())
            if data:
                acts += 1
                if not dry:
                    os.makedirs(dstdir, exist_ok=True)
                    with open(os.path.join(dstdir, mp) + '.ja2n-tmp', 'wb') as wf:
                        wf.write(data)
                    os.replace(os.path.join(dstdir, mp) + '.ja2n-tmp', os.path.join(dstdir, mp))
    # (d) vfs_config: mount Data/<LANG>.SLF as a library, prepended so it wins (F3 pattern); mods that
    # already ship the entry for their language (AR: German) are left untouched
    if slf:
        jini = inipatch.Ini(ci(game, 'Ja2.ini') or os.path.join(game, 'Ja2.ini'))
        vpath = vfound = None
        for part in (jini.get('Ja2 Settings', 'VFS_CONFIG_INI') or '').split(','):  # the engine takes a list (sgp.cpp)
            part = part.strip()
            p = ci(game, part) if part else None
            if not p or not os.path.isfile(p):
                continue
            vfound = p
            if inipatch.Ini(p).get('PROFILE_SlfLibs', 'LOCATIONS') is not None:
                vpath = p  # the LAST file defining the section wins the engine's merge
        vpath = vpath or vfound
        if vpath:
            ini = inipatch.Ini(vpath)
            locs = (ini.get('PROFILE_SlfLibs', 'LOCATIONS') or '').strip()
            if lname.lower() not in [x.strip().lower() for x in locs.split(',') if x.strip()]:
                ini.set('PROFILE_SlfLibs', 'LOCATIONS', (lname + ', ' + locs) if locs else lname)
                ini.set('LOC_' + lname, 'TYPE', 'LIBRARY')
                ini.set('LOC_' + lname, 'PATH', slf_rel.replace('\\', '/'))
                ini.set('LOC_' + lname, 'VFS_PATH', lname + '.slf')
                ini.set('LOC_' + lname, 'MOUNT_POINT', '')
                ini.set('LOC_' + lname, 'OPTIONAL', 'True')
                acts += 1
                if not dry:
                    ini.save()
    return acts


# ---------- locating the original ----------
def find_data_root(top, marker='Data', depth=4):
    """Find the dir below top that has <marker> (case-insensitive) as a child, breadth first."""
    level = [top]
    for _ in range(depth + 1):
        nxt = []
        for d in level:
            if ci(d, marker) and os.path.isdir(ci(d, marker)):
                return d
            try:
                nxt += [os.path.join(d, e) for e in sorted(os.listdir(d)) if os.path.isdir(os.path.join(d, e))]
            except OSError:
                pass
        level = nxt
    return None


WILDFIRE_EXE = 'WF6.exe'
CLASSIC_DLC_DIR = 'Jagged Alliance 2 Classic'


def resolve_base(root, where=None, quiet=False):
    """D-042: the supported purchase is GOG "Jagged Alliance 2: Wildfire"; its base data is the bundled
    "Jagged Alliance 2 Classic" DLC, installed into <wildfire>/Jagged Alliance 2 Classic. Wildfire's own Data is a
    different game (not a base edition, see docs/plan/wildfire-extras.md), so a Wildfire root is redirected to its
    Classic DLC. Any other root (Classic DLC, GOG/Steam/CD JA2) is returned unchanged. `where` names the root in
    messages (the installer file instead of its temporary extraction folder)."""
    if not root or not os.path.isfile(ci(root, WILDFIRE_EXE) or ''):
        return root
    sub = ci(root, CLASSIC_DLC_DIR)
    data = sub and ci(sub, 'Data')
    if data and os.path.isdir(data) and any(e.lower().endswith('.slf') for e in os.listdir(data)):
        if not quiet:
            log('Jagged Alliance 2: Wildfire found at %s; using its Classic DLC as the base game' % (where or root))
        return sub
    dlc = 'install it in GOG Galaxy (it goes to "%s/%s"), or pass ' % (root, CLASSIC_DLC_DIR) if not where else 'pass '
    raise Fail('%s is Jagged Alliance 2: Wildfire without its Classic DLC. The base game is the "Jagged Alliance 2 Classic" '
               'DLC of the same GOG purchase: %s--gog-installer setup_jagged_alliance_2_classic_*.exe from the Wildfire '
               'downloads page' % (where or root, dlc), EXIT_USAGE)


def default_original_candidates():
    h = os.path.expanduser('~')
    pats = ['GOG Games/Jagged Alliance 2*', 'Games/GOG/Jagged Alliance 2*', 'Games/Jagged Alliance 2*', 'Games/JA2*',
            'Games/Heroic/Jagged Alliance 2*', '.wine/drive_c/GOG Games/Jagged Alliance 2*', '.local/share/Steam/steamapps/common/Jagged Alliance 2*']
    return [p for pat in pats for p in sorted(glob.glob(os.path.join(h, pat))) if os.path.isdir(p)]


def extract_gog_installer(exe, dest):
    if not shutil.which('innoextract'):
        raise Fail('the GOG installer needs innoextract (zlib licence); install it (e.g. apt install innoextract) '
                   'or point --original at an existing install', EXIT_DEPS)
    os.makedirs(dest, exist_ok=True)
    log('extracting %s with innoextract (read-only input) ...' % exe)
    r = subprocess.run(['innoextract', '--gog', '--silent', '--output-dir', dest, exe])
    if r.returncode:
        raise Fail('innoextract failed (%d)' % r.returncode)
    root = find_data_root(dest)
    if not root:
        raise Fail('no Data folder in the extracted installer')
    return resolve_base(root, where=exe)


# ---------- archives ----------
def unpack(archive, dest):
    from ja2n_campaigns import _extract

    if needs_seven_zip(archive) and not seven_zip_tool():
        raise Fail('unpacking %s needs 7-Zip: %s' % (os.path.basename(archive), SEVEN_ZIP_HELP), EXIT_DEPS)
    stage = Path(dest)
    try:
        stage.mkdir()
    except OSError as exc:
        raise Fail('cannot create archive staging directory: %s' % stage) from exc
    try:
        _extract(Path(archive), stage, skip_windows=False)
        validate_source_tree(stage)
    except (OSError, ValueError, zipfile.BadZipFile, subprocess.CalledProcessError) as exc:
        raise Fail('unpacking %s failed: %s' % (archive, exc)) from exc


def seven_zip_tool():
    return next((t for t in ('7zz', '7z', '7za') if shutil.which(t)), None)


def needs_seven_zip(path):
    low = path.lower()
    return os.path.isfile(path) and not low.endswith(('.zip', '.tar', '.tar.gz', '.tgz', '.tar.xz', '.tar.bz2'))


SEVEN_ZIP_HELP = ('install 7-Zip: apt install 7zip (older Debian/Ubuntu: p7zip-full) | dnf install p7zip-plugins | '
                  'pacman -S 7zip')


# ---------- copying ----------
def excluded(rel, pats):
    r = rel.replace('\\', '/').lower()
    for p in pats:
        p = p.lower()
        if fnmatch.fnmatch(r, p) or fnmatch.fnmatch(r.rsplit('/', 1)[-1], p) and '/' not in p:
            return True
    return False


def check_source_entries(root, dirs, files):
    for entries, check in ((dirs, stat.S_ISDIR), (files, stat.S_ISREG)):
        for name in entries:
            path = os.path.join(root, name)
            if not check(os.lstat(path).st_mode):
                raise Fail('unsupported source entry: %s' % path)


def validate_source_tree(src):
    if os.path.islink(src):
        raise Fail('unsupported source directory: %s' % src)
    for root, dirs, files in os.walk(src):
        check_source_entries(root, dirs, files)


def unambiguous_destination(root, rel, *, prefer_exact_file=False):
    cur = root
    parts = Path(rel).parts
    for i, part in enumerate(parts):
        if os.path.islink(cur) or (os.path.exists(cur) and not os.path.isdir(cur)):
            raise Fail('unsafe destination directory: %s' % cur)
        if not os.path.exists(cur):
            return os.path.join(cur, *parts[i:])
        matches = [name for name in os.listdir(cur) if name.casefold() == part.casefold()]
        if len(matches) > 1:
            # A language fixup may deliberately create a case-distinct script alias.
            if prefer_exact_file and i == len(parts) - 1 and part in matches:
                return os.path.join(cur, part)
            raise Fail('ambiguous case variants at %s' % os.path.join(cur, part))
        cur = os.path.join(cur, matches[0] if matches else part)
    return cur


def copy_tree(src, dst, top_layers=None, exclude=(), keep_existing=(), dry=False, link=False, skip_rel=(),
              *, resolve_case=False):
    """Copy src -> dst. top_layers limits the top-level names (case-insensitive). Files matching keep_existing
    are not overwritten when present in dst (user settings, saves). Returns the number of files copied."""
    if os.path.islink(src):
        raise Fail('unsupported source directory: %s' % src)
    copies = []
    checked_parents = set()
    want = {layer.lower(): layer for layer in top_layers} if top_layers else None
    for root, dirs, files in os.walk(src):
        rel_root = os.path.relpath(root, src)
        if rel_root == '.':
            if want is not None:
                dirs[:] = [d for d in dirs if d.lower() in want]
                files = [f for f in files if f.lower() in want]
        check_source_entries(root, dirs, files)
        if resolve_case:
            names = dirs + files
            if len({name.casefold() for name in names}) != len(names):
                raise Fail('ambiguous case variants in source directory: %s' % root)
        dirs.sort()
        for f in sorted(files):
            rel = f if rel_root == '.' else os.path.join(rel_root, f)
            if rel.lower() in skip_rel or excluded(rel, exclude):
                continue
            if want is not None:
                top, sep, rest = rel.partition(os.sep)
                rel = want[top.lower()] + sep + rest
            out = (unambiguous_destination(dst, rel, prefer_exact_file=True)
                   if resolve_case else os.path.join(dst, rel))
            if os.path.isdir(out):
                raise Fail('destination file is a directory: %s' % out)
            if os.path.exists(out) and excluded(rel, keep_existing):
                continue
            for parent in Path(out).absolute().parents:
                if parent in checked_parents:
                    break
                if os.path.lexists(parent) and not os.path.isdir(parent):
                    raise Fail('destination parent is not a directory: %s' % parent)
                checked_parents.add(parent)
            copies.append((os.path.join(root, f), out))
    if not dry:
        for source, out in copies:
            parent = os.path.dirname(out)
            os.makedirs(parent, exist_ok=True)
            fd, tmp = tempfile.mkstemp(dir=parent, prefix='.ja2n-tmp-')
            try:
                os.close(fd)
                if link:
                    os.unlink(tmp)
                    try:
                        os.symlink(os.path.abspath(source), tmp)
                    except FileExistsError:
                        tmp = None
                        raise
                else:
                    shutil.copyfile(source, tmp)
                    os.chmod(tmp, 0o644)
                os.replace(tmp, out)
                tmp = None
            finally:
                if tmp is not None:
                    Path(tmp).unlink(missing_ok=True)
    return len(copies)


# Loose base files (1.0.1): GOG copies keep part of the base data outside the .slf archives, e.g. Data/Tilecache/
# HELI_SH.STI, ShadeTables, BinaryData, Mercedt, NpcData, Npc_Speech, Intro/*.SMK. Without them tactical aborts with
# "cannot load TILECACHE/HELI_SH.STI". Copied after the mod layers and the base archives, never over an existing file
# (mod files win; compared case-insensitively per path component), into existing directories of any case.
LOOSE_SKIP = ('*.slf', 'goggame*', '*.exe', '*.dll', '*.ico', 'webcache.zip', 'thumbs.db', 'desktop.ini', '._*',
              '.ds_store', '*.ja2n-tmp')


def copy_loose_base(orig, game, skip_rel=(), link=False, dry=False, retiring=None):
    """Copy every loose file below <orig>/Data (any case) to <game>/Data unless a file of that path already exists
    (case-insensitive) or the lower-case relative path 'data/...' is in skip_rel (other languages' files).
    Returns the number of files copied (or that would be copied on a dry run)."""
    src = ci(orig, 'Data')
    if not src or not os.path.isdir(src):
        return 0
    skip_rel = {x.lower() for x in skip_rel}
    retiring = retiring or {}
    n = 0
    for root, dirs, files in os.walk(src):
        dirs[:] = sorted(d for d in dirs if not d.startswith('.') and d.lower() not in ('__redist', '__support'))
        rel_root = os.path.relpath(root, src)
        for f in sorted(files):
            rel = 'Data/' + (f if rel_root == '.' else os.path.join(rel_root, f).replace(os.sep, '/'))
            if excluded(f, LOOSE_SKIP) or rel.lower() in skip_rel:
                continue
            existing = ci(game, rel)
            if existing:
                actual = os.path.relpath(existing, game)
                if actual not in retiring or installed_hash(game, actual) != retiring[actual]:
                    continue  # keep the current provider unless it is unchanged old-language data
            dst = ci_dst(game, rel)
            n += 1
            if dry:
                continue
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if link:
                if os.path.lexists(dst):
                    os.unlink(dst)  # dangling symlink from an earlier --link install
                os.symlink(os.path.abspath(os.path.join(root, f)), dst)
            else:
                shutil.copyfile(os.path.join(root, f), dst + '.ja2n-tmp')
                os.replace(dst + '.ja2n-tmp', dst)
    return n


# ---------- launcher ----------
LAUNCH_PROFILES = '# ja2n-launch-profiles: '  # Read registration data without executing the launcher.
LAUNCH_LANG = '.ja2n-launch-lang'
LANG_NAMES = dict(zip(LANGS, ('English', 'Deutsch', 'Français', 'Polski', 'Русский')))


def write_owned(path, text, mode=0o644, dry=False):
    """Write a file we own. An existing file without our marker is never overwritten (PLAN 7.9)."""
    if os.path.exists(path):
        with open(path, encoding='utf-8', errors='replace') as f:
            if MARK not in f.read(400):
                log('keep  %s (exists and was not made by this installer)' % path)
                return False
    log('write %s' % path)
    if dry:
        return True
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path + '.ja2n-tmp', 'w', encoding='utf-8') as f:
        f.write(text)
    os.chmod(path + '.ja2n-tmp', mode)
    os.replace(path + '.ja2n-tmp', path)
    return True


def launcher_profiles(path, args):
    try:
        with open(path, encoding='utf-8', errors='replace') as f:
            f.readline()
            if not f.readline().startswith(MARK):
                return {}
            line = f.readline()
            if line.startswith(LAUNCH_PROFILES):
                profiles = json.loads(line[len(LAUNCH_PROFILES):])
                return profiles if isinstance(profiles, dict) else {}
            # Import an install made by the previous single-language launcher.
            tokens = split(f.read())
        if (len(tokens) != 8 or tokens[0] != 'cd' or tokens[2:6] != ['||', 'exit', '1', 'exec']
                or tokens[7] != '$@'):
            return {}
        prefix = os.path.dirname(tokens[1])
        record = load_json(os.path.join(prefix, '.ja2n-install.json'))
        lang = record.get('lang')
        recorded_files = record.get('language_files', {})
        if (lang not in LANGS or not record.get('edition') or (lang != 'en' and not recorded_files)
                or tokens[6] != os.path.join(prefix, 'bin', 'ja2-' + lang)):
            return {}
        files = set(recorded_files)
        for edition in base_manifests(args.manifests):
            if edition['edition'] == record['edition']:
                files.update(f['path'] for f in edition['files'])
                break
        return {lang: {'prefix': prefix, 'files': sorted(files), 'legacy': True}}
    except (OSError, ValueError):
        return {}


def launcher_text(profiles):
    lines = ['#!/bin/sh', MARK, LAUNCH_PROFILES + json.dumps(profiles),
             'language=' + next(reversed(profiles), ''),
             'if [ "${1-}" = --lang ]; then',
             '    language=${2-}', '    shift', '    if [ "$#" -gt 0 ]; then shift; fi', 'fi',
             'unavailable() {',
             '    printf "ja2n: language %s unavailable: %s\\n" "${language:-unspecified}" "$1" >&2',
             '    exit 4', '}',
             'case "$language" in']
    for lang, profile in profiles.items():
        prefix = profile['prefix']
        stamp = quote(os.path.join(prefix, LAUNCH_LANG))
        lines.extend(['    %s)' % lang,
                      '        prefix=' + quote(prefix),
                      '        binary=' + quote(os.path.join(prefix, 'bin', 'ja2-' + lang)),
                      '        game=' + quote(os.path.join(prefix, 'game')),
                      '        stamp=' + stamp,
                      '        installed=$language' if profile.get('legacy') else '        installed='])
        if profile['files']:
            files = ' '.join(quote(rel) for rel in profile['files'])
            lines.extend(['        for rel in %s; do' % files,
                          '            [ -f "$game/$rel" ] && [ -r "$game/$rel" ] || unavailable "missing or unreadable $rel"',
                          '        done'])
        lines.append('        ;;')
    lines.extend(['    *) unavailable "install this language in a separate prefix" ;;',
                  'esac',
                  'if [ -f "$stamp" ]; then read -r installed < "$stamp" || installed=; fi',
                  '[ "$installed" = "$language" ] || unavailable "install or repair this language"',
                  '[ -f "$binary" ] && [ -x "$binary" ] || unavailable "missing executable $binary"',
                  'cd "$game" || unavailable "missing game directory $game"',
                  'if [ "$#" -eq 0 ] && [ -x "$prefix/installer/ja2n-campaign" ]; then',
                  '    if [ -x "$prefix/bin/ja2-campaign-gui" ]; then',
                  '        marker_dir=$(mktemp -d "${TMPDIR:-${XDG_RUNTIME_DIR:-$game}}/ja2n-launch.XXXXXXXX") || exit 1',
                  '        LAUNCHED_MARKER=$marker_dir/launched',
                  '        cleanup_marker() { rm -f "$LAUNCHED_MARKER"; rmdir "$marker_dir"; }',
                  '        trap cleanup_marker EXIT',
                  "        trap 'exit 1' HUP INT TERM",
                  '        JA2N_LAUNCHED_MARKER="$LAUNCHED_MARKER" "$prefix/bin/ja2-campaign-gui" --game-dir "$game" --bin-dir "$prefix/bin" --campaign-tool "$prefix/installer/ja2n-campaign" --lang "$language"',
                  '        rc=$?',
                  '        [ ! -e "$LAUNCHED_MARKER" ] || exit "$rc"',
                  '        [ "$rc" -ne 0 ] || exit 0',
                  '        cleanup_marker',
                  '        trap - EXIT HUP INT TERM',
                  '    fi',
                  '    if [ -t 0 ] && [ -t 1 ]; then',
                  '        "$prefix/installer/ja2n-campaign" --game-dir "$game" --bin-dir "$prefix/bin" --lang "$language" --select',
                  '        rc=$?',
                  '        case "$rc" in 75|126|127) ;; *) exit "$rc" ;; esac',
                  '    fi',
                  'fi',
                  'if [ "${1-}" = --campaign ] && [ -x "$prefix/installer/ja2n-campaign" ]; then',
                  '    camp=${2-}; shift; if [ "$#" -gt 0 ]; then shift; fi',
                  '    exec "$prefix/installer/ja2n-campaign" --game-dir "$game" --bin-dir "$prefix/bin" --lang "$language" --play "$camp" "$@"',
                  'fi',
                  'if [ "${1-}" = --select-campaign ] && [ -x "$prefix/installer/ja2n-campaign" ]; then',
                  '    shift',
                  '    exec "$prefix/installer/ja2n-campaign" --game-dir "$game" --bin-dir "$prefix/bin" --lang "$language" --select "$@"',
                  'fi',
                  'lock="$game/.ja2n-launch.lock"',
                  'lockdir=',
                  'if command -v flock >/dev/null 2>&1 || command -v python3 >/dev/null 2>&1; then',
                  '    [ ! -L "$lock" ] || unavailable "unsafe launch lock $lock"',
                  '    exec 9<>"$lock" || unavailable "could not open launch lock $lock"',
                  '    if command -v flock >/dev/null 2>&1; then',
                  '        flock -n 9 || unavailable "another campaign is running or being prepared"',
                  '    else',
                  '        python3 -c "import fcntl; fcntl.flock(9, fcntl.LOCK_EX | fcntl.LOCK_NB)" 2>/dev/null || unavailable "could not acquire launch lock $lock"',
                  '    fi',
                  'else',
                  '    lockdir="$game/.ja2n-launch.lockdir"',
                  '    mkdir "$lockdir" || unavailable "could not acquire launch lock $lockdir"',
                  '    trap \'rmdir "$lockdir"\' EXIT',
                  "    trap 'exit 1' HUP INT TERM",
                  'fi',
                  'backup="$game/.ja2n-ja2ini.bak"',
                  '[ ! -L "$backup" ] || unavailable "unsafe Ja2.ini backup $backup"',
                  'if [ -e "$backup" ]; then',
                  '    ini="$game/Ja2.ini"',
                  '    if [ ! -e "$ini" ] && [ ! -L "$ini" ]; then',
                  '        for candidate in "$game"/[Jj][Aa]2.[Ii][Nn][Ii]; do',
                  '            if [ -e "$candidate" ] || [ -L "$candidate" ]; then ini=$candidate; break; fi',
                  '        done',
                  '    fi',
                  '    if [ -L "$ini" ] || { [ -e "$ini" ] && [ ! -f "$ini" ]; }; then',
                  '        unavailable "unsafe Ja2.ini recovery path $ini"',
                  '    fi',
                  '    if [ -d "$backup" ]; then',
                  '        rm -f "$ini" && rmdir "$backup" || unavailable "could not restore $ini"',
                  '    elif [ -f "$backup" ]; then',
                  '        mv -f "$backup" "$ini" || unavailable "could not restore $ini"',
                  '    else',
                  '        unavailable "unsafe Ja2.ini backup $backup"',
                  '    fi',
                  'fi',
                  'if [ -n "$lockdir" ]; then',
                  '    "$binary" "$@"',
                  '    exit "$?"',
                  'fi',
                  'exec "$binary" "$@"'])
    return '\n'.join(lines) + '\n'


def desktop_text(name, launcher, icon, launcher_owned, profiles):
    # Exec applies desktop-entry string escaping before parsing its quoted arguments.
    launcher = os.path.abspath(launcher)
    command = re.sub(r'(["`$\\])', r'\\\1', launcher).replace('\\', '\\\\').replace('%', '%%')
    # Keep the path as an argument so desktop launchers can expand literal percent signs.
    command = '/usr/bin/env "' + command.replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t') + '"'
    entry = '''[Desktop Entry]
%s
Type=Application
Name=%s
Comment=Unofficial native Linux build of the JA2 v1.13 mod (requires your own copy of Jagged Alliance 2)
Exec=%s
%sTerminal=false
Categories=Game;StrategyGame;
''' % (MARK, name, command, ('Icon=%s\n' % icon) if icon else '')
    if launcher_owned and profiles:
        actions = ''.join('Language%s;' % lang.upper() for lang in profiles)
        entry += '''Actions=ControllerMapping;InputSettings;%s

[Desktop Action ControllerMapping]
Name=Controller Mapping
Exec=%s --pad-mapper

[Desktop Action InputSettings]
Name=Input Devices
Exec=%s --input-settings
''' % (actions, command, command)
        for lang in profiles:
            entry += '\n[Desktop Action Language%s]\nName=%s\nExec=%s --lang %s\n' % (
                lang.upper(), LANG_NAMES[lang], command, lang)
    return entry


def update_launcher(args, prefix, lang=None, files=()):
    launcher = os.path.abspath(os.path.join(args.bindir, args.name))
    desktop = os.path.join(args.appdir, args.name + '.desktop')
    mac_app = os.path.expanduser('~/Applications/Jagged Alliance 2 Native Port.app')
    bindir = os.path.dirname(launcher)
    lock = None
    if not args.dry_run:
        if not args.uninstall:
            os.makedirs(bindir, exist_ok=True)
        if os.path.isdir(bindir):
            lock = os.open(bindir, os.O_RDONLY | os.O_DIRECTORY)
    try:
        if lock is not None:
            import fcntl

            fcntl.flock(lock, fcntl.LOCK_EX)
        profiles = {code: profile for code, profile in launcher_profiles(launcher, args).items()
                    if profile['prefix'] != prefix and os.path.isdir(os.path.join(profile['prefix'], 'game'))}
        if lang:
            profiles.pop(lang, None)
            profiles[lang] = {'prefix': prefix, 'files': files}
        if args.uninstall and not profiles:
            for path in (launcher, desktop):
                if os.path.isfile(path):
                    with open(path, encoding='utf-8', errors='replace') as f:
                        if MARK not in f.read(400):
                            continue
                    log('remove %s' % path)
                    if not args.dry_run:
                        os.unlink(path)
            if sys.platform == 'darwin' and os.path.isfile(os.path.join(mac_app, 'Contents/MacOS/launch')):
                with open(os.path.join(mac_app, 'Contents/MacOS/launch'), encoding='utf-8', errors='replace') as f:
                    if MARK in f.read(400):
                        log('remove %s' % mac_app)
                        if not args.dry_run:
                            shutil.rmtree(mac_app, ignore_errors=True)
            return
        owned = write_owned(launcher, launcher_text(profiles), 0o755, args.dry_run)
        if sys.platform == 'darwin':
            launch_bin = os.path.join(mac_app, 'Contents', 'MacOS', 'launch')
            plist = os.path.join(mac_app, 'Contents', 'Info.plist')
            mac_script = '#!/bin/sh\n%s\nexport PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"\nexec %s "$@"\n' % (MARK, quote(launcher))
            mac_plist = ('<?xml version="1.0" encoding="UTF-8"?>\n'
                         '<!-- %s -->\n'
                         '<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">\n' % MARK +
                         '<plist version="1.0"><dict>\n'
                         '<key>CFBundleName</key><string>Jagged Alliance 2 Native Port</string>\n'
                         '<key>CFBundleExecutable</key><string>launch</string>\n'
                         '<key>CFBundleIdentifier</key><string>dev.goodoldgames.ja2native</string>\n'
                         '<key>CFBundlePackageType</key><string>APPL</string>\n'
                         '<key>NSHighResolutionCapable</key><true/>\n'
                         '</dict></plist>\n')
            write_owned(launch_bin, mac_script, 0o755, args.dry_run)
            write_owned(plist, mac_plist, 0o644, args.dry_run)
        else:
            icon = os.path.join(INST, 'icon', 'ja2n.svg')
            write_owned(desktop, desktop_text(args.name, launcher, icon if os.path.isfile(icon) else '', owned, profiles),
                        0o644, args.dry_run)
    finally:
        if lock is not None:
            os.close(lock)


def write_launch_language(prefix, lang):
    path = os.path.join(prefix, LAUNCH_LANG)
    with open(path + '.new', 'w', encoding='utf-8') as f:
        f.write(lang + '\n')
    os.replace(path + '.new', path)


# ---------- steps ----------
def choose_inputs(arg, found, interactive):
    pre = det.default_inputs(found)
    if arg and arg != 'auto':
        sel = []
        for x in (s.strip() for s in arg.split(',')):  # a subset: trimmed, no duplicates
            if x and x not in sel:
                sel.append(x)
        bad = [x for x in sel if x not in INPUTS]
        if bad or not sel:
            raise Fail('--input: unknown %s (choose from %s)' % (','.join(bad) or '(empty)', ','.join(INPUTS)), EXIT_USAGE)
        return sel
    if interactive:
        log('input devices detected: %s' % (', '.join(sorted(found)) or 'none'))
        ans = input('Enable which inputs? [%s] (comma list of %s, Enter = accept): ' % (','.join(pre), ','.join(INPUTS))).strip()
        if ans:
            return choose_inputs(ans, found, False)
    return pre


def choose_lang(arg, langs, force=False):
    verified = [l for l, s in langs.items() if s == 'verified']
    if arg and arg != 'auto':
        if arg not in LANGS:
            raise Fail('--lang must be one of %s' % ', '.join(LANGS), EXIT_USAGE)
        if arg != 'en' and langs.get(arg) != 'verified':
            # H-8-Follow-up: only a verified set's files are installed (lang_files), so an absent/unverified/
            # mismatched set would be skipped silently and the binary would die later at the H-8 language gate.
            st = langs.get(arg, 'absent')
            why = {'absent': 'your copy does not carry the %s language data (marker not found)' % arg,
                   'unverified': 'the %s set in your copy is incomplete or not yet hashed in the manifest' % arg,
                   'mismatch': 'the %s files in your copy differ from the known %s language pack' % (arg, arg)
                   }.get(st, 'the %s set is %s' % (arg, st))
            msg = ('--lang %s: %s (language %s is %s, manifests/lang/%s.sha256). Only a verified set is installed: '
                   'the %s files would be skipped and the %s build would start without them - a de/pl/ru build '
                   'refuses to start at all (H-8: language archive Data/<Lang>.slf not found). Install the %s '
                   'language pack into your original copy, use --lang en, or pass --force to install anyway'
                   % (arg, why, arg, st, arg, arg, arg, arg))
            if not force:
                raise Fail(msg, EXIT_VERIFY)
            log('warning: ' + msg + ' (--force)')
        return arg
    return verified[0] if len(verified) == 1 else 'en'


def selected_mods(args):
    if args.no_mods and args.mod:
        raise Fail('--mod cannot be combined with --no-mods', EXIT_USAGE)
    if args.no_mods:
        return [], {}
    comps = load_json(os.path.join(args.manifests, 'components.json'))['components']
    known = {c['id'] for c in comps}
    src = {}
    for s in args.mod or []:
        prefix, sep, path = s.partition('=')
        if sep and prefix in known:
            k, v = prefix, path
        else:
            # An existing path wins over the ambiguous bare ID=PATH spelling.
            if (sep and re.fullmatch(r'[A-Za-z0-9_-]+', prefix)
                    and not os.path.lexists(os.path.expanduser(s))):
                raise Fail('unknown --mod component: %s' % prefix, EXIT_USAGE)
            k, v = 'sci-7609-ar', s
        if k not in known:
            raise Fail('unknown --mod component: %s' % k, EXIT_USAGE)
        if k in args.without:
            raise Fail('--mod %s conflicts with --without %s' % (k, k), EXIT_USAGE)
        if not v or k in src:
            raise Fail('--mod %s requires one nonempty path' % k, EXIT_USAGE)
        src[k] = os.path.abspath(os.path.expanduser(v))
    selected = [c for c in comps if c['id'] not in args.without
                and (c.get('default', True) or c['id'] in src)]
    return selected, src


def mod_sources(src, comps):
    """Find archives for selected components without an explicit source path."""
    for c in comps:  # look for the exact archive name in the usual places
        if c['id'] in src or not c.get('archive'):
            continue
        for d in [os.getcwd(), os.path.expanduser('~/Downloads')]:
            p = os.path.join(d, c['archive'])
            if os.path.isfile(p):
                log('found %s in %s' % (c['archive'], d))
                src[c['id']] = p
                break
    return src


def obtain_mod(c, path, work, force):
    """Return the unpacked mod root for component c from a user path (archive or folder)."""
    if os.path.isdir(path):
        root = find_data_root(path, c.get('root_marker', 'Data'))
        if not root:
            raise Fail('%s: no %s folder below %s' % (c['id'], c.get('root_marker'), path))
        log('%s: using the folder %s (an unpacked tree cannot be hash-checked; archive hash recommended)' % (c['id'], root))
        return root
    if not os.path.isfile(path):
        raise Fail('%s: %s not found' % (c['id'], path))
    size, want = os.path.getsize(path), c.get('sha256')
    if c.get('size') and size != c['size'] or want and sha256(path) != want:
        msg = '%s: %s does not match the manifest (size %d / SHA-256), expected %s' % (c['id'], path, size, c.get('archive'))
        if not force:
            raise Fail(msg + ' (use --force to install it anyway)', EXIT_VERIFY)
        log('warning: ' + msg + ' (--force)')
    else:
        log('%s: archive verified (SHA-256)' % c['id'])
    dest = os.path.join(work, c['id'])
    shutil.rmtree(dest, ignore_errors=True)
    log('%s: unpacking %s ...' % (c['id'], os.path.basename(path)))
    unpack(path, dest)
    root = find_data_root(dest, c.get('root_marker', 'Data'))
    if not root:
        raise Fail('%s: unpacked, but no %s folder inside' % (c['id'], c.get('root_marker')))
    return root


def build_or_take_binary(args, prefix, lang, dry, build_ub=False, ub_required=False):
    out = os.path.join(prefix, 'bin', 'ja2-' + lang)
    pre = os.path.join(REPO, 'bin', 'ja2-' + lang)  # release tarball layout (scripts/package.sh)
    binary = args.binary
    if not binary and not args.build and os.path.isfile(pre):
        binary = pre
    ub_names = ('ja2-ub-' + lang,)
    if lang == 'en':
        ub_names += ('ja2-ub',)
    build_only_ub = False
    if binary:
        bin_dir = os.path.dirname(os.path.abspath(binary))
        log('binary: %s -> %s' % (binary, out))
        if not dry:
            if os.path.realpath(binary) != os.path.realpath(out):
                os.makedirs(os.path.dirname(out), exist_ok=True)
                shutil.copyfile(binary, out + '.new')
                os.chmod(out + '.new', 0o755)
                os.replace(out + '.new', out)
            pkg_lib = os.path.join(os.path.dirname(bin_dir), 'lib')
            dst_lib = os.path.join(prefix, 'lib')
            if os.path.isdir(pkg_lib) and os.path.realpath(pkg_lib) != os.path.realpath(dst_lib):
                os.makedirs(dst_lib, exist_ok=True)
                for fn in sorted(os.listdir(pkg_lib)):
                    src_l = os.path.join(pkg_lib, fn)
                    dst_l = os.path.join(dst_lib, fn)
                    if os.path.realpath(src_l) == os.path.realpath(dst_l):
                        continue
                    if os.path.islink(src_l):
                        if os.path.lexists(dst_l):
                            os.unlink(dst_l)
                        os.symlink(os.readlink(src_l), dst_l)
                    elif os.path.isfile(src_l):
                        shutil.copyfile(src_l, dst_l)
                        os.chmod(dst_l, 0o755)
        install_campaign_tools(prefix, bin_dir, dry)
        if not build_ub or any(
                (os.path.isfile(os.path.join(prefix, 'bin', name))
                 and os.access(os.path.join(prefix, 'bin', name), os.X_OK))
                or (dry and (os.path.isfile(os.path.join(bin_dir, name))
                             or os.path.isfile(os.path.join(REPO, 'bin', name))))
                for name in ub_names):
            return out
        build_only_ub = True
    if args.no_build:
        if build_only_ub:
            installed_ub = (os.path.join(prefix, 'bin', name) for name in ub_names)
            if ub_required and not any(os.path.isfile(path) and os.access(path, os.X_OK)
                                       for path in installed_ub):
                raise Fail('--no-build but the bundle has no Unfinished Business binary for %s' % lang)
            return out
        if not os.path.isfile(out) and not dry:
            raise Fail('--no-build but %s does not exist' % out)
        install_campaign_tools(prefix, os.path.join(REPO, 'bin'), dry)
        if ub_required and not dry and not any(
                os.path.isfile(os.path.join(prefix, 'bin', name)) for name in ub_names):
            raise Fail('--no-build but no Unfinished Business binary for %s is installed' % lang)
        return out
    script = os.path.join(REPO, 'scripts', 'build-linux.sh')
    if not os.path.isfile(script):
        if build_only_ub:
            if ub_required:
                raise Fail('no bundled Unfinished Business binary for %s and no scripts/build-linux.sh' % lang)
            return out
        raise Fail('no prebuilt bin/ja2-%s and no scripts/build-linux.sh next to the installer' % lang)
    cmd = ['sh', script, '--lang', lang, '--prefix', prefix, '--build-dir', os.path.join(prefix, 'build', lang)]
    if not build_only_ub:
        install_campaign_tools(prefix, os.path.join(REPO, 'bin'), dry)
    commands = [] if build_only_ub else [cmd]
    if build_ub or os.path.isfile(os.path.join(REPO, 'bin', 'ja2-ub-' + lang)):
        commands.append(cmd[:-1] + [cmd[-1] + '-ub', '--ub'])
    for command in commands:
        log('build: ' + ' '.join(command))
        if not dry:
            optional_ub = command[-1] == '--ub' and not ub_required
            try:
                r = subprocess.run(command, cwd=REPO)
            except OSError as e:
                if not optional_ub:
                    raise
                log('warning: Unfinished Business build could not start: %s' % e)
                continue
            if optional_ub and r.returncode:
                log('warning: Unfinished Business build failed (%d)' % r.returncode)
                continue
            if r.returncode == 3:
                raise Fail('build dependencies missing (see the command printed above)', EXIT_DEPS)
            if r.returncode:
                raise Fail('build failed (%d), see the output above' % r.returncode)
    if ub_required and not dry and not any(
            os.path.isfile(os.path.join(prefix, 'bin', name)) for name in ub_names):
        raise Fail('build did not install the Unfinished Business binary for %s' % lang)
    if not dry:
        build_campaign_gui(prefix)
    return out


def build_campaign_gui(prefix):
    dest = Path(prefix) / 'bin' / 'ja2-campaign-gui'
    source = Path(INST) / 'ja2_campaign_selector_gui.cpp'
    if (dest.is_file() or os.environ.get('JA2N_TEST_INPUT_SETTINGS')
            or not source.is_file() or not (Path(REPO) / 'scripts/build-setup-gui.sh').is_file()):
        return
    compiler = shutil.which('g++')
    pkg_config = shutil.which('pkg-config')
    if not compiler or not pkg_config:
        return
    flags = subprocess.run([pkg_config, '--cflags', '--libs', 'sdl2'],
                           capture_output=True, text=True)
    if flags.returncode:
        return
    sdl_flags = split(flags.stdout)
    headers = subprocess.run([compiler, '-E', '-x', 'c++', '-include', 'SDL.h', '-', *sdl_flags],
                             input=b'', stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if headers.returncode:
        return
    dest.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
        output = Path(tmp) / dest.name
        log('build: ' + str(source))
        result = subprocess.run([compiler, '-O2', '-std=c++17', '-pthread', str(source),
                                 *sdl_flags, '-o', str(output)])
        if result.returncode:
            raise Fail('campaign selector build failed (%d), see the output above' % result.returncode)
        os.replace(output, dest)


def install_campaign_tools(prefix, src_dir, dry):
    if dry:
        return
    files = {
        rel: (os.path.join(REPO, rel), 0o755 if rel == 'installer/ja2n-campaign' else 0o644)
        for rel in (
            'installer/ja2n-campaign', 'installer/lib/ja2n_campaigns.py',
            'installer/gamecontrollerdb.txt',
            'installer/lib/inipatch.py', 'installer/manifests/campaigns.json',
            'installer/manifests/components.json',
            'tools/unified-item-pool.py', 'tools/ub-sector-audit.py', 'tools/metavira-to-113.py',
            'tools/aimnas-bigmap-complete.py',
        )
    }
    for directory in (os.path.join(REPO, 'bin'), src_dir):
        for source in (
                sorted(glob.glob(os.path.join(directory, 'ja2-ub-*')))
                + sorted(glob.glob(os.path.join(directory, 'ja2-ai-*')))
                + [os.path.join(directory, 'ja2-ub'),
                   os.path.join(directory, 'ja2-campaign-gui'),
                   os.path.join(directory, 'ja2-ai')]):
            if os.path.isfile(source):
                files[os.path.join('bin', os.path.basename(source))] = (source, 0o755)
    for rel, (source, mode) in files.items():
        if not os.path.isfile(source):
            continue
        dest = os.path.join(prefix, rel)
        if os.path.realpath(source) == os.path.realpath(dest):
            continue
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        shutil.copyfile(source, dest)
        os.chmod(dest, mode)


def extract_classic_imp_faces_from_slf(faces_slf, dst_impfaces):
    """Extract classic 200..219 I.M.P. faces from the user's own Data/Faces.slf into IMPFaces/ if missing."""
    if not faces_slf or not os.path.isfile(faces_slf):
        return 0
    extracted = 0
    with open(faces_slf, 'rb') as f:
        hdr = f.read(532)
        if len(hdr) < 532:
            return 0
        num_entries, _ = struct.unpack('<ii', hdr[512:520])
        f.seek(-num_entries * 280, os.SEEK_END)
        entries = []
        for _ in range(num_entries):
            e = f.read(280)
            name = e[:256].split(b'\x00', 1)[0].decode('latin-1', errors='ignore').replace('\\', '/')
            off, length, state = struct.unpack('<IIB', e[256:265])
            if state == 0 and any(name.upper().endswith('/%d.STI' % i) or name.upper() == '%d.STI' % i for i in range(200, 220)):
                entries.append((name, off, length))
        for name, off, length in entries:
            out = ci_dst(dst_impfaces, name)
            if os.path.isfile(out):
                continue
            os.makedirs(os.path.dirname(out), exist_ok=True)
            f.seek(off)
            with open(out, 'wb') as wf:
                wf.write(f.read(length))
            extracted += 1
    return extracted


def install_custom_imp_faces(game, dry):
    """Install all 40 custom v6.1 animated camo I.M.P. portraits (195..199, 220..254) and merge TableData/IMPPortraits.xml."""
    cdir = os.path.join(INST, 'custom_imp_faces')
    src_faces = os.path.join(cdir, 'IMPFaces')
    base_xml = os.path.join(cdir, 'IMPPortraits_base.xml')
    snip_xml = os.path.join(cdir, 'IMPPortraits_snippet.xml')
    if not os.path.isdir(src_faces) or not os.path.isfile(snip_xml):
        return
    snip_txt = open(snip_xml, encoding='utf-8', errors='replace').read()
    custom_ids = [int(x) for x in re.findall(r'<PortraitId>\s*(\d+)\s*</PortraitId>', snip_txt)]
    if dry:
        log('imp-faces: %d custom animated I.M.P. portraits ready to install' % len(custom_ids))
        return
    faces_slf = ci(game, 'Data/Faces.slf')
    data_imp = ci_dst(game, 'Data/IMPFaces')
    if faces_slf and not ci(data_imp, 'BigFaces/200.sti'):
        extract_classic_imp_faces_from_slf(faces_slf, data_imp)
    targets = [data_imp]
    if ci(game, 'Data-1.13'):
        targets.append(ci_dst(game, 'Data-1.13/IMPFaces'))
    if ci(game, 'Profiles/UserProfile_JA2AR'):
        targets.append(ci_dst(game, 'Profiles/UserProfile_JA2AR/IMPFaces'))
    copied = 0
    for t in targets:
        for root, _, files in os.walk(src_faces):
            rel_root = os.path.relpath(root, src_faces)
            for fn in sorted(files):
                rel = fn if rel_root == '.' else os.path.join(rel_root, fn)
                dst = ci_dst(t, rel)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                shutil.copyfile(os.path.join(root, fn), dst + '.ja2n-tmp')
                os.replace(dst + '.ja2n-tmp', dst)
                copied += 1
    # Merge IMPPortraits.xml with all available portraits (classic 200..219 + 40 custom 195..199, 220..254).
    base_txt = open(base_xml, encoding='utf-8', errors='replace').read() if os.path.isfile(base_xml) else '<IMPPORTRAITSLIST>\n</IMPPORTRAITSLIST>\n'
    blocks = re.findall(r'<IMP>.*?</IMP>', base_txt + '\n' + snip_txt, flags=re.S)
    seen_pids = set()
    kept_blocks = []
    for blk in blocks:
        m = re.search(r'<PortraitId>\s*(\d+)\s*</PortraitId>', blk)
        if not m:
            continue
        pid = int(m.group(1))
        if pid in seen_pids:
            continue
        has_big = any(
            ci(game, '%s/IMPFaces/BigFaces/%02d.sti' % (layer, pid))
            for layer in ('Data', 'Data-1.13', 'Profiles/UserProfile_JA2AR')
        )
        if has_big:
            seen_pids.add(pid)
            kept_blocks.append('\t' + blk.strip())
    merged_xml = '<?xml version="1.0" encoding="utf-8"?>\n<IMPPORTRAITSLIST>\n' + '\n'.join(kept_blocks) + '\n</IMPPORTRAITSLIST>\n'
    xml_targets = [ci_dst(game, 'Data/TableData/IMPPortraits.xml')]
    if ci(game, 'Data-1.13'):
        xml_targets.append(ci_dst(game, 'Data-1.13/TableData/IMPPortraits.xml'))
    if ci(game, 'Profiles/UserProfile_JA2AR'):
        xml_targets.append(ci_dst(game, 'Profiles/UserProfile_JA2AR/TableData/IMPPortraits.xml'))
    for xt in xml_targets:
        os.makedirs(os.path.dirname(xt), exist_ok=True)
        with open(xt, 'w', encoding='utf-8') as wf:
            wf.write(merged_xml)
    log('imp-faces: installed %d custom animated I.M.P. portraits (%d total selectable portraits)' % (len(custom_ids), len(kept_blocks)))


LIB_HELP = {'libSDL2-2.0': 'apt install libsdl2-2.0-0 | dnf install SDL2 | pacman -S sdl2',
            'liblua5.1': 'apt install liblua5.1-0 | dnf install compat-lua-libs | pacman -S lua51',
            'libexpat': 'apt install libexpat1 | dnf install expat | pacman -S expat'}


def missing_libs(binary):
    """Shared libraries the dynamic loader cannot find for binary (ldd 'not found' lines); [] if ldd is absent."""
    if not shutil.which('ldd'):
        return []
    try:
        r = subprocess.run(['ldd', binary], capture_output=True, text=True, timeout=20)
    except (OSError, subprocess.SubprocessError):
        return []
    return [l.split()[0] for l in r.stdout.splitlines() if 'not found' in l]


VIM1S_DIR = os.path.join(INST, 'vim1s')
COVER_NAMES = ('cover.png',)  # Games tile cover, 320x160 PNG


def _download_cover_png(url):
    try:
        if urlsplit(url).scheme not in ('http', 'https'):
            return None
        req = urllib.request.Request(url, headers={'User-Agent': 'ja2n-install/1.0'})
        with urllib.request.urlopen(req, timeout=10) as resp:
            data = resp.read(524289)
        if 33 <= len(data) <= 524288 and data.startswith(b'\x89PNG\r\n\x1a\n'):
            return data
    except (OSError, urllib.error.URLError, ValueError):
        pass
    return None


def install_console_files(prefix, lang, vim1s, dry, cover_url=None):
    for name in COVER_NAMES:
        cover = next((path for path in (os.path.join(VIM1S_DIR, name), os.path.join(INST, name))
                      if os.path.isfile(path)), None)
        dst = os.path.join(prefix, name)
        url = None
        if cover is None:
            url = os.environ.get('JA2N_COVER_URL')
            if not url and cover_url and vim1s and os.uname().machine == 'aarch64':
                url = cover_url
            if not url:
                continue
        log('write %s (from %s)' % (dst, cover if cover is not None else 'cover download'))
        if not dry:
            data = _download_cover_png(url) if url else None
            if data is None and cover is None:
                log('cover download failed')
                continue
            dest = Path(dst)
            dest.parent.mkdir(parents=True, exist_ok=True)
            tmp_path = None
            try:
                with tempfile.NamedTemporaryFile(dir=dest.parent, prefix='.ja2n-cover-',
                                                 suffix='.tmp', delete=False) as stream:
                    tmp_path = Path(stream.name)
                    if data is not None:
                        stream.write(data)
                    else:
                        with open(cover, 'rb') as source:
                            shutil.copyfileobj(source, stream)
                    os.chmod(tmp_path, 0o644)
                os.replace(tmp_path, dest)
            finally:
                if tmp_path is not None:
                    tmp_path.unlink(missing_ok=True)
    tpl = os.path.join(VIM1S_DIR, 'launch.sh.in')
    if vim1s and os.path.isfile(tpl):
        with open(tpl, encoding='utf-8') as f:
            write_owned(os.path.join(prefix, 'launch.sh'), f.read().replace('@LANG@', lang), 0o755, dry)


def self_test(binary, game, dry):
    if dry:
        return True
    ok = True
    try:
        r = subprocess.run([binary, '--version'], capture_output=True, text=True, timeout=20)
        log('self-test: %s --version -> %s' % (os.path.basename(binary), (r.stdout or r.stderr).strip().splitlines()[0] if (r.stdout or r.stderr).strip() else r.returncode))
        ok = r.returncode == 0
    except (OSError, subprocess.SubprocessError) as e:
        log('self-test: cannot run %s: %s' % (binary, e))
        ok = False
    if not ok:
        for lib in missing_libs(binary):
            log('self-test: missing shared library %s (%s)' % (lib, LIB_HELP.get(lib.split('.so')[0], 'install it with your package manager')))
    for need in ('Ja2.ini', 'Data'):
        if not ci(game, need):
            log('self-test: %s missing in %s' % (need, game))
            ok = False
    return ok


# LEGAL.md section 4 (project name pending, LEGAL Q3a)
DISCLAIMER = ('JA2 Native Port installer. JA2 Native Port is an unofficial, non-commercial fan project. It is not affiliated '
              'with, endorsed by, or sponsored by THQ Nordic, Strategy First, Sir-Tech, or any other rights holder of Jagged '
              'Alliance. "Jagged Alliance" and related names are trademarks of their respective owners and are used here only '
              'to describe compatibility. No game data is included: this installs from your own copy of Jagged Alliance 2. '
              'The engine is a derivative of the Jagged Alliance 2 source code released by Strategy First Inc. in 2004 under the '
              'SFI Source Code License Agreement (see LICENSE); non-commercial use only. '
              'Mods remain the work of their authors (credits are listed below).')


def parse_args(argv):
    ap = argparse.ArgumentParser(prog='ja2n-install', description='Install the JA2 Native Port from your own game files.')
    ap.add_argument('--original', help='your JA2 install: the GOG "Jagged Alliance 2: Wildfire" folder (its Classic DLC is used) or any folder with Data/*.slf (GOG, Steam or CD copy)')
    ap.add_argument('--gog-installer', help='GOG offline installer of the base game, e.g. setup_jagged_alliance_2_classic_*.exe from the Wildfire purchase (needs innoextract)')
    ap.add_argument('--ub-original', '--ub-base', help='installed JA2: Unfinished Business folder (GOG, Steam or CD)')
    ap.add_argument('--ub-gog-installer', help='GOG offline installer for JA2: Unfinished Business (needs innoextract)')
    ap.add_argument('--campaign-mod', action='append', default=[], metavar='ID=PATH',
                    help='install a user-supplied campaign mod archive or folder')
    ap.add_argument('--tracona-expansion', action='append', default=[], metavar='PATH',
                    help='audit a mod archive or folder and merge conflict-free Tracona sectors')
    ap.add_argument('--mod', action='append', metavar='[ID=]PATH', help='mod archive or unpacked folder (default component: sci-7609-ar)')
    ap.add_argument('--no-mods', action='store_true', help='install the plain 1.13 engine on the base game only (mods are ON by default, D-010)')
    ap.add_argument('--without', action='append', default=[], metavar='ID', help='skip one component')
    ap.add_argument('--lang', default='auto', help='en|de|fr|pl|ru|auto (auto: the one verified language set, else en; an unverified explicit language is refused unless --force)')
    ap.add_argument('--input', default='auto', help='comma list of pad,touch,mouse,keyboard, or auto (detected; asks on a terminal)')
    ap.add_argument('--adult-content', choices=('on', 'off'), default='off',
                    help='uncensored German brothel scenes (San Mona): conscious adult opt-in, adults only '
                         '(fictional pixel content); default off; data-only, only your own hash-verified '
                         'German data is used (D-040h, LEGAL.md 5.3)')
    ap.add_argument('--coop', choices=('on', 'off'), default='off',
                    help='local co-op: up to 6 pads join on their first button press, one I.M.P. merc per player (CO-14; '
                         'pairs with pad in --input; default off = single player exactly as before)')
    ap.add_argument('--original-title', action='store_true', help='use the original title images instead of the mod ones (PLAN R8)')
    ap.add_argument('--prefix', help='install dir (default ${XDG_DATA_HOME:-~/.local/share}/<name>)')
    ap.add_argument('--name', default='ja2-native-port', help='project/launcher name (LEGAL Q3a pending)')
    ap.add_argument('--bindir', default=os.path.expanduser('~/.local/bin'), help='where the launcher goes')
    ap.add_argument('--appdir', default=os.path.join(os.environ.get('XDG_DATA_HOME') or os.path.expanduser('~/.local/share'), 'applications'))
    ap.add_argument('--no-launcher', action='store_true')
    ap.add_argument('--vim1s', action='store_true', help='also write <prefix>/launch.sh for the Khadas VIM1S console Games section (aarch64)')
    ap.add_argument('--binary', help='use this prebuilt ja2 binary instead of building')
    ap.add_argument('--build', action='store_true', help='build from source even if a prebuilt binary is present')
    ap.add_argument('--no-build', action='store_true', help='keep the installed binary')
    ap.add_argument('--link', action='store_true', help='symlink the base .slf files instead of copying (saves ~1 GB; keep the original in place)')
    ap.add_argument('--update', action='store_true', help='repair/update: keep user-changed settings and all saves')
    ap.add_argument('--uninstall', action='store_true', help='remove the install dir and our launcher files (saves are inside game/Profiles: back them up)')
    ap.add_argument('--force', action='store_true', help='continue with unverified base files or mod archives')
    ap.add_argument('--quick-verify', action='store_true', help='check file sizes only (fast; not a hash check)')
    ap.add_argument('--yes', '-y', action='store_true', help='no questions (non-interactive)')
    ap.add_argument('--dry-run', action='store_true', help='show what would happen, write nothing')
    ap.add_argument('--detect', action='store_true', help='print the detection result and exit')
    ap.add_argument('--manifests', default=os.path.join(INST, 'manifests'), help=argparse.SUPPRESS)
    ap.add_argument('--lang-manifests', default=os.path.join(REPO, 'manifests', 'lang'), help=argparse.SUPPRESS)
    ap.add_argument('--preset', default=os.path.join(INST, 'preset', 'default.ini-patch'), help='settings preset (key=value list)')
    return ap.parse_args(argv)


def uninstall(prefix, args):
    if not os.path.isfile(os.path.join(prefix, '.ja2n-install.json')):
        raise Fail('%s was not made by this installer (no .ja2n-install.json); not removing it' % prefix)
    saves = glob.glob(os.path.join(prefix, 'game', 'Profiles', '*', 'SavedGames*', '*'))
    if saves and not args.yes:
        raise Fail('%d save file(s) in %s/game/Profiles; back them up, then re-run with --yes' % (len(saves), prefix))
    log('remove %s' % prefix)
    if not args.dry_run:
        shutil.rmtree(prefix)
    update_launcher(args, prefix)
    return EXIT_OK


def run(argv):
    args = parse_args(argv)
    dry = args.dry_run
    d = det.detect()
    if args.detect:
        print(json.dumps(d, indent=1))
        return EXIT_OK
    if d['system'] not in ('Linux', 'Darwin') or d['arch'] not in ('x86_64', 'aarch64'):
        raise Fail('this installer supports Linux and macOS on x86_64 and aarch64 (found %s %s)' % (d['system'], d['arch']), EXIT_DEPS)
    prefix = os.path.abspath(os.path.expanduser(args.prefix or os.path.join(
        os.environ.get('XDG_DATA_HOME') or os.path.expanduser('~/.local/share'), args.name)))
    if args.uninstall:
        return uninstall(prefix, args)
    game = os.path.join(prefix, 'game')
    with ExitStack() as stack:
        return _run_install(args, d, prefix, game, stack)


def _run_install(args, d, prefix, game, stack):
    dry = args.dry_run
    comps, supplied = selected_mods(args)
    srcs = mod_sources(supplied, comps)
    stamp = time.strftime('%Y%m%d-%H%M%S')
    log(DISCLAIMER)
    log('target %s (%s, %s%s)' % (prefix, d['arch'], ' '.join(d['distro']).strip() or 'unknown distro', ', dry run' if dry else ''))
    interactive = sys.stdin.isatty() and not args.yes

    # 1. original files
    # dependency preflight (1.0.1): fail before the long hash check, not halfway through the install
    if args.gog_installer and not shutil.which('innoextract'):
        raise Fail('--gog-installer needs innoextract: apt install innoextract | dnf install innoextract | '
                   'pacman -S innoextract (or point --original at an installed copy)', EXIT_DEPS)
    if not dry:
        if any(needs_seven_zip(a) for a in srcs.values()) and not seven_zip_tool():
            raise Fail('the mod archive is a .7z file and no 7-Zip tool was found: %s' % SEVEN_ZIP_HELP, EXIT_DEPS)
    work = tempfile.mkdtemp(prefix='ja2n-install-')
    try:
        wf_root = None
        if args.gog_installer:
            if args.link:
                raise Fail('--link needs a kept original (--original): the unpacked --gog-installer copy is temporary', EXIT_USAGE)
            orig = extract_gog_installer(os.path.abspath(args.gog_installer), os.path.join(work, 'gog'))
        elif args.original:
            top = os.path.abspath(os.path.expanduser(args.original))
            cand = top if os.path.isfile(ci(top, WILDFIRE_EXE) or '') else find_data_root(top)
            if cand and os.path.isfile(ci(cand, WILDFIRE_EXE) or ''):
                wf_root = cand
            orig = resolve_base(cand)
            if not orig:
                raise Fail('no Data folder in %s' % args.original, EXIT_USAGE)
        else:
            cands, seen, skipped = [], set(), None
            for cand in (find_data_root(p, depth=1) for p in default_original_candidates()):
                wf = cand if cand and os.path.isfile(ci(cand, WILDFIRE_EXE) or '') else None
                try:
                    c = resolve_base(cand, quiet=True)
                except Fail as e:
                    log('skip: %s' % e)
                    skipped, c = skipped or e, None
                if c and os.path.realpath(c) not in seen:
                    seen.add(os.path.realpath(c))
                    cands.append((c, wf))
            if not cands and skipped:
                raise skipped
            if not cands:
                raise Fail('point --original at your JA2 folder (the one with Data/*.slf) or --gog-installer at the GOG setup .exe', EXIT_USAGE)
            orig, wf_root = cands[0]
            log('found an install at %s%s' % (orig, ' (the Classic DLC of a Wildfire install, D-042)'
                                             if os.path.basename(orig).lower() == CLASSIC_DLC_DIR.lower() else ''))
        log('original: %s' % orig)
        langs = classify_langs(orig, args.lang_manifests)
        lang_roots = {l: orig for l, s in langs.items() if s == 'verified'}
        if wf_root and os.path.realpath(wf_root) != os.path.realpath(orig):
            for l, st in classify_langs(wf_root, args.lang_manifests).items():
                if langs.get(l) != 'verified':
                    if st == 'verified':
                        langs[l] = 'verified'
                        lang_roots[l] = wf_root
                    elif langs.get(l, 'absent') == 'absent' and st != 'absent':
                        langs[l] = st
        log('languages: en=base ' + ' '.join('%s=%s' % kv for kv in sorted(langs.items())))
        lang = choose_lang(args.lang, langs, args.force)  # before verify: only the chosen set may stand in for base files
        lang_orig = lang_roots.get(lang, orig)
        if lang_orig != orig:
            log('language %s: using verified pack at %s (keeping %s as base)' % (lang, lang_orig, orig))
        lf = lang_files(args.lang_manifests, langs, lang)
        ed, rep = verify_base(orig, args.manifests, args.quick_verify, lf)
        for l in rep:
            log('verify: ' + l)
        if not ed:
            if not args.force:
                raise Fail('your base game files do not match a known edition (see above). Re-check the copy, '
                           'or use --force to continue unverified. No game files are ever downloaded.', EXIT_VERIFY)
            log('warning: continuing with unverified base files (--force)')
        inputs = choose_inputs(args.input, set(d['inputs']), interactive)
        log('language %s, inputs %s, adult content %s, co-op %s' % (lang, ','.join(inputs), args.adult_content, args.coop))
        if args.coop == 'on' and 'pad' not in inputs:
            log('note: co-op is on but pad input is disabled; add pad to --input or the pads cannot join (CO-14)')

        # 2. mods (default ON)
        import ja2n_campaigns

        roots = []
        campaign_mods = []
        for c in comps:
            if c['id'] not in srcs:
                raise Fail('mod %s is installed by default but was not supplied.\n  %s\n  by %s\n  get %s from %s\n'
                           '  then pass --mod %s=<path to the archive or the unpacked folder>, or skip it with --without %s / --no-mods'
                           % (c['id'], c['name'], ', '.join(c['authors']), c.get('archive', 'it'), ' | '.join(c['urls']), c['id'], c['id']), EXIT_USAGE)
            source = srcs[c['id']]
            if c.get('campaign_id') and not c.get('layers'):
                strict = not args.force and not os.path.isdir(source)
                campaign_mods.append((c, source, strict))
            else:
                roots.append((c, obtain_mod(c, source, work, args.force)))
            log('credits: %s by %s (%s)' % (c['name'], ', '.join(c['authors']), ' | '.join(c['urls'])))
        if campaign_mods:
            mod_catalog = ja2n_campaigns.load_catalog()
            for c, source, strict in campaign_mods:
                try:
                    ja2n_campaigns.install_campaign_mod(
                        game, c['campaign_id'], source, mod_catalog, components={'components': comps},
                        strict_hash=strict, dry_run=True)
                except (OSError, ValueError) as e:
                    raise Fail(str(e)) from e

        # 3. binary
        if not dry:
            root = Path(game).resolve()
            try:
                root.mkdir(parents=True, exist_ok=True)
                stack.enter_context(ja2n_campaigns._launch_lock(root))
            except (OSError, ValueError) as e:
                raise Fail(str(e)) from e
            log.to(os.path.join(prefix, 'logs', 'install-%s.log' % stamp))
            with open(os.path.join(prefix, 'logs', 'detect.json'), 'w', encoding='utf-8') as f:
                json.dump(d, f, indent=1)
            write_launch_language(prefix, '')  # The game tree may be changing in place.
        ub_required = bool(args.ub_original or args.ub_gog_installer or args.tracona_expansion)
        ub_layers = {'Data-UB', 'Data-UB-GOG'}
        campaign_manifest = os.path.join(REPO, 'installer', 'manifests', 'campaigns.json')
        if os.path.isfile(campaign_manifest):
            campaigns = load_json(campaign_manifest)['campaigns']
            shared_layers = {layer for c in campaigns if c['engine'] != 'ja2-ub'
                             for layer in c['mod_layers']}
            requested = {spec.partition('=')[0] for spec in args.campaign_mod}
            requested.update(c['campaign_id'] for c, _, _ in campaign_mods)
            for campaign in campaigns:
                if campaign['engine'] == 'ja2-ub':
                    ub_required |= campaign['id'] in requested
                    ub_layers.update(set(campaign['mod_layers']) - shared_layers)
        build_ub = ub_required or any(os.path.isdir(ci(root, layer) or '')
                                      for root in [game, *(root for _, root in roots)]
                                      for layer in ub_layers)
        binary = build_or_take_binary(args, prefix, lang, dry, build_ub=build_ub,
                                      ub_required=ub_required)

        # 4. assemble game/ (mods first, then the base SLFs from the user's own copy)
        entries = inipatch.parse_preset(args.preset) if os.path.isfile(args.preset) else []
        keep = ['Profiles/*/SavedGames*/*']
        state_path = os.path.join(prefix, '.ja2n-install.json')
        previous = {}
        if args.update and os.path.isfile(state_path):
            try:
                record = load_json(state_path)
                if isinstance(record, dict):
                    previous = record
            except (OSError, ValueError) as e:
                log('cannot read the previous install receipt: %s' % e)
        base_files = (ed or {'files': []})['files']
        base_hashes = {f['path'].lower(): f.get('sha256') for f in base_files}
        have = set(base_hashes)
        installed, retiring, protected = {}, {}, set()
        # Keep known base paths even with --force, where no edition may have verified.
        editions = [ed] if ed else base_manifests(args.manifests)
        base_paths = {f['path'].lower() for m in editions for f in m['files']}
        base_paths.update(rel.lower() for m in editions for rel in m.get('optional', []))
        unselected = lang_files(args.lang_manifests, langs).keys() - lf.keys() - base_paths
        skip_original = {rel for rel in unselected if rel.startswith('data/')}
        if args.update:  # user settings survive: every file the preset edits, profile INIs, Ja2.ini, controls.ini
            keep += ['Profiles/*/*.ini', 'Ja2.ini', 'controls.ini'] + sorted({e[0] for e in entries})
            old_lang = previous.get('lang')
            old_pack_present = old_lang in LANGS and langs.get(old_lang) == 'verified'
            for rel, digest in previous_language_files(previous, game, args.lang_manifests, args.manifests, lang).items():
                low = rel.lower()
                layer, _, asset = low.partition('/')
                if (not layer.startswith('data') or not asset or '\\' in rel
                        or any(p in ('', '.', '..') for p in low.split('/'))
                        or not isinstance(digest, str) or not re.fullmatch('[0-9a-f]{64}', digest)):
                    continue
                current = installed_hash(game, rel)
                replacement = lf.get('data/' + asset, (base_hashes.get(low),))[0]
                if current != digest and (current is None or current != replacement) and os.path.lexists(os.path.join(game, rel)):
                    log('keep %s (differs from the installed language file)' % rel)
                    protected.add(low)
                if 'data/' + asset in lf or low in base_paths:
                    continue  # the selected language or the new base supplies this path
                if layer == 'data':
                    source = ci(orig, rel)
                    if source and os.path.isfile(source) and sha256(source) == digest:
                        if not old_pack_present:
                            continue  # shared loose file in the new source
                        skip_original.add(low)
                if current == digest:
                    retiring[rel] = digest
        total = 0
        for c, root in roots:
            ex = list(c.get('exclude', []))
            if args.original_title:
                ot = c.get('exclude_if', {}).get('original_title', [])
                ex += ot
                for p in glob.glob(os.path.join(game, '**', '*'), recursive=True):  # drop overrides from an earlier install
                    rel = os.path.relpath(p, game)
                    if os.path.isfile(p) and rel.lower() not in protected and excluded(rel, ot):
                        log('remove %s (--original-title)' % rel)
                        if not dry:
                            os.unlink(p)
            n = copy_tree(root, game, c.get('layers'), ex, keep, dry,
                          skip_rel=protected, resolve_case=True)
            log('%s: %d file(s) -> game/' % (c['id'], n))
            total += n
        if not roots:  # plain base game: Ja2.ini and the vanilla layout come from the original
            total += copy_tree(orig, game, ['Data', 'Ja2.ini'], ['*.exe', '*.dll'], keep, dry,
                               skip_rel=protected | skip_original, resolve_case=True)
        nb = 0
        for f in base_files:
            low = f['path'].lower()
            if low in protected:
                continue
            p = (ci(lang_orig, lf[low][1]) or ci(orig, f['path'])) if low in lf else ci(orig, f['path'])
            directory, name = os.path.split(f['path'])
            dst = os.path.join(unambiguous_destination(game, directory), name)
            nb += 1
            if dry:
                continue
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            old = ci(game, f['path'])
            if old and old != dst:
                os.unlink(old)  # differently cased leftover from the mod tree
            if args.link:
                if os.path.lexists(dst):
                    os.unlink(dst)
                os.symlink(p, dst)
            else:
                shutil.copyfile(p, dst + '.ja2n-tmp')
                os.replace(dst + '.ja2n-tmp', dst)
            if low in lf:
                installed[f['path']] = lf[low][0]
        if not ed:  # --force: copy whatever SLFs exist
            for p in sorted(glob.glob(os.path.join(orig, '*', '*.[sS][lL][fF]'))):
                if os.path.basename(os.path.dirname(p)).lower() == 'data':
                    rel = 'Data/' + os.path.basename(p)
                    low = rel.lower()
                    if low in protected or low in skip_original:
                        continue
                    have.add(low)
                    nb += 1
                    if not dry:
                        src = (ci(lang_orig, lf[low][1]) or p) if low in lf else p
                        data_dir = unambiguous_destination(game, 'Data')
                        os.makedirs(data_dir, exist_ok=True)
                        dst = os.path.join(data_dir, os.path.basename(p))
                        old = ci(game, 'Data/' + os.path.basename(p))
                        if old and old != dst:
                            os.unlink(old)  # differently-cased leftover from the mod tree (H-14-Vis-F2a)
                        shutil.copyfile(src, dst + '.ja2n-tmp')
                        os.replace(dst + '.ja2n-tmp', dst)
                        if low in lf:
                            installed[rel] = lf[low][0]
        # the chosen language set's own Data files (GERMAN.SLF, RUSSIAN.SLF, Russian loose speech overrides, H-10)
        nl = 0
        for low, (h, rel) in sorted(lf.items()):
            if low in have or low in protected or not low.startswith('data/'):
                continue
            p, dst = ci(lang_orig, rel), ci_dst(game, rel)
            nl += 1
            if dry:
                continue
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if args.link:
                if os.path.lexists(dst):
                    os.unlink(dst)
                os.symlink(p, dst)
            else:
                shutil.copyfile(p, dst + '.ja2n-tmp')
                os.replace(dst + '.ja2n-tmp', dst)
            installed[os.path.relpath(dst, game)] = h
        # Fill gaps in the modded Data tree with loose originals, excluding files exclusive to unselected packs.
        nlo = copy_loose_base(orig, game, protected | skip_original, args.link, dry, retiring) if roots else 0
        log('base: %d .slf file(s) from your copy%s%s, %d loose file(s)' % (
            nb, ' (symlinked)' if args.link else '', ', %d %s language file(s)' % (nl, lang) if nl else '', nlo))
        install_custom_imp_faces(game, dry)
        plus_ai = os.path.join(INST, 'plus_ai')
        if os.path.isdir(plus_ai):
            n = copy_tree(plus_ai, unambiguous_destination(game, 'Data-PlusAI'),
                          dry=dry, resolve_case=True)
            log('Data-PlusAI: %d override file(s)' % n)
        if not dry:
            for c, source, strict in campaign_mods:
                try:
                    ja2n_campaigns.install_campaign_mod(
                        game, c['campaign_id'], source, mod_catalog, components={'components': comps},
                        strict_hash=strict, _lock_held=True)
                except (OSError, ValueError, subprocess.CalledProcessError) as e:
                    raise Fail(str(e)) from e
        if args.ub_original or args.ub_gog_installer or args.campaign_mod or args.tracona_expansion:
            try:
                install_ub_and_campaigns(args, game, work, dry, _lock_held=not dry)
            except (OSError, ValueError, subprocess.CalledProcessError) as e:
                log('error: %s' % e)
                return EXIT_FAIL

        # 5. preset + native options
        if not roots:
            entries = [e for e in entries if e[0].lower() == 'ja2.ini' and e[2] != 'VFS_CONFIG_INI']
        entries += [('Ja2.ini', 'Native', 'input', ','.join(inputs)),
                    ('Ja2.ini', 'Native', 'adult_content', '1' if args.adult_content == 'on' else '0'),
                    ('Ja2.ini', 'Native', 'coop', '1' if args.coop == 'on' else '0')]
        stp = os.path.join(game, '.preset-applied.json')
        state = load_json(stp) if os.path.isfile(stp) else {}
        if not dry:
            for rel in sorted({e[0] for e in entries}):
                if not ci(game, rel) and not rel.lower().startswith('ja2.ini'):
                    log('note: %s not in the mod tree; the preset creates it with only the preset keys' % rel)
        state, ch = inipatch.apply(game, entries, state, args.update, dry, log)
        if not dry:
            with open(stp, 'w', encoding='utf-8') as f:
                json.dump(state, f, indent=1, sort_keys=True)
        log('preset: %d change(s)' % len(ch))
        if roots:  # H-14-Vis-F2: a verified --lang over a mod re-applies the set over the mod's Data layers.
            mlay = sorted({l for c, _ in roots for l in (c.get('layers') or []) if l.lower().startswith('data')})
            nfix = apply_lang_mod_fixups(game, lang_orig, lf, lang, mlay, dry, args.link, installed, protected)
            if nfix:  # after the preset: it may switch VFS_CONFIG_INI to the config that needs the patch
                log('lang %s over mod: %d fixup(s): set re-applied over mod layer twins, script/MP title aliases, vfs_config library mount (H-14-Vis-F2)' % (lang, nfix))

        # 6. console integration (1.0.1): cover image for the VIM1S Games tile next to launch.sh (installer/vim1s/,
        # original art, no game data) and, with --vim1s, the console launcher itself
        install_console_files(prefix, lang, args.vim1s, dry)

        # 7. self-test, receipt and launcher
        ok = self_test(binary, game, dry)
        if ok:
            for rel, digest in retiring.items():
                if installed_hash(game, rel) == digest:
                    log('remove %s (previous language %s)' % (rel, previous['lang']))
                    if not dry:
                        os.unlink(os.path.join(game, rel))
        if not dry and (ok or previous.get('lang', lang) == lang):
            with open(state_path + '.new', 'w', encoding='utf-8') as f:
                json.dump({'edition': ed['edition'] if ed else None, 'lang': lang, 'inputs': inputs, 'adult_content': args.adult_content,
                           'coop': args.coop, 'language_files': installed,
                           'mods': [c['id'] for c in comps], 'original_title': args.original_title, 'time': stamp,
                           'arch': d['arch']}, f, indent=1)
            os.replace(state_path + '.new', state_path)
        if ok:
            verified = ed is not None and (lang == 'en' or langs.get(lang) == 'verified')
            if verified and not dry:
                write_launch_language(prefix, lang)
            if not args.no_launcher:
                required = {f['path'] for f in base_files}
                required.update(rel for low, (_, rel) in lf.items() if low.startswith('data/'))
                files = sorted({os.path.relpath(ci(game, rel) or os.path.join(game, rel), game)
                                for rel in required})
                update_launcher(args, prefix, lang if verified else None, files)
        log('done%s: run %s' % ('' if ok else ' (self-test FAILED, see above)', os.path.join(args.bindir, args.name) if not args.no_launcher else binary))
        return EXIT_OK if ok else EXIT_FAIL
    finally:
        shutil.rmtree(work, ignore_errors=True)


def valid_ub_slf(path):
    try:
        with open(path, 'rb') as stream:
            header = stream.read(532)
            if len(header) != 532:
                return False
            entries, used, _, version = struct.unpack_from('<iiHH', header, 512)
            version = (version >> 8) or version  # Also accept major versions encoded as 0xMM00.
            stride = 276 if version <= 1 else 280
            directory = stream.seek(0, os.SEEK_END) - entries * stride
            if entries <= 0 or not 0 <= used <= entries or directory < len(header):
                return False
            stream.seek(directory)
            for _ in range(entries):
                record = stream.read(stride)
                if len(record) != stride:
                    return False
                offset, length, state = struct.unpack_from('<IIB', record, 256)
                if state not in (0, 1, 0xfe, 0xff):
                    return False
                if state == 0 and (not record[0] or not len(header) <= offset <= directory - length):  # FILE_OK
                    return False
            return True
    except OSError:
        return False


def publish_ub_archives(staging, target):
    if not target.exists():
        os.replace(staging, target)
        return

    # Exchange populated directories in one operation. The old tree ends up at staging.
    import ctypes

    libc = ctypes.CDLL(None, use_errno=True)
    if sys.platform == 'darwin':
        result = libc.renamex_np(os.fsencode(staging), os.fsencode(target), 0x2)  # RENAME_SWAP
    else:
        exchange = getattr(libc, 'renameat2', None)
        if exchange is None:
            raise OSError('Atomic UB archive replacement requires renameat2')
        result = exchange(-100, os.fsencode(staging), -100, os.fsencode(target), 2)  # AT_FDCWD, RENAME_EXCHANGE
    if result != 0:
        error = ctypes.get_errno()
        raise OSError(error, os.strerror(error), str(target))


def install_ub_base(args, root, work):
    target = root / 'Data-UB-GOG'
    if target.is_symlink() or (target.exists() and not target.is_dir()):
        raise ValueError(f'Unsafe UB archive destination: {target}')

    manifest = load_json(os.path.join(REPO, 'installer', 'manifests', 'base-ub-gog-17724.json'))
    archives = {}
    for source, extract in ((args.ub_gog_installer, True), (args.ub_original, False)):
        if not source:
            continue
        source_root = os.path.abspath(source)
        if extract:
            source_root = os.path.join(work, 'ub-gog')
            subprocess.run(['innoextract', '--silent', '--output-dir', source_root,
                            os.path.abspath(source)], check=True)
            data = ci(source_root, 'app/Data') or ci(source_root, 'Data')
        else:
            data = ci(source_root, 'Data') or source_root

        files = []
        mismatches = []
        for entry in manifest['files']:
            rel = entry['path'][len('Data/'):]
            found = ci(data, rel) if data else None
            if (not found or not os.path.isfile(found) or os.path.getsize(found) != entry['size']
                    or sha256(found) != entry['sha256']):
                mismatches.append(rel)
            files.append((rel, found))

        if not mismatches:
            log('Verified GOG UB (build 17724)')
        elif extract:
            raise Fail('Unfinished Business GOG file missing or mismatched in %s: %s'
                       % (source, mismatches[0]), EXIT_VERIFY)
        else:
            for rel, found in files:
                if rel.lower().endswith('.slf') and (
                        not found or not os.path.isfile(found) or not valid_ub_slf(found)):
                    raise Fail('Unfinished Business SLF missing or invalid in %s: %s'
                               % (source, rel), EXIT_VERIFY)
            log('UB retail/Steam base detected (non-GOG checksums, SLF headers valid)')

        for rel, found in files:
            if found and os.path.isfile(found):
                archives[rel] = (found, args.link and not extract)

    staging = Path(tempfile.mkdtemp(dir=root, prefix=f'.{target.name}.stage-'))
    try:
        for rel, (source, link) in archives.items():
            dest = staging / rel
            dest.parent.mkdir(parents=True, exist_ok=True)
            resolved = Path(source).resolve()
            if link and not resolved.is_relative_to(target):
                dest.symlink_to(resolved)
            else:
                shutil.copy2(source, dest)
        publish_ub_archives(staging, target)
    finally:
        if staging.exists():
            shutil.rmtree(staging)


def install_ub_and_campaigns(args, game, work, dry, *, _lock_held=False):
    import ja2n_campaigns

    campaigns = []
    for spec in args.campaign_mod:
        cid, _, path = spec.partition('=')
        if not cid or not path:
            raise ValueError('--campaign-mod requires ID=PATH: %s' % spec)
        campaigns.append((cid, path))

    if dry:
        for source in filter(None, (args.ub_original, args.ub_gog_installer)):
            log('would stage Unfinished Business data from %s' % source)
        for cid, path in campaigns:
            log('would install campaign %s from %s' % (cid, path))
        for path in args.tracona_expansion:
            log('would audit Tracona expansion from %s' % path)
        log('would build Data-Unified-Pool')
        return

    catalog = ja2n_campaigns.load_catalog()
    expansion_mods = []
    for index, path in enumerate(args.tracona_expansion):
        mod = os.path.abspath(path)
        if not os.path.isdir(mod):
            mod = os.path.join(work, 'tracona-%d' % index)
            os.makedirs(mod)
            ja2n_campaigns._extract(Path(os.path.abspath(path)), Path(mod))
        expansion_mods.append(mod)
    if args.ub_original or args.ub_gog_installer or campaigns or expansion_mods:
        root = Path(game).resolve()
        with (nullcontext() if _lock_held else ja2n_campaigns._launch_lock(root)):
            if args.ub_original or args.ub_gog_installer:
                install_ub_base(args, root, work)
            for cid, path in campaigns:
                ja2n_campaigns.install_campaign_mod(root, cid, path, catalog, _lock_held=True)
            if expansion_mods:
                overlay = root / 'Data-Tracona-Expanded'
                ja2n_campaigns.check_destination_parent(root, overlay / 'UB_Options.ini')
                if overlay.is_dir():
                    expansion_mods.insert(0, str(overlay))
                command = [sys.executable, os.path.join(REPO, 'tools', 'ub-sector-audit.py')]
                for mod in expansion_mods:
                    command.extend(['--mod', mod])
                ub_dir = ja2n_campaigns._path(root, 'Data-UB')
                ub_gog = ja2n_campaigns._path(root, 'Data-UB-GOG')
                nested_ub = ja2n_campaigns._path(root, 'Data/Campaigns/Unfinished Business')
                data_113 = ja2n_campaigns._path(root, 'Data-1.13')
                if data_113.is_dir():
                    command.extend(['--protect-dir', str(data_113)])
                if nested_ub.is_dir():
                    command.extend(['--protect-dir', str(nested_ub)])
                if ub_gog.is_dir():
                    command.extend(['--protect-dir', str(ub_gog)])
                addons = ja2n_campaigns._path(ub_dir, 'AddOns')
                ub_addon = ja2n_campaigns._path(addons, 'Data-UB-1.13')
                if not ub_dir.is_symlink() and ub_dir.is_dir():
                    command.extend(['--protect-dir', str(ub_dir)])
                    if not addons.is_symlink() and not ub_addon.is_symlink() and ub_addon.is_dir():
                        command.extend(['--protect-dir', str(ub_addon)])
                command.extend(['--build-overlay', str(overlay)])
                subprocess.run(command, check=True)

            ja2n_campaigns.build_unified_pool(game, catalog)


def main():
    try:
        return run(sys.argv[1:])
    except Fail as e:
        log('error: %s' % e)
        return e.code
    except KeyboardInterrupt:
        log('aborted')
        return EXIT_FAIL


if __name__ == '__main__':
    sys.exit(main())
