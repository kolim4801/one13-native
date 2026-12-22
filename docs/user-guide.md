# User guide

JA2 Native Port (working name) is an unofficial, non-commercial fan project. It contains no game data: you need
your own copy of Jagged Alliance 2. See the disclaimer in `README.md`.

## 1. Requirements

- Linux on x86_64 or aarch64, a desktop session (X11 or Wayland) or KMS/DRM console.
- Runtime libraries for the prebuilt pure C11 installer, launcher, and game binaries:

  | Distribution | Command (only `libsdl2-2.0-0` needed for GUI; `innoextract` optional for GOG `.exe`) |
  |---|---|
  | Debian / Ubuntu | `sudo apt install libsdl2-2.0-0` (plus `innoextract` if unpacking a GOG `.exe`) |
  | Fedora | `sudo dnf install SDL2` (plus `innoextract` if unpacking a GOG `.exe`) |
  | Arch | `sudo pacman -S --needed sdl2` (plus `innoextract` if unpacking a GOG `.exe`) |

  Since 1.5.0, the installer (`ja2n-install`, `ja2-setup-gui`) and campaign selector (`ja2n-campaign`, `ja2-campaign-gui`) are pure C11 (`libc` + `SDL2`), needing **zero Python**, **zero 7-Zip**, and **zero C++ runtime libraries** (`libstdc++`/`libc++`). The release `.run` installer unpacks via streaming `tail` + `tar` (+ `gzip` for Light).
- Khadas VIM1S console: install on a PC-class aarch64 system or in the console's programs chroot with `--vim1s`
  (writes `launch.sh` for the Games section); `cover.png` for the Games tile is placed next to it.

## 2. Your game files

The supported purchase is GOG "Jagged Alliance 2: Wildfire" (D-042). It comes with the "Jagged Alliance 2
Classic" DLC, the original game, which is the base data of this port; the Classic builds in the other languages
(German, French, Polish, Russian) are downloads of the same purchase. Wildfire's own data is a different game and
is not used (why: `docs/plan/wildfire-extras.md`).

Use one of:

- `--gog-installer FILE`: the GOG offline installer of the Classic DLC, `setup_jagged_alliance_2_classic_*.exe`
  (Wildfire downloads page, "DLC"). It is unpacked with innoextract into a temporary folder; the `.exe` itself is
  only read. Passing the Wildfire installer itself stops with a hint, because it holds no Classic data.
- `--original DIR`: an installed copy. A GOG Wildfire folder (with `WF6.exe`) is redirected to its Classic DLC in
  `Jagged Alliance 2 Classic/`; if the DLC is not installed the installer stops (exit 2) and says so. Any other
  folder that contains `Data/*.slf` works too (an older GOG Gold copy, Steam's `steamapps/common/Jagged Alliance 2`,
  a CD copy). Without the option the installer looks in the usual places, including GOG/Heroic `Games` folders.

The 22 base `.slf` files are checked against `installer/manifests/base-*.json` (size and SHA-256). Verified so
far: GOG Gold build 80537 and GOG Classic 6.08dlc build 67213 (both English). Other editions are reported with the closest match and the files that differ; `--force`
installs anyway (unsupported). `--quick-verify` checks sizes only. Your original files are never changed.

## 3. Mods (Light On-Demand or Full Offline Pack)

- **Light Installer:** Fetches pinned SHA-256-verified `.zip` mod archives over HTTPS `GET` directly from `goodoldgames.dev/media/ja2-mods/` (no Python, no 7-Zip required).
- **Full Offline All-Mods Installer:** Bundles all **26 verified `.zip` mod archives (27 campaigns + IoV Revised Arsenal)** (`~4.23 GiB`) offline; use one-click GUI or `--offline`.
- **Defaults & flags:** `--all-mods` (default: all 27 campaigns), `--ar` (Arulco Revisited 1.4 only), `--base-only` / `--no-mods` (JA2 v1.13 Vanilla), `--mod ID[=PATH]`, `--without ID`, `--original-title`, and `--credits` to inspect full engine & mod author credits. The installer takes the shared 1.13 files from the verified `ja2-113-r7609-ar14.zip` archive. For a fresh offline Vanilla installation with the Light installer, provide the archive via `--mods-dir`. The Full Offline installer already includes it.

