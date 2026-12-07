// JA2 native port: minimal Bink-shaped declarations written for this project (not the RAD SDK).
// Headless stub: BinkOpen always fails, so videos are skipped.
#pragma once
#include "windows.h"
struct BINK { unsigned int Width, Height, Frames, FrameNum; };
typedef BINK* HBINK;
#define BINKSURFACE555    9
#define BINKSURFACE565   10
#define BINKSURFACE655   11
#define BINKFILEHANDLE   0x00800000u
#define BINKNOTHREADEDIO 0x08000000u
inline HBINK BinkOpen(const char*, unsigned int) { return NULL; }
inline void  BinkClose(HBINK) {}
inline int   BinkWait(HBINK) { return 0; }
inline int   BinkDoFrame(HBINK) { return 0; }
inline void  BinkNextFrame(HBINK) {}
inline void  BinkGoto(HBINK, unsigned int, int) {}
inline int   BinkCopyToBuffer(HBINK, void*, int, unsigned int, unsigned int, unsigned int, unsigned int) { return 0; }
inline int   BinkSoundUseDirectSound(void*) { return 0; }
