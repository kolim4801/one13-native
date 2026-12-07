#!/bin/sh
# Usage: scripts/export-public-source.sh --out DIR [--ref REF] [--verify]
# Export a clean single-commit public source snapshot from REF (default HEAD)
# via git archive, without touching or rewriting this repository's history.
set -eu

usage() { sed -n '2,4s/^# //p' "$0"; }
die() { printf '%s\n' "$*" >&2; exit 1; }

out=
ref=HEAD
verify=0
while [ "$#" -gt 0 ]; do
  case "$1" in
    --out) [ "$#" -ge 2 ] || die '--out requires a directory'; out=$2; shift ;;
    --ref) [ "$#" -ge 2 ] || die '--ref requires a ref'; ref=$2; shift ;;
    --verify) verify=1 ;;
    -h|--help) usage; exit 0 ;;
    *) die "unknown option: $1" ;;
  esac
  shift
done

[ -n "$out" ] || die '--out requires a non-empty directory path'
[ -n "$ref" ] || die '--ref requires a non-empty ref'
git rev-parse --verify --end-of-options "${ref}^{tree}" >/dev/null 2>&1 || die "invalid ref: $ref"
case "$out" in /*) ;; *) out="./$out" ;; esac
if [ -e "$out" ] || [ -L "$out" ]; then
  [ -d "$out" ] && [ -r "$out" ] && [ -x "$out" ] || die "output must be an accessible directory: $out"
  for entry in "$out"/* "$out"/.[!.]* "$out"/..?*; do
    if [ -e "$entry" ] || [ -L "$entry" ]; then
      die "output directory is not empty: $out"
    fi
  done
fi

mkdir -p "$out"
git archive --format=tar "$ref" | tar -xf - -C "$out"
# Keep internal planning and VM/test harnesses out of the public snapshot.
(
  cd "$out"
  rm -rf -- AGENTS.md CLAUDE.md HANDOVER.md BACKLOG.md DECISIONS.md ROADMAP.md \
    docs/PLAN.md docs/vim1s.md docs/vm-setup.md docs/settings-inventory.md \
    docs/compliance-checklist.md docs/plan docs/outreach \
    scripts/vm-*.sh scripts/amd64-chroot.sh \
    tests/coop-imp*.sh tests/ngplus-*.sh tests/flows tests/aimnas-bigmap \
    tests/ub-sector-audit tests/unified-item-pool
)
git -C "$out" init -q
git -C "$out" symbolic-ref HEAD refs/heads/main
git -C "$out" add -f -A
GIT_AUTHOR_NAME='one13-native Contributors' GIT_AUTHOR_EMAIL='noreply@goodoldgames.dev' \
GIT_COMMITTER_NAME='one13-native Contributors' GIT_COMMITTER_EMAIL='noreply@goodoldgames.dev' \
  git -C "$out" commit -q -m 'Initial public source import'

if [ "$verify" = 1 ]; then
  (cd "$out" && sh scripts/check-release.sh)
fi
