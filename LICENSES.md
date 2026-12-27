# Third-party licences

Audit of `src/` (upstream 1dot13/source `af1f5c5e1`, import commit `2ae263f`) on 2026-10-30.
This is not legal advice. Have it reviewed before the public launch (see `LEGAL.md`).
Exact paths to remove are in `docs/purge-list.txt`.

"Redistributable" means: may this item be in the public source repo of this project?

## 1. The game code itself

| Component | Path | Licence | Redistributable | Notes |
|---|---|---|---|---|
| JA2 engine source (Sir-Tech Canada, 1999), released 2004 by Strategy First with JA2 Wildfire | most of `src/` | SFI Source Code License Agreement (SFI-SCLA), non-commercial | Yes, non-commercial only, with verbatim SFI-SCLA, change notices with dates, no broader licence | See `LEGAL.md` §2. Upstream 1.13 repo has no LICENSE file, so we add the verbatim text ourselves. |
| JA2 v1.13 mod changes (community, SVN 2005-2022, GitHub since 2022) | most of `src/` | None stated. Derivative of SFI code, so SFI-SCLA terms apply (clause 3) | Yes, under SFI-SCLA (same as upstream public GitHub) | Contributors never signed a licence. Open question Q2 in `LEGAL.md`. |
| Original game strings | `src/Utils/_*Text.cpp` | SFI-SCLA ("Copyright (C) 1999 Sir-tech Canada Ltd." notices) | Yes (part of the SFI release) | Notices must not be removed (clause 1). |
| ModularizedTacticalAI | `src/ModularizedTacticalAI/` | None stated, 1.13 contribution | Yes, under SFI-SCLA | |
| ja2export tool | `src/ext/export/` | None stated, 1.13 contribution | Yes, under SFI-SCLA | |
| Windows resource script, app icon | `src/Res/ja2.rc`, `src/Res/jagged3.ico` | SFI-SCLA; icon is original game artwork | .rc: yes. Icon: **no** (artwork/branding) | Icon in purge list. |

## 2. Vendored open-source code (source files in the tree)

