// win_api_posix.cpp - POSIX / portable MinGW implementations of the Win32 file/time/thread/memory API
// subset in win_api.h, plus inert Phase-A stubs for windowing, input, clipboard and registry. Own code.
#include "side_fields.h"
#include <sys/types.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <process.h>
#else
#include <sys/mman.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <fnmatch.h>
#endif
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <limits.h>
#include <sys/sysctl.h>
#endif
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <atomic>
#include <map>
#include <memory>
#include "win_types.h"
#include "wstr16.h"
#include "win_api.h"
#include "path_ci.h"
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

// ---------------------------------------------------------------- handles
void ja2_ci_path_invalidate_parent(const std::string &path);
namespace {
enum HKind { HK_FILE = 1, HK_FIND, HK_EVENT, HK_THREAD };
struct HBase { int kind; explicit HBase(int k) : kind(k) {} virtual ~HBase() {} };
struct HFile : HBase { int fd; explicit HFile(int f) : HBase(HK_FILE), fd(f) {} };
struct HFind : HBase { std::string dir, pat; DIR *d = nullptr; HFind() : HBase(HK_FIND) {} };
static std::mutex &event_mutex() { static std::mutex *m = new std::mutex(); return *m; }
static std::condition_variable &event_cv() { static std::condition_variable *cv = new std::condition_variable(); return *cv; }
struct HEvent : HBase {
  bool manual, set;
  HEvent(bool man, bool init) : HBase(HK_EVENT), manual(man), set(init) {}
};
struct HThread : HBase {
  std::thread t;
  std::shared_ptr<std::atomic<bool>> done = std::make_shared<std::atomic<bool>>(false);
  HThread() : HBase(HK_THREAD) {}
};
template <class T> T *as(HANDLE h, int k) {
  if (!h || h == INVALID_HANDLE_VALUE) return nullptr;
  HBase *b = (HBase *)h; return b->kind == k ? (T *)b : nullptr;
}
// Win32 paths use '\\' and Windows spellings; resolve both against the disk (D-022, path_ci.cpp).
std::string px(LPCSTR p) { return ja2_ci_path(p ? p : ""); }
void unix_to_filetime(time_t t, FILETIME *ft) {
  uint64_t v = ((uint64_t)t + 11644473600ull) * 10000000ull;
  ft->dwLowDateTime = (DWORD)v; ft->dwHighDateTime = (DWORD)(v >> 32);
}
uint64_t ft64(const FILETIME *f) { return ((uint64_t)f->dwHighDateTime << 32) | f->dwLowDateTime; }
DWORD attrs_of(const struct stat &st) {
  DWORD a = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
  if (!(st.st_mode & S_IWUSR)) a |= FILE_ATTRIBUTE_READONLY;
  return a;
}
void fill_find(const std::string &dir, const char *name, WIN32_FIND_DATAA *fd) {
  memset(fd, 0, sizeof *fd);
  snprintf(fd->cFileName, sizeof fd->cFileName, "%s", name);
  struct stat st; std::string full = dir + "/" + name;
  if (stat(full.c_str(), &st) == 0) {
    fd->dwFileAttributes = attrs_of(st);
    fd->nFileSizeLow = (DWORD)st.st_size; fd->nFileSizeHigh = (DWORD)((uint64_t)st.st_size >> 32);
    unix_to_filetime(st.st_mtime, &fd->ftLastWriteTime);
    unix_to_filetime(st.st_atime, &fd->ftLastAccessTime);
    unix_to_filetime(st.st_ctime, &fd->ftCreationTime);
  } else fd->dwFileAttributes = FILE_ATTRIBUTE_NORMAL;
}
bool find_match_ci(const char *pat, const char *str) {
#ifndef _WIN32
  return fnmatch(pat, str, FNM_CASEFOLD) == 0;
#else
  while (*pat) {
    if (*pat == '*') {
      while (*pat == '*') ++pat;
      if (!*pat) return true;
      for (const char *s = str; *s; ++s) if (find_match_ci(pat, s)) return true;
      return false;
    }
    if (!*str) return false;
    if (*pat != '?' && tolower((unsigned char)*pat) != tolower((unsigned char)*str)) return false;
    ++pat; ++str;
  }
  return *str == 0;
#endif
}
bool find_next(HFind *f, WIN32_FIND_DATAA *fd) {
  while (dirent *e = readdir(f->d)) {
    if (find_match_ci(f->pat.c_str(), e->d_name)) { fill_find(f->dir, e->d_name, fd); return true; }
  }
  errno = ENOENT; return false;
}
}

#ifdef _WIN32
extern "C" {
uint32_t ja2_win32_exe_path(char *buf, uint32_t n);
void *ja2_win32_valloc(void *addr, size_t n);
int ja2_win32_vfree(void *p, size_t n, uint32_t type);
int ja2_win32_vlock(void *p, size_t n);
int ja2_win32_vunlock(void *p, size_t n);
int ja2_win32_disk_free(const char *root, uint32_t *spc, uint32_t *bps, uint32_t *fc, uint32_t *tc);
void ja2_win32_mem_status(uint64_t *tot_phys, uint64_t *avail_phys, uint32_t *load);
int ja2_win32_setenv(const char *name, const char *val);
int64_t ja2_win32_tz_offset_sec(int64_t unix_sec);
int ja2_win32_mkdir(const char *path);
int ja2_win32_ftruncate(int fd, int64_t len);
int ja2_win32_fsync(int fd);
}
#endif

