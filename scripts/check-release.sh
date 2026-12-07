#!/bin/sh
# Public-release readiness check (docs/compliance-checklist.md A-C, LEGAL.md). Read-only; publishes nothing.
# Usage: scripts/check-release.sh [--no-history]
#   JA2N_PRIVATE_PATTERNS=FILE  extra grep -E patterns, one per line (user names, host names, ids). Keep that
#                               file OUTSIDE the repository: the patterns themselves are personal data.
# Exit 0: no blocker found (warnings may remain), 1: blockers found, 2: usage.
set -u
cd "$(dirname "$0")/.." || exit 1
hist=1
case "${1:-}" in --no-history) hist=0 ;; '') ;; -h|--help) sed -n '2,6p' "$0"; exit 0 ;; *) echo "unknown option: $1" >&2; exit 2 ;; esac
git rev-parse --git-dir >/dev/null 2>&1 || { echo "not a git checkout" >&2; exit 2; }
fail=0 warn=0
bad() { echo "BLOCKER: $*"; fail=$((fail + 1)); }
wrn() { echo "warning: $*"; warn=$((warn + 1)); }
ok() { echo "ok: $*"; }
tmp=$(mktemp -d "${TMPDIR:-/tmp}/ja2n-check.XXXXXX") || exit 1
trap 'rm -rf "$tmp"' EXIT INT TERM
git ls-files >"$tmp/files"

# A1/A2: purge list (working tree and, unless --no-history, every commit reachable from any ref)
grep -v '^#' docs/purge-list.txt | sed 's/[[:space:]]*$//' | grep . >"$tmp/purge"
n=0
while IFS= read -r p; do
  case "$p" in */) grep -F -- "$p" "$tmp/files" | grep -q "^$p" && { bad "purge-list directory in tree: $p"; n=$((n + 1)); } ;;
                *) grep -qxF -- "$p" "$tmp/files" && { bad "purge-list path in tree: $p"; n=$((n + 1)); } ;; esac
done <"$tmp/purge"
[ $n = 0 ] && ok "no purge-list path in the working tree ($(wc -l <"$tmp/purge" | tr -d ' ') entries)"
if [ $hist = 1 ]; then
  git log -m --all --name-only --format= >"$tmp/history-paths" && sort -u "$tmp/history-paths" >"$tmp/hist" || exit 1
  if grep -F -f "$tmp/purge" "$tmp/hist" >"$tmp/hhit"; then bad "purge-list paths in history ($(wc -l <"$tmp/hhit" | tr -d ' ')), e.g. $(head -1 "$tmp/hhit")"
  else ok "no purge-list path anywhere in the history"; fi
fi

# A3/A4: binaries and game/mod data
BINX='\.(lib|dll|so|exe|pdb|idb|aps|obj|o|a|dylib|pyc|qcow2|iso|img)$|\.so\.[0-9]'
DATX='\.(slf|sti|smk|bik|wav|ogg|mp3|pcx|jsd|edt|dat|ico|png|bmp|jpg|jpeg|tga|ttf|otf|sav|7z|zip|rar|exe|bin|tar|gz|tgz|xz|bz2|zst)$'
if grep -iE "$BINX" "$tmp/files" >"$tmp/bin"; then bad "binary files tracked: $(tr '\n' ' ' <"$tmp/bin")"; else ok "no binaries tracked"; fi
if grep -iE "$DATX" "$tmp/files" | grep -vE "^installer/custom_imp_faces/IMPFaces/.*\.sti$|^installer/vim1s/cover\.png$" >"$tmp/data"; then
  bad "game/mod data or artwork extensions tracked: $(tr '\n' ' ' <"$tmp/data")"
else ok "no game/mod data or artwork file types tracked"; fi
if [ $hist = 1 ] && grep -iE "$BINX|$DATX" "$tmp/hist" | grep -vxF -f "$tmp/purge" | grep -vE '^installer/custom_imp_faces/IMPFaces/.*\.sti$|^installer/vim1s/cover\.png$' >"$tmp/hdata"; then
  bad "binary, data or archive file types in history: $(head -3 "$tmp/hdata" | tr '\n' ' ')"
