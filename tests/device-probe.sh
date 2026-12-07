#!/bin/sh
# P-9e graphics fixtures and P-1a/P-1b/P-5a profile budget fixtures.
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d "${TMPDIR:-$repo}/.ja2n-device-probe.XXXXXX")
trap 'rm -rf "$tmp"' EXIT

drm=$tmp/sys/class/drm
mkdir -p "$tmp/bin" "$tmp/drivers/meson-drm" "$tmp/drivers/panfrost" \
  "$drm/card0/device" "$drm/card1/device" "$drm/card12" \
  "$drm/renderD128/device" "$drm/card1-HDMI-A-1/device"
ln -s "$tmp/drivers/panfrost" "$drm/card0/device/driver"
ln -s "$tmp/drivers/meson-drm" "$drm/card1/device/driver"
ln -s "$tmp/drivers/panfrost" "$drm/renderD128/device/driver"
ln -s "$tmp/drivers/meson-drm" "$drm/card1-HDMI-A-1/device/driver"
printf '%s\n' disconnected > "$drm/card1-HDMI-A-1/status"

# Isolate the optional graphics tools from the host's PATH.
for tool in awk cat grep id ls nproc readlink sed tr uname wc; do
  ln -s "$(command -v "$tool")" "$tmp/bin/$tool"
done
cat > "$tmp/bin/eglinfo" <<'EOF'
#!/bin/sh
[ "$#" -eq 1 ] && [ "$1" = -B ] || exit 2
cat "$0.summary"
echo 'OpenGL core profile version: desktop'
exit 1
EOF
cat > "$tmp/bin/eglinfo.summary" <<'EOF'
GBM platform:
EGL API version: 1.5
EGL vendor string: Mesa Project
EGL version string: 1.5
EGL client APIs: OpenGL OpenGL_ES
EGL driver name: panfrost
OpenGL ES profile vendor: Mesa
OpenGL ES profile renderer: Mali-G31 (Panfrost)
OpenGL ES profile version: OpenGL ES 3.1 Mesa
OpenGL ES profile shading language version: OpenGL ES GLSL ES 3.10
Wayland platform:
eglinfo: eglInitialize failed
Surfaceless platform:
EGL vendor string: Mesa Project
OpenGL ES profile renderer: llvmpipe
OpenGL ES profile version: OpenGL ES 3.2 Mesa
Device platform:
Device #0:
Platform Device:
OpenGL ES profile renderer: Mali-G31 (Panfrost)
EOF
chmod +x "$tmp/bin/eglinfo"

run_probe() {
  PATH="$tmp/bin" LC_ALL=C JA2N_DRM_SYSFS="$drm" EGL_PLATFORM=surfaceless \
    DISPLAY="$1" WAYLAND_DISPLAY='' /bin/sh "$repo/scripts/device-probe.sh" > "$tmp/out"
  grep -Fxq '== SDL2' "$tmp/out"
  sed -n '/^drm node /p; /^connector /p' "$tmp/out" > "$tmp/drm.actual"
  diff -u "$tmp/drm.expected" "$tmp/drm.actual"
}

cat > "$tmp/drm.expected" <<'EOF'
drm node card0: driver=panfrost
drm node card1: driver=meson-drm
drm node card12: driver=unavailable
drm node renderD128: driver=panfrost
connector card1-HDMI-A-1: disconnected
EOF
run_probe ''
grep -Fxq 'eglinfo (EGL_PLATFORM=surfaceless):' "$tmp/out"
sed -n '/^eglinfo (EGL_PLATFORM=/,/^$/ { /^eglinfo (EGL_PLATFORM=/d; /^$/d; p; }' "$tmp/out" > "$tmp/egl.actual"
diff -u "$tmp/bin/eglinfo.summary" "$tmp/egl.actual"

rm "$tmp/bin/eglinfo"
cat > "$tmp/bin/es2_info" <<'EOF'
#!/bin/sh
[ "$EGL_PLATFORM" = x11 ] || exit 2
printf '%s\n' 'EGL_VERSION: 1.5' 'GL_RENDERER: Mali-G31 (Panfrost)' 'GL_VERSION: OpenGL ES 3.1 Mesa'
EOF
chmod +x "$tmp/bin/es2_info"
run_probe :99
grep -Fxq 'eglinfo: unavailable' "$tmp/out"
grep -Fxq 'es2_info (EGL/X11): EGL_VERSION: 1.5' "$tmp/out"
grep -Fxq 'es2_info (EGL/X11): GL_RENDERER: Mali-G31 (Panfrost)' "$tmp/out"
grep -Fxq 'es2_info (EGL/X11): GL_VERSION: OpenGL ES 3.1 Mesa' "$tmp/out"
echo 'device-probe graphics tests passed'

profile_line() {
  printf '[ja2n] profile: 5.0 s loops %s/s loop avg 0.25 ms max %s ms (2.5%% of wall)' "${4:-100.0}" "$1"
  printf ' present %s/s avg %s ms max %s ms (0.0%%)' "$2" "$3" "$3"
  printf ' cpu 10.0%% (user 9.0 sys 1.0) rss 300 MB peak 310 MB allocs %s\n' \
    "${5:-30.0/loop (3000/s) in-loop 5.0/loop}"
}

check_log() {
  status=0
  LC_ALL=C /bin/sh "$repo/scripts/device-probe.sh" --log "$tmp/$1.log" > "$tmp/out" || status=$?
  if [ "$status" -ne "$2" ] || ! grep -Eq "$3" "$tmp/out" || ! grep -Eq "$4" "$tmp/out"; then
    printf '%s: unexpected profile summary (exit %s, expected %s)\n' "$1" "$status" "$2" >&2
    cat "$tmp/out" >&2
    exit 1
  fi
}

