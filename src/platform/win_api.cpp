// win_api.cpp - POSIX implementations / Phase-A stubs of the Win32 functions in win_api.h. Own code.
#include <time.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <atomic>
#include <cstddef>
#include <mutex>
#include <shared_mutex>
#include <vector>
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
struct CsImpl {
	std::recursive_mutex mu;
	std::atomic<int> refs{1};
};

static std::shared_timed_mutex &cs_table_mu() {
	static auto *m = new std::shared_timed_mutex;
	return *m;
}

static CsImpl *cs_acquire(CRITICAL_SECTION *cs) {
	{
		std::shared_lock<std::shared_timed_mutex> g(cs_table_mu());
		if (cs->impl) {
			auto *p = static_cast<CsImpl *>(cs->impl);
			p->refs.fetch_add(1, std::memory_order_relaxed);
			return p;
		}
	}
	std::unique_lock<std::shared_timed_mutex> g(cs_table_mu());
	if (!cs->impl) {
		cs->impl = new CsImpl;
	}
	auto *p = static_cast<CsImpl *>(cs->impl);
	p->refs.fetch_add(1, std::memory_order_relaxed);
	return p;
}

static void cs_release(CsImpl *p) {
	if (p && p->refs.fetch_sub(1, std::memory_order_acq_rel) == 1) {
		delete p;
	}
}

struct CsHeldEntry {
	CRITICAL_SECTION *cs;
	CsImpl *impl;
};

static constexpr size_t CS_INLINE_CAP = 16;
struct CsHeldInline {
	CsHeldEntry entries[CS_INLINE_CAP];
	size_t count;
};

// Trivially-destructible POD TLS slots stay valid during atexit() after __call_tls_dtors().
static thread_local CsHeldInline tl_cs_inline = {};
static thread_local std::vector<CsHeldEntry> *tl_cs_overflow = nullptr;
static thread_local bool tl_cs_tls_destroyed = false;

struct CsOverflowCleanup {
	bool armed = false;
	~CsOverflowCleanup() {
		delete tl_cs_overflow;
		tl_cs_overflow = nullptr;
		tl_cs_tls_destroyed = true;
	}
};

static thread_local CsOverflowCleanup tl_cs_overflow_cleanup;

static void cs_held_push(CRITICAL_SECTION *cs, CsImpl *p) {
	if (!tl_cs_overflow && tl_cs_inline.count < CS_INLINE_CAP) {
		tl_cs_inline.entries[tl_cs_inline.count++] = {cs, p};
		return;
	}
	if (!tl_cs_overflow) {
		tl_cs_overflow = new std::vector<CsHeldEntry>();
		if (!tl_cs_tls_destroyed) {
			tl_cs_overflow_cleanup.armed = true;
		}
	}
	tl_cs_overflow->push_back({cs, p});
}

void InitializeCriticalSection(CRITICAL_SECTION *cs) {
	if (!cs) return;
	auto *p = new CsImpl;
	std::unique_lock<std::shared_timed_mutex> g(cs_table_mu());
	cs->impl = p;
}

void DeleteCriticalSection(CRITICAL_SECTION *cs) {
	if (!cs) return;
	CsImpl *p = nullptr;
	{
		std::unique_lock<std::shared_timed_mutex> g(cs_table_mu());
		p = static_cast<CsImpl *>(cs->impl);
		cs->impl = nullptr;
	}
	cs_release(p);
}

void EnterCriticalSection(CRITICAL_SECTION *cs) {
	if (!cs) return;
	CsImpl *p = cs_acquire(cs);
	p->mu.lock();
	cs_held_push(cs, p);
}

void LeaveCriticalSection(CRITICAL_SECTION *cs) {
	if (!cs) return;
	if (tl_cs_overflow) {
		for (auto it = tl_cs_overflow->rbegin(); it != tl_cs_overflow->rend(); ++it) {
			if (it->cs == cs) {
				CsImpl *p = it->impl;
				tl_cs_overflow->erase(std::next(it).base());
				if (tl_cs_overflow->empty()) {
					delete tl_cs_overflow;
					tl_cs_overflow = nullptr;
				}
				p->mu.unlock();
				cs_release(p);
				return;
			}
		}
	}
	for (size_t i = tl_cs_inline.count; i > 0; --i) {
		if (tl_cs_inline.entries[i - 1].cs == cs) {
			CsImpl *p = tl_cs_inline.entries[i - 1].impl;
			for (size_t j = i; j < tl_cs_inline.count; ++j) {
				tl_cs_inline.entries[j - 1] = tl_cs_inline.entries[j];
			}
			--tl_cs_inline.count;
			p->mu.unlock();
			cs_release(p);
			return;
		}
	}
}

BOOL TryEnterCriticalSection(CRITICAL_SECTION *cs) {
	if (!cs) return 0;
	CsImpl *p = cs_acquire(cs);
	if (p->mu.try_lock()) {
		cs_held_push(cs, p);
		return 1;
	}
	cs_release(p);
	return 0;
}

int MessageBoxA(HWND, LPCSTR text, LPCSTR caption, UINT) { fprintf(stderr, "[MessageBox] %s: %s\n", caption ? caption : "", text ? text : ""); return IDOK; }
int MessageBoxW(HWND h, LPCWSTR text, LPCWSTR caption, UINT t) { return MessageBoxA(h, ja2_narrow(text).c_str(), ja2_narrow(caption).c_str(), t); }
