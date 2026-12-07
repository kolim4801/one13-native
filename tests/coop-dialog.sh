#!/usr/bin/env bash
# CO-15 (first case): scripted two-pad test of CO-7 dialog ownership in the arm64 VM.
# Two virtual pads join (P1, P2), the Alt+X quit box opens in tactical, P1's hand-over is refused and
# P2's press is locked out while it is open; after Escape closes it, P1's hand-over goes to P2.
# Uses a temporary controls.ini ([default] base.guide=coop:handover) in the VM game dir; an existing one
# is backed up and restored on any exit. Usage: tests/coop-dialog.sh   (evidence: vm/evidence/coop-dialog)
set -u
cd "$(dirname "$0")/.."
export LIMA_HOME=${LIMA_HOME:-$PWD/vm/lima}
vm() { limactl shell --workdir / ja2-arm64 bash -c "$1"; }
GD='$HOME/gamedata/JA2-Arulco-Revisited'
vm "[ ! -e $GD/controls.ini ] || cp -p $GD/controls.ini /tmp/controls.ini.bak || exit 1; rm -f /tmp/controls.ini.none; [ -e $GD/controls.ini ] || touch /tmp/controls.ini.none; printf '[default]\nbase.guide=coop:handover\n' > $GD/controls.ini" || { echo "controls.ini setup failed"; exit 2; }
restore() { vm "if [ -e /tmp/controls.ini.none ]; then rm -f $GD/controls.ini /tmp/controls.ini.none; else cp -p /tmp/controls.ini.bak $GD/controls.ini; fi" || echo "RESTORE OF controls.ini FAILED (backup: /tmp/controls.ini.bak in the VM)" >&2; }
trap restore EXIT; trap 'exit 130' INT TERM
F="$(cat tests/flows/newgame-to-tactical.txt);70000:pad:dpup,80,1;72000:pad:dpup,80,2;80000:kdown:Left Alt;80300:key:x;80600:kup:Left Alt"
F="$F;82000:pad:guide,80,1;83000:pad:dpup,80,2;84000:key:Escape;86000:pad:guide,80,1"
RUN_ENV="JA2N_SEED=1 JA2N_COOP=1 JA2N_VPAD=2" scripts/vm-run-scripted.sh arm64 coop-dialog "$F" "81500,87000" 90000 >/dev/null 2>&1
L=vm/evidence/coop-dialog/run.log
# co-op lines after P2 joined, without the feedback noise (badge/blip) and the dialog-opened line
got=$(grep -o 'coop: .*' "$L" | sed -n '/joined as P2/,$p' | grep -E 'refused|locked out|dialog closed|hand-over ->' | head -4)
echo "$got"
want="coop: hand-over refused, P1's dialog is open
coop: P2 locked out (holder P1)
coop: dialog closed (P1)
coop: hand-over -> P2"
grep -q "pad [0-9]* joined as P1" "$L" && grep -q "pad [0-9]* joined as P2" "$L" || { echo "FAIL: the two pads did not join"; exit 1; }
[ "$got" = "$want" ] && echo PASS || { echo "FAIL: expected"; echo "$want"; exit 1; }
