#!/bin/sh
# H-8 (B-D22) VFS clean-error regression: a non-English binary must name its missing language archive
# and exit 1 instead of crashing (reported PL/FR startup SIGSEGV on English-only data).
# Reproduces with an EXPLICIT test VFS config (USE_VFS build) - no game data needed, the failure happens
# before any data file loads. Covers missing-required, truncated/corrupt-required and missing-optional
# separately (BACKLOG H-8), plus a present-archive control that must NOT trip the gate.
# Usage: tests/vfs-error.sh [--bin PATH]   (default: builds build/<arch>-pl via scripts/build-linux.sh)
# Exit 0 = all cases pass, 1 = failure. No CI polling, no sleeps; fixtures go to $TMPDIR (disk, not /tmp).
#
# Cross-arch run (M5c): set JA2N_RUNNER to execute the same 14 checks on the aarch64 cross build
# under qemu-user (same pattern as tests/unit/run.sh, M5b) — proves the VFS/vfs::Exception paths on
# the second architecture. Without --bin the PL binary is cross-compiled via
# scripts/build-cross-aarch64.sh (build/cross/aarch64-pl/ja2) and every run goes through the runner
# with the sysroot LD_LIBRARY_PATH (SDL2 + pulsecommon private dir + cross glibc/libstdc++):
#   JA2N_RUNNER="qemu-aarch64 -L build/cross/aarch64-sysroot -L /usr/aarch64-linux-gnu" \
#     tests/vfs-error.sh
# JA2N_SYSROOT moves the sysroot (default build/cross/aarch64-sysroot). --bin overrides the build
# step but is still checked to be an AArch64 ELF when JA2N_RUNNER is set.
set -u
cd "$(dirname "$0")/.."
bin=''
while [ $# -gt 0 ]; do
  case "$1" in
    --bin) bin=${2:?}; shift 2 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
runner=${JA2N_RUNNER:-}
run_libs=''
if [ -n "$runner" ]; then
  sysroot=${JA2N_SYSROOT:-build/cross/aarch64-sysroot}
  [ -e "$sysroot/.ja2n-sysroot-ok" ] || { echo "JA2N_RUNNER set but sysroot $sysroot not prepared (run scripts/build-cross-aarch64.sh --prepare-deps-only)" >&2; exit 3; }
  # qemu-user runtime lib resolution: sysroot SDL2 deps + libpulsecommon private dir + cross glibc/libstdc++
  # (same LD_LIBRARY_PATH as scripts/build-cross-aarch64.sh and tests/unit/run.sh)
  pulse_priv="$PWD/$sysroot/usr/lib/aarch64-linux-gnu/pulseaudio"
  run_libs="$PWD/$sysroot/usr/lib/aarch64-linux-gnu:$PWD/$sysroot/usr/lib:$PWD/$sysroot/lib/aarch64-linux-gnu"
  [ -d "$pulse_priv" ] && run_libs="$run_libs:$pulse_priv"
  run_libs="$run_libs:/usr/aarch64-linux-gnu/lib"
  if [ -z "$bin" ]; then
    sh scripts/build-cross-aarch64.sh --lang pl --type RelWithDebInfo >/dev/null || { echo "FAIL cross build pl"; exit 1; }
    bin=build/cross/aarch64-pl/ja2
  fi
  machine=$(readelf -h "$bin" | sed -n 's/.*Machine:[[:space:]]*//p')
  [ "$machine" = "AArch64" ] || { echo "FAIL $bin is $machine, not AArch64 (JA2N_RUNNER expects the cross build)"; exit 1; }
elif [ -z "$bin" ]; then
  sh scripts/build-linux.sh --lang pl --type RelWithDebInfo >/dev/null || { echo "FAIL build pl"; exit 1; }
  bin=build/$(uname -m)-pl/ja2
fi
[ -x "$bin" ] || { echo "FAIL no binary: $bin"; exit 1; }
if [ -n "$runner" ]; then
  LD_LIBRARY_PATH="$run_libs" $runner "$bin" --version >/dev/null 2>&1 || { echo "FAIL binary does not run under JA2N_RUNNER"; exit 1; }
else
  "$bin" --version >/dev/null 2>&1 || { echo "FAIL binary does not run"; exit 1; }
fi

