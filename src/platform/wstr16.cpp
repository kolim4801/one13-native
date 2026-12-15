// wstr16.cpp - implementation of the 16-bit wide-string CRT subset (see wstr16.h). Own code.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wctype.h>
#include <algorithm>
#include <climits>
#include <string>
#include <vector>
#include "wstr16.h"

static inline char16_t lower16(char16_t c) { return (char16_t)towlower((wint_t)c); }
static inline char16_t upper16(char16_t c) { return (char16_t)towupper((wint_t)c); }

size_t wcslen(const char16_t *s) { const char16_t *p = s; while (*p) ++p; return (size_t)(p - s); }
size_t wcsnlen(const char16_t *s, size_t n) { size_t i = 0; while (i < n && s[i]) ++i; return i; }
char16_t *wcscpy(char16_t *d, const char16_t *s) { char16_t *r = d; while ((*d++ = *s++)) {} return r; }
char16_t *wcsncpy(char16_t *d, const char16_t *s, size_t n) {
  size_t i = 0; for (; i < n && s[i]; ++i) d[i] = s[i]; for (; i < n; ++i) d[i] = 0; return d; }
char16_t *wcscat(char16_t *d, const char16_t *s) { wcscpy(d + wcslen(d), s); return d; }
char16_t *wcsncat(char16_t *d, const char16_t *s, size_t n) {
  char16_t *p = d + wcslen(d); size_t i = 0; for (; i < n && s[i]; ++i) p[i] = s[i]; p[i] = 0; return d; }
int wcscmp(const char16_t *a, const char16_t *b) {
  while (*a && *a == *b) { ++a; ++b; } return (int)*a - (int)*b; }
int wcsncmp(const char16_t *a, const char16_t *b, size_t n) {
  for (size_t i = 0; i < n; ++i) { if (a[i] != b[i] || !a[i]) return (int)a[i] - (int)b[i]; } return 0; }
int _wcsicmp(const char16_t *a, const char16_t *b) {
  for (;; ++a, ++b) { char16_t x = lower16(*a), y = lower16(*b); if (x != y || !x) return (int)x - (int)y; } }
int _wcsnicmp(const char16_t *a, const char16_t *b, size_t n) {
  for (size_t i = 0; i < n; ++i) { char16_t x = lower16(a[i]), y = lower16(b[i]); if (x != y || !x) return (int)x - (int)y; }
  return 0; }
const char16_t *wcschr(const char16_t *s, char16_t c) {
  for (;; ++s) { if (*s == c) return s; if (!*s) return nullptr; } }
const char16_t *wcsrchr(const char16_t *s, char16_t c) {
  const char16_t *r = nullptr; for (;; ++s) { if (*s == c) r = s; if (!*s) return r; } }
const char16_t *wcsstr(const char16_t *h, const char16_t *n) {
  size_t ln = wcslen(n); if (!ln) return h;
  for (; *h; ++h) if (*h == *n && wcsncmp(h, n, ln) == 0) return h; return nullptr; }
size_t wcsspn(const char16_t *s, const char16_t *a) { size_t i = 0; while (s[i] && wcschr(a, s[i])) ++i; return i; }
size_t wcscspn(const char16_t *s, const char16_t *r) { size_t i = 0; while (s[i] && !wcschr(r, s[i])) ++i; return i; }
char16_t *wcstok(char16_t *s, const char16_t *delim, char16_t **save) {
  if (!s) s = *save; if (!s) return nullptr;
  s += wcsspn(s, delim); if (!*s) { *save = nullptr; return nullptr; }
  char16_t *e = s + wcscspn(s, delim); if (*e) { *e = 0; *save = e + 1; } else *save = nullptr; return s; }
char16_t *wcstok(char16_t *s, const char16_t *delim) { static thread_local char16_t *save; return wcstok(s, delim, &save); }
char16_t *_wcsdup(const char16_t *s) { size_t n = wcslen(s) + 1; char16_t *d = (char16_t *)malloc(n * 2); if (d) memcpy(d, s, n * 2); return d; }
char16_t *_wcslwr(char16_t *s) { for (char16_t *p = s; *p; ++p) *p = lower16(*p); return s; }
char16_t *_wcsupr(char16_t *s) { for (char16_t *p = s; *p; ++p) *p = upper16(*p); return s; }
char16_t *wmemset(char16_t *d, char16_t c, size_t n) { for (size_t i = 0; i < n; ++i) d[i] = c; return d; }
char16_t *wmemcpy(char16_t *d, const char16_t *s, size_t n) { memcpy(d, s, n * 2); return d; }

