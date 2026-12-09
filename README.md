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
- **Mods (Light or Full Offline, zero external unpacker needed):**
  - **Light Installer:** Downloads pinned SHA-256-verified `.zip` mod archives via HTTPS `GET` on demand using pure C11 HTTP + pure C11 RFC 1951 inflate/ZIP64 (no `python3`, no `7z`).
  - **Full Offline All-Mods Installer:** Bundles all **25 verified `.zip` mod archives** (`4.16 GiB`) unlocking all **27 campaigns** offline out of the box (1-click GUI or `--offline`). Default selects `All 27 Campaigns`; `--ar` installs Arulco Revisited 1.4 only; `--base-only` / `--no-mods` installs plain 1.13 on the base game.
- **Runtime:** Pure C11 installers & GUIs (`libc` + `SDL2` on Linux; `KERNEL32`/`msvcrt` + `SDL2.dll` on Windows; Apple Silicon `.app` on macOS). Zero Python, zero 7-Zip, and zero `libstdc++`/`libc++` required; `innoextract` is only needed on Linux/macOS when unpacking straight from a GOG `.exe`.

## Quick start

One-click Light or Full Offline `.run` on Linux (or `.zip`/`-setup.exe` on Windows, `.dmg` on macOS):

```sh
chmod +x ja2-native-port-1.5.2-linux-x86_64-light.run
./ja2-native-port-1.5.2-linux-x86_64-light.run
# Or headless CLI:
./ja2n-install --original ~/GOG\ Games/Jagged\ Alliance\ 2\ Wildfire
./ja2n-install --credits    # list license disclaimer & all mod author credits
ja2-native-port             # launches the Campaign Selector GUI
```

From source (`bin/` C11 tools + game engine):

```sh
sh scripts/build-installer-c.sh --target linux-$(uname -m) --out bin
bin/ja2n-install --original ~/GOG\ Games/Jagged\ Alliance\ 2 --yes
```

Everything else (input choice, language, adult content, update, uninstall, troubleshooting): `docs/user-guide.md`.

Adult content note: `--adult-content on` (uncensored German brothel scenes, San Mona) is a deliberate
opt-in for adults only (fictional pixel content). It is off by default and data-only: nothing ships with
the port; when enabled, only your own hash-verified German data is used (`LEGAL.md` §5.3).

## Status

Released: 1.5.2 (2026-12-09, 10-round C11 launcher/installer hardening, per-original Classic/UB path setup, display mode previews, Light & Full Offline installers across all 4 platforms; see [CHANGELOG.md](CHANGELOG.md)). Native builds are available for Linux `x86_64` and `aarch64`, macOS `arm64`, and Windows `x64`. All 27/27 campaigns were live-verified on both Classic and Tactical AI Plus (`ja2-ai` / `ja2-ub-ai`).

- **Pure C11 One-Click Setup & Launcher.** Both GUIs (`ja2-setup-gui`, `ja2-campaign-gui`) and CLIs (`ja2n-install`, `ja2n-campaign`) run natively in strict C11 with zero Python or C++ runtime overhead.
- **Controllers.** Bundled mappings in `installer/gamecontrollerdb.txt`. Hold `Back` for the Controller Cheat Sheet or press `L3 + R3` for the D-pad Virtual Keyboard, both with controller-type glyphs. Optional controller rumble (`[Native] rumble=1`).
- **Display and screenshots.** `Shift+F11` cycles Linear, Sharp Pixel, Integer Sharp, and CRT modes; `Ctrl+F11` toggles aspect fit/stretch. `F12` saves PNG screenshots to `Screenshots/`.
- **Launcher and PlusAI.** Resume Last Campaign, `INSTALL MOD` / `Install All / Scan Mods`, `Credits [K]`, and Balanced/Full PlusAI Artillery toggles.

## Licences

- `LICENSE`: the SFI Source Code License Agreement (verbatim) for the engine and everything derived from it (non-commercial only).
- `LICENSES.md`: third-party components and their licences. `LEGAL.md`: what may be shipped and why.
- Copyrighted original Jagged Alliance 2 data files are never included in Git or installers: you must supply your own copy.
- AI & engine credits go to JA2 v1.13 Team, [`travnik`](https://github.com/travnik/Ja2_AI_travnik), and [`sevenfm`](https://github.com/sevenfm/Ja2_AI). Full campaign & mod attributions live in [CREDITS.md](CREDITS.md), [permissions record](docs/outreach/PERMISSIONS-AND-CREDITS.md), `--credits`, and the GUI.
- Public source repository: [kolim4801/one13-native](https://github.com/kolim4801/one13-native) (exported via `scripts/export-public-source.sh`).

## For developers

Start with `HANDOVER.md` (state and next steps), `ARCHITECTURE.md`, `ROADMAP.md`, `BACKLOG.md`, `DECISIONS.md`.
Build: `scripts/build-linux.sh`; tests: `tests/unit/run.sh`, `tests/installer/run.sh`; release tarball:
`scripts/package.sh`; release check: `scripts/check-release.sh`. Device bring-up: `docs/vim1s.md`.
`src/` starts as the unmodified upstream import (commit 5a3452d); every change after that is a small commit,
so `git diff 5a3452d` shows the whole port. Modified upstream files carry a dated change notice on line 1.
