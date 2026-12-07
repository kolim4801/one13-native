#!/bin/sh
# P-9c: per-language live-board smoke for the static VIM1S builds of ALL 5 languages
# (en/de/fr/pl/ru). For each stripped deploy binary build/vim1s/ja2.vim1s-<lang>:
#   1. ja2-<lang> --version — real engine banner on real hardware
#   2. bare no-data boot: clean [ja2n] FATAL ("Initializing Virtual File System failed",
#      sgp.cpp) + exit 1, no SIGSEGV — identical for every language (VFS init precedes
#      the H-8 language gate)
#   3. language proof on silicon: de/pl/ru builds refuse to boot when their <Lang>.slf is
#      only an OPTIONAL VFS location (H-8 gate names Data/<Lang>.slf — proves the baked-in
#      JA2_LANGUAGE define); en/fr are ungated (D-040: no own archive) and die later on
#      real data instead — negative control: no language-archive and no VFS-init fatal, but
#      a clean asset fatal (fr: splash screen; en: font init — the first missing asset
#      differs per language, both are post-VFS data deaths).
# Board dir: /tmp/ja2n-langs (955 MB tmpfs — 5 stripped binaries ~70 MB do not fit the
# 256 MB root overlay comfortably; still RAM-only, NEVER write /dev/mtd* or mmcblk*boot*).
# Cleanup trap like tests/vim1s-smoke.sh. Exit 0 = all pass, N = failures.
# Prerequisite: scripts/build-vim1s-static.sh --lang <en|de|fr|pl|ru> for all 5 languages.
set -u
cd "$(dirname "$0")/.."
langs="en de fr pl ru"
fail=0
for L in $langs; do
  bin="build/vim1s/ja2.vim1s-$L"
  [ -x "$bin" ] || { echo "FAIL no binary: $bin (run scripts/build-vim1s-static.sh --lang $L)" >&2; exit 1; }
  machine=$(readelf -h "$bin" | sed -n 's/.*Machine:[[:space:]]*//p')
  [ "$machine" = "AArch64" ] || { echo "FAIL $bin is $machine, not AArch64" >&2; exit 1; }
  if readelf -l "$bin" | grep -q INTERP; then echo "FAIL $bin is not static (INTERP present)" >&2; exit 1; fi
done
command -v board-ssh >/dev/null 2>&1 || { echo "FAIL board-ssh not available (needs the vim1s pairing)" >&2; exit 3; }
command -v board-cp  >/dev/null 2>&1 || { echo "FAIL board-cp not available" >&2; exit 3; }

remote=/tmp/ja2n-langs
work=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-vim1s-langs-XXXXXX") || exit 1
trap 'rm -rf "$work"; board-ssh "rm -rf $remote" >/dev/null 2>&1' EXIT

cat > "$work/run.sh" <<'EOF'
#!/bin/sh
# board-side per-language runner (busybox sh) — mirrors tests/vim1s-smoke.sh fixtures
cd /tmp/ja2n-langs || exit 3
fail=0
check() { name=$1; shift; if "$@" >/dev/null 2>&1; then echo "PASS $name"; else echo "FAIL $name"; tail -4 last.err 2>/dev/null; fail=$((fail+1)); fi; }
has() { grep -q "$2" "$1"; }
lacks() { ! grep -q "$2" "$1"; }
any() { f=$1; shift; for p in "$@"; do grep -q "$p" "$f" && return 0; done; return 1; }
wrap=''
command -v timeout >/dev/null 2>&1 && wrap='timeout 30'

lang_slf() { case "$1" in de) echo German.slf ;; pl) echo Polish.slf ;; ru) echo Russian.slf ;; *) echo '' ;; esac; }

