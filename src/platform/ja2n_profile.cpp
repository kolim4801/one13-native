// JA2 Native Port: profiling harness (BACKLOG P-2), see ja2n_profile.h.
#include <cstdint>
#include "ja2n_profile.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#ifndef _WIN32
#include <sys/resource.h>
#endif
#if defined(__GLIBC__)
#include <dlfcn.h>
#include <execinfo.h>
#endif

// Heap allocation counter: dynamic glibc builds interpose malloc & co. via __libc_*.
// Static glibc builds use linker wrapping because libc.a defines malloc and realloc itself.
// Not with sanitizers (they own malloc) and only on glibc.
#if defined(__GLIBC__) && !defined(__SANITIZE_ADDRESS__) && !defined(JA2N_NO_MALLOC_COUNT)
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define JA2N_NO_MALLOC_COUNT 1
#endif
#endif
#endif
#if defined(__GLIBC__) && !defined(__SANITIZE_ADDRESS__) && !defined(JA2N_NO_MALLOC_COUNT)
static std::atomic<uint64_t> g_allocs{0};
// P-5: in-loop allocations (main thread inside the GameLoop dispatch) and an optional stack sampler
static __thread bool t_in_loop __attribute__((tls_model("initial-exec"))); // per thread: other threads (SDL audio) never count
static uint64_t g_loop_allocs = 0; static bool g_trace = false;
static bool g_trace_armed = false; static uint64_t g_trace_from = 0, g_trace_to = UINT64_MAX; // us since init; JA2N_ALLOCTRACE=<from_s>-<to_s>
constexpr int kTraceDepth = 7, kTraceSlots = 4096, kTraceEvery = 8;
struct TraceSlot { void *pc[kTraceDepth]; uint64_t n; };
static TraceSlot g_slots[kTraceSlots]; static uint64_t g_trace_lost = 0;
static __thread bool t_busy __attribute__((tls_model("initial-exec")));
static void trace_alloc() {
  if (t_busy || g_loop_allocs % kTraceEvery) return;
  t_busy = true; void *bt[kTraceDepth + 2]; int n = backtrace(bt, kTraceDepth + 2); // bt[0] trace_alloc, bt[1] malloc
  void *pc[kTraceDepth] = {}; for (int i = 2; i < n; ++i) pc[i - 2] = bt[i];
  uintptr_t h = 1469598103u; for (void *p : pc) h = (h ^ (uintptr_t)p) * 1099511628211u;
  for (int i = 0; i < 64; ++i) {
    TraceSlot &s = g_slots[(h + i) % kTraceSlots];
    if (!s.n) { memcpy(s.pc, pc, sizeof pc); s.n = 1; t_busy = false; return; }
    if (!memcmp(s.pc, pc, sizeof pc)) { ++s.n; t_busy = false; return; }
  }
  ++g_trace_lost; t_busy = false;
}
static inline void count_alloc() {
  g_allocs.fetch_add(1, std::memory_order_relaxed);
  if (t_in_loop && !t_busy) { ++g_loop_allocs; if (g_trace) trace_alloc(); } // only the main thread sets t_in_loop
}
extern "C" {
#ifdef JA2N_WRAP_MALLOC
#define JA2N_ALLOC_ENTRY(name) __wrap_##name
#define JA2N_ALLOC_IMPL(name) __real_##name
#else
#define JA2N_ALLOC_ENTRY(name) name
#define JA2N_ALLOC_IMPL(name) __libc_##name
#endif
void *JA2N_ALLOC_IMPL(malloc)(size_t);
void *JA2N_ALLOC_IMPL(calloc)(size_t, size_t);
void *JA2N_ALLOC_IMPL(realloc)(void *, size_t);
void *JA2N_ALLOC_ENTRY(malloc)(size_t n) { count_alloc(); return JA2N_ALLOC_IMPL(malloc)(n); }
void *JA2N_ALLOC_ENTRY(calloc)(size_t a, size_t b) { count_alloc(); return JA2N_ALLOC_IMPL(calloc)(a, b); }
void *JA2N_ALLOC_ENTRY(realloc)(void *p, size_t n) { count_alloc(); return JA2N_ALLOC_IMPL(realloc)(p, n); }
#undef JA2N_ALLOC_ENTRY
#undef JA2N_ALLOC_IMPL
}
static void trace_dump() {
  t_busy = true; g_trace = g_trace_armed = false;
  TraceSlot *top[30] = {}; uint64_t total = 0;
  for (TraceSlot &s : g_slots) { if (!s.n) continue; total += s.n;
    for (int k = 0; k < 30; ++k) if (!top[k] || s.n > top[k]->n) { memmove(top + k + 1, top + k, (29 - k) * sizeof *top); top[k] = &s; break; } }
  fprintf(stderr, "[ja2n] alloctrace: %llu sampled in-loop allocs (1 in %d), %llu lost; top stacks (module+offset):\n", (unsigned long long)total, kTraceEvery, (unsigned long long)g_trace_lost);
  for (int k = 0; k < 30 && top[k]; ++k) {
    fprintf(stderr, "[ja2n] alloctrace %5.1f%%", 100.0 * top[k]->n / (total ? total : 1));
    for (void *p : top[k]->pc) { if (!p) break; Dl_info d{}; if (dladdr(p, &d) && d.dli_fname) { const char *b = strrchr(d.dli_fname, '/');
        fprintf(stderr, " %s+0x%lx", b ? b + 1 : d.dli_fname, (unsigned long)((uintptr_t)p - (uintptr_t)d.dli_fbase)); } else fprintf(stderr, " %p", p); }
    fprintf(stderr, "\n");
  }
}
static uint64_t allocs() { return g_allocs.load(std::memory_order_relaxed); }
#define JA2N_HAVE_ALLOCS 1
#else
static uint64_t allocs() { return 0; }
#ifdef __linux__
static __thread bool t_in_loop __attribute__((tls_model("initial-exec"))); // per thread: other threads (SDL audio) never count
#else
static thread_local bool t_in_loop = false;
#endif
static uint64_t g_loop_allocs = 0;
#define JA2N_HAVE_ALLOCS 0
#endif

