// JA2 native port: Smacker-shaped surface for the RAD Game Tools Smacker SDK as used by
// Utils/Cinematics.cpp. Native implementation: src/platform/ja2_smk.cpp on the vendored libsmacker
// decoder (src/ext/libsmacker, D-043); SMK audio chunks are routed through the SDL2 audio backend
// (D-041, src/platform/ja2_smk_audio.cpp).
#pragma once
#include "windows.h"
typedef unsigned int u32;
struct Smack { u32 Version, Width, Height, Frames, MSPerFrame, SmackerType, FrameNum; void *ja2n; };
struct SmackBuf { u32 Width, Height; };
#define SMACKBUFFER555   0x80000000u
#define SMACKBUFFER565   0xC0000000u
#define SMACKTRACKS      0x0007F00u
#define SMACKFILEHANDLE  0x01000u
#define SMACKAUTOEXTRA   0xFFFFFFFFu
#define SMACKAUTOBLIT    0
Smack*    SmackOpen(const char*, u32, u32);
void      SmackClose(Smack*);
bool      SmackFinishAudio(Smack*);
bool      SmackDecodeFailed(Smack*);
u32       SmackWait(Smack*);
u32       SmackDoFrame(Smack*);
void      SmackNextFrame(Smack*);
u32       SmackGoto(Smack*, u32);
void      SmackToBuffer(Smack*, u32, u32, u32, u32, u32, void*, u32);
void      SmackUseMMX(u32);
u32       SmackSoundUseDirectSound(void*);
SmackBuf* SmackBufferOpen(HWND, u32, u32, u32, u32, u32);
void      SmackBufferClose(SmackBuf*);
