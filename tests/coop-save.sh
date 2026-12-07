#!/usr/bin/env bash
# CO-12: scripted test of the co-op save companion <save>.coopmeta in the arm64 VM (autoload of the QuickSave slot).
#  1 co-op off: no pad input, quicksave -> no companion (reference .sav)
#  2 co-op on:  two virtual pads press A (the presses only join P1, P2), quicksave -> companion with 2 players;
#               the .sav is rewritten (saves are not byte-deterministic between runs, so no md5 comparison)
#  3 co-op on, no pads: load -> both players restored as reserved slots (re-plug restores them)
#  4 co-op off: load ignores the companion; its quicksave removes the now stale companion
# Uses the VM QuickSave slot; backs it up to /tmp/coopsave/bak first and restores it on any exit (the backup is
# removed only after a good restore; a leftover backup from an aborted run stops the test so it is never overwritten).
# Usage: tests/coop-save.sh   (evidence: vm/evidence/coopsave-1..4)
set -u
cd "$(dirname "$0")/.."
export LIMA_HOME=${LIMA_HOME:-$PWD/vm/lima}
vm() { limactl shell --workdir / ja2-arm64 bash -c "$1"; }
SAV='$HOME/gamedata/JA2-Arulco-Revisited/Profiles/UserProfile_JA2AR/SavedGames'
FILES="$SAV/QuickSave.sav $SAV/QuickSave.sav.coopmeta $SAV/QuickSave.sav.ngplus $SAV/QuickSave.sav.ngplus.tmp"
vm "[ ! -e /tmp/coopsave/bak ]" || { echo "/tmp/coopsave/bak exists in the VM (aborted run?): restore the slot from it, then remove it"; exit 2; }
vm "rm -rf /tmp/coopsave && mkdir -p /tmp/coopsave/bak && for f in $FILES; do [ ! -e \$f ] || cp -p \$f /tmp/coopsave/bak/ || exit 1; done" || { echo "backup of the QuickSave slot failed"; exit 2; }
restore() { vm "rm -f $FILES; for f in /tmp/coopsave/bak/*; do [ ! -e \$f ] || cp -p \$f $SAV/ || exit 1; done && rm -rf /tmp/coopsave/bak" || echo "RESTORE OF THE QUICKSAVE SLOT FAILED: copy it back from /tmp/coopsave/bak in the VM" >&2; }
reset_slot() { vm "rm -f $FILES; cp -p /tmp/coopsave/bak/QuickSave.sav $SAV/"; }
trap restore EXIT; trap 'exit 130' INT TERM
SAVE="25000:kdown:Left Alt;25300:key:s;25600:kup:Left Alt"
PADS="20000:pad:a,80,1;21000:pad:a,80,2"
run() { RUN_ENV="JA2N_SEED=1 JA2N_AUTOLOAD=0 $2" scripts/vm-run-scripted.sh arm64 "coopsave-$1" "$3" "" 32000 >/dev/null 2>&1; }
L() { echo "vm/evidence/coopsave-$1/run.log"; }
fail=0; bad() { echo "FAIL: $*"; fail=1; }

vm "md5sum < /tmp/coopsave/bak/QuickSave.sav > /tmp/coopsave/orig.md5"
reset_slot; run 1 "JA2N_COOP=0" "$SAVE"
vm "[ ! -e $SAV/QuickSave.sav.coopmeta ]" || bad "run 1: companion written with co-op off"
grep -q 'coop:' "$(L 1)" && bad "run 1: co-op lines with co-op off"

reset_slot; run 2 "JA2N_COOP=1 JA2N_VPAD=2" "$PADS;$SAVE"
grep -q 'coopmeta saved (2 players, holder P1, 0 owners)' "$(L 2)" || bad "run 2: companion not saved"
vm "grep -qx JA2NCOOP $SAV/QuickSave.sav.coopmeta && [ \$(grep -c '^player=' $SAV/QuickSave.sav.coopmeta) = 2 ]" || bad "run 2: companion content"
vm "! md5sum < $SAV/QuickSave.sav | cmp -s - /tmp/coopsave/orig.md5" || bad "run 2: .sav not rewritten"

run 3 "JA2N_COOP=1" ""
grep -q 'coopmeta restored (2 players, 2 reserved, holder P1, 0 owners)' "$(L 3)" || bad "run 3: companion not restored"
grep -q 'autoload: slot 0' "$(L 3)" || bad "run 3: co-op save did not load"

run 4 "JA2N_COOP=0" "$SAVE"
grep -q 'coop:' "$(L 4)" && bad "run 4: co-op lines with co-op off"
grep -q 'autoload: slot 0' "$(L 4)" || bad "run 4: autoload not seen"
vm "[ ! -e $SAV/QuickSave.sav.coopmeta ]" || bad "run 4: stale companion not removed"

grep -h 'coop: .*coopmeta' "$(L 2)" "$(L 3)" | sed 's/.*coop: //'
[ $fail = 0 ] && echo PASS || echo FAIL
exit $fail
