#!/bin/sh
# Build and run all unit tests (no game data needed). Usage: tests/unit/run.sh [outdir]  (default build/unit)
# Used by CI (.github/workflows/build.yml) and by hand on Linux. Exit = number of failed tests.
#
# Cross-arch test runs (M5b): set JA2N_RUNNER to build the tests with the Debian aarch64 cross
# toolchain and execute them under qemu-user. pkg-config is then pointed at the local arm64 sysroot
# (created by scripts/build-cross-aarch64.sh --prepare-deps-only), so pad_map_test/sound_test link
# the sysroot SDL2 and run with LD_LIBRARY_PATH on it (same env as the cross-build script):
#   JA2N_RUNNER="qemu-aarch64 -L build/cross/aarch64-sysroot -L /usr/aarch64-linux-gnu" \
#     tests/unit/run.sh build/unit-aarch64
# CXX/CC can still be overridden (e.g. another triplet); JA2N_SYSROOT moves the sysroot
# (default build/cross/aarch64-sysroot). Without JA2N_RUNNER everything runs natively as before.
#
# Static board mode (P-9b): set JA2N_BOARD=1 to build ALL tests as fully static aarch64
# binaries (same pattern as scripts/build-vim1s-static.sh: cross toolchain + -static + the
# MINIMAL static SDL2 prefix for pad_map_test/sound_test — dummy video/audio + dummy/virtual
# joystick, hermetic PKG_CONFIG_LIBDIR; lua5.1/expat .a from the M5 sysroot are NOT needed
# here — no unit-test link line references them) and run them NATIVELY on the live VIM1S via
# board-cp/board-ssh (RAM overlay /root/ja2n/unit, cleanup trap; never /dev/mtd*/mmcblk*boot*):
#   JA2N_BOARD=1 tests/unit/run.sh build/unit-vim1s
# Needs the SDL2 prefix once: scripts/build-vim1s-static.sh --sdl-only; JA2N_SDL_PREFIX moves it.
set -u
cd "$(dirname "$0")/../.."
out=${1:-build/unit}; mkdir -p "$out"
fail=0

# ---- M5b: optional cross-compile + qemu-user runner env; P-9b: static board build ----
runner=${JA2N_RUNNER:-}
board=${JA2N_BOARD:-}
names=''
if [ -n "$board" ]; then
  # P-9b: fully static aarch64 tests for the live VIM1S (musl Buildroot, no glibc/SDL2 — a static
  # ELF needs no dynamic loader). Only the minimal static SDL2 prefix is referenced via a hermetic
  # PKG_CONFIG_LIBDIR (dummy drivers only — pad_map_test/sound_test pass SDL_*_DRIVER=dummy on the
  # board); the tests never link lua/expat, so no sysroot libs are needed: the cross toolchain
  # provides libc/libstdc++/libgcc (-static). End-of-line libs mirror the game link's
  # CMAKE_CXX_STANDARD_LIBRARIES.
  sdlpfx=${JA2N_SDL_PREFIX:-build/vim1s/sdl2-static}
  [ -e "$sdlpfx/lib/libSDL2.a" ] || { echo "JA2N_BOARD set but minimal static SDL2 missing: $sdlpfx/lib/libSDL2.a (run scripts/build-vim1s-static.sh --sdl-only)" >&2; exit 3; }
  CXX=${CXX:-aarch64-linux-gnu-g++}; CC=${CC:-aarch64-linux-gnu-gcc}
  unset PKG_CONFIG_PATH
  export PKG_CONFIG_LIBDIR="$PWD/$sdlpfx/lib/pkgconfig"
  cross_inc=''; cross_ld='-static -lm -lpthread -ldl'; run_libs=''
