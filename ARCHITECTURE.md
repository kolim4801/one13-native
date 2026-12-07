# ARCHITECTURE

## Source base
`src/` = upstream 1dot13/source commit af1f5c5e1 (Build 7606; released as 1.13 r7609). About 590k lines of game code (excluding `ext/`), C++ (MSVC dialect, VS2005 to VS2013 projects), Windows-only. Upstream master (294a305a6, post-2022) has CMake and clang-cl/mingw presets but is NOT the base: it differs from r7609 in data and save compatibility. Use it only as a reference for portability fixes.

## Layers (target design)
- `src/Standard Gaming Platform/` (SGP): the hardware abstraction already in the game. Port by replacing implementations, not call sites:
  - Video: `DirectDraw Calls.cpp`, `DirectX Common.cpp`, `video.cpp`, `vsurface`, `vobject` (DirectDraw surfaces) -> software 16 bpp surfaces in RAM + one SDL2 streaming texture, presented with aspect-fit and linear filter, vsync/60 fps cap.
  - Input: `input.cpp`, `mousesystem`, keyboard hooks -> SDL2 events. Controller (SDL_GameController) and touch (SDL finger events) are translated to the same mouse/keyboard queue.
  - Audio: `soundman.cpp`, `Mss.h` (Miles) / FMOD binaries -> SDL2 audio + decoder (WAV, OGG, MP3 per VFS data), mixer in our code.
  - Video playback: `smack` (Smacker) and Bink -> libsmacker (open source); Bink skipped or replaced if data needs it.
  - Files: `FileMan.cpp`, `ext/VFS` (the 1.13 virtual file system, already has CMake) -> POSIX paths, case-insensitive lookup, `/` separators.
  - Threads/timers/critical sections: Win32 -> std::thread, std::mutex, SDL timers.
- `src/Standard Gaming Platform/` also holds ~10 assembly files (x86 inline asm, MSVC): replace with portable C/C++ (blitters, `Mem Man`, `sgp` helpers).
- Wide strings: Windows `wchar_t` is 16 bit, Linux 32 bit. 5,423 wide-string calls. Plan: a `wchar16`/`CHAR16` typedef of `char16_t` with our own `wcs*` wrappers (no `<wchar.h>` dependency) so save files and XML data stay binary compatible. Decision pending in DECISIONS.md D-003.
- Compat layer (new, `src/platform/`): `win_compat.h` with typedefs (DWORD, HANDLE, BOOL, etc.), Win32 API shims actually used, `_stricmp`, `_snprintf`, etc.

## Save compatibility
Saves must stay binary compatible with the Windows build (struct packing, 32-bit `long`!). On LP64 Linux `long` is 64 bit: audit `UINT32/INT32` typedefs and any `long`, `DWORD` use in saved structs. Test: load a Windows save from the Wine install in the native build (read-only copy).

## Data layout (runtime)
VFS config `vfs_config.AR.ini`: SlfLibs (Data/*.slf) -> Data -> Data-1.13 -> Data-AR -> Profiles/UserProfile_JA2AR (write). Native build reads the user's own installed files; no data in repo.

## Platforms
Linux x86_64 and aarch64 (both little-endian, LP64). Test: Lima VMs on the Mac (aarch64 native, x86_64 emulated), then final tests on the MSI Claw.

**Hard requirement (D-038):** the low end is the Khadas VIM1S (ARM64, Amlogic S905Y4 4x Cortex-A35, 2 GB RAM class, Mali-G31, GLES2, no X required). Design for low CPU/RAM/GPU use, small binaries and few dependencies (SDL2 plus the libraries the game already uses: expat, lua5.1, zlib/png in-tree). Budget (BACKLOG P-1): GameLoop >= 95/s, GameLoop avg <= 1 ms / max <= 50 ms outside loads, present avg <= 5 ms, tactical CPU idle <= 15 % and walking/scrolling <= 50 % of one Cortex-A35 core, RSS <= 400 MB (G9), quickload <= 5 s, <= 20 allocs per GameLoop (P-1). Proxy perf tests run in an arm64 VM with CPU/RAM limits (P-8) until the real device is available (P-3). Render path: GLES2 texture upload of the 640x480 frame with GPU scaling (no CPU-side 2x scaler), dirty-only presents (D-031 rev. 2). Device build/deploy/test guide: `docs/vim1s.md` (bring-up checklist P-9).
