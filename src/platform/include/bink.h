// JA2 native port: minimal Bink-shaped declarations written for this project (not the RAD SDK).
#pragma once
#include "windows.h"
struct BINK { unsigned int Width, Height, Frames, FrameNum; void *ja2n; };
typedef BINK* HBINK;
#define BINKSURFACE555    9
#define BINKSURFACE565   10
#define BINKSURFACE655   11
#define BINKFILEHANDLE   0x00800000u
#define BINKNOTHREADEDIO 0x08000000u
HBINK BinkOpen(const char*, unsigned int);
void  BinkClose(HBINK);
int   BinkWait(HBINK);
int   BinkDoFrame(HBINK);
void  BinkNextFrame(HBINK);
void  BinkGoto(HBINK, unsigned int, int);
int   BinkCopyToBuffer(HBINK, void*, int, unsigned int, unsigned int, unsigned int, unsigned int);
int   BinkSoundUseDirectSound(void*);