elif [ -n "$runner" ]; then
  sysroot=${JA2N_SYSROOT:-build/cross/aarch64-sysroot}
  [ -e "$sysroot/.ja2n-sysroot-ok" ] || { echo "JA2N_RUNNER set but sysroot $sysroot not prepared (run scripts/build-cross-aarch64.sh --prepare-deps-only)" >&2; exit 3; }
  CXX=${CXX:-aarch64-linux-gnu-g++}; CC=${CC:-aarch64-linux-gnu-gcc}
  # pkg-config resolves SDL2 from the arm64 sysroot only (same env as scripts/build-cross-aarch64.sh)
  export PKG_CONFIG_SYSROOT_DIR="$PWD/$sysroot"
  export PKG_CONFIG_LIBDIR="$PWD/$sysroot/usr/lib/aarch64-linux-gnu/pkgconfig:$PWD/$sysroot/usr/share/pkgconfig:$PWD/$sysroot/usr/lib/pkgconfig"
  # Debian multiarch include dir (SDL2/_real_SDL_config.h). Link closure: SDL2's DT_NEEDED deps
  # (X11/drm/wayland/alsa/gbm/pulse) live in the sysroot lib dir, pulsecommon only in the private
  # dir — -L does not resolve transitive NEEDED, so pass both as -rpath-link (like the CMake build
  # passes -rpath). Runtime resolution stays with LD_LIBRARY_PATH below.
  cross_inc="-isystem $PWD/$sysroot/usr/include/aarch64-linux-gnu"
  sysroot_lib="$PWD/$sysroot/usr/lib/aarch64-linux-gnu"
  pulse_priv="$sysroot_lib/pulseaudio"
  cross_ld="-Wl,-rpath-link,$sysroot_lib"
  [ -d "$pulse_priv" ] && cross_ld="$cross_ld -Wl,-rpath-link,$pulse_priv"
  run_libs="$sysroot_lib:$PWD/$sysroot/usr/lib:$PWD/$sysroot/lib/aarch64-linux-gnu"
  [ -d "$pulse_priv" ] && run_libs="$run_libs:$pulse_priv"
  run_libs="$run_libs:/usr/aarch64-linux-gnu/lib"
else
  CXX=${CXX:-c++}; CC=${CC:-cc}; cross_inc=''; cross_ld=''; run_libs=''
fi

run_test() { # run_test <binary> — natively, or via $runner (qemu-user) with sysroot LD_LIBRARY_PATH
  if [ -n "$runner" ]; then LD_LIBRARY_PATH="$run_libs" $runner "$1"; else "$1"; fi
}
t() { # t <name> <std> <sources...> -- <extra flags>
  name=$1 std=$2; shift 2
  compiler=$CXX
  if [ "$std" = c11 ]; then compiler=$CC; fi
  if $compiler -std=$std -O1 $cross_inc -I src/platform "$@" $cross_ld -o "$out/$name" 2>"$out/$name.build.log"; then
    if [ -n "$board" ]; then echo "BUILT $name (static aarch64)"; names="$names $name"
    elif run_test "$out/$name" >"$out/$name.log" 2>&1; then echo "PASS $name"; else echo "FAIL $name (see $out/$name.log)"; fail=$((fail + 1)); fi
  else echo "FAIL $name (build, see $out/$name.build.log)"; fail=$((fail + 1)); fi
}
t coop_test c++17 tests/unit/coop_test.cpp src/platform/coop.cpp
t hud_terrain_test c11 tests/unit/hud_terrain_test.c src/platform/hud_terrain.c
t tracona_sector_names_test c11 -Wall -Wextra -Werror tests/unit/tracona_sector_names_test.c src/platform/tracona_sector_names.c
t campaign_map_test c11 -Wall -Wextra -Werror -DJA2_JSON_PARSE_ONLY -Iinstaller/c tests/unit/campaign_map_test.c src/platform/campaign_map_data.c installer/c/ja2c_json.c
t hud_art_test c11 tests/unit/hud_art_test.c src/platform/hud_art.c
t side_fields_test c11 -Wall -Wextra -Werror tests/unit/side_fields_test.c src/platform/side_fields.c
t hud_cover_test c11 -Wall -Wextra -Werror tests/unit/hud_cover_test.c src/platform/hud_cover.c
t strategy_actions_test c11 tests/unit/strategy_actions_test.c src/platform/strategy_actions.c
t tactical_actions_test c11 -Wall -Wextra -Werror tests/unit/tactical_actions_test.c src/platform/tactical_actions.c
t tactical_field_test c11 -Wall -Wextra -Werror tests/unit/tactical_field_test.c src/platform/tactical_field.c
t tactical_aid_test c11 -Wall -Wextra -Werror tests/unit/tactical_aid_test.c src/platform/tactical_aid.c
t hud_log_test c11 -Wall -Wextra -Werror tests/unit/hud_log_test.c src/platform/hud_log.c
t tactical_roster_test c11 -Wall -Wextra -Werror tests/unit/tactical_roster_test.c src/platform/tactical_roster.c
t etrle_walk_test c++14 tests/unit/etrle_walk_test.cpp
# P-2a: keep explicit malloc/calloc/realloc calls intact and wrap only the profile clock.
profile_flags='-fno-builtin-malloc -fno-builtin-calloc -fno-builtin-realloc -Wl,--wrap=clock_gettime -pthread -ldl'
if [ -z "$board" ]; then
  t profile_test c++17 tests/unit/profile_test.cpp src/platform/ja2n_profile.cpp $profile_flags
