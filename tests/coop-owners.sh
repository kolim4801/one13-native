#!/usr/bin/env bash
# CO-8: scripted two-pad test of merc claiming in the arm64 VM, driven by quickloads of the VM QuickSave
# (one merc; read-only use, its md5 is checked). P1 and P2 join, P1 hands over to P2, Alt+L: the select made
# while loading is ignored, the owners are reset (no companion) and the holder P2 claims the merc; P2 hands
# over to P1, Alt+L again: P1 claims it. Hand-back and spectator rules need two mercs; tests/unit/coop_test.cpp.
# Uses a temporary controls.ini ([default] base.guide=coop:handover) in the VM game dir; an existing one
# is backed up and restored on any exit. Usage: tests/coop-owners.sh   (evidence: vm/evidence/coop-owners)
set -u
cd "$(dirname "$0")/.."
export LIMA_HOME=${LIMA_HOME:-$PWD/vm/lima}
vm() { limactl shell --workdir / ja2-arm64 bash -c "$1"; }
GD='$HOME/gamedata/JA2-Arulco-Revisited'
vm "[ ! -e $GD/controls.ini ] || cp -p $GD/controls.ini /tmp/controls.ini.bak || exit 1; rm -f /tmp/controls.ini.none; [ -e $GD/controls.ini ] || touch /tmp/controls.ini.none; printf '[default]\nbase.guide=coop:handover\n' > $GD/controls.ini" || { echo "controls.ini setup failed"; exit 2; }
restore() { vm "if [ -e /tmp/controls.ini.none ]; then rm -f $GD/controls.ini /tmp/controls.ini.none; else cp -p /tmp/controls.ini.bak $GD/controls.ini; fi" || echo "RESTORE OF controls.ini FAILED (backup: /tmp/controls.ini.bak in the VM)" >&2; }
trap restore EXIT; trap 'exit 130' INT TERM
Q="$GD/Profiles/UserProfile_JA2AR/SavedGames/QuickSave.sav"
before=$(vm "md5sum < $Q") || { echo "FAIL: no QuickSave in the VM"; exit 2; }
F="12000:pad:dpup,80,1;13000:pad:dpup,80,2;15000:pad:guide,80,1;17000:kdown:Left Alt;17300:key:l;17600:kup:Left Alt"
F="$F;24000:pad:guide,80,2;26000:kdown:Left Alt;26300:key:l;26600:kup:Left Alt"
RUN_ENV="JA2N_COOP=1 JA2N_VPAD=2 JA2N_AUTOLOAD=0" scripts/vm-run-scripted.sh arm64 coop-owners "$F" "" 36000 >/dev/null 2>&1
L=vm/evidence/coop-owners/run.log
[ "$(vm "md5sum < $Q")" = "$before" ] || { echo "FAIL: QuickSave changed"; exit 1; }
grep -q "pad [0-9]* joined as P1" "$L" && grep -q "pad [0-9]* joined as P2" "$L" || { echo "FAIL: the two pads did not join"; exit 1; }
got=$(grep -o 'coop: .*' "$L" | sed -n '/joined as P2/,$p' | grep -E 'claimed|belongs to|hand-over ->|owners reset' | sed 's/merc [0-9]*/merc N/' | head -6)
echo "$got"
want="coop: hand-over -> P2
coop: no SavedGames\\QuickSave.sav.coopmeta, owners reset
coop: P2 claimed merc N
coop: hand-over -> P1
coop: no SavedGames\\QuickSave.sav.coopmeta, owners reset
coop: P1 claimed merc N"
[ "$got" = "$want" ] && echo PASS || { echo "FAIL: expected"; echo "$want"; exit 1; }
