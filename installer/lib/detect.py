#!/usr/bin/env python3
"""JA2 Native Port: hardware/OS detection for the installer (PLAN 7.3, D-033). Own code, stdlib only.
CLI: detect.py [--json]   prints what was found; the installer stores it as logs/detect.json."""
import glob, json, os, platform, re, shutil, subprocess, sys

PKG = [('apt-get', 'apt'), ('dnf', 'dnf'), ('pacman', 'pacman'), ('xbps-install', 'xbps'), ('zypper', 'zypper')]


def _run(cmd):
    try:
        return subprocess.run(cmd, capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        return ''


def os_release():
    d = {}
    try:
        with open('/etc/os-release', encoding='utf-8') as f:
            for l in f:
                if '=' in l:
                    k, v = l.rstrip('\n').split('=', 1)
                    d[k] = v.strip('"')
    except OSError:
        pass
    return d


def input_devices(path='/proc/bus/input/devices'):
    """Parse /proc/bus/input/devices into dicts with name, handlers and the ABS/EV/KEY bitmaps."""
    devs, cur = [], {}
    try:
        text = open(path, encoding='utf-8', errors='replace').read()
    except OSError:
        return devs
    for l in text.splitlines() + ['']:
        if not l.strip():
            if cur:
                devs.append(cur)
            cur = {}
            continue
        if l.startswith('N: Name='):
            cur['name'] = l[8:].strip().strip('"')
        elif l.startswith('H: Handlers='):
            cur['handlers'] = l[12:].split()
        elif l.startswith('B: '):
            k, _, v = l[3:].partition('=')
            cur[k.strip()] = v.strip()
    return devs


def _bit(bitmap, n):
    words = bitmap.split()
    if not words:
        return False
    w = n // 64
    if w >= len(words):
        return False
    return bool(int(words[len(words) - 1 - w], 16) >> (n % 64) & 1)


def classify_inputs(devs):
    """Return the detected input classes: pad, touch, mouse, keyboard (D-033 names)."""
    found = set()
    for d in devs:
        h = d.get('handlers', [])
        name = d.get('name', '').lower()
        abs_ = d.get('ABS', '')
        if any(x.startswith('js') for x in h):
            found.add('pad')
        elif abs_ and _bit(abs_, 0x35) and _bit(abs_, 0x36):  # ABS_MT_POSITION_X/Y: touch screen
            found.add('touch')
        elif 'mouse' in ' '.join(h) or 'touchpad' in name:
            found.add('mouse')
        if 'kbd' in h and d.get('EV', '').lower().endswith('13') and _bit(d.get('KEY', ''), 30):  # has KEY_A
            found.add('keyboard')
    return found


def detect():
    r = {'arch': platform.machine(), 'system': platform.system()}
    r['arch'] = {'arm64': 'aarch64', 'amd64': 'x86_64'}.get(r['arch'], r['arch'])
    osr = os_release()
    r['distro'] = osr.get('ID', ''), osr.get('VERSION_ID', '')
    r['pkg'] = next((n for b, n in PKG if shutil.which(b)), '')
    cc = shutil.which('g++') or shutil.which('clang++') or shutil.which('c++')
    out = _run([cc, '--version']) if cc else ''
    lines = out.splitlines()
    r['compiler'] = lines[0] if lines else ''
    r['sdl2'] = _run(['pkg-config', '--modversion', 'sdl2']) if shutil.which('pkg-config') else ''
    r['display'] = 'wayland' if os.environ.get('WAYLAND_DISPLAY') else 'x11' if os.environ.get('DISPLAY') else 'kmsdrm'
    gpus = []
    for p in sorted(glob.glob('/sys/class/drm/card[0-9]*/device/driver')):
        gpus.append(os.path.basename(os.path.realpath(p)))
    r['gpu'] = sorted(set(gpus))
    r['inputs'] = sorted(classify_inputs(input_devices()))
    r['battery'] = bool(glob.glob('/sys/class/power_supply/BAT*'))
    r['tools'] = {t: bool(shutil.which(t)) for t in ('7zz', '7z', '7za', 'bsdtar', 'innoextract', 'cmake', 'ninja', 'make')}
    return r


def default_inputs(found, battery=False):
    """Preselection for the input step: what is present; mouse + keyboard on a desktop with nothing detected."""
    sel = [c for c in ('pad', 'touch', 'mouse', 'keyboard') if c in found]
    return sel or ['mouse', 'keyboard']


if __name__ == '__main__':
    d = detect()
    print(json.dumps(d, indent=1) if '--json' in sys.argv else '\n'.join('%s: %s' % kv for kv in d.items()))