namespace {
bool g_on = false;
uint64_t g_t = 0, g_cpu_u = 0, g_cpu_s = 0, g_allocs0 = 0, g_loop_allocs0 = 0;
uint64_t g_loops = 0, g_loop_us = 0, g_loop_max = 0, g_pres = 0, g_pres_us = 0, g_pres_max = 0;
#ifndef _WIN32
uint64_t tv_us(const timeval &t) { return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_usec; }
#endif
long status_kb(const char *key) { // VmRSS / VmHWM from /proc/self/status (Linux)
  FILE *f = fopen("/proc/self/status", "r"); if (!f) return -1;
  char line[256]; long v = -1; size_t k = strlen(key);
  while (fgets(line, sizeof line, f)) if (!strncmp(line, key, k)) { v = atol(line + k + 1); break; }
  fclose(f); return v;
}
void reset() {
#ifndef _WIN32
  rusage r{}; getrusage(RUSAGE_SELF, &r); g_cpu_u = tv_us(r.ru_utime); g_cpu_s = tv_us(r.ru_stime);
#else
  g_cpu_u = g_cpu_s = 0;
#endif
  g_t = ja2n_prof_now_us(); g_allocs0 = allocs(); g_loop_allocs0 = g_loop_allocs;
  g_loops = g_loop_us = g_loop_max = g_pres = g_pres_us = g_pres_max = 0;
}
}

