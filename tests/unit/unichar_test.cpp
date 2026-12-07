// Unit test for src/platform/ja2n_unichar.* (H-14, BACKLOG D-040d/e). Own code.
// Spies composed text-input events (UTF-8 -> UTF-16 decode mirroring sdl_win.cpp, WM_CHAR
// fold mirroring input.cpp FoldCharIntoLastKeyDown) through the real name/text-field gates.
// The gates live in their own TU so this runs headless without game data; the visual IMP
// acceptance on a RUSSIAN build stays VM-gated.
// Build (VM): c++ -std=c++17 -I src/platform tests/unit/unichar_test.cpp src/platform/ja2n_unichar.cpp
#include "ja2n_unichar.h"
#include <cstdio>
#include <string>
#include <vector>
using namespace ja2n;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

// KEYSTATE_UNICODE_CHAR (src/Standard Gaming Platform/input.h): the usKeyState bit marking a
// folded composed character. Mirrored here to keep the test free of game headers.
static const unsigned kUni = 0x08;

// Mirror of the SDL_TEXTINPUT UTF-8 -> UTF-16 walk in sdl_win.cpp (SDL_TEXTINPUT case):
// each composed code point becomes one WM_CHAR code unit (two for astral characters).
static std::vector<unsigned> utf8_to_utf16(const std::string &s)
{
	std::vector<unsigned> out;
	const unsigned char *p = (const unsigned char *)s.data();
	while (*p) {
		unsigned cp = *p++; int n = cp >= 0xF0 ? 3 : cp >= 0xE0 ? 2 : cp >= 0xC0 ? 1 : 0;
		if (n) cp &= 0x3F >> n;
		for (; n && *p; --n) cp = (cp << 6) | (*p++ & 0x3F);
		if (cp >= 0x10000) { cp -= 0x10000; out.push_back(0xD800 + (cp >> 10)); out.push_back(0xDC00 + (cp & 0x3FF)); }
		else out.push_back(cp);
	}
	return out;
}

// Mirror of one queued keyboard atom (InputAtom) as the game sees it after the fold.
struct SpyAtom { unsigned usEvent = 1 /*KEY_DOWN*/; unsigned usParam; unsigned usKeyState = 0; };

// Mirror of the WM_CHAR routing (sgp.cpp): non-ASCII code units fold into the atom of the
// same press (input.cpp FoldCharIntoLastKeyDown), ASCII is skipped (VK path delivers it).
static void wm_char(SpyAtom &a, unsigned unit)
{
	if (unit >= 0x80 && unit < 0x10000) { a.usParam = unit; a.usKeyState |= kUni; }
}

// Spy the full typing pipeline: a key press delivers the layout-composed character
// (non-ASCII folds over the VK atom, ASCII arrives as the plain VK atom) into a name.
static std::u16string type_name(const char *utf8)
{
	std::u16string name;
	for (unsigned unit : utf8_to_utf16(utf8)) {
		SpyAtom a;
		if (unit < 0x80) a.usParam = unit;  // ASCII via the VK path (no WM_CHAR fold)
		wm_char(a, unit);
		if (name_char_allowed(a.usParam, (a.usKeyState & kUni) != 0))
			name.push_back((char16_t)a.usParam);
	}
	return name;
}

