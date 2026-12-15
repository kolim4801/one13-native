// wstr16_conv_test.cpp - A-D3: char16_t <-> wchar_t/UTF-8/Latin-1 conversion audit gate.
// Tests the narrow <-> wide cores at the BMP/Latin-1 boundaries: surrogate pairs, 4-byte
// UTF-8, and the German CP1252 codepage behavior (Latin-1 subset choice, see wstr16.h).
// Covers wcstombs/mbstowcs + ja2_to_wstring/ja2_to_u16/ja2_narrow (src/platform/wstr16.cpp)
// and the MultiByteToWideChar/WideCharToMultiByte codepage core (src/platform/win_api_posix.cpp).
// Own code; runs headless without game data.
#include "win_api.h"
#include "wstr16.h"
#include <climits>
#include <cstdio>
#include <cstring>
#include <string>

char *ja2_itoa(long long v, char *buf, int radix);

static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

static bool u16eq(const char16_t *w, const char16_t *expect) {
  size_t n = 0; while (expect[n]) ++n;
  return wcsncmp(w, expect, n + 1) == 0;
}

template <class W>
static bool utf8_decode_matches(const char *src, int srcLen, const W *expected) {
  const int length = (int)std::char_traits<W>::length(expected) + (srcLen == -1);
  std::basic_string<W> out(length + 1, '!');
  const int required = MultiByteToWideChar(CP_UTF8, 0, src, srcLen, static_cast<W *>(nullptr), 0);
  const int written = MultiByteToWideChar(CP_UTF8, 0, src, srcLen, out.data(), length);
  return required == length && written == length &&
         std::char_traits<W>::compare(out.data(), expected, length) == 0 && out[length] == '!';
}