std::string ja2_narrow(const char16_t *s) {
  std::string r; if (!s) return r; for (; *s; ++s) r += (*s < 256) ? (char)*s : '?'; return r; }
static std::string narrow_n(const char16_t *s, size_t n) {
  std::string r; for (size_t i = 0; i < n && s[i]; ++i) r += (s[i] < 256) ? (char)s[i] : '?'; return r; }
template <class F> static auto via_narrow(const char16_t *s, char16_t **end, F f) -> decltype(f((const char *)0, (char **)0)) {
  std::string n = narrow_n(s, wcslen(s)); char *e = nullptr; auto v = f(n.c_str(), &e);
  if (end) *end = const_cast<char16_t *>(s) + (e - n.c_str()); return v; }
long wcstol(const char16_t *s, char16_t **end, int b) { return via_narrow(s, end, [b](const char *p, char **e) { return strtol(p, e, b); }); }
unsigned long wcstoul(const char16_t *s, char16_t **end, int b) { return via_narrow(s, end, [b](const char *p, char **e) { return strtoul(p, e, b); }); }
long long wcstoll(const char16_t *s, char16_t **end, int b) { return via_narrow(s, end, [b](const char *p, char **e) { return strtoll(p, e, b); }); }
double wcstod(const char16_t *s, char16_t **end) { return via_narrow(s, end, [](const char *p, char **e) { return strtod(p, e); }); }
float wcstof(const char16_t *s, char16_t **end) { return via_narrow(s, end, [](const char *p, char **e) { return strtof(p, e); }); }
int _wtoi(const char16_t *s) { return (int)wcstol(s, (char16_t **)nullptr, 10); }
long _wtol(const char16_t *s) { return wcstol(s, (char16_t **)nullptr, 10); }
long long _wtoi64(const char16_t *s) { return wcstoll(s, nullptr, 10); }
double _wtof(const char16_t *s) { return wcstod(s, nullptr); }

static char *itoa_impl(long long v, char *buf, int radix, bool wide64) {
  if (radix < 2 || radix > 36) { buf[0] = 0; return buf; }
  char tmp[72]; int i = 0; bool neg = v < 0 && radix == 10;
  unsigned long long u = (neg ? (0ULL - static_cast<unsigned long long>(v)) :
      ((radix == 10 || wide64) ? static_cast<unsigned long long>(v) :
       static_cast<unsigned long long>(static_cast<unsigned int>(v))));
  do { int d = (int)(u % radix); tmp[i++] = (char)(d < 10 ? '0' + d : 'a' + d - 10); u /= radix; } while (u);
  int j = 0; if (neg) buf[j++] = '-'; while (i) buf[j++] = tmp[--i]; buf[j] = 0; return buf; }
char *ja2_itoa(long long v, char *buf, int radix) { return itoa_impl(v, buf, radix, true); }
static char16_t *itow_impl(long long v, char16_t *buf, int radix, bool wide64) {
  char t[72]; itoa_impl(v, t, radix, wide64); size_t i = 0; for (; t[i]; ++i) buf[i] = (unsigned char)t[i]; buf[i] = 0; return buf; }
char16_t *_itow(int v, char16_t *b, int r) { return itow_impl(v, b, r, false); }
char16_t *_ltow(long v, char16_t *b, int r) { return itow_impl((int)v, b, r, false); }
char16_t *_ultow(unsigned long v, char16_t *b, int r) { return itow_impl((long long)(unsigned int)v, b, r, false); }
char16_t *_i64tow(long long v, char16_t *b, int r) { return itow_impl(v, b, r, true); }

