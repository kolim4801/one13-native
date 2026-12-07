#!/bin/sh
# P-9a: live-board smoke for the static VIM1S build (scripts/build-vim1s-static.sh).
# Pushes the stripped static binary + a fixture runner into the board's RAM overlay
# (/root/ja2n — the vim1s-console rootfs IS a RAM overlay; NEVER write /dev/mtd* or mmcblk*boot*),
# then executes NATIVELY on the Cortex-A35 silicon:
#   0.  ja2 --version — the real engine binary on real hardware
#   0b. bare no-data boot: clean [ja2n] FATAL + exit 1 (no SIGSEGV)
#   1-14. the 14 H-8 VFS-clean-error checks from tests/vfs-error.sh (same fixtures, same greps)
# Exit 0 = all pass, N = failures. Usage: tests/vim1s-smoke.sh [binary]
# Default binary: build/vim1s/ja2.vim1s-pl (PL build = H-8 language gate). Board access:
# board-ssh / board-cp (VIM1S_HOST=vim1s, VIM1S_USER=root, root AGENTS section 6). No CI polling.
set -u
cd "$(dirname "$0")/.."
bin=${1:-build/vim1s/ja2.vim1s-pl}
[ -x "$bin" ] || { echo "FAIL no binary: $bin (run scripts/build-vim1s-static.sh first)" >&2; exit 1; }
command -v board-ssh >/dev/null 2>&1 || { echo "FAIL board-ssh not available (needs the vim1s pairing)" >&2; exit 3; }
command -v board-cp  >/dev/null 2>&1 || { echo "FAIL board-cp not available" >&2; exit 3; }
machine=$(readelf -h "$bin" | sed -n 's/.*Machine:[[:space:]]*//p')
[ "$machine" = "AArch64" ] || { echo "FAIL $bin is $machine, not AArch64" >&2; exit 1; }
if readelf -l "$bin" | grep -q INTERP; then echo "FAIL $bin is not static (INTERP present)" >&2; exit 1; fi

remote=/root/ja2n
work=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-vim1s-XXXXXX") || exit 1
trap 'rm -rf "$work"; board-ssh "rm -rf $remote" >/dev/null 2>&1' EXIT

cat > "$work/run.sh" <<'EOF'
#!/bin/sh
# board-side fixture runner (busybox sh) — mirrors tests/vfs-error.sh + bare-boot checks
cd /root/ja2n || exit 3
bin=/root/ja2n/ja2
fail=0
check() { name=$1; shift; if "$@" >/dev/null 2>&1; then echo "PASS $name"; else echo "FAIL $name"; tail -4 last.err 2>/dev/null; fail=$((fail+1)); fi; }
has() { grep -q "$2" "$1"; }
lacks() { ! grep -q "$2" "$1"; }
wrap=''
command -v timeout >/dev/null 2>&1 && wrap='timeout 30'

# 0. version banner on real hardware
"$bin" --version >version.out 2>&1
check "version: prints banner" has version.out 'ja2 native port'

# 0b. bare no-data boot: clean fatal, exit 1, no SIGSEGV (headless disclaimer-boot equivalent:
#     the boot reaches the data gate and dies cleanly instead of crashing)
mkdir -p bare
(cd bare && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy $wrap "$bin" >/dev/null 2>err.log); rc=$?
cp bare/err.log last.err
check "bare: exit 1" [ "$rc" = 1 ]
check "bare: clean FATAL" has last.err '\[ja2n\] FATAL'

mkgame() { # mkgame <dir> <OPTIONAL-line> <slf-bytes or ''>  (same fixtures as tests/vfs-error.sh)
  mkdir -p "$1/Data"
  printf '[Ja2 Settings]\r\nVFS_CONFIG_INI = vfs_config.test.ini\r\n' > "$1/Ja2.ini"
  { printf '[vfs_config]\r\nPROFILES = Base\r\n\r\n[PROFILE_Base]\r\nNAME = Base\r\nPROFILE_ROOT = ./\r\nLOCATIONS = DataDir, Lang\r\n\r\n[LOC_DataDir]\r\nTYPE = DIRECTORY\r\nPATH = Data\r\n\r\n[LOC_Lang]\r\nTYPE = LIBRARY\r\nPATH = Data/Polish.slf\r\n'
    [ -n "$2" ] && printf '%s\r\n' "$2"
  } > "$1/vfs_config.test.ini"
  [ -n "$3" ] && printf '%s' "$3" > "$1/Data/Polish.slf"
}
run() { # run <dir> -> err.log, sets rc
  (cd "$1" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_SAVE_PROFILE=pl $wrap "$bin" >/dev/null 2>err.log)
  rc=$?
}

# 1. missing REQUIRED language archive
mkgame req "" ""; run req; cp req/err.log last.err
check "req: exit 1" [ "$rc" = 1 ]
check "req: [ja2n] FATAL line" has last.err '^\[ja2n\] FATAL:'
check "req: names Polish.slf" has last.err 'Polish.slf'
check "req: no MessageBox box" lacks last.err 'MessageBox'

# 2. truncated/corrupt REQUIRED archive (64 zero bytes)
mkgame cor "" "$(printf '%064d' 0)"; run cor; cp cor/err.log last.err
check "corrupt: exit 1" [ "$rc" = 1 ]
check "corrupt: [ja2n] FATAL line" has last.err '^\[ja2n\] FATAL:'
check "corrupt: names Polish.slf" has last.err 'Polish.slf'

# 3. missing OPTIONAL archive: H-8 gate still refuses to boot a pl build
mkgame opt "OPTIONAL = TRUE" ""; run opt; cp opt/err.log last.err
check "optional-missing: exit 1" [ "$rc" = 1 ]
check "optional-missing: [ja2n] FATAL" has last.err '^\[ja2n\] FATAL:'
check "optional-missing: names Polish.slf" has last.err 'Data/Polish.slf'

# 4. control: archive PRESENT (garbage, optional): gate passes, game fails later on real data
mkgame ok "OPTIONAL = TRUE" "JA2"; run ok; cp ok/err.log last.err
check "present: no archive fatal" lacks last.err 'FATAL: language archive'
check "present: fails on data" has last.err 'splash'

# 5. JA2N_ERROR_SCREEN=1 restores the original error box
(cd req && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_ERROR_SCREEN=1 $wrap "$bin" >/dev/null 2>err2.log); rc2=$?
cp req/err2.log last.err
check "error-screen: exit 1" [ "$rc2" = 1 ]
check "error-screen: box shown" has last.err 'MessageBox.*JA2 Fatal Error'

echo "vim1s-smoke: $fail failed"
exit $fail
EOF

board-ssh "mkdir -p $remote && rm -rf $remote/bare $remote/req $remote/cor $remote/opt $remote/ok" >/dev/null 2>&1 || { echo "FAIL board unreachable" >&2; exit 1; }
board-cp push "$bin" "$remote/ja2" || { echo "FAIL board-cp push binary" >&2; exit 1; }
board-cp push "$work/run.sh" "$remote/run.sh" || { echo "FAIL board-cp push runner" >&2; exit 1; }
out=$(board-ssh "sh $remote/run.sh"); rc=$?
echo "$out"
echo "--- board: $(board-ssh "uname -m; grep -m1 'CPU part' /proc/cpuinfo; free -m | sed -n 2p" 2>/dev/null | tr '\n' ' ')"
echo "vim1s-smoke rc=$rc (0 = all pass)"
exit $rc