#ifdef _WIN32
extern "C" uint64_t ja2_win32_now_us(void);
uint64_t ja2n_prof_now_us() { return ja2_win32_now_us(); }
#else
uint64_t ja2n_prof_now_us() { timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u; }
#endif
void ja2n_prof_init() {
  const char *e = getenv("JA2N_PROFILE"); g_on = e && atoi(e); if (g_on) reset();
#if JA2N_HAVE_ALLOCS
  const char *t = getenv("JA2N_ALLOCTRACE");
  bool want = t && (atoi(t) || strchr(t, '-')); // "0-10" is a window from the start, not "off"
  if (!g_on && want) fprintf(stderr, "[ja2n] JA2N_ALLOCTRACE needs JA2N_PROFILE=1, ignored\n");
  if (g_on && want) { // "1" = whole run, "<from_s>-<to_s>" = only that window (seconds since start)
    const char *dash = strchr(t, '-'); uint64_t t0 = ja2n_prof_now_us();
    if (dash) { g_trace_from = t0 + (uint64_t)atoi(t) * 1000000u; g_trace_to = t0 + (uint64_t)atoi(dash + 1) * 1000000u;
      fprintf(stderr, "[ja2n] alloctrace window %d-%d s\n", atoi(t), atoi(dash + 1)); } else g_trace_from = 0;
    void *w[2]; (void)backtrace(w, 2); g_trace_armed = true; g_trace = !dash; atexit(trace_dump); } // warm up the unwinder first
#endif
}
void ja2n_prof_loop_begin() {
  if (!g_on) return;
#if JA2N_HAVE_ALLOCS
  if (g_trace_armed) { uint64_t n = ja2n_prof_now_us(); g_trace = n >= g_trace_from && n < g_trace_to; }
#endif
  t_in_loop = true;
}
bool ja2n_prof_on() { return g_on; }
void ja2n_prof_quickload(Ja2nQuickloadPhase phase, uint64_t at_us) {
  if (!g_on) return;
  if (!at_us) at_us = ja2n_prof_now_us();
  const char *event = phase == Ja2nQuickloadPhase::Start ? "start" : "tactical-ready";
  fprintf(stderr, "[ja2n] profile quickload: %s %llu us\n", event, (unsigned long long)at_us);
}

void ja2n_prof_loop(uint64_t us) { t_in_loop = false; ++g_loops; g_loop_us += us; if (us > g_loop_max) g_loop_max = us; }
void ja2n_prof_present(uint64_t us) { ++g_pres; g_pres_us += us; if (us > g_pres_max) g_pres_max = us; }
void ja2n_prof_tick() {
  if (!g_on) return;
  uint64_t now = ja2n_prof_now_us(), dt = now - g_t; if (dt < 5000000u) return;
#ifndef _WIN32
  rusage r{}; getrusage(RUSAGE_SELF, &r);
  double u = 100.0 * (tv_us(r.ru_utime) - g_cpu_u) / dt, s = 100.0 * (tv_us(r.ru_stime) - g_cpu_s) / dt;
#else
  double u = 0.0, s = 0.0;
#endif
  double sec = dt / 1e6; uint64_t na = allocs() - g_allocs0;
  fprintf(stderr, "[ja2n] profile: %.1f s loops %.1f/s loop avg %.2f ms max %.2f ms (%.1f%% of wall) present %.1f/s avg %.2f ms max %.2f ms (%.1f%%) cpu %.1f%% (user %.1f sys %.1f) rss %ld MB peak %ld MB",
          sec, g_loops / sec, g_loops ? g_loop_us / 1000.0 / g_loops : 0.0, g_loop_max / 1000.0, 100.0 * g_loop_us / dt,
          g_pres / sec, g_pres ? g_pres_us / 1000.0 / g_pres : 0.0, g_pres_max / 1000.0, 100.0 * g_pres_us / dt,
          u + s, u, s, status_kb("VmRSS") / 1024, status_kb("VmHWM") / 1024);
  if (JA2N_HAVE_ALLOCS) fprintf(stderr, " allocs %.1f/loop (%.0f/s) in-loop %.1f/loop\n", g_loops ? (double)na / g_loops : 0.0, na / sec,
                                g_loops ? (double)(g_loop_allocs - g_loop_allocs0) / g_loops : 0.0);
  else fprintf(stderr, " allocs n/a\n");
  reset();
}