## 4. Options chosen at install time

| Option | Values | Default | Written to |
|---|---|---|---|
| `--input` | comma list of `pad`, `touch`, `mouse`, `keyboard`, or `auto` | `auto`: detected devices (`mouse`+`keyboard` when none detected); asked on a terminal | `Ja2.ini` `[Native] input=` |
| `--lang` | `en`, `de`, `fr`, `pl`, `ru`, `auto` | the one verified language set, else `en` | binary `bin/ja2-<lang>` |
| `--adult-content` | `on`, `off` | `off` | `Ja2.ini` `[Native] adult_content=` |
| `--coop` | `on`, `off` | `off` | `Ja2.ini` `[Native] coop=` |
| `--preset` | key=value list | `installer/preset/default.ini-patch` | the INI files it names |

`--adult-content on` enables the uncensored San Mona brothel scenes of the original German data. It is a
deliberate adult-content opt-in for adults only (fictional pixel content), off by default, and data-only:
nothing comes from this port, and when ON only your own hash-verified German data is layered, so Arulco
Revisited gameplay is unchanged in both states (`LEGAL.md` §5.3, D-040h).

Language sets are checked against `manifests/lang/*.sha256`; an explicit `--lang <L>` whose set is not *verified*
(absent/unverified/mismatch) is refused with exit code 4 — the installer would skip those files and the game would
fail at startup (H-8 language archive gate). Install the language pack into your original copy, use `--lang en`,
or pass `--force` to install anyway (then with a warning). Controller mapping: `controls.ini` in the game folder
(format: `docs/input.md` in the source tree).

### Window scale and filter (`[Native]` in `Ja2.ini`)

The default preset writes `scale=fit` and `filter=linear` into the `[Native]` section of
`<prefix>/game/Ja2.ini`. Add the optional keys below there, or use the campaign launcher's controls.
`--update` keeps your version of `Ja2.ini`.

| Key | Values | Meaning |
|---|---|---|
| `scale=` | whole number `1`, `2`, `3`, … or `fit`/`auto` | window size = n × 640×480. `fit`/`auto` picks the largest whole-number scale that still fits your desktop (never below 1). |
| `filter=` | `nearest`, `linear`, `best` — or `0`, `1`, `2`; case-insensitive | pixel scaling of the window presentation: `nearest` keeps hard pixels, `linear` (default) smooths, `best` lets the renderer choose. |
| `integer_scale=` | `0` (default), `1` | use whole-number presentation scaling in aspect-fit mode; pair with `filter=nearest` for Integer Sharp. |
| `crt=` | `0` (default), `1` | enable the CRT scanline effect. |
| `rumble=` | `0` (default), `1` | opt into haptic feedback on supported controllers. |

Scale and filter are read at startup, at window creation. The engine seeds them into the `JA2N_SCALE` /
`JA2N_SCALE_QUALITY` environment hooks and prints one `[ja2n] [Native] ...` line per key to the terminal, e.g.
`[ja2n] [Native] scale=fit -> JA2N_SCALE=2 (fit 640x480 into 1920x1080)` — run the launcher from a terminal
(section 9) to confirm your edit took effect. A variable you export yourself is never overwritten:
`JA2N_SCALE=3 ja2-native-port` wins over `Ja2.ini` (this is also the automation path; on low-end GLES2 devices
`JA2N_SCALE=1` with GPU scaling is preferred, see `docs/vim1s.md` in the source tree). Unrecognized values are
ignored — `1.5`, trailing text or out-of-range numbers seed nothing, and the built-in defaults apply instead:
scale 2 and `linear`.

### Runtime hotkeys and controller overlays

| Hotkey | Action |
|---|---|
| `F11` or `Alt+Enter` | toggle fullscreen. |
| `Shift+F11` | cycle Linear → Sharp Pixel → Integer Sharp → CRT Scanlines, with a brief HUD toast. |
| `Ctrl+F11` | toggle aspect fit and stretch fill, with a HUD toast. |
| `F12` | save a timestamped PNG screenshot in `Screenshots/` under the game working directory. |

