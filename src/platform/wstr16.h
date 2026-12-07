// wstr16.h - 16-bit wide strings (D-003): CHAR16 is char16_t, as Windows wchar_t is 16 bit.
// These overloads give the MSVC CRT wide-string API for char16_t, with MSVC semantics
// (swprintf without count, %s = wide string, %S/%hs = narrow string, %ld = 32 bit).
// glibc's wchar_t (32 bit) functions stay available for wchar_t arguments (used by bfVFS).
// Narrow <-> wide conversion here is Latin-1 (ISO-8859-1); see BACKLOG A-D3.
//
// German codepage behavior (A-D3): the game's German data is Windows CP1252. CP_ACP in this
// port decodes every byte as U+0000..U+00FF, i.e. Latin-1 -- identical to CP1252 for all of
// 0xA0-0xFF, so German umlauts/sz (A4 D6 DC DF E4 F6 FC = AE OUSS ae ouss) round-trip
// byte-identically. The only divergence is 0x80-0x9F: CP1252 punctuation (e.g. 0x84 = ",
// 0x96 = dash, 0x80 = EUR sign) decodes as C1 control codes instead of glyphs. JA2 German
// game text does not use that range (ASCII punctuation + umlauts only), so Latin-1 is a safe
// subset choice; astral code points (> U+FFFF) and non-Latin-1 BMP chars narrow to '?'.
#ifndef JA2_WSTR16_H
#define JA2_WSTR16_H
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <string>

size_t wcslen(const char16_t *s);
size_t wcsnlen(const char16_t *s, size_t n);
char16_t *wcscpy(char16_t *d, const char16_t *s);
char16_t *wcsncpy(char16_t *d, const char16_t *s, size_t n);
char16_t *wcscat(char16_t *d, const char16_t *s);
char16_t *wcsncat(char16_t *d, const char16_t *s, size_t n);
int wcscmp(const char16_t *a, const char16_t *b);
int wcsncmp(const char16_t *a, const char16_t *b, size_t n);
int _wcsicmp(const char16_t *a, const char16_t *b);
int _wcsnicmp(const char16_t *a, const char16_t *b, size_t n);
inline int wcsicmp(const char16_t *a, const char16_t *b) { return _wcsicmp(a, b); }
inline int wcsnicmp(const char16_t *a, const char16_t *b, size_t n) { return _wcsnicmp(a, b, n); }
inline int wcscasecmp(const char16_t *a, const char16_t *b) { return _wcsicmp(a, b); }
const char16_t *wcschr(const char16_t *s, char16_t c);
const char16_t *wcsrchr(const char16_t *s, char16_t c);
const char16_t *wcsstr(const char16_t *h, const char16_t *n);
inline char16_t *wcschr(char16_t *s, char16_t c) { return const_cast<char16_t *>(wcschr((const char16_t *)s, c)); }
inline char16_t *wcsrchr(char16_t *s, char16_t c) { return const_cast<char16_t *>(wcsrchr((const char16_t *)s, c)); }
inline char16_t *wcsstr(char16_t *h, const char16_t *n) { return const_cast<char16_t *>(wcsstr((const char16_t *)h, n)); }
size_t wcsspn(const char16_t *s, const char16_t *accept);
size_t wcscspn(const char16_t *s, const char16_t *reject);
char16_t *wcstok(char16_t *s, const char16_t *delim);                       // MSVC 2-arg form
char16_t *wcstok(char16_t *s, const char16_t *delim, char16_t **save);
char16_t *_wcsdup(const char16_t *s);
inline char16_t *wcsdup(const char16_t *s) { return _wcsdup(s); }
char16_t *_wcslwr(char16_t *s);
char16_t *_wcsupr(char16_t *s);
inline char16_t *wcslwr(char16_t *s) { return _wcslwr(s); }
inline char16_t *wcsupr(char16_t *s) { return _wcsupr(s); }
char16_t *wmemset(char16_t *d, char16_t c, size_t n);
char16_t *wmemcpy(char16_t *d, const char16_t *s, size_t n);
long wcstol(const char16_t *s, char16_t **end, int base);
unsigned long wcstoul(const char16_t *s, char16_t **end, int base);
long long wcstoll(const char16_t *s, char16_t **end, int base);
double wcstod(const char16_t *s, char16_t **end);
float wcstof(const char16_t *s, char16_t **end);
int _wtoi(const char16_t *s);
long _wtol(const char16_t *s);
double _wtof(const char16_t *s);
long long _wtoi64(const char16_t *s);
char16_t *_itow(int v, char16_t *buf, int radix);
char16_t *_ltow(long v, char16_t *buf, int radix);
char16_t *_ultow(unsigned long v, char16_t *buf, int radix);
char16_t *_i64tow(long long v, char16_t *buf, int radix);

int vswprintf(char16_t *buf, size_t cap, const char16_t *fmt, va_list ap);
int vswprintf(char16_t *buf, const char16_t *fmt, va_list ap);
int swprintf(char16_t *buf, const char16_t *fmt, ...);
int swprintf(char16_t *buf, size_t cap, const char16_t *fmt, ...);
int _snwprintf(char16_t *buf, size_t cap, const char16_t *fmt, ...);
int _vsnwprintf(char16_t *buf, size_t cap, const char16_t *fmt, va_list ap);
int swprintf_s(char16_t *buf, size_t cap, const char16_t *fmt, ...);
template <size_t N> inline int swprintf_s(char16_t (&buf)[N], const char16_t *fmt, ...) {
  va_list ap; va_start(ap, fmt); int r = vswprintf(buf, N, fmt, ap); va_end(ap); return r; }
// narrow printf with MSVC %S semantics (see wstr16.cpp)
int ja2_vsnprintf_ms(char *buf, size_t cap, const char *fmt, va_list ap);
int ja2_sprintf_ms(char *buf, const char *fmt, ...);
int ja2_snprintf_ms(char *buf, size_t cap, const char *fmt, ...);
int ja2_fprintf_ms(FILE *f, const char *fmt, ...);
template <size_t N> inline int ja2_sprintf_s_ms(char (&buf)[N], const char *fmt, ...) {
  va_list ap; va_start(ap, fmt); int r = ja2_vsnprintf_ms(buf, N, fmt, ap); va_end(ap); return r; }
int swscanf(const char16_t *s, const char16_t *fmt, ...);
int wprintf(const char16_t *fmt, ...);
int fwprintf(FILE *f, const char16_t *fmt, ...);
int wcscpy_s(char16_t *d, size_t n, const char16_t *s);
template <size_t N> inline int wcscpy_s(char16_t (&d)[N], const char16_t *s) { return wcscpy_s(d, N, s); }
int wcscat_s(char16_t *d, size_t n, const char16_t *s);
template <size_t N> inline int wcscat_s(char16_t (&d)[N], const char16_t *s) { return wcscat_s(d, N, s); }
int wcsncpy_s(char16_t *d, size_t n, const char16_t *s, size_t c);

// narrow <-> 16-bit wide (Latin-1)
size_t wcstombs(char *d, const char16_t *s, size_t n);
size_t mbstowcs(char16_t *d, const char *s, size_t n);
inline int iswprint16(char16_t c) { return c >= 0x20 && c != 0x7f; }

// helpers for code that mixes CHAR16 with std::wstring / vfs (32-bit wchar_t)
std::wstring ja2_to_wstring(const char16_t *s);
std::u16string ja2_to_u16(const wchar_t *s);
std::u16string ja2_to_u16(const std::wstring &s);
std::string ja2_narrow(const char16_t *s);
#endif
