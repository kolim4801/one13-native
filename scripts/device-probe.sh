#!/bin/sh
# VIM1S / target-device probe for the P-9 bring-up (docs/vim1s.md sections 0 and 3). Read-only: prints the facts the
# results table needs, and with --log checks a JA2N_PROFILE=1 game log against the P-1 budget.
# Usage: scripts/device-probe.sh                 # device facts (OS, CPU, RAM, GPU nodes, SDL2, session, thermal)
#        scripts/device-probe.sh --log run.log   # profile summary vs budget (1 on failure, 2 if measurement is missing)
#        scripts/device-probe.sh --bin PATH      # also run PATH --version (the ja2-<lang> binary)
# Run a profiled game first, e.g.: JA2N_PROFILE=1 ~/.local/bin/ja2-native-port 2> run.log
# JA2N_DRM_SYSFS overrides /sys/class/drm for fixture tests.
set -u
log='' bin=''
while [ $# -gt 0 ]; do
  case "$1" in
    --log) log=${2:?}; shift 2 ;;
    --bin) bin=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,8p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done

if [ -n "$log" ]; then
  [ -r "$log" ] || { echo "cannot read $log" >&2; exit 2; }
  # Budget (BACKLOG P-1/P-5 / D-038). The first profile line (startup + loads) and lines with a loop max above 1 s
  # (screen loads) are reported but not judged.
  LC_ALL=C awk '
  /\[ja2n\] (gles2|renderer|texture|video)/ && !seen[$0]++ { print "info: " $0 }
  /^\[ja2n\] profile quickload: start [0-9]+ us$/ {
    if (quickload_pending) quickload_incomplete = 1
    quickload_start = $5 + 0
    quickload_pending = 1
  }
  /^\[ja2n\] profile quickload: tactical-ready [0-9]+ us$/ {
    elapsed = $5 - quickload_start
    if (!quickload_pending || elapsed < 0) quickload_incomplete = 1
    else {
      have_quickload = 1
      if (elapsed > quickload_max) quickload_max = elapsed
    }
    quickload_pending = 0
  }
  /\[ja2n\] profile:/ {
    n++
    pr = pa = 0
    al = -1
    for (i = 1; i <= NF; i++) {
      if ($i == "loops") lr = $(i+1) + 0
      if ($i == "loop" && $(i+1) == "avg") { la = $(i+2) + 0; lm = $(i+5) + 0 }
      if ($i == "present" && $(i+2) == "avg") { pr = $(i+1) + 0; pa = $(i+3) + 0 }
      if ($i == "peak") pk = $(i+1) + 0
      if ($i == "in-loop" && $(i+1) ~ /^[0-9]+(\.[0-9]+)?\/loop$/) al = $(i+1) + 0
      if ($i == "cpu") cpu = $(i+1) + 0
    }
    if (n == 1 || lm > 1000) { skipped++; next }
    j++
    if (j == 1 || lr < minlr) minlr = lr
    if (la > maxla) maxla = la
    if (lm > maxlm) maxlm = lm
    if (pr > 0) {
      have_present = 1
      if (pa > maxpa) maxpa = pa
    }
    if (pk > maxpk) maxpk = pk
    if (al >= 0) {
      have_allocs = 1
      if (al > maxal) maxal = al
    }
    if (cpu > maxcpu) maxcpu = cpu
  }
  function chk(name, val, op, lim, unit, precision,   ok) {
    ok = (op == ">=") ? (val >= lim) : (val <= lim)
    printf "%-4s %-26s %10.*f %s (budget %s %s)\n", ok ? "ok" : "FAIL", name, precision ? precision : 2, val, unit, op, lim
    if (!ok) bad++
  }
  END {
    if (have_quickload) chk("Quickload (max)", quickload_max / 1000000, "<=", 5, "s", 6)
    if (quickload_pending || quickload_incomplete)
      printf "n/a  %-26s (incomplete start/tactical-ready markers)\n", "Quickload"
    if (j == 0) { print "no judged profile lines (run with JA2N_PROFILE=1 for > 10 s)"; exit bad ? 1 : 2 }
    printf "profile lines: %d judged, %d skipped (startup/loads)\n", j, skipped
    chk("GameLoop rate (min)", minlr, ">=", 95, "/s")
    chk("GameLoop avg (max)", maxla, "<=", 1, "ms")
    chk("GameLoop max (max)", maxlm, "<=", 50, "ms")
    if (have_present) chk("present avg (max)", maxpa, "<=", 5, "ms")
    else printf "n/a  %-26s (no presents in judged windows)\n", "present avg (max)"
    chk("RSS peak", maxpk, "<=", 400, "MB")
    printf "info %-26s %10.2f %% (judge per screen: idle <= 15, walk/scroll <= 50)\n", "CPU (max line)", maxcpu
    if (have_allocs) chk("in-loop allocs (max)", maxal, "<=", 20, "/loop")
    else printf "n/a  %-26s (no allocation data in judged windows)\n", "in-loop allocs (max)"
    if (bad) exit 1
    exit (have_present && have_allocs && !quickload_pending && !quickload_incomplete) ? 0 : 2
  }' "$log"
  exit $?
fi