Hold `Back` for at least 300 ms to show the Controller Cheat Sheet; release it to close. A quick tap
still sends `M`. The sheet shows your current bindings and shoulder-layer actions and hides rows whose
base and shoulder actions are both unbound. Xbox, PlayStation, and Nintendo controllers use their own
button labels/glyphs in the sheet and Virtual Keyboard, so follow the labels shown for your pad.

Press `L3 + R3` to toggle the built-in Virtual Keyboard for I.M.P. names and save labels. Use the D-pad
or stick to select a key. In Xbox labels, `A` types, `X` backspaces, `Y` toggles Shift, `Start` confirms,
and `B` closes; the overlay shows the corresponding buttons for other controller types. The keyboard
also offers digits and `BS`, `SHF`, `SPC`, `OK`, and `ESC` keys. While open, it consumes navigation
input so those presses do not trigger gameplay actions.

## 5. Where things go

| What | Default path |
|---|---|
| Install (binary, game folder, logs) | `${XDG_DATA_HOME:-~/.local/share}/ja2-native-port` (`--prefix`) |
| Game folder (Ja2.ini, Data, Profiles) | `<prefix>/game` |
| Saves | `<prefix>/game/Profiles/<profile>/SavedGames` |
| PNG screenshots (`F12`) | `<prefix>/game/Screenshots/` when launched normally |
| Launcher | `~/.local/bin/ja2-native-port` (`--bindir`, `--no-launcher`) |
| Desktop entry | `~/.local/share/applications/ja2-native-port.desktop` (`--appdir`) |
| Install logs | `<prefix>/logs/install-*.log`, `<prefix>/logs/detect.json` |

`--link` symlinks the base `.slf` files instead of copying them (saves about 1 GB; keep the original in place).
`--dry-run` shows every step and writes nothing.

To switch languages, install each verified language into a separate `--prefix` using
the same `--name`, `--bindir` and `--appdir`. Choose a language from the desktop entry's
actions or run `ja2-native-port --lang ru` (replace `ru` with the desired code).
Opening the launcher normally starts the most recently registered language. The
launcher reports an unavailable language or missing files before starting the game.

## 6. Building from source

Run `sh scripts/build-installer-c.sh --target linux-$(uname -m) --out bin` to build the 4 pure C11 installer/launcher tools, and `scripts/build-linux.sh --lang en --prefix DIR` to build the engine (`cmake`, `ninja` or `make`, `pkg-config`, `gcc` 12+ or `clang` 15+, SDL2, expat, Lua 5.1 `-dev` packages).

## 7. Update, repair, uninstall

- `--update`: re-runs the install in place. Keeps all saves, profile INIs, `Ja2.ini`, `controls.ini` and every
  setting you changed after the install (the installer remembers the values it wrote in `game/.preset-applied.json`).
- `--uninstall`: removes the install folder and the launcher files the installer made (files without its marker are
  never touched). It stops if there are saves; back them up, then re-run with `--yes`.

## 8. Campaigns, Unfinished Business (Tracona) & New Game Plus

Launching opens the native SDL2 Campaign & NG+ Selector (`ja2-campaign-gui`, with `ja2n-campaign` as the CLI
fallback). **Arulco Revisited 1.4 [RECOMMENDED]** is pre-selected by default.

Use the D-pad or left stick to select a campaign, `A` to play, `B` to quit, `X` to toggle NG+,
and `Y` to switch engine (Xbox button names). The launcher's buttons also accept mouse/touch input.

| Launcher control | Keyboard | Gamepad |
|---|---|---|
| PlusAI Artillery (`Balanced` / `Full`) | `R` | `LB` |
| Display (Linear / Sharp / Integer / CRT) | `V` | `RB` |
| Mute Unfocused | `M` | `Back` |
| Scan & Install Mods/ | `I` | `Start` |
| Sector Save (sector-entry autosaves) | `S` | select the on-screen button with the pointer |
| Rumble | `U` | select the on-screen button with the pointer |
| Remap Controls | `C` | select the on-screen button with the pointer |

