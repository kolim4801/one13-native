// win_api.cpp - POSIX implementations / Phase-A stubs of the Win32 functions in win_api.h. Own code.
#include <time.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <mutex>
#include "win_types.h"
#include "wstr16.h"
#include "win_api.h"

static uint64_t now_ns() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000000ull + t.tv_nsec; }
DWORD GetTickCount(void) { return (DWORD)(now_ns() / 1000000ull); }
DWORD timeGetTime(void) { return GetTickCount(); }
void Sleep(DWORD ms) { timespec t{ (time_t)(ms / 1000), (long)(ms % 1000) * 1000000L }; while (nanosleep(&t, &t) == -1 && errno == EINTR) {} }
BOOL QueryPerformanceCounter(LARGE_INTEGER *c) { c->QuadPart = (LONGLONG)now_ns(); return 1; }
BOOL QueryPerformanceFrequency(LARGE_INTEGER *f) { f->QuadPart = 1000000000ll; return 1; }
DWORD GetLastError(void) { return (DWORD)errno; }
void OutputDebugStringA(LPCSTR s) { // newline added so the next stderr line (e.g. FATAL) starts cleanly (B-D10)
  if (!s || !*s) return; fputs(s, stderr); if (s[strlen(s) - 1] != '\n') fputc('\n', stderr); }

// Win32 tolerates use of a never-initialised or already-deleted CRITICAL_SECTION (the game's
// atexit shutdown does this, e.g. ClearTimerNotifyCallbacks), so the mutex is created on demand.
static std::recursive_mutex *cs_get(CRITICAL_SECTION *cs) {
	static std::mutex create;
	std::lock_guard<std::mutex> g(create);
	if (!cs->impl) cs->impl = new std::recursive_mutex;
	return (std::recursive_mutex *)cs->impl;
}
void InitializeCriticalSection(CRITICAL_SECTION *cs) { cs->impl = new std::recursive_mutex; }
void DeleteCriticalSection(CRITICAL_SECTION *cs) { delete (std::recursive_mutex *)cs->impl; cs->impl = nullptr; }
void EnterCriticalSection(CRITICAL_SECTION *cs) { cs_get(cs)->lock(); }
void LeaveCriticalSection(CRITICAL_SECTION *cs) { if (cs->impl) ((std::recursive_mutex *)cs->impl)->unlock(); }
BOOL TryEnterCriticalSection(CRITICAL_SECTION *cs) { return cs_get(cs)->try_lock(); }

int MessageBoxA(HWND, LPCSTR text, LPCSTR caption, UINT) { fprintf(stderr, "[MessageBox] %s: %s\n", caption ? caption : "", text ? text : ""); return IDOK; }
int MessageBoxW(HWND h, LPCWSTR text, LPCWSTR caption, UINT t) { return MessageBoxA(h, ja2_narrow(text).c_str(), ja2_narrow(caption).c_str(), t); }