sec() { printf '\n== %s\n' "$1"; }
have() { command -v "$1" >/dev/null 2>&1; }
sec "system"
uname -srm
[ -r /etc/os-release ] && . /etc/os-release && echo "os: ${PRETTY_NAME:-?}"
[ -r /proc/device-tree/model ] && echo "model: $(tr -d '\0' < /proc/device-tree/model)"
echo "cpus: $(nproc 2>/dev/null || echo ?)"
[ -r /proc/cpuinfo ] && awk -F': ' '/^CPU part/ {p[$2]++} END {for (k in p) printf "cpu part %s x%d (0xd04 = Cortex-A35)\n", k, p[k]}' /proc/cpuinfo
awk '/^MemTotal|^MemAvailable|^SwapTotal/ {printf "%s %d MB\n", $1, $2 / 1024}' /proc/meminfo
have ldd && ldd --version 2>/dev/null | head -1
sec "graphics"
echo "session: ${XDG_SESSION_TYPE:-none} wayland=${WAYLAND_DISPLAY:-} display=${DISPLAY:-}"
ls -l /dev/dri 2>/dev/null || echo "no /dev/dri (no KMS/DRM: SDL kmsdrm impossible)"
drm_class=${JA2N_DRM_SYSFS:-/sys/class/drm}
for node in "$drm_class"/card[0-9]* "$drm_class"/renderD[0-9]*; do
  [ -d "$node" ] || continue
  name=${node##*/}
  index=${name#card}
  index=${index#renderD}
  # Connector directories share the card prefix.
  case "$index" in *[!0-9]*) continue ;; esac
  driver=$(readlink "$node/device/driver" 2>/dev/null) || driver=unavailable
  printf 'drm node %s: driver=%s\n' "$name" "${driver##*/}"
done
for c in "$drm_class"/card[0-9]*-*; do
  [ -r "$c/status" ] && printf 'connector %s: %s\n' "${c##*/}" "$(cat "$c/status")"
done
echo "groups: $(id -nG)  (kmsdrm needs video/render or a logind seat)"
if have eglinfo; then
  printf 'eglinfo (EGL_PLATFORM=%s):\n' "${EGL_PLATFORM:-auto}"
  # Keep platform and device headings in output order, including partial successes.
  LC_ALL=C eglinfo -B 2>/dev/null | grep -E \
    -e '^[[:space:]]*([^:]+ platform|Device #[0-9]+|Platform Device|Default display|eglinfo):' \
    -e '^[[:space:]]*EGL (API version|(vendor|version)( string)?|client APIs|driver name):' \
    -e '^[[:space:]]*OpenGL ES( profile)? (vendor|renderer|version|shading language version)( string)?:' \
    || echo "EGL/GLES information unavailable"
else
  echo "eglinfo: unavailable"
fi
if [ -n "${DISPLAY:-}" ]; then
  if have es2_info; then
    LC_ALL=C EGL_PLATFORM=x11 es2_info 2>/dev/null |
      grep -E '^(EGL_(VERSION|VENDOR|CLIENT_APIS)|GL_(VENDOR|RENDERER|VERSION|SHADING_LANGUAGE_VERSION)):' |
      sed 's/^/es2_info (EGL\/X11): /'
  fi
  if have glxinfo; then
    LC_ALL=C glxinfo -B 2>/dev/null |
      grep -E '^OpenGL (renderer|ES profile (vendor|renderer|version|shading language version)) string:' |
      sed 's/^/glxinfo (GLX\/X11): /'
  fi
fi
sec "SDL2"
lib=''
ldc=$(command -v ldconfig || echo /sbin/ldconfig)
for p in $("$ldc" -p 2>/dev/null | awk '/libSDL2-2\.0\.so\.0 / {print $NF}') /usr/lib/*-linux-gnu/libSDL2-2.0.so.0 /usr/lib/libSDL2-2.0.so.0; do
  [ -e "$p" ] && { lib=$p; break; }
done
if [ -n "$lib" ]; then
  echo "lib: $(readlink -f "$lib")"
  for v in kmsdrm x11 wayland; do
    if grep -qi "$v" "$lib" 2>/dev/null; then echo "video driver compiled in: $v"; fi
  done
  grep -q "opengles2" "$lib" 2>/dev/null && echo "render driver compiled in: opengles2"
else echo "libSDL2-2.0.so.0 not found (apt install libsdl2-2.0-0)"; fi
have pkg-config && pkg-config --modversion sdl2 2>/dev/null | sed 's/^/sdl2 dev: /'
sec "thermal / cpufreq"
for z in /sys/class/thermal/thermal_zone*; do [ -r "$z/temp" ] && echo "${z##*/} $(cat "$z/type" 2>/dev/null): $(( $(cat "$z/temp") / 1000 )) C"; done 2>/dev/null
f=/sys/devices/system/cpu/cpu0/cpufreq
[ -r $f/scaling_cur_freq ] && echo "cpu0 $(( $(cat $f/scaling_cur_freq) / 1000 )) MHz (max $(( $(cat $f/cpuinfo_max_freq) / 1000 )) MHz, governor $(cat $f/scaling_governor))"
sec "input"
ls /dev/input/js* /dev/input/event* 2>/dev/null | wc -l | sed 's/^/input event nodes: /'
[ -r /proc/bus/input/devices ] && awk -F'"' '/^N: Name/ {print "input: " $2}' /proc/bus/input/devices
if [ -n "$bin" ]; then sec "binary"; "$bin" --version 2>&1 | head -1; have ldd && ldd "$bin" | grep -E 'not found|SDL2|lua|expat'; fi
exit 0