fi
big=$(git ls-tree -r -l HEAD | awk -F '\t' '{split($1, a, " "); if (a[4] + 0 > 2000000) print $2}')
[ -n "$big" ] && wrn "files over 2 MB (check they are ours): $big"
for g in '*.slf' '*.SLF' '*.sti' '*.wav' '*.ogg' '*.smk' '*.bik' 'gamedata/'; do
  grep -qxF -- "$g" .gitignore || wrn ".gitignore does not list $g"
done

# A5: GPL code in source files (LGPL is fine, see LICENSES.md; docs such as zlib's FAQ only mention the GPL)
git grep -lIiE 'General Public License|SPDX-License-Identifier:.*GPL' -- 'src/*.c' 'src/*.cpp' 'src/*.cc' 'src/*.cxx' 'src/*.h' 'src/*.H' 'src/*.hpp' 'src/*.inl' | while IFS= read -r f; do
  grep -iqE '(Lesser|Library)[[:space:]]+General Public|LGPL' "$f" || echo "$f"
done >"$tmp/gpl"
if [ -s "$tmp/gpl" ]; then bad "GPL text in: $(tr '\n' ' ' <"$tmp/gpl")"; else ok "no GPL-only files under src/"; fi

# A6: personal data and secrets (generic patterns + optional private pattern file)
pat='(/Users/[A-Za-z][A-Za-z0-9._-]+|/home/[A-Za-z][A-Za-z0-9._-]+|ghp_[A-Za-z0-9]{20,}|github_pat_[A-Za-z0-9_]{20,}|AKIA[0-9A-Z]{16}|-----BEGIN [A-Z ]*PRIVATE KEY|(^|[^0-9.])(192\.168\.[0-9]{1,3}\.[0-9]{1,3}|10\.[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}|172\.(1[6-9]|2[0-9]|3[01])\.[0-9]{1,3}\.[0-9]{1,3})([^0-9.]|$))'
git grep -nIE "$pat" -- . ':!scripts/check-release.sh' >"$tmp/pii"
case $? in
  0) bad "personal paths, private IPs or secrets: $(cut -c1-160 "$tmp/pii" | head -5 | tr '\n' ' ')" ;;
  1) ok "no personal paths, private IPs or secrets in the tree (generic patterns)" ;;
  *) bad "git grep failed during the generic pattern check" ;;
esac
if [ $hist = 1 ]; then
  git log -m --all -p --format= -- . ':!scripts/check-release.sh' >"$tmp/patches" || exit 1
  git log --all --format='%an %ae %cn %ce %B' >"$tmp/messages" || exit 1
  grep -qE "$pat" "$tmp/patches"
  case $? in
    0) bad "personal paths, private IPs or secrets in the history (publish a fresh or filtered history, docs/compliance-checklist.md A)" ;;
    1) ok "no personal paths, private IPs or secrets in the history (generic patterns)" ;;
    *) bad "grep failed during the generic history pattern check" ;;
  esac
  grep -qE "$pat" "$tmp/messages"
  case $? in
    0) bad "personal paths, private IPs or secrets in commit messages or authors" ;;
    1) ;;
    *) bad "grep failed during the generic commit message pattern check" ;;
  esac
fi
if [ -n "${JA2N_PRIVATE_PATTERNS:-}" ]; then
  if [ -r "$JA2N_PRIVATE_PATTERNS" ]; then
    sed '/^#/d; s/[[:space:]]*$//; /^$/d' <"$JA2N_PRIVATE_PATTERNS" >"$tmp/privpat" || exit 1
    [ -s "$tmp/privpat" ] || { echo "JA2N_PRIVATE_PATTERNS has no patterns" >&2; exit 2; }
    grep -E -f "$tmp/privpat" /dev/null >/dev/null
    [ "$?" = 1 ] || { echo "invalid JA2N_PRIVATE_PATTERNS regex file" >&2; exit 1; }
    git grep -nIiE -f "$tmp/privpat" -- . >"$tmp/priv"
    case $? in
      0) bad "private patterns in the tree: $(wc -l <"$tmp/priv" | tr -d ' ') lines, e.g. $(head -1 "$tmp/priv" | cut -d: -f1-2)" ;;
      1) ok "no private pattern in the tree" ;;
      *) bad "git grep failed during the private pattern check" ;;
    esac
    if [ $hist = 1 ]; then
      grep -qiE -f "$tmp/privpat" "$tmp/messages"
      case $? in
        0) wrn "private pattern in commit authors or messages (rewrite or accept before publishing)" ;;
        1) ;;
        *) bad "grep failed during the private commit message pattern check" ;;
      esac
      git log -m --all -p --format= >"$tmp/patches" || exit 1
      grep -qiE -f "$tmp/privpat" "$tmp/patches"
      case $? in
        0) bad "private pattern in the history of some file (git log -m --all -p)" ;;
        1) ;;
        *) bad "grep failed during the private history pattern check" ;;
      esac
    fi
  else echo "cannot read JA2N_PRIVATE_PATTERNS=$JA2N_PRIVATE_PATTERNS" >&2; exit 2; fi