// ---- printf engine with MSVC wide-printf semantics ----
namespace {
struct Out {
  char16_t *buf; size_t cap; size_t n = 0;
  void put(char16_t c) { if (buf && n + 1 < cap) buf[n] = c; ++n; }
  void pad(size_t k, char16_t c) {
    if (buf && n < cap) std::fill_n(buf + n, std::min(k, cap - n - 1), c);
    n += k;
  }
};
}
// nf: the format came from a narrow (char) MSVC printf: there %s/%c are narrow and %S/%C wide.
static int do_vswprintf(char16_t *buf, size_t cap, const char16_t *f, va_list ap, bool nf = false) {
  Out o{buf, cap};
  bool failed = false;
  while (*f && !failed && o.n <= INT_MAX) {
    if (*f != u'%') { o.put(*f++); continue; }
    const char16_t *start = f++;
    if (*f == u'%') { o.put(u'%'); ++f; continue; }
    std::string spec = "%"; bool left = false;
    while (*f && wcschr(u"-+ #0'", *f)) { if (*f == u'-') left = true; spec += (char)*f++; }
    int width = -1, prec = -1;
    if (*f == u'*') { width = va_arg(ap, int); if (width < 0) { left = true; width = -width; spec += '-'; } ++f; }
    else if (*f >= u'0' && *f <= u'9') { width = 0; while (*f >= u'0' && *f <= u'9') width = width * 10 + (*f++ - u'0'); }
    if (*f == u'.') { ++f; prec = 0; if (*f == u'*') { prec = va_arg(ap, int); ++f; }
      else while (*f >= u'0' && *f <= u'9') prec = prec * 10 + (*f++ - u'0'); }
    // length: 0 none, 'h', 'H' hh, 'l', 'L' ll/I64, 'z' size_t/I, 'D' long double
    char len = 0;
    if (*f == u'h') { ++f; len = 'h'; if (*f == u'h') { ++f; len = 'H'; } }
    else if (*f == u'l') { ++f; len = 'l'; if (*f == u'l') { ++f; len = 'L'; } }
    else if (*f == u'w') { ++f; len = 'l'; }
    else if (*f == u'L') { ++f; len = 'D'; }
    else if (*f == u'z' || *f == u'j' || *f == u't') { ++f; len = 'z'; }
    else if (*f == u'I') { if (f[1] == u'6' && f[2] == u'4') { f += 3; len = 'L'; } else if (f[1] == u'3' && f[2] == u'2') { f += 3; len = 0; } else { ++f; len = 'z'; } }
    char16_t conv = *f; if (!conv) break; ++f;
    auto emit_wide = [&](const char16_t *s, size_t l) {
      size_t w = (width > 0 && (size_t)width > l) ? (size_t)width - l : 0;
      if (!left) o.pad(w, u' '); for (size_t i = 0; i < l; ++i) o.put(s[i]); if (left) o.pad(w, u' '); };
    auto emit_formatted = [&](auto value) {
      char tmp[512];
      const size_t room = buf && o.n < cap ? cap - o.n : 0;
      int required = snprintf(tmp, std::min(room, sizeof tmp), spec.c_str(), value);
      if (required < 0) { failed = true; return; }
      const size_t count = std::min(static_cast<size_t>(required), room ? room - 1 : 0);
      if (count < sizeof tmp) {
        for (size_t i = 0; i < count; ++i) buf[o.n + i] = (unsigned char)tmp[i];
      } else {
        std::vector<char> prefix(count + 1);
        if (snprintf(prefix.data(), prefix.size(), spec.c_str(), value) == required)
          for (size_t i = 0; i < count; ++i) buf[o.n + i] = (unsigned char)prefix[i];
      }
      o.n += static_cast<size_t>(required);
    };
    if (width >= 0) spec += std::to_string(width);
    if (prec >= 0) spec += "." + std::to_string(prec);
    switch (conv) {
    case u's': case u'S': {
      bool narrow = ((conv == u'S') != nf) ? (len != 'l') : (len == 'h');
      if (narrow) { const char *s = va_arg(ap, const char *); if (!s) s = "(null)";
        size_t l = strlen(s); if (prec >= 0 && (size_t)prec < l) l = prec;
        std::u16string w; for (size_t i = 0; i < l; ++i) w += (char16_t)(unsigned char)s[i]; emit_wide(w.data(), l); }
      else { const char16_t *s = va_arg(ap, const char16_t *); if (!s) s = u"(null)";
        size_t l = prec >= 0 ? wcsnlen(s, prec) : wcslen(s); emit_wide(s, l); }
      continue; }
    case u'c': case u'C': { char16_t c = (char16_t)va_arg(ap, int);
      if ((((conv == u'C') != nf) && len != 'l') || len == 'h') c = (char16_t)(unsigned char)c; emit_wide(&c, 1); continue; }
    case u'd': case u'i': case u'u': case u'x': case u'X': case u'o': {
      char cc = (char)conv;
      if (len == 'L') { spec += "ll"; spec += cc; emit_formatted(va_arg(ap, long long)); }
      else if (len == 'z') { spec += "z"; spec += cc; emit_formatted(va_arg(ap, size_t)); }
      else { if (len == 'h') spec += "h"; else if (len == 'H') spec += "hh"; spec += cc;
        emit_formatted(va_arg(ap, int)); } // MSVC 'l' = 32 bit
      break; }
    case u'e': case u'E': case u'f': case u'F': case u'g': case u'G': case u'a': case u'A': {
      if (len == 'D') { spec += 'L'; spec += (char)conv; emit_formatted(va_arg(ap, long double)); }
      else { spec += (char)conv; emit_formatted(va_arg(ap, double)); }
      break; }
    case u'p': { spec += 'p'; emit_formatted(va_arg(ap, void *)); break; }
    case u'n': { int *p = va_arg(ap, int *); if (p) *p = (int)o.n; continue; }
    default: for (const char16_t *p = start; p < f; ++p) o.put(*p); continue;
    }
  }
  if (buf && cap) buf[o.n < cap ? o.n : cap - 1] = 0;
  if (failed || o.n > INT_MAX) return -1;
  return (int)o.n;
}
int vswprintf(char16_t *buf, size_t cap, const char16_t *fmt, va_list ap) { return do_vswprintf(buf, cap, fmt, ap); }
int vswprintf(char16_t *buf, const char16_t *fmt, va_list ap) { return do_vswprintf(buf, (size_t)1 << 30, fmt, ap); }
int _vsnwprintf(char16_t *buf, size_t cap, const char16_t *fmt, va_list ap) { return do_vswprintf(buf, cap, fmt, ap); }
int swprintf(char16_t *buf, const char16_t *fmt, ...) { va_list ap; va_start(ap, fmt); int r = do_vswprintf(buf, (size_t)1 << 30, fmt, ap); va_end(ap); return r; }
int swprintf(char16_t *buf, size_t cap, const char16_t *fmt, ...) { va_list ap; va_start(ap, fmt); int r = do_vswprintf(buf, cap, fmt, ap); va_end(ap); return r; }
int _snwprintf(char16_t *buf, size_t cap, const char16_t *fmt, ...) { va_list ap; va_start(ap, fmt); int r = do_vswprintf(buf, cap, fmt, ap); va_end(ap); return r; }
int swprintf_s(char16_t *buf, size_t cap, const char16_t *fmt, ...) { va_list ap; va_start(ap, fmt); int r = do_vswprintf(buf, cap, fmt, ap); va_end(ap); return r; }
static void print_narrow(FILE *f, const char16_t *fmt, va_list ap) {
  char16_t b[4096]; do_vswprintf(b, 4096, fmt, ap); fputs(ja2_narrow(b).c_str(), f); }