d=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-h8-XXXXXX") || exit 1
trap 'rm -rf "$d"' EXIT
mkgame() { # mkgame <dir> <OPTIONAL-line> <slf-bytes or ''>
  mkdir -p "$1/Data"
  printf '[Ja2 Settings]\r\nVFS_CONFIG_INI = vfs_config.test.ini\r\n' > "$1/Ja2.ini"
  { printf '[vfs_config]\r\nPROFILES = Base\r\n\r\n[PROFILE_Base]\r\nNAME = Base\r\nPROFILE_ROOT = ./\r\nLOCATIONS = DataDir, Lang\r\n\r\n[LOC_DataDir]\r\nTYPE = DIRECTORY\r\nPATH = Data\r\n\r\n[LOC_Lang]\r\nTYPE = LIBRARY\r\nPATH = Data/Polish.slf\r\n'
    [ -n "$2" ] && printf '%s\r\n' "$2"
  } > "$1/vfs_config.test.ini"
  [ -n "$3" ] && printf '%s' "$3" > "$1/Data/Polish.slf"
}
run() { # run <dir> -> err.log, sets rc (natively, or via $runner/qemu-user with sysroot LD_LIBRARY_PATH)
  if [ -n "$runner" ]; then
    (cd "$1" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_SAVE_PROFILE=pl timeout 30 env LD_LIBRARY_PATH="$run_libs" $runner "$PWD_old/$bin" >/dev/null 2>err.log)
  else
    (cd "$1" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_SAVE_PROFILE=pl timeout 30 "$PWD_old/$bin" >/dev/null 2>err.log)
  fi
  rc=$?
}
PWD_old=$PWD
fail=0
check() { # check <name> <cmd...>
  name=$1; shift
  if "$@" >/dev/null 2>&1; then echo "PASS $name"; else echo "FAIL $name (see $d case log below)"; tail -8 "$d/last.err" 2>/dev/null; fail=$((fail + 1)); fi
}
has() { grep -q "$2" "$1"; }
lacks() { ! grep -q "$2" "$1"; }

# 1. missing REQUIRED language archive: VFS init throws -> clean [ja2n] FATAL naming Polish.slf, exit 1
mkgame "$d/req" "" ""
run "$d/req"; cp "$d/req/err.log" "$d/last.err"
check "req: exit 1"            [ "$rc" = 1 ]
check "req: [ja2n] FATAL line" has "$d/last.err" '^\[ja2n\] FATAL:'
check "req: names Polish.slf"  has "$d/last.err" 'Polish.slf'
check "req: no MessageBox box" lacks "$d/last.err" 'MessageBox'

# 2. truncated/corrupt REQUIRED archive (64 zero bytes): same clean fatal, library named
mkgame "$d/cor" "" "$(printf '%064d' 0)"
run "$d/cor"; cp "$d/cor/err.log" "$d/last.err"
check "corrupt: exit 1"           [ "$rc" = 1 ]
check "corrupt: [ja2n] FATAL line" has "$d/last.err" '^\[ja2n\] FATAL:'
check "corrupt: names Polish.slf"  has "$d/last.err" 'Polish.slf'

# 3. missing OPTIONAL archive (B-D10 skips it): the H-8 gate must still refuse to boot a pl build
mkgame "$d/opt" "OPTIONAL = TRUE" ""
run "$d/opt"; cp "$d/opt/err.log" "$d/last.err"
check "optional-missing: exit 1"           [ "$rc" = 1 ]
check "optional-missing: [ja2n] FATAL"     has "$d/last.err" '^\[ja2n\] FATAL:'
check "optional-missing: names Polish.slf" has "$d/last.err" 'Data/Polish.slf'

# 4. control: archive PRESENT (garbage, optional): the gate passes, the game fails later on real data
#    (splash screen here) - no false "language archive" fatal
mkgame "$d/ok" "OPTIONAL = TRUE" "JA2"
run "$d/ok"; cp "$d/ok/err.log" "$d/last.err"
check "present: no archive fatal" lacks "$d/last.err" 'FATAL: language archive'
check "present: fails on data"     has "$d/last.err" 'splash'

# 5. JA2N_ERROR_SCREEN=1 restores the original error box (A-D7 semantics, req case)
if [ -n "$runner" ]; then
  (cd "$d/req" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_ERROR_SCREEN=1 timeout 30 env LD_LIBRARY_PATH="$run_libs" $runner "$PWD_old/$bin" >/dev/null 2>err2.log)
else
  (cd "$d/req" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_ERROR_SCREEN=1 timeout 30 "$PWD_old/$bin" >/dev/null 2>err2.log)
fi
rc2=$?
cp "$d/req/err2.log" "$d/last.err"
check "error-screen: exit 1"     [ "$rc2" = 1 ]
check "error-screen: box shown"  has "$d/last.err" 'MessageBox.*JA2 Fatal Error'

echo "vfs-error: $fail failed"
exit $fail
