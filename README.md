# one13-native (JA2 Native Port)

> *JA2 Native Port (`one13-native`) is an unofficial, non-commercial fan project. It is not affiliated with, endorsed by, or
> sponsored by THQ Nordic, Strategy First, Sir-Tech, or any other rights holder of Jagged Alliance.
> "Jagged Alliance" and related names are trademarks of their respective owners and are used here only to
> describe compatibility. This project contains no game data; you need your own legally purchased copy of
> Jagged Alliance 2. The engine source code is a derivative of the Jagged Alliance 2 source code released by
> Strategy First Inc. in 2004 under the SFI Source Code License Agreement (see LICENSE); it may only be used
> for non-commercial purposes.*

An unofficial native 64-bit **C++17 & SDL2 / GLES2** port of **JA2 v1.13** (`r7609`, upstream `1dot13/source` commit `af1f5c5e1`) and **Unfinished Business** (`ja2-ub`) for **Linux `x86_64`**, **Linux `ARM64` (`aarch64`, including Khadas VIM1S)**, **macOS Apple Silicon (`arm64`)**, **Windows `x64`**, and **handhelds (MSI Claw)** — rebuilt cleanly for modern displays, smooth controls, and zero emulator overhead.

It ships all **5 languages (`EN / DE / FR / PL / RU`)**, defaults to **Arulco Revisited 1.4**, **Tactical AI Plus (`+AI`)**, and **CRT Scanlines**, and supports **27 live-verified campaigns**, **Reverse Chopper Extraction** (6 mercs by default at 640×480; scales automatically up to 8 or 10 mercs when squad size is raised via INI at higher resolutions; all active mercs via Strategic Map or Victory NG+), **Endless New Game Plus (`20+` runs)**, and **experimental `1–6` player local co-op**.

**100% free and non-commercial**: no paid builds, no paywalls, no ads (SFI-SCLA, see `LICENSE` and `LEGAL.md`).

## Official Links (`v1.7.6`)