int main() {
  // ---- Latin-1 narrow <-> wide (wstr16): German CP1252 umlauts round-trip byte-identically
  // (0xA0-0xFF map identically in CP1252 and Latin-1: E4 F6 FC DF ae ou ss, C4 D6 DC AE OU SS)
  char16_t w[32]; char nb[32];
  mbstowcs(w, "K\xF6ln \xDF\xC4\xD6\xDC", 32);
  CHECK(u16eq(w, u"K\x00F6ln \x00DF\x00C4\x00D6\x00DC"));
  wcstombs(nb, w, sizeof nb);
  CHECK(strcmp(nb, "K\xF6ln \xDF\xC4\xD6\xDC") == 0);
  // 0x80-0x9F divergence: CP1252 punctuation (0x84 = low double quote) decodes as C1
  // control U+0084, not U+201E -- CP_ACP here is Latin-1, not CP1252
  mbstowcs(w, "\x84\x96", 32);
  CHECK(w[0] == 0x84 && w[1] == 0x96 && w[2] == 0);
  // BMP beyond Latin-1 narrows to the default char '?'
  char16_t smile[2] = {0x263A, 0};               // U+263A, BMP but not Latin-1
  wcstombs(nb, smile, sizeof nb);
  CHECK(strcmp(nb, "?") == 0);
  // astral (> U+FFFF): wcstombs is unit-wise Latin-1 -- one '?' per UTF-16 unit, so a
  // surrogate pair narrows to "??" (pair-aware narrowing is WideCharToMultiByte/ja2_to_wstring)
  char16_t emoji[3] = {0xD83D, 0xDE00, 0};       // U+1F600 as a surrogate pair
  wcstombs(nb, emoji, sizeof nb);
  CHECK(strcmp(nb, "??") == 0);

  // ---- MultiByteToWideChar CP_UTF8: 4-byte sequence -> surrogate pair (16-bit) / one code
  // point (32-bit); srcLen -1 includes the NUL in the returned count (Windows semantics)
  const char *utf8 = "\xF0\x9F\x98\x80";          // U+1F600
  char16_t u16[8]; wchar_t w32[8];
  int n16 = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, u16, 8);
  CHECK(n16 == 3);
  CHECK(u16[0] == 0xD83D && u16[1] == 0xDE00 && u16[2] == 0);
  int n32 = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w32, 8);
  CHECK(n32 == 2 && w32[0] == 0x1F600 && w32[1] == 0);
  // size query without dst; too-small dst returns 0
  CHECK(MultiByteToWideChar(CP_UTF8, 0, utf8, -1, (char16_t *)nullptr, 0) == 3);
  CHECK(MultiByteToWideChar(CP_UTF8, 0, utf8, -1, u16, 2) == 0);
  // 3-byte BMP UTF-8 stays a single unit
  n16 = MultiByteToWideChar(CP_UTF8, 0, "\xE4\xB8\xAD", -1, u16, 8);   // U+4E2D
  CHECK(n16 == 2 && u16[0] == 0x4E2D && u16[1] == 0);

  // A-D3a: replace each maximal invalid subpart and preserve subsequent characters.
  const struct {
    const char *name;
    const char *src;
    int srcLen;
    const char16_t *u16;
    const wchar_t *w32;
  } invalidUtf8[] = {
    {"isolated continuation and invalid leads", "\x80\xF5\xFFx", -1,
     u"\uFFFD\uFFFD\uFFFDx", L"\uFFFD\uFFFD\uFFFDx"},
    {"overlong two-byte sequence", "\xC0\xAFx", -1, u"\uFFFD\uFFFDx", L"\uFFFD\uFFFDx"},
    {"overlong three-byte sequence", "\xE0\x9F\xBFx", -1, u"\uFFFD\uFFFD\uFFFDx", L"\uFFFD\uFFFD\uFFFDx"},
    {"overlong four-byte sequence", "\xF0\x8F\xBF\xBFx", -1,
     u"\uFFFD\uFFFD\uFFFD\uFFFDx", L"\uFFFD\uFFFD\uFFFD\uFFFDx"},
    {"encoded surrogate", "\xED\xA0\x80x", -1, u"\uFFFD\uFFFD\uFFFDx", L"\uFFFD\uFFFD\uFFFDx"},
    {"above U+10FFFF", "\xF4\x90\x80\x80\xF4\x8F\xBF\xBF", -1,
     u"\uFFFD\uFFFD\uFFFD\uFFFD\U0010FFFF", L"\uFFFD\uFFFD\uFFFD\uFFFD\U0010FFFF"},
    {"bad continuation before ASCII", "\xC2x", -1, u"\uFFFDx", L"\uFFFDx"},
    {"bad continuation before astral character", "\xE4\xB8\xF0\x9F\x98\x80", -1,
     u"\uFFFD\U0001F600", L"\uFFFD\U0001F600"},
    {"truncated at NUL", "x\xE4\xB8", -1, u"x\uFFFD", L"x\uFFFD"},
    {"truncated at explicit length", "x\xF0\x9F\x98\x80", 4, u"x\uFFFD", L"x\uFFFD"},
  };
  for (const auto &test : invalidUtf8) {
    const int before = fails;
    CHECK(utf8_decode_matches(test.src, test.srcLen, test.u16));
    CHECK(utf8_decode_matches(test.src, test.srcLen, test.w32));
    if (fails != before) fprintf(stderr, "UTF-8 case: %s\n", test.name);
  }

  // ---- WideCharToMultiByte CP_UTF8: pair -> 4-byte UTF-8 round-trip
  char out[16];
  int m = WideCharToMultiByte(CP_UTF8, 0, emoji, -1, out, sizeof out, nullptr, nullptr);
  CHECK(m == 5 && strcmp(out, utf8) == 0);        // 4 bytes + NUL
  // unpaired high surrogate -> U+FFFD (EF BF BD) for CP_UTF8 (Windows Vista+), never CESU-8
  char16_t loneHi[2] = {0xD83D, 0};
  m = WideCharToMultiByte(CP_UTF8, 0, loneHi, -1, out, sizeof out, nullptr, nullptr);
  CHECK(m == 4 && strcmp(out, "\xEF\xBF\xBD") == 0);
  // high surrogate followed by a non-low unit -> U+FFFD for the surrogate only
  char16_t hiThenBmp[3] = {0xD83D, 'x', 0};
  m = WideCharToMultiByte(CP_UTF8, 0, hiThenBmp, -1, out, sizeof out, nullptr, nullptr);
  CHECK(m == 5 && strcmp(out, "\xEF\xBF\xBDx") == 0);
  // lone low surrogate -> U+FFFD
  char16_t loneLo[2] = {0xDE00, 0};
  m = WideCharToMultiByte(CP_UTF8, 0, loneLo, -1, out, sizeof out, nullptr, nullptr);
  CHECK(m == 4 && strcmp(out, "\xEF\xBF\xBD") == 0);

  // ---- CP_ACP (Latin-1): umlaut byte passes, astral pair -> '?', 0x80-0x9F stay C1 controls
  char16_t auml[2] = {0xE4, 0};
  m = WideCharToMultiByte(CP_ACP, 0, auml, -1, out, sizeof out, nullptr, nullptr);
  CHECK(m == 2 && (unsigned char)out[0] == 0xE4 && out[1] == 0);
  m = WideCharToMultiByte(CP_ACP, 0, emoji, -1, out, sizeof out, nullptr, nullptr);
  CHECK(m == 2 && out[0] == '?' && out[1] == 0);
  n16 = MultiByteToWideChar(CP_ACP, 0, "\x84", -1, u16, 8);
  CHECK(n16 == 2 && u16[0] == 0x84 && u16[1] == 0);

  // ---- ja2 helpers across the 16/32-bit boundary: pairs combine/split, BMP unchanged
  std::wstring ws = ja2_to_wstring(emoji);
  CHECK(ws.size() == 1 && (unsigned)ws[0] == 0x1F600);      // one code point, not two lone surrogates
  std::u16string back = ja2_to_u16(ws.c_str());
  CHECK(back.size() == 2 && back[0] == 0xD83D && back[1] == 0xDE00);
  CHECK(ja2_to_wstring(u"\x00E4").size() == 1);
  // U+10FFFF is the last splittable code point (pair DBFF DFFF); above the Unicode limit the
  // split would leave the surrogate range -- those values become U+FFFD
  const wchar_t maxCp[2] = {0x10FFFF, 0};
  std::u16string maxPair = ja2_to_u16(maxCp);
  CHECK(maxPair.size() == 2 && maxPair[0] == 0xDBFF && maxPair[1] == 0xDFFF);
  const wchar_t beyondCp[2] = {0x110000, 0};
  std::u16string beyond = ja2_to_u16(beyondCp);
  CHECK(beyond.size() == 1 && beyond[0] == 0xFFFD);
  CHECK(ja2_narrow(emoji) == "??");                         // unit-wise: '?' per surrogate unit

  // ---- wide/narrow integer formatting radix & sign propagation checks
  char16_t wbuf[64];
  char nbuf[64];
  _i64tow(0x123456789abcdef0LL, wbuf, 16);
  CHECK(u16eq(wbuf, u"123456789abcdef0"));
  _i64tow(-1LL, wbuf, 16);
  CHECK(u16eq(wbuf, u"ffffffffffffffff"));
  CHECK(strcmp(ja2_itoa(0x123456789abcdef0LL, nbuf, 16), "123456789abcdef0") == 0);
  CHECK(strcmp(ja2_itoa(LLONG_MIN, nbuf, 10), "-9223372036854775808") == 0);
  _itow(-1, wbuf, 16);
  CHECK(u16eq(wbuf, u"ffffffff"));
  _ltow(-1L, wbuf, 16);
  CHECK(u16eq(wbuf, u"ffffffff"));
  _ultow(0xffffffffUL, wbuf, 16);
  CHECK(u16eq(wbuf, u"ffffffff"));

  if (fails == 0) { printf("wstr16_conv_test: all checks passed\n"); return 0; }
  fprintf(stderr, "wstr16_conv_test: %d check(s) failed\n", fails);
  return 1;
}
