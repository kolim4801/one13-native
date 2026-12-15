// msvc_crt.h - MSVC CRT names mapped to POSIX/glibc (narrow strings only; wide ones are in wstr16.h).
#ifndef JA2_MSVC_CRT_H
#define JA2_MSVC_CRT_H
#include <strings.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <malloc.h>
#endif
#ifndef _WIN32
#define _stricmp strcasecmp
#define stricmp strcasecmp
#define _strcmpi strcasecmp
#define strcmpi strcasecmp
#define _strnicmp strncasecmp
#define strnicmp strncasecmp
#define _snprintf snprintf
#define _vsnprintf vsnprintf
#define _strdup strdup
#define _unlink unlink
#define _access access
#define _getcwd getcwd
#define _chdir chdir
#define _fileno fileno
#define _isnan isnan
#define _finite isfinite
#define _hypot hypot
#define _alloca alloca
#define _fcvt fcvt
#define _ecvt ecvt
#define _gcvt gcvt
#endif
#define sprintf_s snprintf_s_compat
#ifdef __cplusplus
extern "C++" {
#ifndef _WIN32
inline char *_strlwr(char *s) { for (char *p = s; *p; ++p) *p = (char)tolower((unsigned char)*p); return s; }
inline char *_strupr(char *s) { for (char *p = s; *p; ++p) *p = (char)toupper((unsigned char)*p); return s; }
inline char *strlwr(char *s) { return _strlwr(s); }
inline char *strupr(char *s) { return _strupr(s); }
#endif
char *ja2_itoa(long long v, char *buf, int radix);
#ifndef _WIN32
inline char *_itoa(int v, char *b, int r) { return ja2_itoa(r == 10 ? (long long)v : (long long)(unsigned int)v, b, r); }
inline char *itoa(int v, char *b, int r) { return _itoa(v, b, r); }
inline char *_ltoa(long v, char *b, int r) { return ja2_itoa(r == 10 ? (long long)(int)v : (long long)(unsigned int)v, b, r); }
inline char *_i64toa(long long v, char *b, int r) { return ja2_itoa(v, b, r); }
inline char *_ultoa(unsigned long v, char *b, int r) { return ja2_itoa((long long)(unsigned int)v, b, r); }
#endif
inline int _strcmpi_dummy() { return 0; }
template <size_t N> inline int snprintf_s_compat(char (&buf)[N], const char *fmt, ...) {
  va_list ap; va_start(ap, fmt); int r = vsnprintf(buf, N, fmt, ap); va_end(ap); return r; }
#ifndef _WIN32
inline int strcpy_s(char *d, size_t n, const char *s) { snprintf(d, n, "%s", s); return 0; }
template <size_t N> inline int strcpy_s(char (&d)[N], const char *s) { snprintf(d, N, "%s", s); return 0; }
inline int strcat_s(char *d, size_t n, const char *s) { size_t l = strlen(d); if (l < n) snprintf(d + l, n - l, "%s", s); return 0; }
template <size_t N> inline int strcat_s(char (&d)[N], const char *s) { return strcat_s(d, N, s); }
inline int strncpy_s(char *d, size_t n, const char *s, size_t c) { size_t l = strnlen(s, c); if (l >= n) l = n - 1; memcpy(d, s, l); d[l] = 0; return 0; }
inline long long _abs64(long long v) { return v < 0 ? -v : v; }
#endif
#if !defined(_MSC_VER) && !defined(_WIN32)
inline void __debugbreak() { __builtin_trap(); }
#endif
}
#endif
#endif