fi
t profile_no_malloc_count_test c++17 tests/unit/profile_test.cpp src/platform/ja2n_profile.cpp $profile_flags -DJA2N_NO_MALLOC_COUNT
# Windows parity (2026-11-15): MSVC-CRT-compatible generator, canonical sequence gate
t random_test c++17 -I "src/Standard Gaming Platform" tests/unit/random_test.cpp "src/Standard Gaming Platform/ja2_msvc_rand.cpp"
# Differential gate for the native C ports of the vobject_blitters __asm blocks (same defines
# and include closure as the ja2_SGP target, CMakeLists JA2_DEFS/JA2_INCLUDES)
BLIT_FLAGS="-DJA2 -DENGLISH -DCINTERFACE -DXML_STATIC -DVFS_STATIC -DVFS_WITH_SLF -DVFS_WITH_7ZIP -DUSE_VFS -DNDEBUG -DJA2_NATIVE -DJA2_NO_MULTIPLAYER -I src/platform/include -I src/platform -I src -I src/Utils -I src/TileEngine -I src/TacticalAI -I src/ModularizedTacticalAI -I src/Tactical -I src/Strategic -I src/Res -I src/lua -I src/Laptop -I src/Multiplayer -I src/Editor -I src/ext/VFS/include -I src/ext/libpng -I src/ext/zlib"
# shellcheck disable=SC2086
t blit_test gnu++14 -include src/platform/ja2_compat.h -I "src/Standard Gaming Platform" $BLIT_FLAGS tests/unit/blit_test.cpp "src/Standard Gaming Platform/vobject_blitters.cpp"
# A-D1f-5: differential gate for the renderworld z-strip blitter ports — the five functions
# live in their own TU (extracted from renderworld.cpp) and link vobject_blitters for ClippingRect
# shellcheck disable=SC2086
t zstrip_test gnu++14 -include src/platform/ja2_compat.h -I "src/Standard Gaming Platform" $BLIT_FLAGS tests/unit/zstrip_test.cpp src/TileEngine/renderworld_zblitters.cpp "src/Standard Gaming Platform/vobject_blitters.cpp"
# E-2a: link only the production merc route I/O, mirror and path-list helpers.
# shellcheck disable=SC2086
t path_disk_test gnu++14 -w -ffunction-sections -fdata-sections -Wl,--gc-sections \
  -include src/platform/ja2_compat.h -I "src/Standard Gaming Platform" $BLIT_FLAGS \
  tests/unit/path_disk_test.cpp src/SaveLoadGame.cpp src/platform/save_disk_mirrors.cpp "src/Strategic/Strategic Pathing.cpp"