Display, Sector Save, Mute, and Rumble choices apply to the game's `[Native]` settings.
Remap Controls starts the game's controller mapper. Sector Save uses the shared five-slot autosave
rotation and waits until sector entry is safe to save; game save restrictions still apply.

Finishing Arulco automatically exports your squad, including I.M.P. mercs, stats, XP, traits, alive/dead status,
and co-op ownership. The selector recommends **Tracona Expanded (Unfinished Business 1.13)** next. Finishing
Tracona unlocks free NG+ selection across all installed campaigns and Total Conversions.

- Pass `--ub-gog-installer PATH` for the GOG offline installer or `--ub-original DIR` (alias `--ub-base`) for
  an installed GOG, retail, or Steam copy of Unfinished Business. The installer checks the GOG 17724
  manifest first. Installed copies with different hashes are accepted when all required SLF archives
  pass structural validation. Missing or invalid required archives exit with status 4. The port ships zero game data.
- Pass `--tracona-expansion DIR` to merge conflict-free extra Tracona sectors. `tools/ub-sector-audit.py`
  protects UB's 15 surface and 8 underground story sectors.
- Use `--campaign-mod ID=PATH` for installable campaign mods. The selector lists these 19 campaigns.

| Act | Campaign | ID |
|---|---|---|
| 1 | Arulco Revisited 1.4 | `arulco-revisited` |
| 1 alt | JA2 v1.13 Vanilla | `ja2-113` |
| 2 | Tracona Expanded (UB 1.13) | `tracona-expanded` |
| 2 classic | Tracona Classic (UB 1.13) | `tracona-ub` |
| 3+ | Back to Business | `ub-b2b` |
| 3+ | Shady Job | `ub-shady-job` |
| 3+ | Sierra Gorda | `ub-sierra-gorda` |
| 3+ | Vietnam SOG '69 | `ub-sog69` |
| 3+ | Urban Chaos 1.13 | `tc-urban-chaos` |
| 3+ | Vengeance: Reloaded 1.13 | `tc-vengeance` |
| 3+ | Wildfire 6.07 on 1.13 | `tc-wildfire` |
| 3+ | Deidranna Lives! 1.13 | `tc-deidranna-lives` |
| 3+ | Arulco Vacations 1.13 | `tc-arulco-vacations` |
| 3+ | Night Ops 1.13 | `tc-night-ops` |
| 3+ | AIMNAS Bigmaps | `tc-aimnas` |
| 3+ | Arulco Folding Stock (AFS) 1.13 | `tc-afs` |
| 3+ | Renegade Republic 1.13 | `tc-renegade-republic` |
| 3+ | Biohazard 1.13 | `tc-biohazard` |
| 3+ | Bloody Grounds 1.13 | `tc-bloody-grounds` |

Every campaign enforces the same classic preset (`USE_NCTH = 0`, classic traits and inventory, Tons of Guns)
and mounts the Superset Unified Item Pool (`Data-Unified-Pool`, built by `tools/unified-item-pool.py`). It
preserves base IDs `0..1709` and merges campaign-exclusive weapons, ammo, armour, explosives, calibres,
attachments, and non-colliding sounds and icons into slots `1710..15999`, so mercs keep campaign-exclusive
gear across NG+ handoffs.

Run `scripts/build-linux.sh --ub --lang en --prefix DIR` to build the sibling `ja2-ub` binary from source.

## 9. Troubleshooting

| Symptom | What to do |
|---|---|
| exit 2, "mod archive not found" | download the archive from the printed links, pass `--mod PATH` |
| exit 3 | a tool or library is missing; the message names it |
| exit 4, base files or archive "do not match" | wrong edition or a damaged download; re-download, or `--force` |
| black screen or no window | run the launcher from a terminal; the `[ja2n] renderer ...` line shows the video path. `JA2N_RENDER_DRIVER=software` forces the software renderer |
| controller not used | check `[Native] input=` in `<prefix>/game/Ja2.ini` contains `pad` |

Report problems with the install log and the terminal output. Do not attach game files or saves from other people.