HANDLE CreateFileA(LPCSTR name, DWORD access, DWORD, LPSECURITY_ATTRIBUTES, DWORD disp, DWORD, HANDLE) {
  int fl = (access & GENERIC_WRITE) ? ((access & GENERIC_READ) ? O_RDWR : O_WRONLY) : O_RDONLY;
#ifdef O_BINARY
  fl |= O_BINARY;
#endif
  switch (disp) {
    case CREATE_NEW: fl |= O_CREAT | O_EXCL; break;
    case CREATE_ALWAYS: fl |= O_CREAT | O_TRUNC; break;
    case OPEN_ALWAYS: fl |= O_CREAT; break;
    case TRUNCATE_EXISTING: fl |= O_TRUNC; break;
    default: break;
  }
  std::string p = px(name);
  int fd = open(p.c_str(), fl, 0644);
  if (fd >= 0 && (fl & O_CREAT)) ja2_ci_path_invalidate_parent(p);
  return fd < 0 ? INVALID_HANDLE_VALUE : (HANDLE) new HFile(fd);
}
BOOL ReadFile(HANDLE h, LPVOID buf, DWORD n, LPDWORD rd, LPOVERLAPPED) {
  HFile *f = as<HFile>(h, HK_FILE); if (rd) *rd = 0; if (!f) return FALSE;
  ssize_t r = read(f->fd, buf, n); if (r < 0) return FALSE; if (rd) *rd = (DWORD)r; return TRUE;
}
BOOL WriteFile(HANDLE h, LPCVOID buf, DWORD n, LPDWORD wr, LPOVERLAPPED) {
  HFile *f = as<HFile>(h, HK_FILE); if (wr) *wr = 0; if (!f) return FALSE;
  ssize_t r = write(f->fd, buf, n); if (r < 0) return FALSE; if (wr) *wr = (DWORD)r; return TRUE;
}
DWORD SetFilePointer(HANDLE h, LONG dist, PLONG hi, DWORD method) {
  HFile *f = as<HFile>(h, HK_FILE); if (!f) return INVALID_SET_FILE_POINTER;
  int64_t off = hi ? (((int64_t)*hi << 32) | (uint32_t)dist) : (int64_t)dist;
  int wh = method == FILE_CURRENT ? SEEK_CUR : method == FILE_END ? SEEK_END : SEEK_SET;
  off_t r = lseek(f->fd, (off_t)off, wh); if (r < 0) return INVALID_SET_FILE_POINTER;
  if (hi) *hi = (LONG)((int64_t)r >> 32);
  return (DWORD)r;
}
BOOL SetEndOfFile(HANDLE h) {
  HFile *f = as<HFile>(h, HK_FILE); if (!f) return FALSE;
  off_t cur = lseek(f->fd, 0, SEEK_CUR);
  if (cur < 0) return FALSE;
#ifdef _WIN32
  return ja2_win32_ftruncate(f->fd, (int64_t)cur) == 0;
#else
  return ftruncate(f->fd, cur) == 0;
#endif
}
DWORD GetFileSize(HANDLE h, LPDWORD hi) {
  HFile *f = as<HFile>(h, HK_FILE); struct stat st;
  if (!f || fstat(f->fd, &st) != 0) return INVALID_FILE_SIZE;
  if (hi) *hi = (DWORD)((uint64_t)st.st_size >> 32);
  return (DWORD)st.st_size;
}
BOOL GetFileTime(HANDLE h, FILETIME *c, FILETIME *a, FILETIME *w) {
  HFile *f = as<HFile>(h, HK_FILE); struct stat st;
  if (!f || fstat(f->fd, &st) != 0) return FALSE;
  if (c) unix_to_filetime(st.st_ctime, c);
  if (a) unix_to_filetime(st.st_atime, a);
  if (w) unix_to_filetime(st.st_mtime, w);
  return TRUE;
}
BOOL FlushFileBuffers(HANDLE h) {
  HFile *f = as<HFile>(h, HK_FILE);
  if (!f) return FALSE;
#ifdef _WIN32
  return ja2_win32_fsync(f->fd) == 0;
#else
  return fsync(f->fd) == 0;
#endif
}
BOOL CloseHandle(HANDLE h) {
  if (!h || h == INVALID_HANDLE_VALUE) return FALSE;
  HBase *b = (HBase *)h;
  if (b->kind == HK_FILE) close(((HFile *)b)->fd);
  if (b->kind == HK_THREAD) { HThread *t = (HThread *)b; if (t->t.joinable()) t->t.detach(); }
  delete b; return TRUE;
}

HANDLE FindFirstFileA(LPCSTR pattern, WIN32_FIND_DATAA *fd) {
  std::string p = px(pattern); size_t sl = p.rfind('/');
  HFind *f = new HFind;
  f->dir = sl == std::string::npos ? "." : (sl == 0 ? "/" : p.substr(0, sl));
  f->pat = sl == std::string::npos ? p : p.substr(sl + 1);
  if (f->pat == "*.*") f->pat = "*";
  f->d = opendir(f->dir.c_str());
  if (!f->d || !find_next(f, fd)) { if (f->d) closedir(f->d); delete f; return INVALID_HANDLE_VALUE; }
  return (HANDLE)f;
}
BOOL FindNextFileA(HANDLE h, WIN32_FIND_DATAA *fd) { HFind *f = as<HFind>(h, HK_FIND); return f && find_next(f, fd); }
BOOL FindClose(HANDLE h) {
  HFind *f = as<HFind>(h, HK_FIND); if (!f) return FALSE;
  if (f->d) closedir(f->d); delete f; return TRUE;
}
DWORD GetFileAttributesA(LPCSTR name) { struct stat st; return stat(px(name).c_str(), &st) == 0 ? attrs_of(st) : INVALID_FILE_ATTRIBUTES; }
BOOL SetFileAttributesA(LPCSTR name, DWORD attr) {
  std::string p = px(name); struct stat st; if (stat(p.c_str(), &st) != 0) return FALSE;
  mode_t m = st.st_mode & 07777; m = (attr & FILE_ATTRIBUTE_READONLY) ? (m & ~0222) : (m | S_IWUSR);
  return chmod(p.c_str(), m) == 0;
}
BOOL DeleteFileA(LPCSTR name) { std::string p = px(name); bool ok = unlink(p.c_str()) == 0; if (ok) ja2_ci_path_invalidate_parent(p); return ok; }
BOOL CopyFileA(LPCSTR from, LPCSTR to, BOOL failIfExists) {
  std::string t = px(to); struct stat st;
  if (failIfExists && stat(t.c_str(), &st) == 0) { errno = EEXIST; return FALSE; }
  FILE *in = fopen(px(from).c_str(), "rb"); if (!in) return FALSE;
  FILE *out = fopen(t.c_str(), "wb"); if (!out) { fclose(in); return FALSE; }
  ja2_ci_path_invalidate_parent(t);
  char buf[65536]; size_t n; bool ok = true;
  while ((n = fread(buf, 1, sizeof buf, in)) > 0) if (fwrite(buf, 1, n, out) != n) { ok = false; break; }
  fclose(in); if (fclose(out) != 0) ok = false; return ok;
}
BOOL MoveFileA(LPCSTR from, LPCSTR to) { std::string a = px(from), b = px(to); bool ok = rename(a.c_str(), b.c_str()) == 0; if (ok) { ja2_ci_path_invalidate_parent(a); ja2_ci_path_invalidate_parent(b); } return ok; }
BOOL CreateDirectoryA(LPCSTR name, LPSECURITY_ATTRIBUTES) {
  std::string p = px(name);
#ifdef _WIN32
  bool ok = ja2_win32_mkdir(p.c_str()) == 0;
#else
  bool ok = mkdir(p.c_str(), 0755) == 0;
#endif
  if (ok) ja2_ci_path_invalidate_parent(p); return ok;
}
BOOL RemoveDirectoryA(LPCSTR name) { std::string p = px(name); bool ok = rmdir(p.c_str()) == 0; if (ok) { ja2_ci_path_invalidate_parent(p); ja2_ci_path_invalidate(p); } return ok; }
BOOL SetCurrentDirectoryA(LPCSTR name) { bool ok = chdir(px(name).c_str()) == 0; if (ok) ja2_ci_path_invalidate(""); return ok; }
DWORD GetCurrentDirectoryA(DWORD n, LPSTR buf) {
  char tmp[4096]; if (!getcwd(tmp, sizeof tmp)) return 0;
  DWORD len = (DWORD)strlen(tmp); if (!buf || n <= len) return len + 1;
  memcpy(buf, tmp, len + 1); return len;
}
DWORD GetModuleFileNameA(HMODULE, LPSTR buf, DWORD n) {
  if (!buf || !n) return 0;
#ifdef _WIN32
  return ja2_win32_exe_path(buf, n);
#elif defined(__APPLE__)
  uint32_t sz = n;
  if (_NSGetExecutablePath(buf, &sz) == 0) {
    char resolved[PATH_MAX];
    if (realpath(buf, resolved) && strlen(resolved) < n) strcpy(buf, resolved);
    return (DWORD)strlen(buf);
  }
  buf[0] = 0; return 0;
#else
  ssize_t r = readlink("/proc/self/exe", buf, n - 1); if (r < 0) r = 0; buf[r] = 0; return (DWORD)r;
#endif
}
UINT GetSystemDirectoryA(LPSTR buf, UINT n) { const char *s = "/usr/lib"; if (buf && n > strlen(s)) strcpy(buf, s); return (UINT)strlen(s); }
UINT GetDriveTypeA(LPCSTR) { return DRIVE_FIXED; }
DWORD GetLogicalDriveStringsA(DWORD n, LPSTR buf) { if (buf && n >= 3) { buf[0] = '/'; buf[1] = 0; buf[2] = 0; } return 2; }
BOOL GetDiskFreeSpaceA(LPCSTR root, LPDWORD spc, LPDWORD bps, LPDWORD fc, LPDWORD tc) {
#ifdef _WIN32
  uint32_t a = 0, b = 0, c = 0, d = 0;
  if (!ja2_win32_disk_free(root && *root ? px(root).c_str() : nullptr, &a, &b, &c, &d)) return FALSE;
  if (spc) *spc = a; if (bps) *bps = b; if (fc) *fc = c; if (tc) *tc = d;
  return TRUE;
#else
  struct statvfs v; if (statvfs(root && *root ? px(root).c_str() : ".", &v) != 0) return FALSE;
  if (spc) *spc = 1; if (bps) *bps = (DWORD)v.f_frsize;
  if (fc) *fc = (DWORD)std::min<uint64_t>(v.f_bavail, 0xFFFFFFFFu);
  if (tc) *tc = (DWORD)std::min<uint64_t>(v.f_blocks, 0xFFFFFFFFu);
  return TRUE;
#endif
}
BOOL GetVolumeInformationA(LPCSTR, LPSTR vol, DWORD volN, LPDWORD serial, LPDWORD maxComp, LPDWORD fsFlags, LPSTR fs, DWORD fsN) {
  if (vol && volN) snprintf(vol, volN, "%s", "JA2");
  if (serial) *serial = 0; if (maxComp) *maxComp = 255; if (fsFlags) *fsFlags = 0;
  if (fs && fsN) snprintf(fs, fsN, "%s", "posix");
  return TRUE;
}

