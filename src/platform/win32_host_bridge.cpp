// win32_host_bridge.cpp - Thin bridge compiled with real <windows.h> on Windows (WITHOUT src/platform/include).
// Keeps native port win_api.h surface decoupled from Windows SDK headers across all game TUs. Own code.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

extern "C" {

uint32_t ja2_win32_exe_path(char *buf, uint32_t n) {
  if (!buf || !n) return 0;
  DWORD r = GetModuleFileNameA(nullptr, buf, n);
  if (r >= n) r = n - 1;
  buf[r] = 0;
  return (uint32_t)r;
}

void *ja2_win32_valloc(void *addr, size_t n) {
  return VirtualAlloc(addr, n, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
}

int ja2_win32_vfree(void *p, size_t n, uint32_t type) {
  return VirtualFree(p, n, type) ? 1 : 0;
}

int ja2_win32_vlock(void *p, size_t n) {
  return VirtualLock(p, n) ? 1 : 0;
}

int ja2_win32_vunlock(void *p, size_t n) {
  return VirtualUnlock(p, n) ? 1 : 0;
}

int ja2_win32_disk_free(const char *root, uint32_t *spc, uint32_t *bps, uint32_t *fc, uint32_t *tc) {
  DWORD d_spc = 0, d_bps = 0, d_fc = 0, d_tc = 0;
  if (!GetDiskFreeSpaceA(root, &d_spc, &d_bps, &d_fc, &d_tc)) return 0;
  if (spc) *spc = d_spc;
  if (bps) *bps = d_bps;
  if (fc) *fc = d_fc;
  if (tc) *tc = d_tc;
  return 1;
}

void ja2_win32_mem_status(uint64_t *tot_phys, uint64_t *avail_phys, uint32_t *load) {
  MEMORYSTATUSEX ms{};
  ms.dwLength = sizeof(ms);
  if (GlobalMemoryStatusEx(&ms)) {
    if (tot_phys) *tot_phys = ms.ullTotalPhys;
    if (avail_phys) *avail_phys = ms.ullAvailPhys;
    if (load) *load = ms.dwMemoryLoad;
  } else {
    if (tot_phys) *tot_phys = 512ull * 1024 * 1024;
    if (avail_phys) *avail_phys = 256ull * 1024 * 1024;
    if (load) *load = 50;
  }
}

int ja2_win32_setenv(const char *name, const char *val) {
  if (!name || !*name) return 0;
  if (val) {
    _putenv_s(name, val);
    return SetEnvironmentVariableA(name, val) ? 1 : 0;
  }
  _putenv_s(name, "");
  SetEnvironmentVariableA(name, nullptr);
  return 1;
}

int64_t ja2_win32_tz_offset_sec(int64_t unix_sec) {
  time_t t = (time_t)unix_sec;
  struct tm lt{};
  if (localtime_s(&lt, &t) != 0) return 0;
  time_t as_utc = _mkgmtime(&lt);
  if (as_utc == (time_t)-1) return 0;
  return (int64_t)difftime(as_utc, t);
}

uint64_t ja2_win32_now_us(void) {
  static LARGE_INTEGER freq = [] { LARGE_INTEGER f{}; QueryPerformanceFrequency(&f); return f; }();
  LARGE_INTEGER c{};
  QueryPerformanceCounter(&c);
  if (freq.QuadPart <= 0) return 0;
  return (uint64_t)(((__int128)c.QuadPart * 1000000ll) / freq.QuadPart);
}

int ja2_win32_mkdir(const char *path) {
  return _mkdir(path);
}

int ja2_win32_ftruncate(int fd, int64_t len) {
  return _chsize_s(fd, len);
}

int ja2_win32_fsync(int fd) {
  return _commit(fd);
}

} // extern "C"
#endif
