# JA2 Native Port (working name)

> *JA2 Native Port is an unofficial, non-commercial fan project. It is not affiliated with, endorsed by, or
> sponsored by THQ Nordic, Strategy First, Sir-Tech, or any other rights holder of Jagged Alliance.
> "Jagged Alliance" and related names are trademarks of their respective owners and are used here only to
> describe compatibility. This project contains no game data; you need your own legally purchased copy of
> Jagged Alliance 2. The engine source code is a derivative of the Jagged Alliance 2 source code released by
> Strategy First Inc. in 2004 under the SFI Source Code License Agreement (see LICENSE); it may only be used
> for non-commercial purposes.*

An unofficial native 64-bit port of JA2 v1.13 (r7609, upstream 1dot13/source commit `af1f5c5e1`) and Unfinished
Business (`ja2-ub`) for Linux x86_64, Linux ARM64 (aarch64, including Khadas VIM1S), macOS Apple Silicon (arm64),
and Windows x64. Arulco Revisited 1.4 remains the default. The port supports 27 live-verified campaigns,
Reverse Chopper Extraction for up to six mercs, and 1–6 player local co-op, with controller, touch, mouse,
and keyboard input.

Free and non-commercial: no paid builds, no donations, no ads (SFI-SCLA, see `LEGAL.md`).

