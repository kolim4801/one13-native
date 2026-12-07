#!/usr/bin/env bash
# S-3 save-layout oracle (DECISIONS D-023). Dumps clang record layouts of the structs in
# tests/layout/layout_probe.cpp for three ABIs and compares them against the Windows one:
#   msvc32  = i686-pc-windows-msvc  (ABI of the r7609 ja2.exe; ground truth for Windows saves)
#   arm64   = aarch64-linux-gnu     (ja2-arm64 VM)
#   x86_64  = x86_64-linux-gnu      (amd64 chroot inside ja2-arm64)
# No Windows toolchain or SDK is used; clang only lays out our own headers.
# Output: tests/layout/layouts-<abi>.txt (committed; text only) and a report on stdout.
# Usage: tools/layout-oracle.sh            (needs ja2-arm64 running)
set -uo pipefail
source "$(dirname "$0")/../scripts/vm-env.sh"
out="$REPO_ROOT/tests/layout"
vmhome=$(limactl shell --workdir / ja2-arm64 printenv HOME)
limactl shell --workdir / ja2-arm64 bash -c "mkdir -p ~/ja2 && rsync -a --delete --exclude vm/ --exclude '/build*/' --exclude .git/ '$REPO_ROOT/' ~/ja2/" || exit 10
# probe compile; \$S = synced source in the VM home (visible in the chroot too)
probe='S=$HOME/ja2/src; set -f; clang++ "$@" -std=gnu++14 -fsigned-char -fms-extensions -D__debugbreak=ja2n_debugbreak -w -fsyntax-only -Xclang -fdump-record-layouts -DCINTERFACE -DENGLISH -DJA2 -DJA2_NATIVE -DJA2_NO_MULTIPLAYER -DNDEBUG -DUSE_VFS -DVFS_STATIC -DVFS_WITH_7ZIP -DVFS_WITH_SLF -DXML_STATIC -I$S/platform/include -I$S/platform -I$S/. -I$S/Utils -I$S/TileEngine -I$S/TacticalAI -I$S/ModularizedTacticalAI -I$S/Tactical -I$S/Strategic "-I$S/Standard Gaming Platform" -I$S/Res -I$S/lua -I$S/Laptop -I$S/Multiplayer -I$S/Editor -I$S/ext/VFS/include -I$S/ext/libpng -I$S/ext/zlib -I/usr/include/lua5.1 -include $S/platform/ja2_compat.h $S/../tests/layout/layout_probe.cpp'
# Save structs defined inside a .cpp (JA2N_SAVE_STRUCTS_IN_CPP in the probe): one wrapper file per struct that
# #includes the .cpp and instantiates the same ja2n_wrap_<T> probe. Their dumps are appended to the raw output.
incpp='SaveLoadGame.cpp|GENERAL_SAVE_INFO Tactical/Air Raid.cpp|AIR_RAID_SAVE_STRUCT Tactical/TeamTurns.cpp|TEAM_TURN_SAVE_STRUCT Utils/message.cpp|StringSaveStruct'
limactl shell --workdir / ja2-arm64 bash -c 'g=$HOME/ja2/tests/layout/gen; mkdir -p "$g"; IFS=" "; for e in $1; do f=${e%%|*}; t=${e##*|}; f=${f//\%/ }; printf "#include \"%s\"\nstruct ja2n_wrap_%s { %s v; }; extern const unsigned int ja2n_sizeof_%s = sizeof(ja2n_wrap_%s);\n" "$HOME/ja2/src/$f" "$t" "$t" "$t" "$t" > "$g/$t.cpp"; done' _ "${incpp// Tactical\/Air Raid/ Tactical/Air%Raid}" || exit 11
probe_cpp=${probe%' $S/../tests/layout/layout_probe.cpp'}' $S/../tests/layout/gen/$T.cpp'
limactl shell --workdir / ja2-arm64 bash -c "$probe" _ > "$REPO_ROOT/vm/logs/layout-raw-arm64.txt" 2> "$REPO_ROOT/vm/logs/layout-arm64.err"; echo "arm64 rc=$?"
for e in GENERAL_SAVE_INFO AIR_RAID_SAVE_STRUCT TEAM_TURN_SAVE_STRUCT StringSaveStruct; do limactl shell --workdir / ja2-arm64 bash -c "T=$e; $probe_cpp" _ >> "$REPO_ROOT/vm/logs/layout-raw-arm64.txt" 2>> "$REPO_ROOT/vm/logs/layout-arm64.err"; echo "arm64 $e rc=$?"; done
"$REPO_ROOT/scripts/amd64-chroot.sh" bash -c "$probe" _ > "$REPO_ROOT/vm/logs/layout-raw-x86_64.txt" 2> "$REPO_ROOT/vm/logs/layout-x86_64.err"; echo "x86_64 rc=$?"
for e in GENERAL_SAVE_INFO AIR_RAID_SAVE_STRUCT TEAM_TURN_SAVE_STRUCT StringSaveStruct; do "$REPO_ROOT/scripts/amd64-chroot.sh" bash -c "T=$e; $probe_cpp" _ >> "$REPO_ROOT/vm/logs/layout-raw-x86_64.txt" 2>> "$REPO_ROOT/vm/logs/layout-x86_64.err"; echo "x86_64 $e rc=$?"; done
# Windows ABI: Linux system headers, but MSVC record layout and 4-byte pointers.
"$REPO_ROOT/scripts/amd64-chroot.sh" bash -c "$probe" _ --target=i686-pc-windows-msvc -fms-compatibility-version=19 \
  -U_WIN32 -U_WIN64 -U_MSC_VER -D__linux__ -D__unix__ -Dlinux \
  -isystem "$vmhome/ja2/tests/layout/sysinc" -isystem /usr/include/c++/13 -isystem /usr/include/x86_64-linux-gnu/c++/13 -isystem /usr/include/x86_64-linux-gnu -isystem /usr/include \
  > "$REPO_ROOT/vm/logs/layout-raw-msvc32.txt" 2> "$REPO_ROOT/vm/logs/layout-msvc32.err"; echo "msvc32 rc=$?"
for e in GENERAL_SAVE_INFO AIR_RAID_SAVE_STRUCT TEAM_TURN_SAVE_STRUCT StringSaveStruct; do
"$REPO_ROOT/scripts/amd64-chroot.sh" bash -c "T=$e; $probe_cpp" _ --target=i686-pc-windows-msvc -fms-compatibility-version=19 \
  -U_WIN32 -U_WIN64 -U_MSC_VER -D__linux__ -D__unix__ -Dlinux \
  -isystem "$vmhome/ja2/tests/layout/sysinc" -isystem /usr/include/c++/13 -isystem /usr/include/x86_64-linux-gnu/c++/13 -isystem /usr/include/x86_64-linux-gnu -isystem /usr/include \
  >> "$REPO_ROOT/vm/logs/layout-raw-msvc32.txt" 2>> "$REPO_ROOT/vm/logs/layout-msvc32.err"; echo "msvc32 $e rc=$?"
done
python3 "$REPO_ROOT/tools/layout-compare.py" "$REPO_ROOT/tests/layout/layout_probe.cpp" "$REPO_ROOT/vm/logs" "$out"