mkgame() { # mkgame <dir> <slf-name> <OPTIONAL-line> <slf-bytes or ''>  (vim1s-smoke fixtures, slf parametrized)
  mkdir -p "$1/Data"
  printf '[Ja2 Settings]\r\nVFS_CONFIG_INI = vfs_config.test.ini\r\n' > "$1/Ja2.ini"
  { printf '[vfs_config]\r\nPROFILES = Base\r\n\r\n[PROFILE_Base]\r\nNAME = Base\r\nPROFILE_ROOT = ./\r\nLOCATIONS = DataDir, Lang\r\n\r\n[LOC_DataDir]\r\nTYPE = DIRECTORY\r\nPATH = Data\r\n\r\n[LOC_Lang]\r\nTYPE = LIBRARY\r\nPATH = Data/%s\r\n' "$2"
    [ -n "$3" ] && printf '%s\r\n' "$3"
  } > "$1/vfs_config.test.ini"
  [ -n "$4" ] && printf '%s' "$4" > "$1/Data/$2"
}
run() { # run <dir> -> err.log, sets rc ($L comes from the caller's loop)
  (cd "$1" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy JA2N_SAVE_PROFILE=pl $wrap ../ja2-$L >/dev/null 2>err.log)
  rc=$?
}

for L in en de fr pl ru; do
  # 1. version banner on real hardware
  "./ja2-$L" --version >"ver.$L" 2>&1
  check "$L: version banner" has "ver.$L" 'ja2 native port'

  # 2. bare no-data boot: clean early VFS-init fatal, exit 1, no SIGSEGV
  mkdir -p "bare.$L"
  (cd "bare.$L" && SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy $wrap "../ja2-$L" >/dev/null 2>err.log); rc=$?
  cp "bare.$L/err.log" last.err
  check "$L: bare exit 1" [ "$rc" = 1 ]
  check "$L: bare clean FATAL" has last.err '\[ja2n\] FATAL'
  check "$L: bare VFS-init fatal" has last.err 'Initializing Virtual File System failed'

  slf=$(lang_slf "$L")
  if [ -n "$slf" ]; then
    # 3a. de/pl/ru: optional <Lang>.slf missing -> H-8 gate fires and names the archive
    mkgame "opt.$L" "$slf" "OPTIONAL = TRUE" ""; run "opt.$L"; cp "opt.$L/err.log" last.err
    check "$L: H-8 gate exit 1" [ "$rc" = 1 ]
    check "$L: H-8 gate FATAL" has last.err '^\[ja2n\] FATAL:'
    check "$L: H-8 gate names $slf" has last.err "Data/$slf"
  else
    # 3b. en/fr: ungated — same optional fixture must NOT raise the language-archive or
    #     VFS-init fatal; the boot dies later on real data (asset fatal)
    mkgame "ctl.$L" Polish.slf "OPTIONAL = TRUE" "JA2"; run "ctl.$L"; cp "ctl.$L/err.log" last.err
    check "$L: ungated (no lang-archive FATAL)" lacks last.err 'FATAL: language archive'
    check "$L: ungated (no VFS-init fatal)" lacks last.err 'Initializing Virtual File System failed'
    check "$L: dies on data (asset fatal)" any last.err 'splash' 'Cannot init FONT'
  fi
done
echo "vim1s-langs-smoke: $fail failed"
exit $fail
EOF

board-ssh "mkdir -p $remote && rm -rf $remote/*" >/dev/null 2>&1 || { echo "FAIL board unreachable" >&2; exit 1; }
for L in $langs; do
  board-cp push "build/vim1s/ja2.vim1s-$L" "$remote/ja2-$L" || { echo "FAIL board-cp push $L" >&2; exit 1; }
done
board-cp push "$work/run.sh" "$remote/run.sh" || { echo "FAIL board-cp push runner" >&2; exit 1; }
out=$(board-ssh "sh $remote/run.sh"); rc=$?
echo "$out"
echo "--- board: $(board-ssh "uname -m; grep -m1 'CPU part' /proc/cpuinfo; free -m | sed -n 2p" 2>/dev/null | tr '\n' ' ')"
echo "vim1s-langs-smoke rc=$rc (0 = all pass)"
exit $rc