Public source repository: [kolim4801/one13-native](https://github.com/kolim4801/one13-native).

## What you need

- Your own copy of Jagged Alliance 2. Supported purchase: GOG "Jagged Alliance 2: Wildfire"; its bundled
  "Jagged Alliance 2 Classic" DLC (the original game) is the base data, and the per-language Classic builds come
  from the same purchase (D-042). Give the installer the Wildfire folder (it uses `Jagged Alliance 2 Classic/`
  inside it) or the Classic DLC offline installer. Other GOG/Steam/CD copies work if they match a manifest. The
  installer checks every base file against a SHA-256 manifest; verified so far: GOG Classic 6.08dlc build 67213 and
  GOG Gold build 80537 (English). Wildfire's own game data is not used (docs/plan/wildfire-extras.md).
- The mod archive(s) you want, downloaded yourself from the authors' pages (the installer prints the links).
  Default: the "SCI 7609 + Arulco Revisited 1.4" package. `--no-mods` installs plain 1.13 on the base game.
- Linux on x86_64 or aarch64 (glibc 2.38 or newer) with SDL2 (`libsdl2-2.0-0`) for the game and Python 3.8+ for the
  installer (package names: `docs/user-guide.md`). Since 1.0.1 Lua 5.1 and expat are linked into the release binaries.
  `7z`/`7zz` (7-Zip or p7zip) for the `.7z` mod archive; `innoextract` only if you install straight from the GOG `.exe`.
  The installer checks these up front and names the missing package.

## Quick start

From a release tarball:

```
tar xzf ja2-native-port-<version>-linux-<arch>.tar.gz
cd ja2-native-port-<version>-linux-<arch>
./install --gog-installer ~/Downloads/setup_jagged_alliance_2_classic_*.exe --mod ~/Downloads/SCI-7609-AR.7z
# or an installed copy: ./install --original ~/GOG\ Games/Jagged\ Alliance\ 2\ Wildfire --mod ~/Downloads/SCI-7609-AR.7z
ja2-native-port            # launcher in ~/.local/bin
```

From source (builds the binary first; needs cmake, a C++ compiler and the -dev packages):

```
installer/ja2n-install --original ~/GOG\ Games/Jagged\ Alliance\ 2 --build
```

Everything else (input choice, language, adult content, update, uninstall, troubleshooting): `docs/user-guide.md`.

Adult content note: `--adult-content on` (uncensored German brothel scenes, San Mona) is a deliberate
opt-in for adults only (fictional pixel content). It is off by default and data-only: nothing ships with
the port; when enabled, only your own hash-verified German data is used (`LEGAL.md` §5.3).

## Status

Released: 1.4.0 (2026-12-07, UX polish and stability fixes; see [CHANGELOG.md](CHANGELOG.md)). Native builds are available for Linux x86_64 and
aarch64, macOS arm64, and Windows x64. All 27/27 campaigns were live-verified on both Classic (`v1.1.0`) and
Tactical AI Plus (`ja2-ai` / `ja2-ub-ai`, including tactical combat turns in *Arulco Revisited*).
The MSI Claw and Apple Silicon were live playtested. The Windows build was verified via Wine and binary checks.
Local co-op with multiple physical controllers remains experimental. See `BACKLOG.md` for open items.

- **Controllers.** Bundled mappings in `installer/gamecontrollerdb.txt`. Hold `Back` for the Controller Cheat Sheet or press `L3 + R3` for the D-pad Virtual Keyboard, both with controller-type glyphs. Unbound cheat-sheet rows are hidden; optional controller rumble is enabled with `[Native] rumble=1`.
- **Display and screenshots.** `Shift+F11` cycles Linear, Sharp Pixel, Integer Sharp, and CRT modes; `Ctrl+F11` toggles aspect fit/stretch. `F12` saves PNG screenshots to `Screenshots/`, with a brief HUD toast.
- **Launcher and PlusAI.** Resume Last Campaign in one click, scan drop-in mods with `Scan & Install Mods/`, and choose `Balanced` or `Full` for PlusAI Artillery. Gamepad navigation and display, sector autosave, rumble, and Remap Controls buttons expand launcher setup. The Main Menu shows `+AI` when running Tactical AI Plus.
- **Audio, saves, and errors.** SDL switches playback devices without dropping active audio. Enable `Mute Unfocused` in the launcher or set `[Native] mute_unfocused=1` in the INI. Sector entry shares the five rotating autosave slots (`[Native] sector_autosave=1`). Missing-XML VFS logs are concise, and fatal errors show GUI popups.

## Licences

- `LICENSE`: the SFI Source Code License Agreement (verbatim) for the engine and everything derived from it.
- `LICENSES.md`: third-party components and their licences. `LEGAL.md`: what may be shipped and why.
- Game and mod data are never in this repository or in a release: the installer uses your own files.
- AI project credits go to [`travnik`](https://github.com/travnik/Ja2_AI_travnik) and [`sevenfm`](https://github.com/sevenfm/Ja2_AI). See the [campaign credits](CREDITS.md) and [permissions record](docs/outreach/PERMISSIONS-AND-CREDITS.md).
- The catalogue includes **27 verified campaigns**, including JA2/1 Metavira and Legion 2.
  Run `installer/ja2n-campaign --install-all-mods` to install campaign archives from a local
  `mods/` directory. Install the default Arulco Revisited 1.4
  base mod with `./install --mod /path/to/SCI-7609-AR.7z`.
  Run `installer/ja2n-campaign --credits` to display credits.
- `tools/aimnas-bigmap-complete.py` completes AIMNAS Bigmaps at 360×360.
- The optional `[RECOMMENDED]` Tactical AI Plus engines (`--engine plus-ai`), `ja2-ai` and
  `ja2-ub-ai`, are built and shipped alongside `ja2` and `ja2-ub`, with all five languages
  available for each engine. The VFS mounts `Data-PlusAI` above campaign overlays.

## For developers

Start with `HANDOVER.md` (state and next steps), `ARCHITECTURE.md`, `ROADMAP.md`, `BACKLOG.md`, `DECISIONS.md`.
Build: `scripts/build-linux.sh`; tests: `tests/unit/run.sh`, `tests/installer/run.sh`; release tarball:
`scripts/package.sh`; release check: `scripts/check-release.sh`. Device bring-up: `docs/vim1s.md`.
`src/` starts as the unmodified upstream import (commit 5a3452d); every change after that is a small commit,
so `git diff 5a3452d` shows the whole port. Modified upstream files carry a dated change notice on line 1.