# Link the kitchen classifier directly, discarding the rest of the tactical engine.
# shellcheck disable=SC2086
t food_backgrounds_test gnu++14 -w -ffunction-sections -fdata-sections -Wl,--gc-sections \
  -include src/platform/ja2_compat.h -I "src/Standard Gaming Platform" $BLIT_FLAGS \
  tests/unit/food_backgrounds_test.cpp src/Tactical/Food.cpp
t lang_test c++17 tests/unit/lang_test.cpp src/platform/ja2n_lang.cpp src/platform/ja2n_sha256.cpp src/platform/path_ci.cpp
# H-2 follow-up: [Native] scale=/filter= -> JA2N_SCALE/JA2N_SCALE_QUALITY seeds (header-only, env wins)
t scale_ini_test c++17 tests/unit/scale_ini_test.cpp
# H-14/D-040d: Unicode name/text-field gates (SDL_TEXTINPUT -> WM_CHAR fold -> gate logic), headless spy
t unichar_test c++17 tests/unit/unichar_test.cpp src/platform/ja2n_unichar.cpp
# H-14-Vis-F1: SLF dir-table parse gate — on-disk strides (v1 276 / v2.0 280, byte-packed) against
# the REAL CSLFLibrary mount incl. read round-trip; links the bfVFS core subset the SLF reader
# pulls in (no 7z, no SDL; the old unpacked structs padded to 280/284 and desynced the tables)
VFS_CORE="src/ext/VFS/src/Core/Location/vfs_uncompressed_lib_base.cpp src/ext/VFS/src/Core/Location/vfs_lib_dir.cpp src/ext/VFS/src/Core/Location/vfs_directory_tree.cpp src/ext/VFS/src/Core/File/vfs_dir_file.cpp src/ext/VFS/src/Core/File/vfs_lib_file.cpp src/ext/VFS/src/Core/File/vfs_file.cpp src/ext/VFS/src/Core/vfs_path.cpp src/ext/VFS/src/Core/vfs_string.cpp src/ext/VFS/src/Core/vfs_file_raii.cpp src/ext/VFS/src/Core/vfs_debug.cpp src/ext/VFS/src/Core/vfs_os_functions.cpp src/ext/VFS/src/Core/vfs_types.cpp src/ext/VFS/src/Core/vfs.cpp src/ext/VFS/src/Core/vfs_vfile.cpp src/ext/VFS/src/Core/vfs_vloc.cpp src/ext/VFS/src/Core/vfs_profile.cpp src/ext/VFS/src/Tools/vfs_tools.cpp src/ext/VFS/src/Tools/vfs_parser_tools.cpp src/ext/VFS/src/Tools/vfs_log.cpp src/ext/VFS/src/Core/Interface/vfs_interface_members.cpp src/ext/VFS/src/Tools/vfs_allocator.cpp src/ext/VFS/src/Aspects/vfs_logging.cpp src/ext/VFS/src/Aspects/vfs_settings.cpp src/ext/VFS/src/Aspects/vfs_synchronization.cpp src/platform/path_ci.cpp"
# shellcheck disable=SC2086
t slf_test c++17 -w -DVFS_WITH_SLF -I src/ext/VFS/include -I src/ext/VFS/ext/utfcpp/source -I src/platform tests/unit/slf_test.cpp src/ext/VFS/src/Ext/slf/vfs_slf_library.cpp $VFS_CORE
t ngplus_test c++17 tests/unit/ngplus_test.cpp src/platform/ngplus.cpp
t field_web_test c11 -Wall -Wextra -Werror -I src/Laptop tests/unit/field_web_test.c
for lang in ENGLISH GERMAN FRENCH POLISH RUSSIAN; do
  t "field_web_ambient_replies_$lang" c++17 -Wall -Wextra -Werror -D"$lang" -I src/Laptop tests/unit/field_web_ambient_replies_test.cpp
  t "field_web_daily_catalog_$lang" c++17 -Wall -Wextra -Werror -Wno-missing-braces -D"$lang" -I src/Laptop tests/unit/field_web_daily_catalog_test.cpp