LONG CompareFileTime(const FILETIME *a, const FILETIME *b) { uint64_t x = ft64(a), y = ft64(b); return x < y ? -1 : x > y ? 1 : 0; }
static void tm_to_st(const struct tm &t, WORD ms, SYSTEMTIME *st) {
  st->wYear = (WORD)(t.tm_year + 1900); st->wMonth = (WORD)(t.tm_mon + 1); st->wDayOfWeek = (WORD)t.tm_wday;
  st->wDay = (WORD)t.tm_mday; st->wHour = (WORD)t.tm_hour; st->wMinute = (WORD)t.tm_min; st->wSecond = (WORD)t.tm_sec;
  st->wMilliseconds = ms;
}
static inline void ja2_gmtime(time_t t, struct tm *tm) {
#ifdef _WIN32
  gmtime_s(tm, &t);
#else
  gmtime_r(&t, tm);
#endif
}
static inline void ja2_localtime(time_t t, struct tm *tm) {
#ifdef _WIN32
  localtime_s(tm, &t);
#else
  localtime_r(&t, tm);
#endif
}
BOOL FileTimeToSystemTime(const FILETIME *ft, SYSTEMTIME *st) {
  uint64_t v = ft64(ft); time_t t = (time_t)(v / 10000000ull - 11644473600ull); struct tm tm{};
  ja2_gmtime(t, &tm); tm_to_st(tm, (WORD)((v / 10000ull) % 1000), st); return TRUE;
}
BOOL FileTimeToLocalFileTime(const FILETIME *ft, FILETIME *lft) {
  uint64_t v = ft64(ft); time_t t = (time_t)(v / 10000000ull - 11644473600ull);
#ifdef _WIN32
  v += (uint64_t)(ja2_win32_tz_offset_sec((int64_t)t) * 10000000ll);
#else
  struct tm tm{}; ja2_localtime(t, &tm);
  v += (uint64_t)((int64_t)tm.tm_gmtoff * 10000000ll);
#endif
  lft->dwLowDateTime = (DWORD)v; lft->dwHighDateTime = (DWORD)(v >> 32); return TRUE;
}
BOOL SystemTimeToTzSpecificLocalTime(void *, const SYSTEMTIME *u, SYSTEMTIME *l) {
  struct tm tm = {}; tm.tm_year = u->wYear - 1900; tm.tm_mon = u->wMonth - 1; tm.tm_mday = u->wDay;
  tm.tm_hour = u->wHour; tm.tm_min = u->wMinute; tm.tm_sec = u->wSecond;
#ifdef _WIN32
  time_t t = _mkgmtime(&tm);
#else
  time_t t = timegm(&tm);
#endif
  struct tm lt{}; ja2_localtime(t, &lt); tm_to_st(lt, u->wMilliseconds, l); return TRUE;
}
void GetLocalTime(SYSTEMTIME *st) { timespec ts{}; clock_gettime(CLOCK_REALTIME, &ts); struct tm tm{}; ja2_localtime(ts.tv_sec, &tm); tm_to_st(tm, (WORD)(ts.tv_nsec / 1000000), st); }
void GetSystemTime(SYSTEMTIME *st) { timespec ts{}; clock_gettime(CLOCK_REALTIME, &ts); struct tm tm{}; ja2_gmtime(ts.tv_sec, &tm); tm_to_st(tm, (WORD)(ts.tv_nsec / 1000000), st); }

