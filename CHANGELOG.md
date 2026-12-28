# Changelog

## v1.7.6 (2026-12-28)

- **Multi-line popup word-wrap (`src/Utils/WordWrap.cpp`, `src/platform/ngplus_game.cpp`).** Fixes `NEWLINE_CHAR`/`\n` truncation in `LineWrap` and `LineWrapForSingleCharWords` (preserving explicit blank lines, freeing partial allocations on OOM, and guarding the fast-path) and tightens NG+ chopper extraction and campaign-import confirmation list lengths so every line renders cleanly without clipping.
- **Cross-campaign guest & UB Classic-RPC portraits (`src/platform/ngplus_game.cpp`).** Writes guest portraits (`FACES\`, `b`, `BIGFACES\`, `65Face\`, `33Face\`) through `vfs::COpenWriteFile(..., SF_STOP_ON_WRITABLE_PROFILE)` with `%02d.sti` names (eliminating read-only VFS override failures on slots `202..219, 254`) and preserves source-campaign portrait cache paths for non-story Classic RPCs (`57..72`, e.g. Conrad) entering Unfinished Business so UB displays their real portraits instead of `"NOT DONE"` placeholders.

## v1.7.5 (2026-12-27)

- **Food supply, cantinas, Bobby Ray delivery, and merc backgrounds across all 27 campaigns.** Ensures food availability, cantinas, Bobby Ray delivery destinations, and merc backgrounds work consistently across Classic and all 8 Unfinished Business campaigns.
- **Cross-campaign guest mercs, story protection, and confirm popups.** Allows eligible non-story mercs to carry over via protected guest slots (`202..219, 254`), isolates story-crucial NPCs across all 27 campaigns, and adds Confirm/Cancel popups listing who stays behind and who comes along. Hardens portrait, small-face, and pause-lock fallbacks.
- **20-round quest-progression, crash, and preview hardening.** Isolates Classic-only `IGGY`/`CONRAD`/`GENERAL`/RPC triggers behind `#ifndef JA2UB`; NULL-guards `SPECK_PLAYABLE` and `TacticalCharacterDialogue`; preserves `LETTER` and skips `IC_KEY` during NG+ inventory transfer; name-gates Larry `46`/`47` deduplication, swap, and death handling; and adds UB Classic-twin isolation and bidirectional Manuel alias guards. Defers guest portrait, EDT, and small-face sync until `HireMerc` succeeds, with validated CWD-independent cache paths and `same_source_slot` persistence; excludes guest slots from the `LoadSavedMercProfiles` `bLifeMax <= 0` fallback; adds `ja2n_ngplus_has_imp()` and collision-free cross-engine, cross-roster I.M.P. slot re-homing; and aligns read-only import previews and chopper eligibility.

## v1.7.4 (2026-12-26)

- **Native Bink playback.** Vendored LGPL-2.1 `libbinkdec` provides `.bik` video and audio for intros and endings in mods such as Back to Business and Shady Job (`src/ext/libbinkdec/`, `src/platform/ja2_bink.cpp`, `src/platform/ja2_bink_game.cpp`).
- **Native MP3 playback.** Vendored Public Domain / MIT-0 `dr_mp3` adds streaming and memory decoding for mod audio such as `Wind_loop.mp3` (`src/ext/dr_mp3/`, `src/platform/ja2_sdl_audio.cpp`).
- **Multiplayer menu.** Disabled the nonfunctional button and `m` hotkey under `JA2_NO_MULTIPLAYER`, keeping RakNet excluded without corrupting save state or entering dead stubs (`src/MainMenuScreen.cpp`).
- **Local co-op saves.** Loading saves without `.coopmeta` preserves and rebinds live connected controllers, with holder repair (`src/platform/coop_game.cpp`).
- **Legacy saves.** Fixed 32-bit Windows disk layouts on 64-bit builds for `SOLDIERTYPE::Load` (v102–v150), `OLD_REAL_OBJECT_101`, and `OLD_MERC_LEAVE_ITEM_101`; fixed `WORLDITEM::Load` overwriting legacy data with uninitialized `oldWorldItem`; and closed the `hFile` leak on incompatible attachment-system errors (`src/SaveLoadGame.cpp`).
- **Unfinished Business veteran import.** Initialize heli-crash gridnos before NG+ import to preserve `gfFirstTimeInGameHeliCrash`, and populate `FACT_PLAYER_IMPORTED_SAVE`, Arulco NPC casualty facts, `fImportCharactersFromOldJa2Save`, and `fBiffWasKilledWhenImportingSave` (`src/Strategic/Game Init.cpp`, `src/platform/ngplus_game.cpp`).

## v1.7.3 (2026-12-26)

- Setup and the campaign launcher now build the optional IoV Revised arsenal and all 27 campaign drop tables in C11. No Python installation is needed for IoV. The native importer uses statically linked Expat and a separate cache revision.
- Full Offline includes all 28 components, including the HUD scenery, Legion 2 languages and IoV source archive. Players still provide their original game data.

## v1.7.2 (2026-12-26)

- **Urban Chaos and New Game Plus.** The shared roster could load Dimitri in Elhi’s place at A10. Urban Chaos now restores Elhi from its own campaign data. A matching Elhi record in reserve can rejoin on return to Urban Chaos. Other campaigns keep their own profiles.
- **Existing saves.** The repair skips recruited, wounded and previously encountered characters. It does not convert an existing Dimitri record into Elhi.
- **Windows setup.** Fixed an extraction failure reproduced under Wine at `Data-1.13/AI.ini` during Arulco Revisited installation. Setup now uses the full destination path when moving extracted files and backups into place.

## v1.7.0 (2026-12-22)

- **Performance overhaul in seven batches** (`c9b7963`, `5cf3f0a`, `ec1b184`, `37bedf5`, `7d40f6a`, `196ff20`, `f97cee0`).
  - **Pathfinding, AI, and items.** `PATHAI` uses sentinel clearing and a `UINT16` `trailCostUsed`. Added `GetLBESlotsFixed` and cached PlusAI LOS, cover, and shot traces with full multi-pellet shotgun RNG parity. Added CSR and sorted `Items` indices for `Attachment`, `Launchable`, `IncompatibleAttachments`, `CompatibleFaceItems`, `Merge`, and `Magazine`.
  - **Rendering.** NEON and SSE2 RGB565 → ARGB8888 conversion is bit-exact across all 65,536 colors. `ja2_ddraw` uses top/bottom dirty diffing, SIMD keyed-blit skipping, and `primary_sync` clipping. `gles_present` adds TBDR optimizations, a plain-shader path, and dirty-band side fields. `hud_art.c` uses SWAR and NEON, and `SurfaceData` uses a flat pointer hash.
  - **VFS and runtime.** `path_ci` uses an O(1) `(st_dev, st_ino)` cache. SLF uses a 32-handle LRU and bounded 256-entry directory reads. `XML_*` uses O(1) `charDataLen` tracking and includes upstream taunt fixes for `TAUNT_PROGRESS_GT`/`TAUNT_PROGRESS_LT`, `NUM_FACTS` bounds, and the `militia`/`green` `uiFlags2` flags. `win_api_posix` adds an ASCII fast path and process-lifetime event singletons. FieldWeb optimizes hashing and parsing.
  - **Audio, video, input, and builds.** `ja2_sdl_audio` caches WAVs and checks idle state atomically. `ja2_smk` uses a 256-entry palette LUT. `pad.cpp` uses stat-cached controls and `_wfullpath` on Windows. Release-only LTO uses `-fno-delete-null-pointer-checks` and GCC version-guarded `-flto=auto`.
- **Measured v1.6.6 → v1.7.0 benchmarks.** GCC 14.2.0, `-O3 -DNDEBUG`, median of five, with bit-exact checksums.
  - **Real subsystem libraries.** HUD border backing 85.8 → 31.8 ms (2.70×), DDraw flip + dirty diff 68.7 → 53.8 ms (1.28×), `path_ci` 2k misses on `Data-1.13/BigItems` 17.9 → 14.7 ms (1.22×), DDraw keyed blit 26.7 → 25.0 ms (1.07×), and `path_ci` 50k cache lookups 71.4 → 67.5 ms (1.06×).
  - **Exact mirrors of algorithmic kernels.** `Attachment` 84k queries over 11,421 rows 300.0 → 1.24 ms (241.4×), RGB565 → ARGB8888 SSE2 151.0 → 5.08 ms (29.8×, 0/65,536 differences), `Magazine` 90k queries 3.26 → 0.36 ms (9.1×), Smacker palette LUT over 120 frames 53.6 → 14.2 ms (3.79×), and `PATHAI` visited reset 5k iterations 1.69 → 1.06 ms (1.60×).
  - **Live Xvfb (`llvmpipe`).** Cold startup fell from 2,441 to 2,014 ms (−17.5%, median 2,035 → 2,018 ms). A static screen presented 0.0 frames/s with all dirty causes at zero and used 3.4% → 2.7% of one core (−22.0% CPU). Omerta A9 CPU use fell from 17.4% to 16.0% with a still camera (−8.1%) and from 25.3% to 22.9% while walking and scrolling (−9.5%).
- **Windowed mode and scroll-up verification.** Fixed `video.cpp` primary-surface sizing for `JA2_NATIVE` windowed mode (`iScreenMode == 1`), which previously stayed at 640×480 and cropped higher resolutions. Made `rcWindow` synchronization unconditional. Visual checks confirmed distortion-free upward scrolling with 4:3 interactive side borders, at 1280×720 widescreen, and at 1264×720 windowed.
- **Three full bug-audit rounds** (`6bbf9a4`, `54baa4c`, `f08e7ef`). Unit and CTest suites passed under ASan+UBSan. Updated `ngplus_import_test` for the slot limits in `22159b5` and initial arrival in `eeba9832`, and `ngplus-import.sh` for the log wording in `8e9bd10`.

## 1.6.6 (2026-12-22)

- **27-Campaign × 60-Minute UBSan Playtest & Engine Hardening.** All 27 campaigns passed automated 60-minute UBSan soak tests with zero crashes, hangs, or unresolved UBSan errors. Fixed the closed-door macro in `PATHAI.H` (`<<` to `<=`) and hardened TacticalAI and TacticalAI Plus with null checks for `FindLaunchableAttachment`, `INT64` math in `CalcCoverValue`, and bounds checks for `WeSawSomeoneThisTurn`'s `bOppList`, `TeamTurns`' `gusSelectedSoldier`, Ja25 Strategic AI, and the UB Morris attacker index. Reference-counted `Bars.sti` and guarded `gFacesData[-1]`, `gTilesets[-1]`, and `NOBODY` face accesses. Fixed Bobby Ray's inventory, shipments, and pagination, IMP portrait and quiz bounds, MercTextBox bounds, and Urban Chaos 8-bit ETRLE PNG decoding in `vsurface.cpp`. Guarded null Ogg `memcpy` arguments, Soldier Add structure references, missing `TILECACHE`, `HELI_SH.STI`, `KNIFING.STI`, and `SPIT2.STI`, and invalid state in Explosion Control, `physics.cpp`, and PreBattle. Fixed synthetic key modifiers in `sdl_win.cpp` and corrected rendering, enemy choice XML, chopper squad selection, weapon unjamming, screen borders and CRT, controller input, NG+, and save companion handling.
- **Unified Item Pool Binary Sanitization.** Kept one item pool (`gMAXITEMS_READ = 2867`) across all 27 campaigns for cross-campaign chopper extraction and NG+ parity. Added `SanitizeLoadedObject()` in `Item Types.{h,cpp}` and `SaveLoadGame.cpp` under `#ifndef JA2EDITOR`. Guarded `GetBurstSizeBonus` and `GetRateOfFireBonus` and filtered Inventory Choosing inputs so mod-only item and ammo IDs in legacy maps and saves avoid assertions and out-of-bounds reads.
- **Full Offline All-Mods + IoV Revised Arsenal Bundling (28/28 Components).** Bundled `mod-iov-arsenal` (`iov-revised-c6283eed.zip`), all 25 verified campaign mods, `JA2-Strategie-Rahmen.zip`, and `ja2-legion2-v38-languages.zip` in Full Offline installers for Linux (`x86_64` and `aarch64`), macOS (`arm64`), and Windows (`x64`). Unified `ja2c_iov_input_fingerprint()` in `installer/c/ja2c_mod.{h,c}` so `ja2n-campaign --prepare` reuses the installed `IoVArsenal-<fp>` without Python. Fixed installer rollback, symlink and TOCTOU issues with descriptor-relative copies, HTTP staging, uninstall, and launcher, VFS, JSON, GUI, and CLI bugs.
- **Version Bump.** Updated pure C11 installers, launchers, the NSIS script, packaging defaults, and installer test expectations to `1.6.6`.

## 1.6.5 (2026-12-21)

- **Tactical Chopper Extraction.** In `src/Tactical/Merc Entering.cpp`, `RequestChopperExtractRun` and `BeginChopperExtractNow` now check `INCOMBAT` in place of `INCOMBAT | TURNBASED`. Tactical initialization sets `TURNBASED`, so the previous check blocked extraction even outside combat.
- **Version bump.** Updated the C11 installers, launchers, NSIS script, packaging defaults, and installer test expectations to `1.6.5`.

## 1.6.4 (2026-12-21)

- **Instruments of Violence (IoV Revised) Arsenal Integration (`upstream_direct`).** Integrated the IoV Revised pool via `tools/iov-arsenal-merge.py`: 425 added weapons (392 `IC_GUN` firearms), 432 magazines, 2,868 total items, and 11,421 attachments. Preserved original JA2 1.13 Classic aiming and jamming mechanics (`USE_NCTH=0`, `INVENTORY_ATTACHMENTS=0`, `reliability_range [-3, 4]`), with exact normalized `canon_name` deduplication and zero duplicate imported weapons, remapped or stripped item-ID reference tags, STCI palette-remapped sprites, sound fallbacks, and Bobby Ray's and NPC merchant integration. No IoV game data is committed or redistributed.
- **27-Campaign Themed Weapon Drops.** Generated deterministic, unique weapon-drop subsets for all 27 campaigns under `Profiles/Shared/IoVArsenal-<fp>/Drops/<campaign_id>/`, mounted above the untouched Stock `UnifiedPool` so campaigns drop distinct themed weapons.
- **Installer & VFS Hardening.** Added `mod-iov-arsenal` with `permission: "upstream_direct"` and `download_layout: "zip_subpath"`; `ja2c_zip_extract_subpath` with two-pass validation, DOS-device, symlink and executable guards, and atomic writes; dynamic `bItemNo1..120` parsing (`MAX_ARMY_ITEM_CHOICES=120`) in `XML_EnemyWeaponChoice` and `XML_EnemyItemChoice`; content-addressed `IoVArsenal-<fp>` staging and publishing; and offline bundler exclusion for `upstream_direct` assets.
- **Round 21 & 5 Dedicated Audit/Fix Rounds.** Included Round 21 cross-platform rendering, AI, localization, and installer fixes; the `TacticalRemoveSoldier` early-UB restart null guard (`326bab9`); and five dedicated audit/fix rounds verified with Linux Clang `-Wall -Wextra -Werror`, the Win64 MinGW C11 installer, synthetic IoV tests, a real-data merge, unit tests, and 21/21 plus cross builds.

## 1.6.3 (2026-12-20)

Release summary covering the runtime, AI, HUD, localization, and C11 installer fixes landed in bugfix Rounds 16–20 since v1.6.2; this release commit bumps version strings, installer build defaults, installer test expectations, and release documentation to 1.6.3.

- **Map Scroll-Up & Rendering Fixes.** Fixed map scroll-up graphic distortion (`video.cpp`, `vobject_blitters.cpp`, `renderworld.cpp` with `blit_test`/`zstrip_test`), double-scroll handling, `JA2_SDL` CMake definitions, and `vsurface.cpp`/`vfs_string.cpp` bounds and encoding safety.
- **Tactical HUD Modal & Scroll Pointer Isolation.** Isolated modal inventory popups (including `gfInSectorStackPopup` on `MAP_SCREEN`), scroll gestures, side-log, and strategy-field captures using typed `Ja2TacticalPointerDevice` slots; fixed `sdl_win.cpp` mapper lock ordering and `AidPress` soldier instance verification.
- **AI, Combat, Co-op, Save & Localization Hardening.** Fixed `JA2N_HISPEED` pad/audio race conditions, AI roof-climb/steal/deadlock/OOB bugs (`MercStealFromMerc` already-adjacent `ubPendingAction` stall, `TacticalAI`/`TacticalAI_PlusAI`), `JA2UB` snitch dialogue bit collision (`0x40000000`), `SaveLoadScreen` page-relative slot validation with bounded header checks, multiplayer grenade `ObjectSlots` bounds, and 16 localized `_*Text.cpp` syntax/alignment fixes.
- **C11 Installer & Release Compliance.** Canonicalized `eff.pkg_root` before mod converter discovery under symlinked ancestors (e.g. macOS `/tmp`), linked `-lm` for Clang C11 builds (`build-installer-c.sh`, `ja2n-install`, `ja2n-campaign`), bumped all version strings to `1.6.3`, and passed ASan+UBSan, `aarch64` QEMU, installer, and 6-engine builds.

## 1.6.2 (2026-12-15)

- **Tactical HUD, Side Panels & SDL2 Present Hardening.** Scoped pointer-cancel handling cleanly across HUD aid previews, compact action bars, route lists, and strategy side panels; cleared stale cross-edge drags and scheduled `g_present_pending` on critical-section contention.
- **Tactical AI, Combat & Utility Bounds.** Hardened `TacticalAI` and `TacticalAI_PlusAI` grenade/toss and combat checks; guarded `Text Input`, `WordWrap`, `MercTextBox`, and `message` buffer/pointer bounds; added `tests/unit/critsec_test.cpp`.
- **Inventory, Profile Gear, Lua, Editor & Co-op Fixes.** Eliminated `gTempObject` self-aliasing, guarded `PlaceObject` against occupied slots, and rescued partial-move / two-handed displaced stacks in `CopyProfileItems`; fixed stack duplication/overwrites and small-pocket filtering in `DistributeInitialGear` / `AnyFreeBigEnoughPocket`; hardened `Tactical Save`, `XML_ExtraItems`, `LuaInitNPCs`, `Assignments` militia-gear counters, `Items`/`Keys`/`Handle Items` key rings and pool bounds, `Quest Debug System`, `EditorItems`, `editscreen`, and multiplayer item drops.
- **Version Bump & Release Compliance.** Bumped pure-C11 launcher, installer, CLI, NSIS, and packaging scripts to `1.6.2` and verified 5-engine builds, release unit tests, ASan+UBSan+LSan checks, and upstream dated change notices.

## 1.6.1 (2026-12-14)

- **AIMNAS Batch & v2 Upgrade Hardening.** Preserved atomic backup and rollback across filesystems on map layer upgrade failures; blocked symlink and Windows reparse-point escapes using handle-pinned `FileRenameInfo` and POSIX `openat` device/inode checks. Added Base85 `uint64_t` and delta overflow checks, `WORLD_MAX` tile-grid and template-index bounds, and schedule-ID bounds (`< 255`).
- **Pure-C11 Launcher & Installer Fixes.** Enforced saved campaign resolution slot minimums during `[Y]` cycling; added `.ja2n-base113-incomplete` and `.ja2n-legion2-lang-incomplete` recovery markers, recursive destination symlink checks, and manifest download-pin guards. Enabled zipped sector extraction for `Campaigns/Unfinished Business` without `Campaign.ini` and `Current Campaign/MAPS.SLF` mounting; made `scripts/embed-glsl.sh` staging atomic with `mktemp`.
- **Engine, Mail, Forum & Tactical Stability.** Validated GLES2 output-effects FBO completeness on resize; persisted delivered mail follow-ups across saves and deletion; prevented duplicate `FIELD_WEB_FORUM_REPLY_TIME` keys; and supported legacy `source=chopper_extract` NG+ handoffs. Preserved converted Metavira Derek & Oliver inventories under New Inventory and unloaded wounded inherited NPC HP; added `lua_legion2` item bounds, preserved global `fTracer` during shot previews, honored `gfDontChargeAPsToPickup` in `TacticalInventoryCanDrop`, and guarded `Vehicles` seats, `PATHAI`/`opplist` null and grid bounds, and `XML_Items` allocation failures.

## 1.6.0 (2026-12-14)

- **Native Tactical HUD, Action Strip, Terrain & Cover Scenery.** Added campaign-native tactical/strategic UI skins, live directional sight-cover readouts, immediate touch first-aid from bleeding log warnings, and field shortcuts for consumables, binoculars, optics, camouflage, doors, lockpicking, pickup, and roof climbing. Interactive 4:3 HUD side panels use the first-party `Data-HudScenery` atlas with weather and day/night lighting. CRT Scanlines remain the default, joined by Hyllian xBR Lv2 No-Blend, an optional curved CRT monitor mode, and save-aware widescreen launcher presets.
- **In-Game Laptop Websites, Support Funds & Mercenary Forum.** Added per-campaign Support Fund websites with custom pixel badges, mine pledge reallocation, monthly payout reports, and original email reply exchanges in the mail reader. Expanded the Mercenary Forum past 5,000 unique daily posts per campaign, with 4×4 contextual reactions and story-NPC encounter threads across all 27 campaigns. Restored Jack & Brenda Richards profiles/threads in Metavira with an updated `tc-metavira` pack, added Rosebud/campaign profiles, and introduced a five-locale bitmap-font glyph guard.
- **Complete 98-Map Native AIMNAS Pipeline & Editor.** Added `ja2-aimnas-editor` and native batch map/radar recipes for all 98 AIMNAS Bigmaps across localized original data, installer v2 incremental upgrades, and maps rebuilt on first launch.
- **Controller PAD Mapper, 1–6P Co-op & Polish/French Font Fixes.** Restyled the PAD mapper with the active campaign skin, per-player slot mapping splits, controller/touch assignment, and a hotplug reconnect dialog. Restored Polish/French accented bitmap glyphs in Shady Job and Renegade Republic; fixed UB campaign VFS map mounting, SLF Maps remapping, zipped map extraction, and `.nomap` patrol routing; added Legion 2 language pack staging.
- **Installer & Cross-Platform Hardening.** Added native Linux ARM64 C11 installer build support, shared 1.13 data installation for individual UB/TC campaigns, French unversioned GOG A1 map recovery, Windows workspace AIMNAS recipe support, and Mac AppleDouble metadata filtering.

## 1.5.3 (2026-12-10)

- Fixed a crash in Tactical AI Plus when handing Enrico’s letter to Fatima or giving other items to NPCs. Item pointers now keep their full width through NPC dialogue on 64-bit builds.
- Fixed a separate Bloody Grounds crash on entering the first sector. The terrain renderer can use its generated shading when the on-disk cache is unavailable.

## 1.5.2 (2026-12-09)
- **10-Round C11 Launcher & Installer Audit.** Hardened worker thread snapshots, atomic monotonic temporary paths (`make_tmp_path`), subprocess `EINTR`/Win32 `realloc` bounds, HTTP redirect & DEFLATE Huffman tree checks, ZIP64 local header verification, INI long-line handling, VFS heap allocation, `-Wall -Wextra -Werror` format-truncation fixes, ASan+UBSan verification, and expanded regression tests in `tests/installer/run.sh`.
- **Missing Original Game Warnings & Individual Base Targets.** Added prominent header `JA2:OK`/`JA2:MISS` and `UB:OK`/`UB:MISS` badges, clickable footer alert banner, and an upgraded Base Games modal (`Base [B]`) supporting separate saved Classic JA2, Unfinished Business, and Local Mods paths in `.ja2n-launcher.ini` plus Classic ↔ UB cross-validation.
- **Visual Display Mode Preview & Launcher UX.** Added live graphical previews for Linear, Sharp Pixel, Integer Sharp, and CRT Scanlines (`Display`), defaulted to `plus-ai` engine and `arulco-revisited` startup campaign with `Set Startup`, first-run-only launcher flow (`ja2-launcher` placed alongside the game directory), and per-campaign / per-language savegame isolation.
- **Setup Wizard & CLI Parity.** Updated setup wizard Classic/UB status badges and Clear buttons, fixed `ja2n-install` `--without`/`--credits` manifest probing and `--link` auto-detect validation, fixed `ja2n-campaign` installed index lookup, and removed erroneous `ja2-stracciatella` disclaimer text in favor of `one13-native`.

## 1.5.1 (2026-12-08)
- Fix case-insensitive base/language SLF copy bug when installing on POSIX filesystems (e.g., `--lang de`/`fr`/`pl`/`ru`).
- Propagate copy failures for improved installation reliability.
- Added regression test for case-insensitive SLF handling.
- Fix BusyBox `tar` compatibility in `scripts/make-run.sh` (decompresses Light archives via `gzip -dc | tar xf -` instead of `tar -z` on minimal/embedded systems such as Khadas VIM1S) and output explicit `-light.run` names for Light self-extractors.

## 1.5.0 (2026-12-08)

- **Pure C11 Zero-Dependency Installer & Campaign Launcher (`installer/c/`).** Rewrote the entire setup wizard (`ja2-setup-gui`), campaign selector (`ja2-campaign-gui`), and CLI tools (`ja2n-install`, `ja2n-campaign`) from scratch in strict C11 (`-std=c11 -O2 -Wall -Wextra -Werror`) with zero Python, zero 7-Zip for verified mods, and zero C++ runtime dependencies (`libc.so.6` / `KERNEL32.dll`+`msvcrt.dll` + `SDL2` for GUIs).
- **Light & Full Offline All-Mods Installers Across All 4 Platforms.** Added one-click Light installers (fetching SHA-256 & byte-size verified `.zip` mods via HTTPS `GET` on demand) and Full Offline All-Mods installers (bundling all **25 verified `.zip` mod archives** unlocking all **27 campaigns**, 4.16 GiB) for **Linux `x86_64`**, **Linux `ARM64` (`aarch64`)**, **macOS Apple Silicon (`arm64`)**, and **Windows `x64`** (ZIP64 store-only + `Install-JA2.bat`, NSIS, UDRO `.dmg`, streaming `.run`).
- **Full Credits Integration.** Embedded `CREDITS.md` attributions directly in `ja2n-install --credits`, `ja2n-campaign --credits`, and scrollable GUI Credits views across every campaign card (`By: <authors>`).
- **Installer & Launcher Bug Fixes.** Fixed case-insensitive twin layer extraction, ZIP/ZIP64 + RFC 1951 DEFLATE bounds and security checks (`..`, symlink, `.exe`/`.dll`, `Data/*.slf` protection), INI comment preservation and multi-run `--update` idempotency, Wildfire Classic DLC vs DLC-less error distinction, French/localized `.sha256` marker detection, uppercase `TITLETEXT_MP_<LANG>.STI` extraction, full `<IMP>...</IMP>` XML merging, UB `Data-UB-GOG` support, Start Menu shortcut subfolder creation/removal, canonicalized file-browser navigation, online release tarball `.sha256` verification, and visible Launch error diagnostics.
- **Public Open-Source Source Release.** Exported clean verified C/C++ port source under SFI-SCLA (non-commercial, zero copyrighted game data) to [`kolim4801/one13-native`](https://github.com/kolim4801/one13-native).

## 1.4.0 (2026-12-07)

- **Controller overlays.** Controller-type glyphs for Xbox, PlayStation, and Nintendo pads in the Cheat Sheet and Virtual Keyboard; hide fully unbound rows and show brief HUD toasts for runtime actions.
- **Runtime display modes.** `Shift+F11` cycles Linear, Sharp Pixel, Integer Sharp, and CRT Scanlines; `Ctrl+F11` toggles aspect fit/stretch fill. Launcher display presets and `[Native] integer_scale` / `crt` select startup behavior.
- **PNG screenshots.** `F12` captures to timestamped `Screenshots/*.png` files and confirms the capture with a HUD toast.
- **Optional haptics.** Enable controller feedback with `[Native] rumble=1` or the launcher Rumble toggle; disabled by default.
- **Campaign launcher.** Full gamepad navigation plus display, sector autosave, rumble, and Remap Controls buttons. `LB` selects Artillery, `RB` Display, `Back` Mute, and `Start` Mods; keyboard shortcuts include `V`, `S`, `U`, and `C`.
- **Error reporting.** Concise missing-XML VFS diagnostics and native GUI fatal-error dialogs make startup failures readable outside a terminal.
- **Round 1–6 stability and bug fixes (consolidated).** Hardened PlusAI flag allocation, turn/interrupt state, attack tracking, and weapon/artillery bounds; map/save validation and rollback, six-merc NG+ extraction, sprite/ETRLE/PNG bounds, radar redraw, and helicopter state. Fixed SMK clipping and bounded PCM streaming, audio buffering/resampling and device-switch recovery, cursor lifetime/UV/palette errors, POSIX thread/timer lifetime and atomic wait-all, UTF-16 handling, and atomic control/settings writes. Hardened controller hotplug, held-button/layer release, co-op input ownership, overlay navigation, screenshot handling, and display scaling. Sector-entry autosaves now share all five timed slots, defer during unsafe transitions, respect save restrictions, and reset duplicate-entry state on load/new game.
- **Installer and tooling stability.** Fixed GUI worker/process lifecycle and pipe handling, Unicode Windows paths and launches, rollback and launch locking, Classic/PlusAI fallback and journaling, INI/portrait preservation, safe archive extraction, and NSIS shortcut/uninstall handling. Hardened AIMNAS map/radar rollback, atomic Unified Item Pool swaps, Metavira bounds, SLF parsing, and portable build/release scripts. Public source exports omit internal planning and VM harnesses and use a clean initial commit.
- **Live verification summary.** All 27/27 campaigns were live-verified on Classic and Tactical AI Plus, including Arulco Revisited tactical combat turns; NG+ export/new-game/hire and repeated carry-over were verified. MSI Claw and Apple Silicon live playtests and Windows Wine/binary verification underpin this release; multiple physical controllers in local co-op remain experimental. Native installer and packaging version fallbacks are now `1.4.0` across Linux, Windows, and macOS.

## 1.3.0 (2026-12-07)

- **Plug-and-Play Controller & Overlay UX.** Bundled the Zlib-licensed `SDL_GameControllerDB` (`installer/gamecontrollerdb.txt`) across all platforms. The game checks for a `gamecontrollerdb.txt` override first, then checks the binary and installer paths. Hold `Back` for at least 300 ms to show the translucent two-column Controller Cheat Sheet, rendered natively on GLES2 and SDL2. A quick tap still sends `M`. Press `L3 + R3` to open the built-in D-pad Virtual Keyboard with QWERTY, digits, and `BS`/`SHF`/`SPC`/`OK`/`ESC` for keyboard-free I.M.P. naming and save labels.
- **Campaign Launcher & Tactical AI Plus Usability.** Added one-click Resume Last Campaign backed by `.ja2n-launcher.ini`, a per-campaign status line with save count and NG+ carry-over status, and a `Scan & Install Mods/` button that scans the drop-in directory in the background without a shell. Added a PlusAI Artillery preset toggle (`Balanced` or `Full`) and a `Mute Unfocused` launcher pill. Builds with `JA2_PLUS_AI` display a `Tactical AI Plus (+AI)` Main Menu badge and append `+AI` to `zVersionLabel`.
- **Audio & Save Quality-of-Life.** Added debounced SDL playback device switching on `SDL_AUDIODEVICEADDED` and `SDL_AUDIODEVICEREMOVED`, preserving active voices, streams, and SMK push buffers while updating resampling steps. Added mute on unfocus (`[Native] mute_unfocused=0|1` or `JA2N_MUTE_UNFOCUSED`). Sector entry rotates through `AutoSave 1`–`AutoSave 3` by default (`[Native] sector_autosave=1` or `JA2N_SECTOR_AUTOSAVE`), respecting Iron Man rules and skipping duplicate entries into the same sector within the same minute.
- **Version & Packaging.** Bumped builds and native installers to `v1.3.0` across Linux (`x86_64`, `aarch64`), Windows (`x64`), and macOS (`arm64`).

## 1.2.1 (2026-12-04)

- **Tactical AI Plus.** Moved all 19 PlusAI soldier flags off colliding bits `0..7` and into `usSoldierFlagMask2` bits `8..26`. Preserved interrupt hit-reaction state until the AI acts, tracked successful player and AI attacks in `Weapons.cpp`, fixed turn-state resets, and hardened bounds checks for weapons, grenades, mortars, focus, smoke, and artillery.
- **Engine, maps, and extraction.** Limited NG+ extraction to up to six boarded mercs. Added map and save validation for EOF, grids, object stacks, and LBE data, with rollback on failure. Guarded against missing sprites and invalid ETRLE and PNG data, forced fallback radar to redraw when dirty, reset helicopter hover time, and fixed an `int64_t` overflow in libpng's `cHRM` handling.
- **Native platform.** Added bounded, continuous SMK PCM audio streaming, fixed SMK clipping, and enabled `-fsigned-char` on ARM64. Fixed SDL audio ring buffering, resampling, NaN handling, and PCM8/PCM32 handling. Fixed DDraw cursor use-after-free and palette wraparound, clamped GLES cursor UVs, fixed POSIX thread and timer use-after-free, and made `WaitForMultipleObjects` wait-all atomic. Made `Controls.ini` and `input_settings` saves atomic and fixed UTF-16 surrogate and `wstr16` handling.
- **Installers and GUIs.** Fixed worker lifecycle races and hardened Windows wide-path handling, `CreateProcessW` launches, RAII rollback, launch locking, SCI allowlisting, and preservation of INI files and portraits. Unified C++ and Python PlusAI journaling, added Classic fallback in `auto` mode, hardened tar extraction, and fixed NSIS shortcut working directories with `SetOutPath` and exact tools uninstall.
- **Tools and scripts.** Fixed AIMNAS v7.30 and legacy offsets and added paired map and radar rollback. Made Unified Item Pool swaps atomic with `renameat2` and added a guarded backup-and-replace fallback. Capped Metavira garrisons at 255, added SLF v1/v2 support to `wildfire-check`, and made build and release scripts portable and ShellCheck-clean.

## 1.2.0 (2026-12-03)

- Shipped native Tactical AI Plus engines `ja2-ai` and `ja2-ub-ai` alongside Classic. All 27/27 campaigns (18 on `ja2-ai`, 9 on `ja2-ub-ai`) were live-verified (`rc=0, fatal=False`) with Old-Traits radio and SAM artillery tuning from `Data-PlusAI`, including tactical drop and enemy combat turns in *Arulco Revisited*. All 27 passed on Classic v1.1.0.
- PlusAI seeds dedicated `_AI` profiles with campaign `Skills_Settings.INI` plus Old-Traits radio/SAM artillery defaults while preserving user edits.
- Fixed LP64 stack safety in `TacticalAI_PlusAI/AIMain.cpp`, `OBJECTTYPE` initialization in `Medical.cpp`, and null item-graphic handling in `AimMembers.cpp`.
- Verified live NG+ export → new game → hire with `tests/ngplus-imp.sh` and repeated carry-over with `tests/ngplus-chain.sh`. Passed all six CTest `ngplus_import` cases, including stats and equipment carry-over through the join hook, retention of `MERC_IS_DEAD` for a dead hireable merc, and an item-table mismatch warning without a crash.
- Added [outreach status](docs/outreach/STATUS.md) to track contacts and written permissions.

## 1.1.0 (2026-12-02)

- **27 Campaigns & Native Unfinished Business (`ja2-ub`) Engine**: Added a full 64-bit native Unfinished Business engine alongside JA2 1.13 Classic. The campaign selector supports: JA2 1.13 Classic, Arulco Revisited, Tracona Classic, Tracona Expanded, Urban Chaos, Wildfire 6.07, Deidranna Lives!, Arulco Folding Stock, AIMNAS Bigmaps, Vengeance: Reloaded, Arulco Vacations, Night Ops, Renegade Republic, Biohazard, Bloody Grounds, Fight for Freedom, Sweet Revenge, Return to San Amaro, Metavira (JA1), Legion 2, Back to Business, Shady Job, Sierra Gorda, Vietnam SOG '69, Critical Edge, Hard to Die, and Rubicon.
- **6-Merc Reverse Chopper Extraction & Campaign Carry-Over (`NG+`)**: Added the full extraction sequence, with helicopter arrival, hoisting for up to six mercs, and departure. Extraction feeds directly into cross-campaign squad and gear carry-over through the Superset Unified Item Pool.
- **Tactical AI Plus & Live Fallback Tactical Radar**: Integrated the optional Tactical AI Plus engine and added runtime tactical radar rendering for sectors without pre-baked `.sti` radar art.
- **Campaign Compatibility Fixes**: Hardened 64-bit map, item, and inventory bounds. Added missing extended `MDP4..8` interface sheet guards & placeholder rendering, plus isolated `Data-Graphics-{UC,DL,AFS}` layers supplying native MDP/SMP sheets for Urban Chaos, Deidranna Lives!, and AFS. Relaxed legacy Sir-Tech/UB empty edgepoint validation for maps such as Shady Job `H7.DAT` and fixed the center-entry height fallback for Sierra Gorda.
- **Cross-Platform Installer Fixes (`v1.1.0`)**: Updated Linux (`x86_64` / `aarch64`), Windows (`win64` NSIS / portable `.zip`), and macOS Apple Silicon (`arm64` `.dmg` / `.tar.gz`) packages to ship `unified-item-pool.py`, `ub-sector-audit.py`, `metavira-to-113.py`, and `aimnas-bigmap-complete.py`. The Windows Setup Wizard installs `ja2-ub` and `ja2-campaign-gui` and can create Campaign Selector shortcuts with the user-selected language. macOS packages preserve `lib/` symlinks, and Linux builds emit versioned standalone setup wizards.

## 1.0.4 (2026-11-24)

- **Subtle Tactical Co-op Player Indicators (`src/platform/coop.{h,cpp}`, `src/platform/coop_game.cpp`, `src/platform/sdl_win.cpp`, `src/platform/gles_present.cpp`)**: Replaced the oversized bright RGB565 boxes, head bars, banner toast, and 28×28 corner badge with muted JA2-palette tactical accents (`0x5C99`/`0xCACA`/`0x6D8D`/`0xD56A`/`0x5D55`/`0xAB95`), recessed `8×2` boot ground pips (`10×4` bevel), `2 px` bottom portrait trims on `TEAM_PANEL`, a compact `36×3` beveled hand-over pill (`y=15`, `900 ms`), and a `10×10` top-right lockout LED.
- **Cross-Platform Rebuild & Playtest (`v1.0.4`)**: Rebuilt and verified Linux `x86_64` / `aarch64`, Windows `x86_64`, and macOS Apple Silicon (`arm64`) packages plus MSI Claw deployment and 4-player Omerta co-op screenshot verification.

## 1.0.3 (2026-11-24)

- **Default `coop:handover` Controller Bindings (`src/platform/pad.cpp`, `docs/input.md`)**: Bound controller `Guide` and `RB + Start` to `coop:handover` by default so every player can trigger a manual hand-over without custom `controls.ini` entries.
- **Main-Thread Tactical Merc Selection & Camera Sync (`src/platform/pad.cpp`, `src/platform/coop_game.cpp`, `src/gameloop.cpp`)**: Queued pending tactical merc selection from controller hand-overs and hotplug unplugs (`ja2n_coop_take_pending_select()`) and applied it safely on the main game thread (`ja2n_coop_tick()`) to select the new holder's merc and center the tactical camera cleanly.
- **Hand-Over HUD Toast on Merc Portrait Selection (`src/platform/pad.cpp`)**: Triggered the `P# — Handed over` HUD toast whenever switching control via merc portrait selection (`ja2n_coop_merc_selected()`).
- **Co-op Non-Holder Lockout Audio Blip (`src/platform/ja2_sdl_audio.{h,cpp}`, `src/platform/sdl_win.cpp`)**: Mixed a clean synthesized 220 Hz / 55 ms lockout tone directly inside the active 44.1 kHz SDL2 audio callback (`ja2n_audio_play_blip()`) instead of opening a competing SDL audio device.
- **I.M.P. Activation Code Box Clear on Refusal (`src/Laptop/IMP HomePage.cpp`)**: Cleared the `XEP624` activation code field (`ResetActivationStringTextBox()`) across all three refusal paths when a co-op player attempts to create a 2nd I.M.P. or the roster is full.
- **4-Player Co-op Verification**: Full 4-player co-op playtest (`P1`–`P4` custom I.M.P.s `ALFA`, `BRAV`, `CHAR`, `DELT`) clearing `A9: Omerta` with `.coopmeta` `QuickSave`/`QuickLoad` round-trip verification.

## 1.0.2 (2026-11-23)

- **macOS Apple Silicon (`arm64`) & Windows (`x86_64`) native ports & graphical installers**: Added native macOS `.dmg`/`.tar.gz` and Windows `-setup.exe`/`.zip` builds compiled with GNU GCC (`-fno-delete-null-pointer-checks` preserved) over SDL2 Metal / Direct3D.
- **I.M.P. Body Type & Rifle Stance UI**: Redesigned I.M.P. color/body selection with palette-matched `2-Hand Rifle` vs `1-Hand Rifle` live sprite preview cards alongside restored **Classic 16-Question Personality Questionnaire** and fixed `"New method"` starter gear crash.
- **Wayland Pointer-Lock Fix (`sdl_win.cpp`)**: Disabled `SDL_VIDEO_WAYLAND_EMULATE_MOUSE_WARP` and synthesized logical `SDL_MOUSEMOTION` in `SetCursorPos()` on Wayland so stance changes (`ADJUST_STANCE_MODE`) never permanently freeze cursor motion on handhelds/desktops.
- **Setup Wizard & Installers (`1.0.2`)**: Cross-platform graphical Setup Wizard support across Linux `x86_64`, Linux `ARM64` (`aarch64`), macOS Apple Silicon (`arm64`), and native Windows `x86_64`.

## 1.0.1 (2026-11-11)

- Installer: copies the loose base files of your GOG copy (`Data/Tilecache`, `ShadeTables`, `BinaryData`, `Mercedt`,
  `NpcData`, `Npc_Speech`, `Intro`, ...) next to the `.slf` archives. 1.0.0 copied only the archives, so tactical
  aborted with "cannot load TILECACHE/HELI_SH.STI". Mod files of the same path (any case) still win; other
  languages' loose files stay out.
- Release binaries link Lua 5.1, expat, libstdc++ and libgcc statically: a fresh system needs only glibc and SDL2
  (1.0.0 failed on systems without `liblua5.1.so.0`).
- Installer checks python3 (3.8+), 7-Zip and innoextract before it starts and names the package to install; the
  self-test lists missing shared libraries.
- `.run` installer: generated by `scripts/make-run.sh`; removes its temporary folder after a command-line install,
  detects a missing display and points to `--cli`.
- Setup wizard: downloads and shows the matching package version (1.0.0 was hard-coded).
- VIM1S: `--vim1s` writes the console launcher `launch.sh`; the Games tile cover `cover.png` is installed next to it.
- Installer tests updated for the 40 shipped I.M.P. portraits (incl. 220) and new loose-file and dependency tests.