int wprintf(const char16_t *fmt, ...) { va_list ap; va_start(ap, fmt); print_narrow(stdout, fmt, ap); va_end(ap); return 0; }
int fwprintf(FILE *f, const char16_t *fmt, ...) { va_list ap; va_start(ap, fmt); print_narrow(f, fmt, ap); va_end(ap); return 0; }
// Narrow printf with MSVC semantics (%S/%ls = 16-bit wide string), for the upstream call sites
// rewritten by tools/route-msvc-narrow-printf.py; glibc would read %S as a 32-bit wchar_t string.
int ja2_vsnprintf_ms(char *buf, size_t cap, const char *fmt, va_list ap) {
  std::u16string f; for (const char *p = fmt; *p; ++p) f += (char16_t)(unsigned char)*p;
  va_list aq; va_copy(aq, ap); int n = do_vswprintf(nullptr, 0, f.c_str(), aq, true); va_end(aq);
  if (!buf || !cap) return n;
  if (n < 0) { buf[0] = 0; return n; }
  std::u16string w(std::min(cap, static_cast<size_t>(n) + 1), u'\0');
  int written = do_vswprintf(&w[0], w.size(), f.c_str(), ap, true);
  if (written < 0) { buf[0] = 0; return written; }
  size_t i = 0;
  for (; i + 1 < w.size(); ++i) buf[i] = w[i] < 256 ? (char)w[i] : '?';
  buf[i] = 0;
  return n; }