| Component | Version | Path | Licence | Redistributable | Plan |
|---|---|---|---|---|---|
| bfVFS (Bitfox VFS) | 1.13 fork | `src/ext/VFS/` | LGPL-2.1 (`COPYING`) | Yes | Keep. Linked statically into an SFI-SCLA program: LGPL §6 needs relinkability; we ship full source, so OK. Keep `COPYING`. |
| LZMA SDK (7z) | 9.22 beta | `src/ext/VFS/ext/7z/` | Public domain (`doc/lzma.txt`) | Yes | Keep. |
| UTF8-CPP (utfcpp) | 2.3.4 | `src/ext/VFS/ext/utfcpp/` | BSL-1.0 | Yes | Keep. |
| zlib | 1.2.8 | `src/ext/zlib/` | Zlib | Yes | Prefer system zlib; keep or drop. |
| zlib (old header copy) | 1.0.4 | `src/Standard Gaming Platform/ZLIB.H` | Zlib | Yes | Obsolete; drop when convenient. |
| stb_vorbis | 1.22 | `src/ext/stb_vorbis/stb_vorbis.c` | Public domain / MIT (licence text at end of the file) | Yes | Keep. Ogg Vorbis decode for the native SDL2 audio backend (D-041); unmodified upstream file from nothings/stb. |
| dr_mp3 | 0.7.5 | `src/ext/dr_mp3/` | Public Domain / MIT-0 (`docs/third-party/dr-mp3-LICENSE.txt`) | Yes | MP3 decoding. |
| Hyllian xBR Lv2 No Blend | 2011–2016 | `Shaders/xbr/xbr-lv2-noblend.glsl` | MIT | Yes | Shader and notice preserved verbatim from [libretro/glsl-shaders](https://github.com/libretro/glsl-shaders/blob/master/xbr/shaders/xbr-lv2-noblend.glsl). |
| libsmacker | master 2026-09 (greg-kennedy) | `src/ext/libsmacker/` | LGPL-2.1 (`COPYING`) | Yes | Keep. Smacker (.smk) video decode for the native player (D-043). One local patch: `smk_free` tolerates NULL (upstream assert aborted on a failed open of a corrupt file). Statically linked like bfVFS (LGPL §6, full source shipped). |
| libbinkdec | Vendored snapshot | `src/ext/libbinkdec/` | LGPL-2.1 or later (`src/ext/libbinkdec/COPYING`) | Yes | Bink video and audio decoding. Local patches for C++14 compatibility and input bounds checks. |
| libpng | 1.2.50 | `src/ext/libpng/` | libpng licence | Yes | Prefer system libpng (1.6); keep `LICENSE`. |
| Lua (headers only) | 5.1 | `src/lua/lua.h`, `luaconf.h`, `lualib.h`, `lauxlib.h` | MIT | Yes | Build against system Lua 5.1 or vendor full Lua 5.1.5 source (MIT). The other files in `src/lua/` are 1.13 code (SFI-SCLA). |
| Expat (header only) | 1.95.x | `src/Standard Gaming Platform/expat.h` | MIT | Yes | Use system libexpat (MIT). |
| Chromium debug_util | 2006-2009 | `src/Standard Gaming Platform/debug_util.*`, `debug_win_util.cpp` | BSD-3-Clause | Yes, keep notice | Windows-only; drop or keep with notice. |
| Console 1.5 (Marko Bozikovic) | 1.5 (2005) | `src/Console/` | **GPL-2.0-or-later** | **No** (GPL cannot be combined with the SFI-SCLA non-commercial restriction; linked into the exe as Console.lib) | Purge, replace with own code. |
| RakNet headers | 3.401 | `src/Multiplayer/raknet/*.h` | CC BY-NC 2.5 **or** GPL-2.0+ **or** commercial (per header) | **Unclear** | Purge. Multiplayer off in first release; later port to RakNet 4.x (BSD-style + patent grant, github.com/facebookarchive/RakNet) or SLikeNet (MIT). |
| "Debugging Applications" code (John Robbins, Microsoft Press) | 1997-2000 | parts of `src/Standard Gaming Platform/ExceptionHandling.cpp` | "All rights reserved", book licence unknown | **Unclear** | Replace with own crash handler. |

## 3. Proprietary SDK files (binaries and headers): all must go

| Component | Path | Owner / licence | Redistributable | Replacement (licence verified 2026-10-30) |
|---|---|---|---|---|
| Smacker 3.2f import lib + header | `src/SMACKW32.LIB`, `SMACK.H`, `RAD.H`, `radbase.h`, `Utils/RADMAL*.I` | RAD Game Tools (now Epic Games), proprietary | **No** | libsmacker, LGPL-2.1 (github.com/greg-kennedy/libsmacker), or FFmpeg libavcodec (LGPL-2.1+) |
| Bink 1.5J import lib + header | `src/binkw32.lib`, `src/Utils/bink.h` | RAD Game Tools, proprietary | **No** | FFmpeg libavcodec Bink decoder (LGPL-2.1+), build without GPL parts |
| Miles Sound System import lib + headers | `src/mss32.lib`, `Mss.h`, `Mss-old.h` | RAD Game Tools, proprietary | **No** | SDL2 audio (Zlib), optional SDL2_mixer (Zlib) |
| FMOD 3.75 import lib + headers | `src/fmodvc.lib`, `fmod.h`, `fmod_errors.h` | Firelight Technologies, proprietary | **No** | SDL2 audio / SDL2_mixer (Zlib); Ogg via libvorbis (BSD-3-Clause) if needed |
| DirectDraw / DirectSound headers + lib | `ddraw.h`, `dsound.h`, `ddraw.lib` | Microsoft, "All Rights Reserved" | **No** | SDL2 video/render + audio (Zlib) |
| DirectSound sample code | `src/Utils/dsutil.*` | Microsoft, "All Rights Reserved" | **No** | own code on SDL2 |
| Intel VTune API | `src/VtuneApi.h`, `src/VtuneApi.lib` | Intel, proprietary | **No** | none needed (profiling hooks removed) |
| RakNet 3.401 prebuilt libs + PDB/IDB | `src/Multiplayer/raknet/*.lib/.pdb/.idb` | Jenkins Software, see above | **No** (binaries) | see RakNet row above |
| Expat / Lua prebuilt libs | `src/libexpatMT.lib`, `src/lua51*.lib` | MIT (allowed, but binaries in a source repo are unwanted) | Licence: yes; policy: **no** | system libexpat, system/vendored Lua 5.1 |

## 4. New dependencies of the native port (planned)

| Dependency | Licence (verified 2026-10-30) | Use | Link |
|---|---|---|---|
| SDL2 | Zlib | video, input, audio, gamecontroller, touch | https://github.com/libsdl-org/SDL |
| SDL_GameControllerDB (`gamecontrollerdb.txt`) | Zlib | `installer/gamecontrollerdb.txt` is bundled in release packages under the Zlib license | https://github.com/mdqinc/SDL_GameControllerDB |
| libsmacker | LGPL-2.1 | Smacker (.smk) intro/cutscene videos | https://github.com/greg-kennedy/libsmacker |
| FFmpeg (libavcodec/libavformat, LGPL build only) | LGPL-2.1-or-later (no `--enable-gpl`/`--enable-nonfree`) | Bink (.bik) videos, only if AR/1.13 data needs Bink | https://ffmpeg.org/legal.html |
| Lua 5.1.5 | MIT | 1.13 scripting (statically linked in release packages since 1.0.1; notice in `docs/third-party/lua-5.1-LICENSE.txt`) | https://www.lua.org/license.html |
| libexpat | MIT | XML data loader (statically linked in release packages since 1.0.1; notice in `docs/third-party/expat-COPYING.txt`) | https://github.com/libexpat/libexpat |
| zlib, libpng | Zlib, libpng | VFS / images | system packages |
| libsamplerate (optional) | BSD-2-Clause | audio resampling | https://github.com/libsndfile/libsamplerate |

Rules for new dependencies: permissive (Zlib, MIT, BSD, BSL) or LGPL with dynamic linking or full-source
distribution. **No GPL** (incompatible with the SFI-SCLA non-commercial restriction). Log each new one here.

## 5. Licence of this project

- Every file derived from the SFI release or from 1.13: SFI-SCLA. `LICENSE` is the verbatim text, byte for byte
  from https://github.com/dariusk/ja2/blob/master/SFI%20Source%20Code%20license%20agreement.txt (SHA-256
  f78ace6a6cfd40cb1b49de2e5fd4a113ebc58cab4864e4a4e5fffd428005c7fd, fetched 2026-11-01). The ja2-stracciatella copy
  differs only in trailing spaces. Not yet compared with the Wildfire CD original (LEGAL Q1).