else wrn "JA2N_PRIVATE_PATTERNS not set: user/host names were not checked"; fi

# B/C: licence files, notices, disclaimer, naming
for f in LICENSE LICENSES.md LEGAL.md README.md src/ext/VFS/COPYING src/ext/libpng/LICENSE; do
  [ -s "$f" ] || bad "missing $f"
done
if [ -s LICENSE ]; then
  grep -q 'Strategy First Inc. Source Code License Agreement' LICENSE && grep -q 'verbatim copy of this License' LICENSE \
    && ok "LICENSE is the SFI-SCLA text" || bad "LICENSE is not the SFI-SCLA text"
fi
head -20 README.md | grep -q 'unofficial, non-commercial fan project' && ok "disclaimer at the top of README.md" || bad "README.md has no disclaimer in its first 20 lines (LEGAL.md section 4)"
grep -qi 'unofficial, non-commercial' src/platform/ja2_main_posix.cpp && ok "--version prints the disclaimer" || bad "--version does not print the disclaimer"
grep -q 'unofficial, non-commercial' installer/lib/ja2n_install.py && grep -q 'SFI Source Code License Agreement' installer/lib/ja2n_install.py \
  && ok "installer prints the disclaimer" || bad "installer does not print the full disclaimer (LEGAL.md section 4)"
# SFI-SCLA clause 4: modified upstream files carry a dated change notice
base=5a3452d
if git cat-file -e "$base^{commit}" 2>/dev/null; then
  # Compare against a base index so staged removals cannot hide working-tree files.
  GIT_INDEX_FILE="$tmp/base-index" git read-tree "$base" || exit 1
  for tree in HEAD worktree; do
    if [ "$tree" = HEAD ]; then
      git -c core.quotePath=false diff --no-renames --name-only --diff-filter=M "$base" HEAD -- src ':!src/platform' >"$tmp/mod" || exit 1
    else
      GIT_INDEX_FILE="$tmp/base-index" git -c core.quotePath=false diff --no-renames --name-only --diff-filter=M "$base" -- src ':!src/platform' >"$tmp/mod" || exit 1
    fi
    : >"$tmp/nonote"
    while IFS= read -r f; do
      blob=$f
      if [ "$tree" = HEAD ]; then
        blob=$tmp/blob
        git show "HEAD:$f" >"$blob" || exit 1
      fi
      head -3 "$blob" | grep -q 'Modified 20[0-9][0-9]-[0-9][0-9]-[0-9][0-9]' || printf '%s\n' "$f" >>"$tmp/nonote"
    done <"$tmp/mod"
    if [ -s "$tmp/nonote" ]; then bad "$tree: modified upstream files without a dated change notice: $(wc -l <"$tmp/nonote" | tr -d ' '), e.g. $(head -3 "$tmp/nonote" | tr '\n' ' ')"
    else ok "$tree: all $(wc -l <"$tmp/mod" | tr -d ' ') modified upstream files carry a dated change notice"; fi
  done
else wrn "upstream import commit $base not found: change notices not checked"; fi
name=$(git config --get remote.origin.url 2>/dev/null | sed 's#.*/##; s#\.git$##')
case "$(printf %s "$name" | tr 'A-Z' 'a-z')" in *ja2*|*jagged*) wrn "repository name '$name' contains the trademark abbreviation (LEGAL Q3a: rename before launch)" ;; esac
if [ -f docs/compliance-checklist.md ]; then
  grep -n '\[ \]' docs/compliance-checklist.md >/dev/null && wrn "docs/compliance-checklist.md still has $(grep -c '\[ \]' docs/compliance-checklist.md) unticked items (incl. open questions in LEGAL.md section 7)"
fi

echo "check-release: $fail blocker(s), $warn warning(s)"
[ $fail = 0 ]