int main()
{
	// ---- validation gate ----
	CHECK(unichar_valid('a')); CHECK(unichar_valid('Z')); CHECK(unichar_valid(' ')); CHECK(unichar_valid('_'));
	CHECK(unichar_valid(0x430));  // а
	CHECK(unichar_valid(0x410));  // А
	CHECK(unichar_valid(0x401));  // Ё
	CHECK(unichar_valid(0xE4));   // ä
	CHECK(unichar_valid(0x142));  // ł
	CHECK(unichar_valid(0x398));  // Θ
	CHECK(unichar_valid(0x4E2D)); // 中
	CHECK(!unichar_valid(0x00)); CHECK(!unichar_valid(0x01)); CHECK(!unichar_valid(0x1B));
	CHECK(!unichar_valid(0x7F)); CHECK(!unichar_valid(0x80)); CHECK(!unichar_valid(0x9F));
	CHECK(!unichar_valid(0xD800)); CHECK(!unichar_valid(0xDFFF));   // surrogates
	CHECK(!unichar_valid(0x0301));                                  // combining acute
	CHECK(!unichar_valid(0x200B)); CHECK(!unichar_valid(0xFEFF));   // zero-width
	CHECK(!unichar_valid(0xFFFE)); CHECK(!unichar_valid(0x20000));  // non-chars / beyond the UTF-16 fold range

	// ---- IMP name gate: ASCII rule verbatim for VK atoms ----
	CHECK(name_char_allowed('a', false)); CHECK(name_char_allowed('Z', false)); CHECK(name_char_allowed('5', false));
	CHECK(name_char_allowed('_', false)); CHECK(name_char_allowed('.', false)); CHECK(name_char_allowed(' ', false));
	CHECK(name_char_allowed(39, false)); CHECK(name_char_allowed('"', false));
	CHECK(!name_char_allowed('#', false)); CHECK(!name_char_allowed(';', false)); CHECK(!name_char_allowed(0x430, false));
	// ...and composed Unicode once the atom is folded
	CHECK(name_char_allowed(0x410, true)); CHECK(name_char_allowed(0x44F, true)); CHECK(name_char_allowed(0xE4, true));
	CHECK(!name_char_allowed(0xD800, true)); CHECK(!name_char_allowed(0x1B, true));
	// composed printable ASCII would pass the Unicode rule too -- unreachable in practice:
	// the WM_CHAR fold (sgp.cpp) only delivers code units >= 0x80
	CHECK(name_char_allowed(';', true));

	// ---- text-field gate: composed non-ASCII letters need INPUTTYPE_ALPHA ----
	CHECK(field_char_allowed(0x410, true, true));
	CHECK(!field_char_allowed(0x410, false, true));   // numeric-only field
	CHECK(!field_char_allowed(0x410, true, false));   // raw VK >=0x80 never leaks in
	CHECK(!field_char_allowed('a', true, true));      // ASCII stays on the original VK paths
	CHECK(!field_char_allowed('5', true, false));

	// ---- spied pipeline: UTF-8 text input -> WM_CHAR fold -> name gate -> typed name ----
	CHECK((type_name("\xD0\x90\xD0\xBD\xD0\xBD\xD0\xB0") == std::u16string(u"\u0410\u043D\u043D\u0430")));  // Анна
	CHECK((type_name("Mary_Jane") == std::u16string(u"Mary_Jane")));                                        // ASCII via VK atoms
	// mixed: '-' is ASCII via the VK atom and rejected by the original ASCII rule (unchanged by H-14)
	CHECK((type_name("Anna-\xD0\x9C\xD0\xB0\xD1\x80\xD0\xB8\xD1\x8F") == std::u16string(u"Anna\u041C\u0430\u0440\u0438\u044F")));
	CHECK((type_name("\xF0\x9F\x98\x80") == std::u16string(u"")));  // astral emoji -> surrogates rejected by the gates
	CHECK((type_name("An;na") == std::u16string(u"Anna")));         // ';' rejected by the ASCII rule

	// Cyrillic VK scan codes (SDL layout-independent latin keys) must never enter as characters:
	// without the WM_CHAR fold the atom keeps the latin VK, which the ASCII rule accepts only as
	// itself -- folded atoms replace it, so "А" (physical F) types Cyrillic, not "F".
	SpyAtom press_f; press_f.usParam = 'F';  // KEY_DOWN from WM_KEYDOWN (sdl_win vk_from)
	CHECK(name_char_allowed(press_f.usParam, (press_f.usKeyState & kUni) != 0));  // plain F is a legal ASCII name char
	wm_char(press_f, 0x430);                    // WM_CHAR а for the same press folds over the VK
	CHECK(press_f.usParam == 0x430 && (press_f.usKeyState & kUni) != 0);
	CHECK(name_char_allowed(press_f.usParam, (press_f.usKeyState & kUni) != 0));

	if (fails == 0) { printf("unichar_test: all checks passed\n"); return 0; }
	fprintf(stderr, "unichar_test: %d check(s) failed\n", fails);
	return 1;
}