#ifndef _WIN32
void _splitpath(const char *path, char *drive, char *dir, char *fname, char *ext) {
  const char *p = path ? path : "";
  if (drive) { if (p[0] && p[1] == ':') { drive[0] = p[0]; drive[1] = ':'; drive[2] = 0; } else drive[0] = 0; }
  if (p[0] && p[1] == ':') p += 2;
  const char *last = nullptr; for (const char *q = p; *q; ++q) if (*q == '/' || *q == '\\') last = q;
  const char *base = last ? last + 1 : p;
  if (dir) { size_t n = (size_t)(base - p); memcpy(dir, p, n); dir[n] = 0; }
  const char *dot = strrchr(base, '.');
  size_t bn = dot ? (size_t)(dot - base) : strlen(base);
  if (fname) { memcpy(fname, base, bn); fname[bn] = 0; }
  if (ext) strcpy(ext, dot ? dot : "");
}
void _makepath(char *path, const char *drive, const char *dir, const char *fname, const char *ext) {
  path[0] = 0;
  if (drive && *drive) { strncat(path, drive, 1); strcat(path, ":"); }
  if (dir && *dir) { strcat(path, dir); size_t n = strlen(path); if (path[n - 1] != '/' && path[n - 1] != '\\') strcat(path, "\\"); }
  if (fname) strcat(path, fname);
  if (ext && *ext) { if (*ext != '.') strcat(path, "."); strcat(path, ext); }
}
#endif

