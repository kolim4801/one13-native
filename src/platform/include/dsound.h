// JA2 native port: minimal DirectSound-shaped declarations written for this project (not an SDK
// header). No device exists headless: DirectSoundCreate fails, so callers take their no-sound path.
#pragma once
#include "windows.h"
struct IDirectSound; struct IDirectSoundBuffer;
typedef IDirectSound* LPDIRECTSOUND; typedef IDirectSoundBuffer* LPDIRECTSOUNDBUFFER;
#ifndef SUCCEEDED
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)
#endif
#define DS_OK                 0
#define DSERR_ALLOCATED       ((HRESULT)0x8878000A)
#define DSERR_INVALIDPARAM    ((HRESULT)0x80070057)
#define DSERR_NOAGGREGATION   ((HRESULT)0x80040110)
#define DSERR_NODRIVER        ((HRESULT)0x88780078)
#define DSERR_OUTOFMEMORY     ((HRESULT)0x8007000E)
#define DSERR_BUFFERLOST      ((HRESULT)0x88780096)
#define DSSCL_NORMAL          1
#define DSBCAPS_PRIMARYBUFFER 0x1
#define DSBCAPS_LOCHARDWARE   0x4
#define DSBPLAY_LOOPING       0x1
struct DSBUFFERDESC { DWORD dwSize, dwFlags, dwBufferBytes, dwReserved; void* lpwfxFormat; };
struct DSBCAPS { DWORD dwSize, dwFlags, dwBufferBytes, dwUnlockTransferRate, dwPlayCpuOverhead; };
inline HRESULT DirectSoundCreate(void*, LPDIRECTSOUND* p, void*) { if (p) *p = NULL; return DSERR_NODRIVER; }
inline HRESULT IDirectSound_SetCooperativeLevel(LPDIRECTSOUND, HWND, DWORD) { return DSERR_NODRIVER; }
inline ULONG   IDirectSound_Release(LPDIRECTSOUND) { return 0; }
inline HRESULT IDirectSound_CreateSoundBuffer(LPDIRECTSOUND, DSBUFFERDESC*, LPDIRECTSOUNDBUFFER* p, void*) { if (p) *p = NULL; return DSERR_NODRIVER; }
inline HRESULT IDirectSoundBuffer_GetCaps(LPDIRECTSOUNDBUFFER, DSBCAPS*) { return DSERR_NODRIVER; }
inline HRESULT IDirectSoundBuffer_Play(LPDIRECTSOUNDBUFFER, DWORD, DWORD, DWORD) { return DSERR_NODRIVER; }
inline HRESULT IDirectSoundBuffer_Stop(LPDIRECTSOUNDBUFFER) { return DSERR_NODRIVER; }
inline HRESULT IDirectSoundBuffer_Restore(LPDIRECTSOUNDBUFFER) { return DSERR_NODRIVER; }
inline HRESULT IDirectSoundBuffer_SetCurrentPosition(LPDIRECTSOUNDBUFFER, DWORD) { return DSERR_NODRIVER; }
inline ULONG   IDirectSoundBuffer_Release(LPDIRECTSOUNDBUFFER) { return 0; }