- Change notices (SFI-SCLA clause 4): every modified upstream file carries a dated line-1 notice
  (`// Modified YYYY-MM-DD by the JA2 Native Port contributors: ...`). `tools/add-change-notices.py --check` lists files
  that lack one; `scripts/check-release.sh` fails on them.
- New files written from scratch (platform layer, installer, scripts): licence still to be decided, see
  `LEGAL.md` open question Q3.

## 5a. Tools the installer calls (installed by the user, never shipped)

| Tool | Licence | Use |
|---|---|---|
| Python 3 | PSF-2.0 | runs the installer (stdlib only) |
| innoextract | Zlib | unpacks the user's GOG offline installer (`--gog-installer`) |
| 7-Zip / p7zip (`7zz`, `7z`, `7za`) or bsdtar | LGPL-2.1-or-later (+ unRAR restriction, BSD-3 parts) / BSD-2 | unpacks `.7z` mod archives |

## 6. Mods and game data (installer, not part of the repo)

Full table, sources and reasoning: `LEGAL.md` §5.1. Rule: bundle only with an explicit licence or permission.
Otherwise the installer fetches from the official source (after the project maintainer's OK, Q5/Q9) or asks the user to supply the files.
Base game data is always the user's own.

| Component | Author(s) | Licence / permission | Distribution |
|---|---|---|---|
| Original JA2 data incl. GOG `Music.slf` | Sir-Tech / THQ Nordic | proprietary | user-supplied only |
| JA2 v1.13 r7609 data (incl. Tons of Guns, Sci-Fi, UB add-ons) | JA2 v1.13 team | none (no LICENSE) | fetch from official Bear's Pit repository (Q5/Q9) or user-supplied |
| 7609 SCI / "SCI 7609 + AR 1.4" | Kitty (assembly) | none | user-supplied |
| Arulco Revisited 1.4 | JAsmine & Beka | none found | user-supplied (Q8) |
| AR 1.4 for 7609 | Strohmann | none; uploaded "without their explicit formal permission" | user-supplied (Q8) |
| CVB bug-fix patch | CVB | none | user-supplied; fetch only if Q9 |
| Greeneyes strategic map | GreenEyes | none | user-supplied (Q8) |
| `german.cp` keyboard table | 1.13 German release | none | replace with our own written table (Q10) |
| INI settings preset | this project | our own | bundled as values only |
| cnc-ddraw / DDrawCompat | FunkyFr3sh / narzoul | MIT / open source | not shipped (not needed natively) |
| Merc Profile Editor | third party | GPL-3.0 | not shipped |