// ---------------------------------------------------------------- INI files (minimal parser)
namespace {
std::string trim(const std::string &s) { size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n"); return a == std::string::npos ? "" : s.substr(a, b - a + 1); }
bool ini_get(LPCSTR file, LPCSTR sec, LPCSTR key, std::string &out) {
  FILE *f = fopen(px(file).c_str(), "rb"); if (!f) return false;
  char line[4096]; bool in = false, found = false;
  while (fgets(line, sizeof line, f)) {
    std::string l = trim(line); if (l.empty() || l[0] == ';') continue;
    if (l[0] == '[') { in = strcasecmp(trim(l.substr(1, l.find(']') - 1)).c_str(), sec) == 0; continue; }
    if (!in) continue;
    size_t eq = l.find('='); if (eq == std::string::npos) continue;
    if (strcasecmp(trim(l.substr(0, eq)).c_str(), key) == 0) { out = trim(l.substr(eq + 1)); found = true; break; }
  }
  fclose(f); return found;
}
}
DWORD GetPrivateProfileStringA(LPCSTR sec, LPCSTR key, LPCSTR def, LPSTR out, DWORD n, LPCSTR file) {
  std::string v; if (!sec || !key || !ini_get(file, sec, key, v)) v = def ? def : "";
  if (!out || !n) return 0;
  snprintf(out, n, "%s", v.c_str()); return (DWORD)strlen(out);
}
UINT GetPrivateProfileIntA(LPCSTR sec, LPCSTR key, INT def, LPCSTR file) { std::string v; return ini_get(file, sec, key, v) ? (UINT)atoi(v.c_str()) : (UINT)def; }
BOOL WritePrivateProfileStringA(LPCSTR sec, LPCSTR key, LPCSTR val, LPCSTR file) {
  fprintf(stderr, "[ja2] WritePrivateProfileString(%s,%s,%s,%s) not implemented (Phase A)\n", sec ? sec : "", key ? key : "", val ? val : "", file ? file : "");
  return FALSE;
}
DWORD GetEnvironmentVariableA(LPCSTR name, LPSTR buf, DWORD n) {
  const char *v = getenv(name); if (!v) return 0; DWORD len = (DWORD)strlen(v);
  if (!buf || n <= len) return len + 1; memcpy(buf, v, len + 1); return len;
}
BOOL SetEnvironmentVariableA(LPCSTR name, LPCSTR val) {
#ifdef _WIN32
  return ja2_win32_setenv(name, val) != 0;
#else
  return (val ? setenv(name, val, 1) : unsetenv(name)) == 0;
#endif
}

// ---------------------------------------------------------------- code pages
// A-D3 audit: CP_ACP (and every non-CP_UTF8 page) is decoded as Latin-1 -- each byte becomes
// U+0000..U+00FF. German CP1252 data round-trips byte-identically for 0xA0-0xFF (umlauts,
// sz); 0x80-0x9F CP1252 punctuation decodes as C1 controls (see wstr16.h for the full note).
// CP_UTF8 decoding is lenient (no MB_ERR_INVALID_CHARS): 4-byte sequences become surrogate
// pairs for 16-bit targets, and each maximal invalid subpart becomes U+FFFD.
// Narrowing maps code points >= U+0100 (incl. astral via pairs) to
// the default char '?'; unpaired surrogates become U+FFFD for CP_UTF8 and '?' otherwise,
// never CESU-8 output bytes.
namespace {
uint32_t decode_utf8(const unsigned char *&s, const unsigned char *end) {
  const unsigned char lead = *s++;
  if (lead < 0x80) return lead;
  if (lead < 0xC2 || lead > 0xF4) return 0xFFFD;

  const int trailing = lead < 0xE0 ? 1 : lead < 0xF0 ? 2 : 3;
  uint32_t codepoint = lead & (0x7Fu >> (trailing + 1));
  // The second-byte bounds exclude overlong forms, surrogates and values above U+10FFFF.
  unsigned char low = lead == 0xE0 ? 0xA0 : lead == 0xF0 ? 0x90 : 0x80;
  unsigned char high = lead == 0xED ? 0x9F : lead == 0xF4 ? 0x8F : 0xBF;
  for (int i = 0; i < trailing; ++i) {
    if (s == end || *s < low || *s > high) return 0xFFFD;
    codepoint = (codepoint << 6) | (*s++ & 0x3F);
    low = 0x80;
    high = 0xBF;
  }
  return codepoint;
}

template <class W> int mb2w(UINT cp, LPCSTR src, int srcLen, W *dst, int dstLen) {
  if (!src) return 0;
  size_t n = srcLen < 0 ? strlen(src) + 1 : (size_t)srcLen;
  size_t ascii = 0;
  while (ascii < n && (unsigned char)src[ascii] < 0x80) ++ascii;
  if (ascii == n) {
    if (!dst || dstLen == 0) return (int)n;
    if ((int)n > dstLen) return 0;
    for (size_t i = 0; i < n; ++i) dst[i] = (W)(unsigned char)src[i];
    return (int)n;
  }
  std::vector<uint32_t> cps; const unsigned char *s = (const unsigned char *)src, *e = s + n;
  while (s < e) {
    uint32_t c = cp == CP_UTF8 ? decode_utf8(s, e) : *s++;
    if (sizeof(W) == 2 && c > 0xFFFF) { c -= 0x10000; cps.push_back(0xD800 + (c >> 10)); cps.push_back(0xDC00 + (c & 0x3FF)); }
    else cps.push_back(c);
  }
  if (!dst || dstLen == 0) return (int)cps.size();
  if ((int)cps.size() > dstLen) return 0;
  for (size_t i = 0; i < cps.size(); ++i) dst[i] = (W)cps[i];
  return (int)cps.size();
}
template <class W> int w2mb(UINT cp, const W *src, int srcLen, LPSTR dst, int dstLen) {
  if (!src) return 0;
  size_t n = 0; if (srcLen < 0) { while (src[n]) ++n; ++n; } else n = (size_t)srcLen;
  size_t ascii = 0;
  while (ascii < n && (uint32_t)src[ascii] < 0x80) ++ascii;
  if (ascii == n) {
    if (!dst || dstLen == 0) return (int)n;
    if ((int)n > dstLen) return 0;
    for (size_t i = 0; i < n; ++i) dst[i] = (char)src[i];
    return (int)n;
  }
  std::string out;
  for (size_t i = 0; i < n; ++i) {
    uint32_t c = (uint32_t)src[i];
    // A-D3: only a high surrogate followed by a real low surrogate is a pair. Unpaired
    // surrogates become U+FFFD for CP_UTF8 and the default char '?' otherwise (Windows
    // Vista+ lenient behavior), never CESU-8 / invalid UTF-8 output bytes.
    if (sizeof(W) == 2 && c >= 0xD800 && c < 0xDC00) {
      if (i + 1 < n && src[i + 1] >= 0xDC00 && src[i + 1] <= 0xDFFF)
        c = 0x10000 + ((c - 0xD800) << 10) + ((uint32_t)src[++i] - 0xDC00);
      else c = cp == CP_UTF8 ? 0xFFFDu : '?';
    } else if (sizeof(W) == 2 && c >= 0xDC00 && c <= 0xDFFF) c = cp == CP_UTF8 ? 0xFFFDu : '?';  // lone low
    if (cp != CP_UTF8) { out += (char)(c < 0x100 ? c : '?'); continue; }
    if (c < 0x80) out += (char)c;
    else if (c < 0x800) { out += (char)(0xC0 | (c >> 6)); out += (char)(0x80 | (c & 0x3F)); }
    else if (c < 0x10000) { out += (char)(0xE0 | (c >> 12)); out += (char)(0x80 | ((c >> 6) & 0x3F)); out += (char)(0x80 | (c & 0x3F)); }
    else { out += (char)(0xF0 | (c >> 18)); out += (char)(0x80 | ((c >> 12) & 0x3F)); out += (char)(0x80 | ((c >> 6) & 0x3F)); out += (char)(0x80 | (c & 0x3F)); }
  }
  if (!dst || dstLen == 0) return (int)out.size();
  if ((int)out.size() > dstLen) return 0;
  memcpy(dst, out.data(), out.size()); return (int)out.size();
}
}
int MultiByteToWideChar(UINT cp, DWORD, LPCSTR src, int srcLen, char16_t *dst, int dstLen) { return mb2w(cp, src, srcLen, dst, dstLen); }
int MultiByteToWideChar(UINT cp, DWORD, LPCSTR src, int srcLen, wchar_t *dst, int dstLen) { return mb2w(cp, src, srcLen, dst, dstLen); }
int WideCharToMultiByte(UINT cp, DWORD, const char16_t *src, int srcLen, LPSTR dst, int dstLen, LPCSTR, BOOL *used) { if (used) *used = FALSE; return w2mb(cp, src, srcLen, dst, dstLen); }
int WideCharToMultiByte(UINT cp, DWORD, const wchar_t *src, int srcLen, LPSTR dst, int dstLen, LPCSTR, BOOL *used) { if (used) *used = FALSE; return w2mb(cp, src, srcLen, dst, dstLen); }
int lstrlenA(LPCSTR s) { return s ? (int)strlen(s) : 0; }
LPSTR CharLowerA(LPSTR s) { for (char *p = s; p && *p; ++p) *p = (char)tolower((unsigned char)*p); return s; }
DWORD FormatMessageA(DWORD flags, LPCVOID, DWORD id, DWORD, LPSTR buf, DWORD n, va_list *) {
  const char *m = strerror((int)id);
  if (flags & FORMAT_MESSAGE_ALLOCATE_BUFFER) { *(char **)buf = strdup(m); return (DWORD)strlen(m); }
  if (!buf || !n) return 0; snprintf(buf, n, "%s", m); return (DWORD)strlen(buf);
}

// ---------------------------------------------------------------- memory
namespace {
// A-D4: lengths of the VirtualAlloc mappings so VirtualFree(MEM_RELEASE) can munmap — Win32
// passes size 0 on release and the mapping length is otherwise unknowable. Every VFS/7z
// MidAlloc/BigAlloc and MemMan MemAllocLocked release goes through here; without the unmap
// each archive read (speech loads, SMK playback) leaks the scratch pages for the process
// lifetime, which matters on the 2 GB VIM1S board.
std::mutex g_valloc_m; std::map<void *, SIZE_T> g_valloc_len;
}
HANDLE GetProcessHeap(void) { static int heap; return (HANDLE)&heap; }
LPVOID HeapAlloc(HANDLE, DWORD flags, SIZE_T n) { return (flags & HEAP_ZERO_MEMORY) ? calloc(1, n ? n : 1) : malloc(n ? n : 1); }
BOOL HeapFree(HANDLE, DWORD, LPVOID p) { free(p); return TRUE; }
LPVOID VirtualAlloc(LPVOID addr, SIZE_T n, DWORD, DWORD) {
  if (!n) return nullptr;
#ifdef _WIN32
  return ja2_win32_valloc(addr, n);
#else
  { // committing an already-mapped region again: anonymous private pages are always committed
    std::lock_guard<std::mutex> l(g_valloc_m);
    if (addr && g_valloc_len.count(addr)) return addr;
  }
  void *p = mmap(addr, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (p == MAP_FAILED) return nullptr;
  std::lock_guard<std::mutex> l(g_valloc_m);
  g_valloc_len[p] = n;
  return p;
#endif
}
BOOL VirtualFree(LPVOID p, SIZE_T n, DWORD type) {
#ifdef _WIN32
  return ja2_win32_vfree(p, n, type) != 0;
#else
  if (type == MEM_DECOMMIT) { // discard the pages' contents; anon reads come back zeroed
    return p && n && madvise(p, n, MADV_DONTNEED) == 0;
  }
  if (type != MEM_RELEASE || n) return FALSE; // Win32: MEM_RELEASE takes size 0 only
  SIZE_T len; {
    std::lock_guard<std::mutex> l(g_valloc_m);
    auto it = g_valloc_len.find(p);
    if (it == g_valloc_len.end()) return FALSE; // not a region base of ours
    len = it->second; g_valloc_len.erase(it);
  }
  return munmap(p, len) == 0;
#endif
}
BOOL VirtualLock(LPVOID p, SIZE_T n) {
#ifdef _WIN32
  return ja2_win32_vlock(p, n) != 0;
#else
  return mlock(p, n) == 0;
#endif
}
BOOL VirtualUnlock(LPVOID p, SIZE_T n) {
#ifdef _WIN32
  return ja2_win32_vunlock(p, n) != 0;
#else
  return munlock(p, n) == 0;
#endif
}
HGLOBAL GlobalAlloc(UINT, SIZE_T n) { return calloc(1, n ? n : 1); }
LPVOID GlobalLock(HGLOBAL h) { return h; }
BOOL GlobalUnlock(HGLOBAL) { return TRUE; }
HGLOBAL GlobalFree(HGLOBAL h) { free(h); return nullptr; }
void GlobalMemoryStatus(MEMORYSTATUS *ms) {
  memset(ms, 0, sizeof *ms); ms->dwLength = sizeof *ms;
#ifdef _WIN32
  uint64_t tot = 0, avail = 0; uint32_t load = 0;
  ja2_win32_mem_status(&tot, &avail, &load);
  ms->dwTotalPhys = (SIZE_T)tot; ms->dwAvailPhys = (SIZE_T)avail;
  ms->dwTotalVirtual = ms->dwAvailVirtual = ms->dwTotalPageFile = ms->dwAvailPageFile = ms->dwTotalPhys;
  ms->dwMemoryLoad = load;
#elif defined(__APPLE__)
  uint64_t memsize = 0; size_t len = sizeof(memsize);
  if (sysctlbyname("hw.memsize", &memsize, &len, nullptr, 0) != 0 || !memsize) memsize = 4ull * 1024 * 1024 * 1024;
  ms->dwTotalPhys = (SIZE_T)memsize; ms->dwAvailPhys = (SIZE_T)(memsize / 2);
  ms->dwTotalVirtual = ms->dwAvailVirtual = ms->dwTotalPageFile = ms->dwAvailPageFile = ms->dwTotalPhys;
  ms->dwMemoryLoad = 50;
#else
  long pages = sysconf(_SC_PHYS_PAGES), avail = sysconf(_SC_AVPHYS_PAGES), ps = sysconf(_SC_PAGESIZE);
  ms->dwTotalPhys = (SIZE_T)pages * ps; ms->dwAvailPhys = (SIZE_T)avail * ps;
  ms->dwTotalVirtual = ms->dwAvailVirtual = ms->dwTotalPageFile = ms->dwAvailPageFile = ms->dwTotalPhys;
  ms->dwMemoryLoad = pages ? (DWORD)(100 - (100 * avail) / pages) : 0;
#endif
}
BOOL GetVersionExA(OSVERSIONINFOA *vi) {
  vi->dwMajorVersion = 6; vi->dwMinorVersion = 1; vi->dwBuildNumber = 0; vi->dwPlatformId = VER_PLATFORM_WIN32_NT;
  vi->szCSDVersion[0] = 0; return TRUE;
}

// ---------------------------------------------------------------- threads, events, timers
HANDLE CreateThread(LPSECURITY_ATTRIBUTES, SIZE_T, LPTHREAD_START_ROUTINE fn, LPVOID arg, DWORD, LPDWORD id) {
  HThread *t = new HThread;
  t->t = std::thread([done = t->done, fn, arg] { fn(arg); { std::lock_guard<std::mutex> l(event_mutex()); done->store(true); } event_cv().notify_all(); });
  if (id) *id = (DWORD)std::hash<std::thread::id>()(t->t.get_id());
  return (HANDLE)t;
}
DWORD GetCurrentThreadId(void) { return (DWORD)std::hash<std::thread::id>()(std::this_thread::get_id()); }
DWORD GetCurrentProcessId(void) { return (DWORD)getpid(); }
HANDLE CreateEventA(LPSECURITY_ATTRIBUTES, BOOL manual, BOOL initial, LPCSTR) { return (HANDLE) new HEvent(manual != 0, initial != 0); }
BOOL SetEvent(HANDLE h) { HEvent *e = as<HEvent>(h, HK_EVENT); if (!e) return FALSE; { std::lock_guard<std::mutex> l(event_mutex()); e->set = true; } event_cv().notify_all(); return TRUE; }
BOOL ResetEvent(HANDLE h) { HEvent *e = as<HEvent>(h, HK_EVENT); if (!e) return FALSE; std::lock_guard<std::mutex> l(event_mutex()); e->set = false; return TRUE; }
DWORD WaitForSingleObject(HANDLE h, DWORD ms) {
  if (HEvent *e = as<HEvent>(h, HK_EVENT)) {
    std::unique_lock<std::mutex> l(event_mutex());
    bool ok = ms == INFINITE ? (event_cv().wait(l, [e] { return e->set; }), true) : event_cv().wait_for(l, std::chrono::milliseconds(ms), [e] { return e->set; });
    if (!ok) return WAIT_TIMEOUT; if (!e->manual) e->set = false; return WAIT_OBJECT_0;
  }
  if (HThread *t = as<HThread>(h, HK_THREAD)) {
    auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(ms == INFINITE ? 0 : ms);
    while (!t->done->load()) { if (ms != INFINITE && std::chrono::steady_clock::now() >= end) return WAIT_TIMEOUT; std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
    return WAIT_OBJECT_0;
  }
  return WAIT_FAILED;
}
DWORD WaitForMultipleObjectsEx(DWORD n, const HANDLE *hs, BOOL all, DWORD ms, BOOL) {
  constexpr DWORD maxWaitObjects = 64;
  if (n == 0 || n > maxWaitObjects || !hs) {
    errno = EINVAL;
    return WAIT_FAILED;
  }
  for (DWORD i = 1; i < n; ++i) {
    for (DWORD j = 0; j < i; ++j) {
      if (hs[i] == hs[j]) {
        errno = EINVAL;
        return WAIT_FAILED;
      }
    }
  }
  if (!all) {
    for (DWORD i = 0; i < n; ++i)
      if (!as<HEvent>(hs[i], HK_EVENT) && !as<HThread>(hs[i], HK_THREAD)) return WAIT_FAILED;
  }
  auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(ms == INFINITE ? 0 : ms);
  std::unique_lock<std::mutex> l(event_mutex());
  for (;;) {
    if (all) {
      bool ready = true;
      for (DWORD i = 0; i < n; ++i) {
        if (HEvent *e = as<HEvent>(hs[i], HK_EVENT)) ready &= e->set;
        else if (HThread *t = as<HThread>(hs[i], HK_THREAD)) ready &= t->done->load();
        else return WAIT_FAILED;
      }
      if (ready) {
        for (DWORD i = 0; i < n; ++i) {
          HEvent *e = as<HEvent>(hs[i], HK_EVENT);
          if (e && !e->manual) e->set = false;
        }
        return WAIT_OBJECT_0;
      }
    } else {
      for (DWORD i = 0; i < n; ++i) {
        if (HEvent *e = as<HEvent>(hs[i], HK_EVENT)) {
          if (e->set) { if (!e->manual) e->set = false; return WAIT_OBJECT_0 + i; }
        } else if (HThread *t = as<HThread>(hs[i], HK_THREAD)) {
          if (t->done->load()) return WAIT_OBJECT_0 + i;
        }
      }
    }
    if (ms != INFINITE && std::chrono::steady_clock::now() >= end) return WAIT_TIMEOUT;
    if (ms == INFINITE) event_cv().wait(l);
    else event_cv().wait_until(l, end);
  }
}
DWORD WaitForMultipleObjects(DWORD n, const HANDLE *hs, BOOL all, DWORD ms) { return WaitForMultipleObjectsEx(n, hs, all, ms, FALSE); }

namespace {
struct MMTimer {
  std::thread t;
  std::shared_ptr<std::atomic<bool>> stop = std::make_shared<std::atomic<bool>>(false);
};
std::mutex g_timer_m; std::map<UINT, MMTimer *> g_timers; UINT g_next_timer = 1;
}
MMRESULT timeSetEvent(UINT delay, UINT, LPTIMECALLBACK fn, DWORD_PTR user, UINT flags) {
  std::lock_guard<std::mutex> l(g_timer_m); UINT id = g_next_timer++;
  MMTimer *mt = new MMTimer; bool periodic = (flags & TIME_PERIODIC) != 0;
  mt->t = std::thread([stop = mt->stop, id, delay, fn, user, periodic] {
    auto next = std::chrono::steady_clock::now();
    do { next += std::chrono::milliseconds(delay ? delay : 1); std::this_thread::sleep_until(next); if (stop->load()) break; fn(id, 0, user, 0, 0); } while (periodic && !stop->load());
  });
  g_timers[id] = mt; return id;
}
MMRESULT timeKillEvent(UINT id) {
  MMTimer *mt; { std::lock_guard<std::mutex> l(g_timer_m); auto it = g_timers.find(id); if (it == g_timers.end()) return TIMERR_NOCANDO; mt = it->second; g_timers.erase(it); }
  mt->stop->store(true); if (mt->t.get_id() == std::this_thread::get_id()) mt->t.detach(); else mt->t.join();
  delete mt; return TIMERR_NOERROR;
}
MMRESULT timeGetDevCaps(TIMECAPS *tc, UINT) { tc->wPeriodMin = 1; tc->wPeriodMax = 1000000; return TIMERR_NOERROR; }
MMRESULT timeBeginPeriod(UINT) { return TIMERR_NOERROR; }
MMRESULT timeEndPeriod(UINT) { return TIMERR_NOERROR; }
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
UINT_PTR SetTimer(HWND, UINT_PTR id, UINT, TIMERPROC) { return id ? id : 1; } // Phase A: window timers inert
BOOL KillTimer(HWND, UINT_PTR) { return TRUE; }
#endif

// ---------------------------------------------------------------- registry: no registry on Linux
LONG RegOpenKeyExA(HKEY, LPCSTR, DWORD, REGSAM, HKEY *out) { if (out) *out = nullptr; return ERROR_FILE_NOT_FOUND; }
LONG RegCreateKeyExA(HKEY, LPCSTR, DWORD, LPSTR, DWORD, REGSAM, LPSECURITY_ATTRIBUTES, HKEY *out, LPDWORD) { if (out) *out = nullptr; return ERROR_FILE_NOT_FOUND; }
LONG RegQueryValueExA(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD) { return ERROR_FILE_NOT_FOUND; }
LONG RegSetValueExA(HKEY, LPCSTR, DWORD, DWORD, const BYTE *, DWORD) { return ERROR_FILE_NOT_FOUND; }
LONG RegDeleteValueA(HKEY, LPCSTR) { return ERROR_FILE_NOT_FOUND; }
LONG RegDeleteKeyA(HKEY, LPCSTR) { return ERROR_FILE_NOT_FOUND; }
LONG RegCloseKey(HKEY) { return ERROR_SUCCESS; }

// ---------------------------------------------------------------- windowing/input: Phase A headless stubs (SDL2 in Phase B)
namespace { [[maybe_unused]] POINT g_cursor = {0, 0}; HWND g_wnd = (HWND)(ULONG_PTR)0x1; }
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
unsigned ja2_side_presented_strategy_actions(void) { return 0; }
bool ja2_side_fits_strategy_canvas(int, int) { return false; }
ATOM RegisterClassA(const WNDCLASSA *) { return 1; }
HWND CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID) { return g_wnd; }
#endif
BOOL ShowWindow(HWND, int) { return TRUE; }
BOOL UpdateWindow(HWND) { return TRUE; }
HWND SetFocus(HWND w) { return w; }
HWND GetFocus(void) { return g_wnd; }
HWND GetActiveWindow(void) { return g_wnd; }
HWND SetActiveWindow(HWND w) { return w; }
BOOL SetForegroundWindow(HWND) { return TRUE; }
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
BOOL DestroyWindow(HWND) { return TRUE; }
#endif
BOOL AdjustWindowRectEx(LPRECT, DWORD, BOOL, DWORD) { return TRUE; }
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
BOOL GetClientRect(HWND, LPRECT r) { r->left = r->top = 0; r->right = 640; r->bottom = 480; return TRUE; }
BOOL GetWindowRect(HWND w, LPRECT r) { return GetClientRect(w, r); }
#endif
BOOL IsWindowVisible(HWND) { return TRUE; }
BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT) { return TRUE; }
HWND FindWindowExA(HWND, HWND, LPCSTR, LPCSTR) { return NULL; } // no single-instance check natively
UINT RegisterWindowMessageA(LPCSTR) { return 0xC000; }
BOOL FreeConsole(void) { return TRUE; }
namespace { std::vector<std::string> g_cmdline_args; }
void ja2n_set_cmdline(int argc, char **argv) {
  g_cmdline_args.clear();
  for (int i = 0; i < argc && argv && argv[i]; ++i) g_cmdline_args.emplace_back(argv[i]);
}
const wchar_t *GetCommandLineW(void)
{
  // MSVC-style command line: args quoted when they contain blanks (sgp.cpp ParseCommandLine splits it again)
  static std::wstring s;
  if (!s.empty()) return s.c_str();
  std::vector<std::string> args = g_cmdline_args;
  if (args.empty()) {
    FILE *f = fopen("/proc/self/cmdline", "rb");
    std::string raw;
    if (f) { char buf[4096]; size_t n; while ((n = fread(buf, 1, sizeof buf, f)) > 0) raw.append(buf, n); fclose(f); }
    size_t i = 0;
    while (i < raw.size()) {
      std::string a(raw.c_str() + i); i += a.size() + 1;
      args.push_back(std::move(a));
    }
  }
  for (const std::string &a : args) {
    bool q = a.empty() || a.find_first_of(" \t") != std::string::npos;
    if (!s.empty()) s += L' ';
    if (q) s += L'"';
    std::wstring w(a.size() + 1, 0); size_t k = mbstowcs(&w[0], a.c_str(), a.size() + 1);
    if (k == (size_t)-1) { w.assign(a.begin(), a.end()); k = a.size(); }
    w.resize(k); s += w;
    if (q) s += L'"';
  }
  if (s.empty()) s = L"ja2";
  return s.c_str();
}
BOOL MoveWindow(HWND, int, int, int, int, BOOL) { return TRUE; }
BOOL ScreenToClient(HWND, LPPOINT) { return TRUE; }
BOOL ClientToScreen(HWND, LPPOINT) { return TRUE; }
BOOL OffsetRect(LPRECT r, int dx, int dy) { r->left += dx; r->right += dx; r->top += dy; r->bottom += dy; return TRUE; }
BOOL SetRect(LPRECT r, int l, int t, int rr, int b) { r->left = l; r->top = t; r->right = rr; r->bottom = b; return TRUE; }
BOOL IntersectRect(LPRECT d, const RECT *a, const RECT *b) {
  RECT r = { std::max(a->left, b->left), std::max(a->top, b->top), std::min(a->right, b->right), std::min(a->bottom, b->bottom) };
  if (r.left >= r.right || r.top >= r.bottom) { SetRect(d, 0, 0, 0, 0); return FALSE; } *d = r; return TRUE;
}
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
int GetSystemMetrics(int i) { return i == SM_CXSCREEN ? 3840 : i == SM_CYSCREEN ? 2160 : 0; }
BOOL GetCursorPos(LPPOINT p) { *p = g_cursor; return TRUE; }
BOOL SetCursorPos(int x, int y) { g_cursor.x = x; g_cursor.y = y; return TRUE; }
BOOL GetClipCursor(LPRECT r) { return GetClientRect(g_wnd, r); }
#endif
HCURSOR SetCursor(HCURSOR c) { return c; }
int ShowCursor(BOOL show) { return show ? 0 : -1; }
BOOL ClipCursor(const RECT *) { return TRUE; }
HWND SetCapture(HWND w) { return w; }
BOOL ReleaseCapture(void) { return TRUE; }
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
SHORT GetAsyncKeyState(int) { return 0; }
SHORT GetKeyState(int) { return 0; }
#endif
HICON LoadIconA(HINSTANCE, LPCSTR) { return nullptr; }
HCURSOR LoadCursorA(HINSTANCE, LPCSTR) { return nullptr; }
#ifndef JA2_SDL // SDL2 versions in sdl_win.cpp
BOOL PeekMessageA(LPMSG, HWND, UINT, UINT, UINT) { return FALSE; }
BOOL GetMessageA(LPMSG m, HWND, UINT, UINT) { memset(m, 0, sizeof *m); m->message = WM_QUIT; return FALSE; }
BOOL TranslateMessage(const MSG *) { return FALSE; }
LRESULT DispatchMessageA(const MSG *) { return 0; }
BOOL PostMessageA(HWND, UINT, WPARAM, LPARAM) { return TRUE; }
LRESULT SendMessageA(HWND, UINT, WPARAM, LPARAM) { return 0; }
LRESULT DefWindowProcA(HWND, UINT, WPARAM, LPARAM) { return 0; }
void PostQuitMessage(int) {}
HHOOK SetWindowsHookExA(int, HOOKPROC, HINSTANCE, DWORD) { return nullptr; }
BOOL UnhookWindowsHookEx(HHOOK) { return TRUE; }
LRESULT CallNextHookEx(HHOOK, int, WPARAM, LPARAM) { return 0; }
#endif
BOOL OpenClipboard(HWND) { return FALSE; }
BOOL CloseClipboard(void) { return TRUE; }
BOOL EmptyClipboard(void) { return TRUE; }
BOOL IsClipboardFormatAvailable(UINT) { return FALSE; }
HANDLE GetClipboardData(UINT) { return nullptr; }
HANDLE SetClipboardData(UINT, HANDLE) { return nullptr; }
HMODULE GetModuleHandleA(LPCSTR) { return nullptr; }

// ---------------------------------------------------------------- GDI text: inert in Phase A
HDC GetDC(HWND) { return nullptr; }
int ReleaseDC(HWND, HDC) { return 1; }
HGDIOBJ SelectObject(HDC, HGDIOBJ o) { return o; }
BOOL DeleteObject(HGDIOBJ) { return TRUE; }
HFONT CreateFontIndirectA(const LOGFONTA *) { static int dummy; return (HFONT)&dummy; }
COLORREF SetTextColor(HDC, COLORREF c) { return c; }
COLORREF SetBkColor(HDC, COLORREF c) { return c; }
int SetBkMode(HDC, int m) { return m; }
UINT SetTextAlign(HDC, UINT a) { return a; }
BOOL TextOutW(HDC, int, int, LPCWSTR, int) { return TRUE; }
BOOL GetTextExtentPoint32W(HDC, LPCWSTR, int n, LPSIZE sz) { sz->cx = 8 * n; sz->cy = 12; return TRUE; }
BOOL GetTextMetricsA(HDC, TEXTMETRICA *tm) { memset(tm, 0, sizeof *tm); tm->tmHeight = 12; tm->tmAscent = 10; tm->tmDescent = 2; tm->tmAveCharWidth = 8; tm->tmMaxCharWidth = 8; return TRUE; }
int lstrlenW(LPCWSTR s) { int n = 0; while (s && s[n]) ++n; return n; }

// D-017: called once per guarded-but-unported inline-asm site (see JA2_ASM_UNPORTED).
extern "C" void ja2_asm_unported(const char* func, const char* file, int line)
{
	const char* base = strrchr(file, '/');
	fprintf(stderr, "ja2: asm not yet ported, skipped: %s (%s:%d)\n", func, base ? base + 1 : file, line);
}