done
t field_web_conduct_test c11 -Wall -Wextra -Werror -I src/Laptop tests/unit/field_web_conduct_test.c
t email_reply_signature_test c11 -Wall -Wextra -Werror -I src/Laptop tests/unit/email_reply_signature_test.c
t field_web_mine_test c11 -Wall -Wextra -Werror -I src/Strategic tests/unit/field_web_mine_test.c
t field_web_side_event_test c11 -Wall -Wextra -Werror -I src/Laptop tests/unit/field_web_side_event_test.c
t field_web_militia_test c11 -Wall -Wextra -Werror -I src/Laptop tests/unit/field_web_militia_test.c
t field_web_clock_test c11 -Wall -Wextra -Werror -I src/Laptop tests/unit/field_web_clock_test.c
t field_web_daily_store_test c++14 -Wall -Wextra -Werror -I src/Laptop tests/unit/field_web_daily_store_test.cpp src/Laptop/FieldWebDailyStore.cpp
t support_finance_test c11 -Wall -Wextra -Werror tests/unit/support_finance_test.c src/platform/support_finance_disk.c
# M4/A-D4: VirtualFree(MEM_RELEASE) really unmaps; win_api_posix pulls in wstr16/path_ci
t vmem_test c++17 tests/unit/vmem_test.cpp src/platform/win_api_posix.cpp src/platform/wstr16.cpp src/platform/path_ci.cpp
# A-D3: char16_t <-> wchar_t/UTF-8/Latin-1 boundary audit gate (surrogate pairs, 4-byte UTF-8,
# German CP1252/Latin-1 codepage behavior); same platform TU set as vmem_test
t wstr16_conv_test c++17 tests/unit/wstr16_conv_test.cpp src/platform/win_api_posix.cpp src/platform/wstr16.cpp src/platform/path_ci.cpp
# H-15/D-041: the SDL2 audio backend links the C decoder separately (g++ would mangle .c symbols)
$CC -std=c11 -O1 -w $cross_inc -c src/ext/stb_vorbis/stb_vorbis.c -o "$out/stb_vorbis.o" 2>"$out/sound_test.vorbis.log" || { echo "FAIL sound_test (stb_vorbis build, see $out/sound_test.vorbis.log)"; fail=$((fail + 1)); }
$CC -std=c11 -O1 -w $cross_inc -c src/ext/dr_mp3/dr_mp3.c -o "$out/dr_mp3.o" 2>"$out/sound_test.mp3.log" || { echo "FAIL sound_test (dr_mp3 build, see $out/sound_test.mp3.log)"; fail=$((fail + 1)); }
bink_objects=''
for source in src/ext/libbinkdec/src/*.c; do
  object="$out/bink_$(basename "$source" .c).o"
  $CC -std=c11 -O1 -w $cross_inc -I src/ext/libbinkdec/interface -I src/ext/libbinkdec/include -c "$source" -o "$object" || { echo "FAIL bink_test ($source build)"; fail=$((fail + 1)); }
  bink_objects="$bink_objects $object"
done
$CC -std=c11 -O1 $cross_inc -c src/platform/pad_mapper_layout.c -o "$out/pad_mapper_layout.o" || {
  echo "FAIL pad mapper layout (build)"; fail=$((fail + 1));
}
# shellcheck disable=SC2046
t pad_map_test c++17 $(pkg-config --cflags sdl2) tests/unit/pad_map_test.cpp src/platform/pad.cpp src/platform/pad_overlay.cpp src/platform/coop.cpp src/platform/path_ci.cpp "$out/pad_mapper_layout.o" $(pkg-config --libs sdl2)
# shellcheck disable=SC2046
t pad_overlay_test c++17 $(pkg-config --cflags sdl2) tests/unit/pad_overlay_test.cpp src/platform/pad_overlay.cpp $(pkg-config --libs sdl2)
# CO-7a/CO-9a: SDL hotplug and the real tactical turn query, with the rest of the co-op game glue discarded.
# shellcheck disable=SC2046,SC2086
t coop_dialog_hotplug_test gnu++17 -ffunction-sections -fdata-sections -Wl,--gc-sections \
  -include src/platform/ja2_compat.h -I "src/Standard Gaming Platform" $BLIT_FLAGS $(pkg-config --cflags sdl2) \
  tests/unit/coop_dialog_hotplug_test.cpp src/platform/coop_game.cpp src/platform/pad.cpp src/platform/pad_overlay.cpp \
  src/platform/coop.cpp src/platform/path_ci.cpp "$out/pad_mapper_layout.o" $(pkg-config --libs sdl2)
# I-4/G6: touch gesture state machine - synthetic SDL_FINGER events, gestures verified through the
# real SDL event queue (the mouse events touch.cpp pushes); links pad.cpp for [Native] input=
# shellcheck disable=SC2046
t touch_gesture_test c++17 $(pkg-config --cflags sdl2) tests/unit/touch_gesture_test.cpp src/platform/touch.cpp src/platform/pad.cpp src/platform/pad_overlay.cpp src/platform/coop.cpp src/platform/path_ci.cpp "$out/pad_mapper_layout.o" $(pkg-config --libs sdl2)
# shellcheck disable=SC2046
t sound_test c++17 -I src/platform/include -I src/ext/dr_mp3 $(pkg-config --cflags sdl2) tests/unit/sound_test.cpp src/platform/ja2_sdl_audio.cpp "$out/stb_vorbis.o" "$out/dr_mp3.o" $(pkg-config --libs sdl2)
# shellcheck disable=SC2086
t bink_test c++17 -w -I src/platform/include -I src/ext/libbinkdec/interface -I src/ext/libbinkdec/include tests/unit/bink_test.cpp src/platform/ja2_bink.cpp src/ext/libbinkdec/src/*.cpp $bink_objects
t ddraw_blit_test c++17 -I src/platform/include -I src/platform tests/unit/ddraw_blit_test.cpp src/platform/ja2_ddraw.cpp
t imp_quiz_map_test c++17 tests/unit/imp_quiz_map_test.cpp
# shellcheck disable=SC2046
sh scripts/embed-glsl.sh Shaders/xbr/xbr-lv2-noblend.glsl "$out/xbr-lv2-noblend.inc" &&
  $CC -std=c11 -O2 $cross_inc $(pkg-config --cflags sdl2) -I"$out" -c src/platform/xbr_gl.c -o "$out/xbr_gl.o" \
  2>"$out/xbr_gl.log" || { echo "FAIL xbr_gl (build, see $out/xbr_gl.log)"; fail=$((fail + 1)); }
# Shared dependencies for tests that drive the real SDL window and message pump.
$CC -std=c11 -O1 $cross_inc -c src/platform/side_fields.c -o "$out/side_fields.o" 2>"$out/side_fields.build.log" \
  || { echo "FAIL side_fields (build, see $out/side_fields.build.log)"; fail=$((fail + 1)); }
sdl_window_test() {
  test_name=$1; shift
  # shellcheck disable=SC2046
  t "$test_name" c++17 -DJA2_SDL -DJA2N_NO_MALLOC_COUNT -I src -I src/platform/include -I src/ext/dr_mp3 $(pkg-config --cflags sdl2) \
    "tests/unit/$test_name.cpp" src/platform/sdl_win.cpp src/platform/gles_present.cpp \
    src/platform/ja2_ddraw.cpp src/platform/ja2n_profile.cpp src/platform/ja2_sdl_audio.cpp \
    src/platform/pad.cpp src/platform/pad_overlay.cpp src/platform/touch.cpp src/platform/coop.cpp src/platform/path_ci.cpp \
    src/platform/ja2n_lang.cpp src/platform/ja2n_sha256.cpp src/platform/win_api.cpp src/platform/wstr16.cpp \
    "$out/stb_vorbis.o" "$out/dr_mp3.o" "$out/xbr_gl.o" "$out/side_fields.o" "$out/pad_mapper_layout.o" $(pkg-config --libs sdl2) "$@"
}
# B-D13a: real SDL warp events through the software renderer at a letterboxed size.
sdl_window_test cursor_warp_test
# T-1a: deterministic script and timeout clocks with the normal SDL event path.
sdl_window_test wait_screen_test -Wl,--wrap=SDL_GetTicks
# A-D6/D-043: the native Smacker player links the vendored C decoder separately (g++ would mangle
# .c symbols); ja2_smk_audio.cpp (FSOUND feed) is deliberately NOT linked here - the test
# installs its own audio sink.
$CC -std=c11 -O1 -w $cross_inc -c src/ext/libsmacker/smacker.c -o "$out/smacker.o" 2>"$out/smk_test.smacker.log" || { echo "FAIL smk_test (smacker build, see $out/smk_test.smacker.log)"; fail=$((fail + 1)); }
t smk_test c++17 -I src/platform -I src/platform/include -I src/ext/libsmacker tests/unit/smk_test.cpp src/platform/ja2_smk.cpp "$out/smacker.o"
t critsec_test c++17 -ffunction-sections -fdata-sections -Wl,--gc-sections -I src/platform -pthread tests/unit/critsec_test.cpp src/platform/win_api.cpp


# ---- P-9b: push the static tests to the live VIM1S and run them natively (Cortex-A35) ----
if [ -n "$board" ]; then
  command -v board-ssh >/dev/null 2>&1 || { echo "FAIL board-ssh not available (needs the vim1s pairing)" >&2; exit 3; }
  command -v board-cp  >/dev/null 2>&1 || { echo "FAIL board-cp not available" >&2; exit 3; }
  remote=/root/ja2n/unit
  trap 'board-ssh "rm -rf $remote" >/dev/null 2>&1' EXIT
  board-ssh "mkdir -p $remote" >/dev/null 2>&1 || { echo "FAIL board unreachable" >&2; exit 1; }
  push=''
  for n in $names; do
    machine=$(readelf -h "$out/$n" | sed -n 's/.*Machine:[[:space:]]*//p')
    if [ "$machine" != "AArch64" ]; then echo "FAIL $n is $machine, not AArch64"; fail=$((fail + 1)); continue; fi
    if readelf -l "$out/$n" | grep -q INTERP; then echo "FAIL $n not static (INTERP segment)"; fail=$((fail + 1)); continue; fi
    board-cp push "$out/$n" "$remote/$n" || { echo "FAIL board-cp push $n" >&2; fail=$((fail + 1)); continue; }
    push="$push $n"
  done
  cat > "$out/board-run.sh" <<'EOF'
#!/bin/sh
# board-side unit runner (busybox sh) — P-9b: each static test natively on the Cortex-A35
cd /root/ja2n/unit || exit 3
fail=0
wrap=''
command -v timeout >/dev/null 2>&1 && wrap='timeout 180'
for n in "$@"; do
  if SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy $wrap "./$n" >"$n.board.log" 2>&1; then
    echo "PASS $n"
  else
    echo "FAIL $n (rc=$?)"; tail -5 "$n.board.log" 2>/dev/null; fail=$((fail + 1))
  fi
done
echo "vim1s board unit: $fail failed"
exit $fail
EOF
  board-cp push "$out/board-run.sh" "$remote/board-run.sh" || { echo "FAIL board-cp push runner" >&2; exit 1; }
  bout=$(board-ssh "sh $remote/board-run.sh$push"); brc=$?
  echo "$bout"
  echo "--- board: $(board-ssh "uname -m; grep -m1 'CPU part' /proc/cpuinfo" 2>/dev/null | tr '\n' ' ')"
  fail=$((fail + brc))
fi
echo "unit tests: $fail failed"
exit $fail