int ja2_sprintf_ms(char *buf, const char *fmt, ...) { va_list ap; va_start(ap, fmt); int r = ja2_vsnprintf_ms(buf, (size_t)1 << 30, fmt, ap); va_end(ap); return r; }
int ja2_snprintf_ms(char *buf, size_t cap, const char *fmt, ...) { va_list ap; va_start(ap, fmt); int r = ja2_vsnprintf_ms(buf, cap, fmt, ap); va_end(ap); return r; }
int ja2_fprintf_ms(FILE *f, const char *fmt, ...) {
  va_list ap, aq; va_start(ap, fmt); va_copy(aq, ap); int n = ja2_vsnprintf_ms(nullptr, 0, fmt, aq); va_end(aq);
  if (n < 0) { va_end(ap); return n; }
  std::string s((size_t)n + 1, '\0'); ja2_vsnprintf_ms(&s[0], s.size(), fmt, ap); va_end(ap);
  return (int)fwrite(s.data(), 1, (size_t)n, f); }
// swscanf: numeric conversions only (that is all the game uses); %s/%c are not supported (A-D3).
int swscanf(const char16_t *s, const char16_t *fmt, ...) {
  std::string ns = ja2_narrow(s), nf = ja2_narrow(fmt);
  va_list ap; va_start(ap, fmt); int r = vsscanf(ns.c_str(), nf.c_str(), ap); va_end(ap); return r; }
int wcscpy_s(char16_t *d, size_t n, const char16_t *s) { if (!n) return 22; size_t l = wcsnlen(s, n - 1); memcpy(d, s, l * 2); d[l] = 0; return 0; }
int wcscat_s(char16_t *d, size_t n, const char16_t *s) { size_t l = wcsnlen(d, n); return l < n ? wcscpy_s(d + l, n - l, s) : 22; }
int wcsncpy_s(char16_t *d, size_t n, const char16_t *s, size_t c) { if (!n) return 22; size_t l = wcsnlen(s, c); if (l >= n) l = n - 1; memcpy(d, s, l * 2); d[l] = 0; return 0; }

size_t wcstombs(char *d, const char16_t *s, size_t n) {
  size_t i = 0; if (!d) return wcslen(s);
  for (; i < n && s[i]; ++i) d[i] = s[i] < 256 ? (char)s[i] : '?'; if (i < n) d[i] = 0; return i; }
size_t mbstowcs(char16_t *d, const char *s, size_t n) {
  size_t i = 0; if (!d) return strlen(s);
  for (; i < n && s[i]; ++i) d[i] = (unsigned char)s[i]; if (i < n) d[i] = 0; return i; }
// A-D3: unit-wise widening would leave surrogate pairs as two lone surrogate wchar_t (invalid
// UTF-32 semantics on glibc) -- combine valid pairs into one code point; unpaired surrogates
// pass through unchanged (garbage in, garbage out, but valid input never gets corrupted).
std::wstring ja2_to_wstring(const char16_t *s) {
  std::wstring r; if (!s) return r;
  for (; *s; ++s) {
    char16_t c = *s;
    if (c >= 0xD800 && c < 0xDC00 && s[1] >= 0xDC00 && s[1] <= 0xDFFF) {
      r += (wchar_t)(0x10000 + ((c - 0xD800) << 10) + (s[1] - 0xDC00)); ++s;
    } else r += (wchar_t)c;
  }
  return r;
}
// A-D3: silently truncating wchar_t > 0xFFFF would map every astral code point onto a BMP
// character -- split into a surrogate pair instead (mirror of ja2_to_wstring). Values above
// the Unicode limit U+10FFFF are not splittable (the high unit would leave the surrogate
// range, e.g. emitting stray NUL-lookalike units) and become U+FFFD.
std::u16string ja2_to_u16(const wchar_t *s) {
  std::u16string r; if (!s) return r;
  for (; *s; ++s) {
    unsigned c = (unsigned)*s;
    if (c > 0x10FFFF) r += (char16_t)0xFFFD;
    else if (c > 0xFFFF) { c -= 0x10000; r += (char16_t)(0xD800 + (c >> 10)); r += (char16_t)(0xDC00 + (c & 0x3FF)); }
    else r += (char16_t)c;
  }
  return r;
}
std::u16string ja2_to_u16(const std::wstring &s) { return ja2_to_u16(s.c_str()); }