- **Website, Guides & Downloads (`v1.7.6`)** for Linux `x86_64`, Linux `ARM64`, macOS `arm64`, and Windows `x64`. [Good Old Games Dev](https://goodoldgames.dev/page/jagged-alliance-2)
- **Good Old Games Dev Portal**: https://goodoldgames.dev
- **`v1.5.2` Devlog**: https://goodoldgames.dev/post/devlog-ja2-v152-c11-launcher-display-modes-27-campaigns
- **Video Showcase & Short**: [YouTube Release Showcase](https://www.youtube.com/watch?v=M64nwrCKsbY) · [9:16 YouTube Short](https://www.youtube.com/shorts/uIV_YXSpROU)
- **Bug Reports & Community Forum**: [Bug Forum (`#bugreport`)](https://goodoldgames.dev/en/social/hashtag/bugreport?content_type=thread) · [Port Forum Hub](https://goodoldgames.dev/en/social)
- **Public Source Repository**: [kolim4801/one13-native](https://github.com/kolim4801/one13-native)

## Key Features (`v1.7.6`)

- **Popup wrapping and campaign portraits (v1.7.6)**
  Multi-line confirmations render cleanly, and guest and Classic RPC portraits carry over reliably between campaigns.

- **Campaign consistency and guest mercs (v1.7.5)**
  Food, cantinas, deliveries, and merc backgrounds work across campaigns; protected guest mercs, story isolation, transfer confirmations, and NG+ fixes improve campaign switches.

- **Playback and save compatibility (v1.7.4)**
  Native Bink video and MP3 audio support mod content, alongside fixes for local co-op saves, legacy saves, UB veteran imports, and the disabled multiplayer menu.

- **IoV Revised in C11 (v1.7.3)**
  - Setup and the launcher generate the arsenal and all 27 campaign drop tables without Python. Source builds require the Expat development headers and static library. The legacy merger remains a development test reference only.

- **Urban Chaos and NG+ (v1.7.2)**
  Elhi now uses her Urban Chaos profile in A10. When the destination lacks a matching character, NG+ keeps the evacuee in reserve. Continue the same NG+ chain into a compatible campaign to bring them back.

- **Performance and Windowed Rendering (`v1.7.0`)**
  Seven optimization batches preserve shotgun RNG and pixel conversion parity. HUD border backing is 2.70× faster, and active walking and scrolling in Omerta A9 used 9.5% less CPU under Xvfb. Windowed mode now sizes the primary surface correctly at higher resolutions. [Release notes](CHANGELOG.md#v170-2026-12-22)
- **Pure-C11 SDL2 Setup Wizard & Launcher (`~135 KiB` Online Wizard + Light / Full Offline Packs)**
  Both graphical tools (`ja2-setup-gui`, `ja2-campaign-gui`) and CLIs (`ja2n-install`, `ja2n-campaign`) run in strict C11 with only `libc` + `SDL2` on Linux (`KERNEL32`/`msvcrt` + `SDL2.dll` on Windows; standalone Apple Silicon `.app` on macOS) — zero Python, 7-Zip, or C++ runtime overhead. Includes clear missing-original alerts, per-game Base `[B]` path setup (**Classic JA2**, **Unfinished Business**, **Local Mods**), automatic temp extraction cleanup, and a **first-run-only launcher lifecycle** (later starts boot your startup campaign directly; run `ja2-launcher` in the same folder anytime to change settings).
- **Live Display Modes (`CRT Scanlines` Default) & Aspect-Correct Grunty `06.STI` Preview**
  Preview **CRT Scanlines** (default), **Hyllian xBR Lv2 No-Blend**, **Linear Smooth**, **Sharp Pixel**, and **Integer Sharp** in `ja2-campaign-gui`, with an optional curved **CRT monitor mode** and save-aware widescreen presets. The aspect-correct Grunty `06.STI` preview includes zoom; `Shift+F11` cycles display modes, `Ctrl+F11` toggles aspect-fit/stretch, and `F12` saves PNG screenshots into `Screenshots/`.
- **27 Live-Verified Campaigns & Strict Savegame Isolation**
  Supports **Arulco Revisited 1.4** *(default)*, **JA2 v1.13 Vanilla**, **Tracona Classic & Expanded (UB 1.13)**, **Urban Chaos 1.13**, **Deidranna Lives! 1.13**, **Back to Business**, **Shady Job**, **Sierra Gorda**, **Vietnam SOG '69**, **Vengeance: Reloaded 1.13**, **Wildfire 6.07 on 1.13**, **Arulco Vacations 1.13**, **Night Ops 1.13**, **AFS 1.13**, **Renegade Republic**, **Biohazard**, **Bloody Grounds**, **Fight for Freedom**, **Sweet Revenge**, **Return to San Amaro**, **Critical Edge**, **Hard to Die**, **Rubicon (UB)**, **JA2/1 Metavira**, **Legion 2**, and **AIMNAS Bigmaps**. Layers mount deterministically via `bfVFS` without modifying original files, and every campaign keeps isolated `PROFILE_ROOT` / `SavedGames` per campaign and language (campaign transfers only happen via in-game **Reverse Chopper Extraction**).
- **Native Tactical AI Plus (`+AI`, Default Engine)**
  Every release bundles `ja2` / `ja2-ub` alongside `ja2-ai` / `ja2-ub-ai` (`Data-PlusAI` balance presets, `Balanced` / `Full` PlusAI Artillery toggles in the launcher).
- **98-Map Native AIMNAS Pipeline & Editor**
  `ja2-aimnas-editor` and native batch map/radar recipes support localized originals, incremental installer upgrades, and first-launch map rebuilding.
- **Endless New Game Plus Carry-Over (`20+` Runs)**
  Export any save (`--ngplus-export 0 ngplus.txt`) to carry surviving custom I.M.P.s (`1–6P`), A.I.M./M.E.R.C. veterans, permadeath state (`Quests.cpp`-safe), optional bank balance, and weapons/attachments into chained campaigns (`src/platform/ngplus.cpp`).
- **40 Custom Animated Camo I.M.P. Mercenary Avatars (`v6.1`)**
  Built-in Woodland, Urban, and Desert camo `.STI` portraits (`#220–#259` in `TableData/IMPPortraits.xml`) selectable alongside the classic roster.
- **Controllers, Touch, Virtual Keyboard, Audio QoL & Native Cutscenes**
  Bundled `SDL_GameControllerDB`, adaptive Xbox/PlayStation/Nintendo Cheat-Sheet Overlay (hold `Back`), `4×11` D-Pad Virtual Keyboard (`L3 + R3`), and campaign-skinned **per-player PAD mapper** (`--pad-mapper`) with controller/touch assignment. Includes optional rumble (`[Native] rumble=1`), native Smacker cutscenes, audio hot-switch, mute-unfocus, and rolling sector-entry autosaves (`AutoSave 1–3`).
- **Campaign-Native HUD, Side Scenery & Field Action Strip**
  Interactive **4:3 side scenery** from the first-party `Data-HudScenery` atlas follows weather and day/night lighting. Tactical/strategic field controls add sight-cover readouts, touch first-aid from bleeding warnings, and equipment, door, pickup, and roof-climb shortcuts. Set `[Native] tactical_actions=1` to show the action strip at narrower resolutions, or `0` to hide it.
- **In-Game Laptop Support Funds, Email Replies & Mercenary Forum**
  Campaign Support Funds offer mine pledges and monthly payout reports; the mail reader supports original reply exchanges. The Mercenary Forum includes over **5,000 unique daily posts per campaign**, contextual reactions, and story-NPC threads across all 27 campaigns.
- **Experimental 1–6 Player Local Co-op**
  Play together on one shared screen with per-player merc ownership (`P1`–`P6` boot pips, `2 px` portrait trims, compact turn hand-over pill via `Guide` / `RB+Start`), per-player mapping slots, and a controller hotplug reconnect dialog. Multiple physical controllers remain experimental.
- **Hardening & Verification (`v1.7.0`)**
  Builds on prior bug-hunt rounds, sanitizer checks, `27/27` E2E campaign boots, and MSI Claw / Khadas VIM1S verification. Includes the IoV Revised arsenal integration with Classic aiming and jamming, zero duplicates, and themed drops across all 27 campaigns, plus Round 21 and five IoV audit/fix rounds (see [CHANGELOG.md](CHANGELOG.md)).
  - Tactical Chopper Extraction works outside combat by checking `INCOMBAT` in place of `INCOMBAT | TURNBASED` in `src/Tactical/Merc Entering.cpp`.
  - In v1.6.6, all 27 campaigns passed 60-minute UBSan playtests with zero crashes, hangs, or unresolved UBSan errors. Full Offline installers bundle all 28 components, including IoV Revised Arsenal. That release added unified-pool binary object sanitization and hardened the engine and installer.

## What you need

- Your own legal copy of *Jagged Alliance 2* (and optionally *Unfinished Business* for UB campaigns). Supported purchase: GOG *Jagged Alliance 2: Wildfire*; its bundled *Jagged Alliance 2 Classic* DLC (the original game) is used as the base data, and per-language Classic builds come from the same purchase (D-042). Give the installer the Wildfire folder (it reads `Jagged Alliance 2 Classic/` inside it), GOG Classic/Gold, or a GOG `.exe` offline installer; every base file is verified against a SHA-256 manifest (verified: GOG Classic `6.08dlc` build `67213` and GOG Gold build `80537` EN). Wildfire's own game data is not used (`docs/plan/wildfire-extras.md`).
- **Mods (Light or Full Offline, zero external unpacker needed):**
  - **Light Installer:** Downloads pinned SHA-256-verified `.zip` mod archives via HTTPS `GET` on demand using pure C11 HTTP + pure C11 RFC 1951 inflate/ZIP64 (no `python3`, no `7z`).
  - **Full Offline All-Mods Installer:** Bundles all **28 components** including the 26 mod archives, HUD scenery and Legion 2 languages for offline setup (1-click GUI or `--offline`). Default selects all campaigns; `--ar` installs Arulco Revisited 1.4 only; `--base-only` / `--no-mods` installs plain 1.13 on the base game.
- **Runtime tools:** Zero Python, zero 7-Zip, and zero C++ stdlib runtime required; `innoextract` is only needed on Linux/macOS when extracting directly from a GOG `.exe` installer.

## Quick start

One-click Light or Full Offline `.run` on Linux (or `.zip` / `-setup.exe` on Windows, `.dmg` on macOS from https://goodoldgames.dev/page/jagged-alliance-2):

```sh
chmod +x ja2-native-port-1.7.6-linux-x86_64-light.run
./ja2-native-port-1.7.6-linux-x86_64-light.run
# Or headless CLI:
./ja2n-install --original ~/GOG\ Games/Jagged\ Alliance\ 2\ Wildfire
./ja2n-install --credits    # list license disclaimer & all mod author credits
ja2-native-port             # launches startup campaign (run ja2-launcher to reconfigure)
```

From source (`bin/` C11 tools + game engine):

```sh
sh scripts/build-installer-c.sh --target linux-$(uname -m) --out bin
bin/ja2n-install --original ~/GOG\ Games/Jagged\ Alliance\ 2 --yes
```

Everything else (input choice, language, adult content, update, uninstall, troubleshooting): `docs/user-guide.md`.

Adult content note: `--adult-content on` (uncensored German brothel scenes, San Mona) is a deliberate opt-in for adults only (fictional pixel content). It is off by default and data-only: nothing ships with the port; when enabled, only your own hash-verified German data is used (`LEGAL.md` §5.3).

## Customizing Hard Limits (Resolution, Squad Size & Max Mercs — Not Default)

> **Retro Default Notice:** This port intentionally defaults to the authentic **1999 retro experience** — low-resolution **`640×480`** pixel art (hardware-scaled with CRT Scanlines / Sharp / Integer modes) and classic **6-merc squads**. Raising resolution, squad size, or roster limits is **not default** on this port and is documented below only for advanced players who want to experiment.

- **Launcher Persistence Note (`installer/manifests/campaigns.json`):** Because `ja2-campaign-gui` / `ja2n-campaign` applies `"unified_gameplay_preset"` from `installer/manifests/campaigns.json` into `Ja2.ini` and `Profiles/<Campaign>/Ja2_sp.ini` before launching, update **`installer/manifests/campaigns.json`** (`"unified_gameplay_preset"`) so custom `SCREEN_RESOLUTION` and `SQUAD_SIZE` values persist across launcher runs (or edit `game/Ja2.ini` and `game/Profiles/<Campaign>/Ja2_sp.ini` directly when launching `bin/ja2*` manually).
- **Resolution (`Ja2.ini` → `[Ja2 Settings]` → `SCREEN_RESOLUTION`):**
  - `0` = **`640×480`** *(Port Default — authentic 1999 retro; locks `SQUAD_SIZE` to `6`)*
  - `2` = `800×600` *(unlocks `SQUAD_SIZE = 8`)* · `4` = `1280×720` *(up to `8`)*
  - `5` = **`1024×768`** *(minimum resolution required to unlock `SQUAD_SIZE = 10`)*
  - Common widescreen / HD codes: `6` = `1280×768`, `8` = `1366×768`, `9` = `1280×800`, `10` = `1440×900`, `11` = `1600×900`, `12` = `1280×960`, `19` = `1680×1050`, `20` = `1920×1080`, `21` = `1600×1200`, `22` = `1920×1200`, `23` = `2560×1440`, `24` = `2560×1600`
  - `25` = Custom resolution (also set `CUSTOM_SCREEN_RESOLUTION_X` and `CUSTOM_SCREEN_RESOLUTION_Y` under `[Ja2 Settings]`, minimum `640×480`).
- **Mercs per Squad (`Profiles/<Campaign>/Ja2_sp.ini` → `[JA2 Singleplayer Initial Settings]` → `SQUAD_SIZE`, also selectable on the New Game screen once resolution is raised):**
  - `6` *(Port Default)*, `8` *(requires `>= 800×600`)*, or **`10`** *(per-squad hard ceiling; requires `>= 1024×768`)*.
  - *Savegame warning:* Loading an `8`-merc save below `800×600` or a `10`-merc save below `1024×768` is refused by the engine.
- **Total Active Player Mercs (`Profiles/<Campaign>/Ja2_Options.INI` → `[System Limit Settings]` → `MAX_NUMBER_PLAYER_MERCS`):**
  - Default `24`, compiled engine hard ceiling **`32`** (`1`–`32`).
  - *Savegame warning:* Changing `MAX_NUMBER_PLAYER_MERCS` (or enemy/militia/civilian slot limits) breaks compatibility with existing savegames — only change before starting a new campaign.
- **Reverse Chopper Extraction vs Strategic / NG+ Limits:**
  - **Tactical Chopper Extraction** (`Options → Chopper` inside an outdoor tactical sector) scales automatically to your active `SQUAD_SIZE` (`6` mercs by default at `640×480`, or up to **`8`** at `>= 800×600` and **`10`** at `>= 1024×768` in `src/Tactical/Merc Entering.cpp`).
  - **Strategic Map Extraction** (`Options → Chopper` from the Strategic Map) and **Victory / `--ngplus-export` Carry-Over** transfer **all active player mercs** (up to your configured `MAX_NUMBER_PLAYER_MERCS`, hard cap `32`).

## Hardware and Platform Verification (`v1.7.0`)

| Target Platform | Hardware / Environment | Verification & Status |
| :--- | :--- | :--- |
| **Linux `x86_64`** | MSI Claw Handheld + Desktop | Live-verified: 27/27 campaigns, CRT/Linear/Sharp/Integer preview, Wayland Intel LNL Mesa OpenGL ES 3.2, Xbox pad |
| **Linux `ARM64`** | Khadas VIM1S | Live-verified: 27/27 campaigns, Mali-G31 Panfrost Wayland GLES 3.1, OverlayFS + `ro,noatime` mount preserved |
| **macOS Apple Silicon** | `arm64` | Native GNU GCC (`gcc-16`) `.dmg`, `-all-mods.dmg`, and `.tar.gz` ad-hoc signed with bundled dylibs and SHA-256 verified |
| **Windows `x86_64`** | Windows 10 / 11 / Wine | All 24 `.exe` binaries verified clean DLL imports + Wine `--version`, NSIS `-setup.exe` & `-all-mods.zip` verified |

## Credits, Upstream Projects & Mod Preservation Permissions

Players always supply their own legally purchased copy of *Jagged Alliance 2* and/or *Unfinished Business*.

- **Sir-Tech Canada & Strategy First** — Original *Jagged Alliance 2* and *Jagged Alliance 2: Unfinished Business* (engine source governed by SFI-SCLA).
- **JA2 v1.13 Team** — Community v1.13 engine and game directory: [1dot13/source](https://github.com/1dot13/source) · [1dot13/gamedir](https://github.com/1dot13/gamedir).
- **`travnik`** — [Ja2_AI_travnik](https://github.com/travnik/Ja2_AI_travnik) (Tactical `+AI`). Written permission granted on 2026-12-02.
- **`sevenfm`** — [Ja2_AI](https://github.com/sevenfm/Ja2_AI) (JA2 v1.13 r7609 & `7609+AI`). Written permission granted on 2026-12-02 under SFI-SCLA terms.
- **`smeagol` (creator), `tais` (maintainer) & AIMNAS Contributors** — [AIMNAS Bigmaps (`aimnas/core`)](https://github.com/aimnas/core). Preservation use confirmed on 2026-12-02.
- **Campaign & Community Mod Authors (All 27 Live-Verified):** Arulco Revisited 1.4 (JA2 v1.13 Team, JAsmine & Beka, Strohmann, CVB, GreenEyes, Kitty / [The Bear's Pit](https://thepit.ja-galaxy-forum.com/index.php?t=msg&th=25108)), Urban Chaos 1.13 & Deidranna Lives! 1.13 (The Mod Squad, Wil473), Tracona Classic & Expanded (Sir-Tech Canada, JA2 v1.13 Team, Will Gates, Bear's Pit UB Campaign One contributors), Back to Business / Shady Job / Sierra Gorda / Vietnam SOG '69 (V.d.M., Neyros & Inshy, Becoming X), Vengeance: Reloaded 1.13 (Hawkeye, Scheinworld, Vengeance: Reloaded Team, The Scorpion / [andrzejfalkowski.pl](https://andrzejfalkowski.pl/javr.html)), Wildfire 6.07 on 1.13 (Jax / Jelinobas, `smeagol`, silversurfer), Arulco Vacations 1.13 / Night Ops 1.13 / AFS 1.13 (edmortimer, The Agony Authorities, Wil473), Renegade Republic / Biohazard / Bloody Grounds / Fight for Freedom / Sweet Revenge / Return to San Amaro (The Scorpion, Zephalo, Badbiker, Khelbun, Patrizier, Nitrat & Azrael, Cobain & campaign teams), Critical Edge / Hard to Die / Rubicon (UB) & JA2/1 Metavira / Legion 2 ([JACenter.pl](https://jagged-alliance.pl/) & respective teams).
- Full attributions live in [CREDITS.md](CREDITS.md), [permissions record](docs/outreach/PERMISSIONS-AND-CREDITS.md), `./ja2n-install --credits`, and `Credits [K]` in the launcher.

## Licences & For Developers

- `LICENSE`: the SFI Source Code License Agreement (verbatim) for the engine and everything derived from it (non-commercial only).
- `LICENSES.md`: third-party components and their licences. `LEGAL.md`: what may be shipped and why.
- Copyrighted original Jagged Alliance 2 data files are never included in Git or installers: you must supply your own copy.
- Public source repository: [kolim4801/one13-native](https://github.com/kolim4801/one13-native) (exported via `scripts/export-public-source.sh`).
- Developer docs: `HANDOVER.md`, `ARCHITECTURE.md`, `ROADMAP.md`, `BACKLOG.md`, `DECISIONS.md`, and `docs/vim1s.md`.
- Build: `scripts/build-linux.sh`, `scripts/build-macos.sh`, `scripts/build-windows.sh`, `scripts/build-installer-c.sh`; tests: `tests/unit/run.sh`, `tests/installer/run.sh`; release & hygiene check: `scripts/package.sh`, `scripts/check-release.sh`.
- `src/` starts as the unmodified upstream import (commit `5a3452d`); every change after that is a small commit, so `git diff 5a3452d` shows the whole port. Modified upstream files carry a dated change notice on line 1.

## Support & Voluntary Donations

**We do not ask for money — this port is 100% free and open source** under non-commercial fan-project terms (SFI-SCLA): there are **zero paid builds, zero paywalls, zero ads, and zero locked features or supporter-only perks**.

If you enjoy the project and would like to help keep our **servers, the [goodoldgames.dev](https://goodoldgames.dev) website, test hardware, and future classic-port work** running, any voluntary help is genuinely appreciated:

- **Voluntary Support / Donate Page:** https://goodoldgames.dev/page/donate *(one-time donation or optional monthly supporter tier via Hedgehog Studios — pure support, no paywalls or extra perks)*
- **Good Old Games Dev Website:** https://goodoldgames.dev
