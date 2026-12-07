// fmod.h - JA2 native port: our own declarations of the FMOD-3-style calls soundman.cpp makes (NOT the FMOD SDK header).
// Phase A: implemented as "no sound device" stubs in src/platform/ja2_sound_stub.cpp; Phase B replaces them (SDL2 audio).
#pragma once
#include "ja2_compat.h"
#define F_API
#define F_CALLBACKAPI
struct FSOUND_STREAM;
typedef void *(F_CALLBACKAPI *FSOUND_OPENCALLBACK)(const char *name);
typedef void (F_CALLBACKAPI *FSOUND_CLOSECALLBACK)(void *handle);
typedef int (F_CALLBACKAPI *FSOUND_READCALLBACK)(void *buffer, int size, void *handle);
typedef int (F_CALLBACKAPI *FSOUND_SEEKCALLBACK)(void *handle, int pos, signed char mode);
typedef int (F_CALLBACKAPI *FSOUND_TELLCALLBACK)(void *handle);
enum { FSOUND_OUTPUT_NOSOUND = 0, FSOUND_OUTPUT_DSOUND = 2 };
enum : unsigned int { FSOUND_CAPS_HARDWARE = 0x1, FSOUND_CAPS_EAX2 = 0x2, FSOUND_CAPS_EAX3 = 0x10 };
enum : unsigned int { FSOUND_INIT_GLOBALFOCUS = 0x2, FSOUND_INIT_DONTLATENCYADJUST = 0x100 };
enum : unsigned int { FSOUND_LOOP_NORMAL = 0x2, FSOUND_2D = 0x2000, FSOUND_LOADMEMORY = 0x8000 };
#define FSOUND_FREE (-1)
signed char FSOUND_SetOutput(int outputtype);
signed char FSOUND_SetBufferSize(int len_ms);
int FSOUND_GetDriver(void);
const char *FSOUND_GetDriverName(int id);
signed char FSOUND_GetDriverCaps(int id, unsigned int *caps);
signed char FSOUND_Init(int mixrate, int maxchannels, unsigned int flags);
void FSOUND_Close(void);
int FSOUND_GetError(void);
int FSOUND_GetOutputRate(void);
void *FSOUND_GetOutputHandle(void);
void FSOUND_File_SetCallbacks(FSOUND_OPENCALLBACK, FSOUND_CLOSECALLBACK, FSOUND_READCALLBACK, FSOUND_SEEKCALLBACK, FSOUND_TELLCALLBACK);
signed char FSOUND_IsPlaying(int channel);
signed char FSOUND_SetVolume(int channel, int vol);
int FSOUND_GetVolume(int channel);
signed char FSOUND_SetPan(int channel, int pan);
signed char FSOUND_SetPaused(int channel, signed char paused);
signed char FSOUND_Stream_SetBufferSize(int ms);
FSOUND_STREAM *FSOUND_Stream_Open(const char *name_or_data, unsigned int mode, int offset, int length);
signed char FSOUND_Stream_SetLoopCount(FSOUND_STREAM *s, int count);
int FSOUND_Stream_PlayEx(int channel, FSOUND_STREAM *s, void *dsp, signed char paused);
signed char FSOUND_Stream_Stop(FSOUND_STREAM *s);
signed char FSOUND_Stream_Close(FSOUND_STREAM *s);