startup=$(profile_line 500.00 20.0 60.00 40.0 '100.0/loop (4000/s) in-loop 90.0/loop')
load=$(profile_line 1200.00 20.0 80.00 40.0 '100.0/loop (4000/s) in-loop 80.0/loop')
idle=$(profile_line 10.00 0.0 0.00 100.0 '5.0/loop (500/s) in-loop 0.0/loop')
at_budget=$(profile_line 10.00 20.0 5.00)
over_budget=$(profile_line 10.00 20.0 5.01)
no_present='^n/a +present avg \(max\) +\(no presents in judged windows\)$'

printf '%s\n' "$idle" "$idle" "$idle" > "$tmp/zero.log"
check_log zero 2 "$no_present" '^ok +in-loop allocs \(max\) +0\.00 /loop \(budget <= 20\)$'

printf '%s\n' "$startup" "$idle" "$load" "$at_budget" "$idle" > "$tmp/pass.log"
check_log pass 0 '^profile lines: 3 judged, 2 skipped' '^ok +present avg \(max\) +5\.00 ms'

printf '%s\n' "$startup" "$over_budget" "$at_budget" "$idle" > "$tmp/over.log"
check_log over 1 '^profile lines: 3 judged, 1 skipped' '^FAIL +present avg \(max\) +5\.01 ms'

printf '%s\n' "$startup" "$load" "$idle" > "$tmp/skipped-presents.log"
check_log skipped-presents 2 '^profile lines: 1 judged, 2 skipped' "$no_present"

printf '%s\n' "$startup" "$load" > "$tmp/no-judged.log"
check_log no-judged 2 '^no judged profile lines' 'JA2N_PROFILE=1 for > 10 s'

printf '%s\n' "$startup" "$(profile_line 10.00 0.0 0.00 94.0)" > "$tmp/slow.log"
check_log slow 1 '^FAIL +GameLoop rate \(min\) +94\.00 /s' "$no_present"

alloc_at_budget=$(profile_line 10.00 20.0 5.00 100.0 '30.0/loop (3000/s) in-loop 20.0/loop')
alloc_over_budget=$(profile_line 10.00 20.0 5.00 100.0 '30.0/loop (3000/s) in-loop 20.1/loop')
alloc_missing=$(profile_line 10.00 20.0 5.00 100.0 n/a)
alloc_total_only=$(profile_line 10.00 20.0 5.00 100.0 '30.0/loop (3000/s)')

printf '%s\n' "$startup" "$alloc_at_budget" "$load" "$at_budget" > "$tmp/alloc-at-budget.log"
check_log alloc-at-budget 0 '^profile lines: 2 judged, 2 skipped' '^ok +in-loop allocs \(max\) +20\.00 /loop \(budget <= 20\)$'

printf '%s\n' "$startup" "$alloc_over_budget" "$at_budget" > "$tmp/alloc-over-budget.log"
check_log alloc-over-budget 1 '^profile lines: 2 judged, 1 skipped' '^FAIL +in-loop allocs \(max\) +20\.10 /loop \(budget <= 20\)$'

printf '%s\n' "$startup" "$alloc_missing" "$load" "$alloc_total_only" > "$tmp/alloc-missing.log"
check_log alloc-missing 2 '^ok +present avg \(max\) +5\.00 ms' '^n/a +in-loop allocs \(max\) +\(no allocation data in judged windows\)$'

quickload_start='[ja2n] profile quickload: start 42000000 us'
quickload_at_budget='[ja2n] profile quickload: tactical-ready 47000000 us'
quickload_over_budget='[ja2n] profile quickload: tactical-ready 47000001 us'
quickload_incomplete='^n/a +Quickload +\(incomplete start/tactical-ready markers\)$'

printf '%s\n' "$startup" "$quickload_start" "$load" "$quickload_at_budget" "$at_budget" > "$tmp/quickload-at-budget.log"
check_log quickload-at-budget 0 '^profile lines: 1 judged, 2 skipped' '^ok +Quickload \(max\) +5\.000000 s \(budget <= 5\)$'

printf '%s\n' "$startup" "$quickload_start" "$quickload_over_budget" \
  '[ja2n] profile quickload: start 48000000 us' '[ja2n] profile quickload: tactical-ready 50000000 us' \
  "$at_budget" > "$tmp/quickload-over-budget.log"
check_log quickload-over-budget 1 '^profile lines: 1 judged, 1 skipped' '^FAIL +Quickload \(max\) +5\.000001 s \(budget <= 5\)$'

printf '%s\n' "$startup" "$at_budget" "$quickload_start" > "$tmp/quickload-incomplete.log"
check_log quickload-incomplete 2 '^profile lines: 1 judged, 1 skipped' "$quickload_incomplete"

printf '%s\n' "$startup" "$quickload_start" \
  '[ja2n] profile quickload: start 48000000 us' '[ja2n] profile quickload: tactical-ready 50000000 us' \
  "$at_budget" > "$tmp/quickload-retry.log"
check_log quickload-retry 2 '^ok +Quickload \(max\) +2\.000000 s \(budget <= 5\)$' "$quickload_incomplete"

printf '%s\n' "$startup" "$quickload_start" "$quickload_over_budget" > "$tmp/quickload-no-judged.log"
check_log quickload-no-judged 1 '^no judged profile lines' '^FAIL +Quickload \(max\) +5\.000001 s'
echo 'device-probe profile budget tests passed'
