// JA2 Native Port: per-language build identity and hooks (BACKLOG D-040, H-10/H-11/H-13/H-17). Own code.
// The language stays a compile-time choice (D-040a, one ja2-xx binary per language); this module gives the
// native side one place for what depends on it:
// - ja2n_lang_code(): "en", "de", "fr", "pl", "ru", ... from the JA2 language define.
// - ja2n_lang_save_dir(): per-language save profile. English keeps "SavedGames" (existing saves stay
//   where they are); every other language saves to "SavedGames-<code>" so a German profile (different
//   save encryption) and the others never share saves. Test hook: JA2N_SAVE_PROFILE=<suffix>.
// - ja2n_native_ini(): [Native] keys from Ja2.ini (installer preset, offline ini-patch).
// - ja2n_adult_content(): [Native] adult_content= (D-040h brothel/uncensored option, default OFF;
//   env JA2N_ADULT_CONTENT overrides). Data-side only: H-17 layers the isolated assets when it is on.
// - font-set hooks: [Native] fontset=<VFS dir> (env JA2N_FONTSET) redirects font files to a per-language
//   set when the file exists there; JA2N_FONTCHECK=1 logs each font's glyph count against the active
//   translation table (H-13: a font must cover every table index).
// - language data detection by SHA-256 manifest (H-10), see manifests/lang/README.md.
#pragma once
#include <string>
#include <vector>

const char *ja2n_lang_code();
const char *ja2n_lang_save_dir();
// H-8 (B-D22): the language archive a build of this language needs ("pl" -> "Polish.slf"), or null when
// the language has none ("en"; "fr" - GOG French Classic ships no FRENCH.SLF, its set replaces the English
// files, D-040). Mirrors the legacy library table in Ja2 Libs.cpp.
const char *ja2n_lang_archive_for(const char *lang_code);
// H-8 (B-D22): one-line fatal reason for a missing language archive (fed to ja2n_fatal_line, no prefix;
// "" = this language needs no archive and cannot fail the gate). Unit-tested in tests/unit/lang_test.cpp.
std::string ja2n_lang_archive_error(const char *lang_code);
std::string ja2n_native_ini(const char *key, const char *def = "");
bool ja2n_adult_content();
// [Native] sector_autosave=1 defaults to ON. JA2N_SECTOR_AUTOSAVE overrides it.
// Returns false when JA2N_INPUT is set unless explicitly enabled via the override.
bool ja2n_sector_autosave();
// Returns the font file to load instead of `file` ("" = keep `file`); the caller checks that it exists.
std::string ja2n_font_candidate(const char *file);
// JA2N_FONTCHECK=1: log glyph count vs the translation table; SHORT = characters at table positions past
// the last glyph (GetIndex() returns the position as the glyph index; a language whose text uses those characters would draw garbage; H-13).
void ja2n_font_loaded(const char *file, unsigned glyphs, const unsigned short *table, unsigned n);

// H-14-Vis-F7/F9/F11: GOG/Buka RU library fonts use their own glyph order - ASCII at identity
// codes, uppercase Cyrillic U+0410..U+042F at 0x80..0x9F (live-verified). Neither size carries
// lowercase Cyrillic (F7's а-я-at-0xA0 claim for the 198-glyph fonts was disproven live in F10),
// so both degrade а-я to the uppercase row and Ё/ё to Е; the 1.13 SCI fonts (229 glyphs, global
// translation-table order) stay.
bool ja2n_buka_font_order(unsigned glyphs);             // ru builds: glyph count 198 or 160 = Buka set
unsigned ja2n_buka_glyph(unsigned glyphs, unsigned ch); // char -> Buka glyph index (0 = fallback)
// H-14-Vis-F12: the GOG/Buka RU EDT records are CP1251 bytes widened to CHAR16 words, NOT UTF-16
// (live dump of the f10 Binarydata.slf IMPTEXT.EDT: records 31-34 decode as "Регистрация в I.M.P.",
// "Пожалуйста, укажите...", "Имя:", "Прозвище:" - every word < 0x100, zero U+04xx words). DecodeString
// (Utils/Encrypted File.cpp) runs RUSSIAN-build strings through this so the Unicode draw path
// (ja2nFontGlyph/ja2n_buka_glyph) gets real Cyrillic code points instead of Latin-1 mojibake.
unsigned ja2n_cp1251_wide(unsigned ch); // 0x80-0xFF -> CP1251 Unicode point, else identity
namespace ja2n {
enum class LangStatus { Absent, Unverified, Mismatch, Verified };
const char *lang_status_name(LangStatus s);
struct LangEntry { std::string sha256, path; }; // sha256 "-" = expected file, hash not known yet
// marker_sha256 (optional): the marker must also have this hash, for a set without a unique file (GOG French
// Classic has no FRENCH.SLF; it is told apart by its ja2.exe)
struct LangManifest { std::string lang, name, marker, marker_sha256; std::vector<LangEntry> entries; };
struct LangResult { std::string lang; LangStatus status; std::vector<std::string> notes; };
// Parses the manifest text; returns false and sets *err on a malformed line.
bool parse_lang_manifest(const std::string &text, LangManifest *m, std::string *err);
// Classifies one language set against a data dir (paths resolve case-insensitively below `data_dir`):
// Absent = marker missing (or its hash differs from marker_sha256); Mismatch = a hashed file differs; Unverified = marker present but a file is
// missing or not hashed yet; Verified = every file present and every hash matches (at least one hash).
LangResult classify_lang(const std::string &data_dir, const LangManifest &m);
// Loads every *.sha256 in `manifest_dir` and classifies each; English base data is not a manifest.
std::vector<LangResult> detect_languages(const std::string &data_dir, const std::string &manifest_dir);
}
