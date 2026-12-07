// Unit test for src/platform/ja2n_lang.* and ja2n_sha256.* (BACKLOG D-040, H-10/H-11). Own code.
// Build and run with tests/unit/run.sh.
#include "ja2n_lang.h"
#include "ja2n_sha256.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <unistd.h>
using namespace ja2n;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)
static std::string sha(const std::string &s) { Sha256 h; h.update(s.data(), s.size()); return h.hex(); }
static void put(const std::string &p, const std::string &s) { std::ofstream(p, std::ios::binary) << s; }
int main() {
  CHECK(sha("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  CHECK(sha("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
  CHECK(sha("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
  CHECK(sha(std::string(1000000, 'a')) == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");

  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::path cwd = fs::current_path(ec);
  if (ec) {
    fprintf(stderr, "lang_test: current directory: %s\n", ec.message().c_str());
    return 1;
  }
  const char *tmp = getenv("TMPDIR");
  std::string d = (cwd / (tmp && *tmp ? tmp : "/tmp") / "ja2n-lang-XXXXXX").string();
  if (!mkdtemp(d.data())) {
    perror("lang_test: mkdtemp");
    return 1;
  }
  CHECK(fs::create_directory(d + "/Data", ec));
  CHECK(fs::create_directory(d + "/man", ec));
  put(d + "/Data/german.slf", "GERMANDATA"); // lower case on disk: lookup is case-insensitive
  std::string h = sha("GERMANDATA");
  LangManifest m; std::string err;
  CHECK(!parse_lang_manifest("lang=de\nmarker=Data/German.slf\nxyz Data/German.slf\n", &m, &err) && !err.empty());
  CHECK(!parse_lang_manifest("lang=de\n- Data/German.slf\n", &m, &err)); // no marker
  CHECK(parse_lang_manifest("# c\nlang=de\nname=German\nmarker=Data/German.slf\n- Data/German.slf\n", &m, &err) && m.entries.size() == 1);
  CHECK(classify_lang(d, m).status == LangStatus::Unverified); // present, not hashed yet
  CHECK(parse_lang_manifest("lang=de  # inline\nmarker=Data/German.slf\t# the marker\n- Data/German.slf # x\n", &m, &err) &&
        m.lang == "de" && m.marker == "Data/German.slf" && m.entries.size() == 1 && m.entries[0].path == "Data/German.slf");
  CHECK(parse_lang_manifest("lang=de\nmarker=Data/German.slf\n" + h + " Data/German.slf\n", &m, &err));
  CHECK(classify_lang(d, m).status == LangStatus::Verified);
  CHECK(parse_lang_manifest("lang=de\nmarker=Data/German.slf\n" + h + " Data/German.slf\n- Data/Speech-de.slf\n", &m, &err));
  CHECK(classify_lang(d, m).status == LangStatus::Unverified); // a listed file is missing
  put(d + "/Data/german.slf", "CHANGED");
  CHECK(parse_lang_manifest("lang=de\nmarker=Data/German.slf\n" + h + " Data/German.slf\n", &m, &err));
  CHECK(classify_lang(d, m).status == LangStatus::Mismatch);
  CHECK(parse_lang_manifest("lang=ru\nmarker=Data/Russian.slf\n- Data/Russian.slf\n", &m, &err));
  CHECK(classify_lang(d, m).status == LangStatus::Absent);
  put(d + "/man/de.sha256", "lang=de\nmarker=Data/German.slf\n" + sha("CHANGED") + " Data/German.slf\n");
  put(d + "/man/ru.sha256", "lang=ru\nmarker=Data/Russian.slf\n- Data/Russian.slf\n");
  put(d + "/man/notes.txt", "ignored");
  std::vector<LangResult> rs = detect_languages(d, d + "/man");
  CHECK(rs.size() == 2 && rs[0].lang == "de" && rs[0].status == LangStatus::Verified && rs[1].status == LangStatus::Absent);
  // GOG German Classic ships DATA names in upper/mixed case (Data/GERMAN.SLF): marker and entries match any case
  CHECK(fs::create_directories(d + "/up/DATA", ec));
  put(d + "/up/DATA/GERMAN.SLF", "GERMANDATA"); put(d + "/up/DATA/Anims.slf", "ANIMS");
  put(d + "/up/ja2.exe", "FRENCHEXE"); // before the first lookup: ja2_ci_path caches directory listings
  CHECK(parse_lang_manifest("lang=de\nmarker=Data/GERMAN.SLF\n" + h + " Data/German.slf\n" + sha("ANIMS") + " data/ANIMS.SLF\n", &m, &err));
  CHECK(classify_lang(d + "/up", m).status == LangStatus::Verified);
  CHECK(parse_lang_manifest("lang=de\nmarker=data/german.slf\n" + h + " DATA/GERMAN.SLF\n", &m, &err));
  CHECK(classify_lang(d + "/up", m).status == LangStatus::Verified);
  // GOG French Classic has no unique file: marker_sha256 tells its ja2.exe from the other builds'
  CHECK(!parse_lang_manifest("lang=fr\nmarker=ja2.exe\nmarker_sha256=xyz\n", &m, &err) && !err.empty());
  CHECK(parse_lang_manifest("lang=fr\nmarker=JA2.EXE\nmarker_sha256=" + sha("FRENCHEXE") + "\n" + sha("ANIMS") + " Data/Anims.slf\n", &m, &err));
  CHECK(classify_lang(d + "/up", m).status == LangStatus::Verified);
  put(d + "/up/ja2.exe", "ENGLISHEXE");
  CHECK(classify_lang(d + "/up", m).status == LangStatus::Absent); // another build's ja2.exe: not French

  // [Native] keys, adult content default off, save profile per language
  CHECK(chdir(d.c_str()) == 0);
  put(d + "/Ja2.ini", "[Ja2 Settings]\nadult_content=1\n[Native]\r\nInput = pad,mouse\r\nfontset=Fonts-ru\r\n[NativeX]\nfontset=wrong\n");
  CHECK(ja2n_native_ini("input") == "pad,mouse");
  CHECK(ja2n_native_ini("missing", "x") == "x");
  CHECK(!ja2n_adult_content()); // the key outside [Native] does not count
  setenv("JA2N_ADULT_CONTENT", "on", 1); CHECK(ja2n_adult_content()); unsetenv("JA2N_ADULT_CONTENT");
  CHECK(ja2n_font_candidate("FONTS\\LARGEFONT1.STI") == "Fonts-ru\\LARGEFONT1.STI");
  CHECK(ja2n_font_candidate("a/b\\C.STI") == "Fonts-ru\\C.STI" && ja2n_font_candidate("D.STI") == "Fonts-ru\\D.STI");
  CHECK(std::string(ja2n_lang_code()) == "en");
  setenv("JA2N_SAVE_PROFILE", "../de/x", 1); CHECK(std::string(ja2n_lang_save_dir()) == "SavedGames-dex"); // sanitised

  // H-8 (B-D22): the language archive gate - which builds need one, and the clean fatal reason
  CHECK(ja2n_lang_archive_for("en") == nullptr);   // English base data has no language SLF
  CHECK(ja2n_lang_archive_for("fr") == nullptr);   // GOG French Classic ships no FRENCH.SLF (D-040)
  CHECK(ja2n_lang_archive_for(nullptr) == nullptr);
  CHECK(std::string(ja2n_lang_archive_for("de")) == "German.slf");
  CHECK(std::string(ja2n_lang_archive_for("pl")) == "Polish.slf");
  CHECK(std::string(ja2n_lang_archive_for("ru")) == "Russian.slf");
  CHECK(std::string(ja2n_lang_archive_for("PL")) == "Polish.slf"); // case-insensitive
  CHECK(ja2n_lang_archive_error("en").empty() && ja2n_lang_archive_error("fr").empty());
  CHECK(ja2n_lang_archive_error("xx").empty());    // unknown language: no gate, no false fatal
  {
    std::string e = ja2n_lang_archive_error("pl");
    CHECK(e.find("Data/Polish.slf") != std::string::npos && e.find("pl") != std::string::npos && e.find('\n') == std::string::npos);
  }

  // Ja2.ini reload after missing lookup in same directory and after chdir to another directory.
  CHECK(fs::create_directory(d + "/reload1", ec));
  CHECK(fs::create_directory(d + "/reload2", ec));
  CHECK(fs::create_directory(d + "/reload3", ec));
  CHECK(chdir((d + "/reload1").c_str()) == 0);
  CHECK(ja2n_native_ini("input", "def") == "def");
  CHECK(ja2n_native_ini("missing", "def") == "def");
  CHECK(ja2n_sector_autosave());
  put(d + "/reload1/Ja2.ini", "[Native]\nsector_autosave=0\nkey=v1\n");
  CHECK(ja2n_native_ini("key") == "v1");
  CHECK(!ja2n_sector_autosave());
  CHECK(chdir((d + "/reload3").c_str()) == 0);
  CHECK(ja2n_native_ini("key", "fallback") == "fallback");
  CHECK(ja2n_sector_autosave());
  put(d + "/reload2/Ja2.ini", "[Native]\nsector_autosave=1\nkey=v2\n");
  CHECK(chdir((d + "/reload2").c_str()) == 0);
  CHECK(ja2n_native_ini("key") == "v2");
  CHECK(ja2n_sector_autosave());

  CHECK(chdir(cwd.c_str()) == 0);
  CHECK(fs::remove_all(d, ec) > 0 && !ec);
  // H-14-Vis-F7/F9/F11: Buka RU library font glyph-order remap (live-verified rows only)
  CHECK(!ja2n_buka_font_order(229));  // 1.13 SCI fonts never remap
  CHECK(ja2n_buka_glyph(198, 'A') == 0x41);
  CHECK(ja2n_buka_glyph(198, 'z') == 0x7A);
  CHECK(ja2n_buka_glyph(198, 0x0410) == 0x80);  // Cyrillic A
  CHECK(ja2n_buka_glyph(198, 0x042F) == 0x9F);  // Ya
  CHECK(ja2n_buka_glyph(198, 0x0430) == 0x80);  // F11: а degrades to А (F7's 0xA0 row disproven live: accented Latin)
  CHECK(ja2n_buka_glyph(198, 0x044F) == 0x9F);  // ya -> Я
  CHECK(ja2n_buka_glyph(198, 0x0401) == 0x85);  // Yo -> Е (no trusted Yo slot)
  CHECK(ja2n_buka_glyph(198, 0x0451) == 0x85);  // yo -> Е
  CHECK(ja2n_buka_glyph(198, 0x2116) == 0);     // No sign: no trusted slot
  CHECK(ja2n_buka_glyph(198, 0x00E4) == 0);     // German a-umlaut: not in the Buka set
#if defined(RUSSIAN)  // classification is a ru-build property; the unit build runs un-defined (en)
  CHECK(ja2n_buka_font_order(160));               // F9: 160 order re-derived from the set's own objects
#else
  CHECK(!ja2n_buka_font_order(160));
#endif
  CHECK(ja2n_buka_glyph(160, '5') == 0x35);
  CHECK(ja2n_buka_glyph(160, 'A') == 0x41);      // F9 atlas: menu fonts carry the FULL ASCII row
  CHECK(ja2n_buka_glyph(160, 'z') == 0x7A);
  CHECK(ja2n_buka_glyph(160, 0x0410) == 0x80);  // menu fonts: uppercase Cyrillic at 0x80-0x9F (same as 198)
  CHECK(ja2n_buka_glyph(160, 0x042F) == 0x9F);  // Я
  CHECK(ja2n_buka_glyph(160, 0x0430) == 0x80);  // а degrades to А (no lowercase slots in the menu fonts)
  CHECK(ja2n_buka_glyph(160, 0x044F) == 0x9F);  // я -> Я
  CHECK(ja2n_buka_glyph(160, 0x0401) == 0x85);  // Ё -> Е (no Yo slot)
  CHECK(ja2n_buka_glyph(160, 0x0451) == 0x85);  // ё -> Е
  CHECK(ja2n_buka_glyph(160, 0x2116) == 0);     // No sign: no slot in the menu fonts
  // H-14-Vis-F12: CP1251 -> Unicode for the Buka EDT strings (authoritative Microsoft table,
  // cross-verified against glibc + libiconv; see ja2n_lang.cpp)
  CHECK(ja2n_cp1251_wide('A') == 'A' && ja2n_cp1251_wide(0x7F) == 0x7F);  // ASCII identity
  CHECK(ja2n_cp1251_wide(0xC8) == 0x0418 && ja2n_cp1251_wide(0xEC) == 0x043C && ja2n_cp1251_wide(0xFF) == 0x044F);  // И м я (the "Имя:" record)
  CHECK(ja2n_cp1251_wide(0xC0) == 0x0410 && ja2n_cp1251_wide(0xDF) == 0x042F);  // А Я
  CHECK(ja2n_cp1251_wide(0xA8) == 0x0401 && ja2n_cp1251_wide(0xB8) == 0x0451);  // Ё ё
  CHECK(ja2n_cp1251_wide(0xB9) == 0x2116);                                     // №
  CHECK(ja2n_cp1251_wide(0x99) == 0x2122 && ja2n_cp1251_wide(0x9A) == 0x0459); // the glibc/libiconv-confirmed 0x99/0x9A slots
  CHECK(ja2n_cp1251_wide(0x98) == 0x0098);                                     // undefined CP1251 slot keeps identity
  CHECK(ja2n_cp1251_wide(0x0418) == 0x0418 && ja2n_cp1251_wide(0x2014) == 0x2014);  // already-Unicode passes through
  CHECK(ja2n_buka_glyph(198, ja2n_cp1251_wide(0xC8)) == 0x88);  // full chain: EDT И -> U+0418 -> Buka glyph slot (0x80 + 8)
  if (!fails) printf("lang_test: all passed\n");
  return fails ? 1 : 0;
}
