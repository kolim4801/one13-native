// JA2 Native Port: per-language build identity and hooks, see ja2n_lang.h. Own code.
#include "ja2n_lang.h"
#include "ja2n_sha256.h"
#include "path_ci.h"

#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <sstream>

namespace {
std::string trim(std::string s) {
  while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
  size_t i = 0; while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i;
  return s.substr(i);
}
std::map<std::string, std::string> &native_keys() {
  static std::map<std::string, std::string> keys;
  static bool read = false;
  static std::string cached_path;
  const std::string p = ja2_ci_path("Ja2.ini");
  char cwd[4096];
  const std::string cache_key = std::string(getcwd(cwd, sizeof cwd) ? cwd : "") + "\n" + p;
  if (read && cache_key == cached_path) return keys;

  keys.clear();
  read = false;
  cached_path.clear();
  std::ifstream f(p);
  if (!f.is_open()) return keys;
  read = true;
  cached_path = cache_key;
  std::string line;
  bool native = false;
  while (std::getline(f, line)) {
    line = trim(line);
    if (line.empty() || line[0] == ';' || line[0] == '#') continue;
    if (line[0] == '[') { native = !strcasecmp(line.c_str(), "[Native]"); continue; }
    size_t e = line.find('='); if (!native || e == std::string::npos) continue;
    std::string k = trim(line.substr(0, e));
    std::transform(k.begin(), k.end(), k.begin(), [](char c) { return std::tolower((unsigned char)c); });
    keys[k] = trim(line.substr(e + 1));
  }
  return keys;
}
bool truthy(const std::string &v) { return v == "1" || !strcasecmp(v.c_str(), "on") || !strcasecmp(v.c_str(), "true") || !strcasecmp(v.c_str(), "yes"); }
bool exists(const std::string &p) { struct stat st; return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode); }
}

const char *ja2n_lang_code() {
#if defined(GERMAN)
  return "de";
#elif defined(FRENCH)
  return "fr";
#elif defined(POLISH)
  return "pl";
#elif defined(RUSSIAN)
  return "ru";
#elif defined(DUTCH)
  return "nl";
#elif defined(ITALIAN)
  return "it";
#elif defined(CHINESE)
  return "zh";
#else
  return "en";
#endif
}

const char *ja2n_lang_save_dir() {
  static std::string dir;
  if (dir.empty()) {
    // JA2N_SAVE_PROFILE (test hook) is reduced to [A-Za-z0-9_-], at most 16 chars: no path tricks, fits gSaveDir
    const char *e = getenv("JA2N_SAVE_PROFILE"); std::string sfx;
    for (const char *c = e ? e : ja2n_lang_code(); *c && sfx.size() < 16; ++c)
      if (isalnum((unsigned char)*c) || *c == '_' || *c == '-') sfx += *c;
    dir = sfx.empty() || sfx == "en" ? "SavedGames" : "SavedGames-" + sfx;
    const char *fs = getenv("JA2N_FONTSET");
    fprintf(stderr, "[ja2n] language %s: save profile %s, adult content %s, font set %s\n", ja2n_lang_code(), dir.c_str(),
            ja2n_adult_content() ? "ON" : "off", (fs ? std::string(fs) : ja2n_native_ini("fontset")).empty() ? "default" : "custom");
  }
  return dir.c_str();
}

const char *ja2n_lang_archive_for(const char *lang_code) {
  if (!lang_code) return nullptr;
  // same languages and file names as the legacy library table (Ja2 Libs.cpp); French is absent there
  // because the French Classic set has no SLF of its own (ja2n_lang.h, D-040)
  if (!strcasecmp(lang_code, "de")) return "German.slf";
  if (!strcasecmp(lang_code, "pl")) return "Polish.slf";
  if (!strcasecmp(lang_code, "ru")) return "Russian.slf";
  if (!strcasecmp(lang_code, "nl")) return "Dutch.slf";
  if (!strcasecmp(lang_code, "it")) return "Italian.slf";
  if (!strcasecmp(lang_code, "zh")) return "Chinese.slf";
  return nullptr;
}

std::string ja2n_lang_archive_error(const char *lang_code) {
  const char *arc = ja2n_lang_archive_for(lang_code);
  if (!arc) return "";
  return std::string("language archive Data/") + arc + " not found - this is a " + lang_code +
         " build and needs " + lang_code + " game data (installer --lang " + lang_code + ")";
}

std::string ja2n_native_ini(const char *key, const char *def) {
  std::string k = key;
  std::transform(k.begin(), k.end(), k.begin(), [](char c) { return std::tolower((unsigned char)c); });
  const auto &keys = native_keys();
  auto it = keys.find(k);
  return it == keys.end() ? def : it->second;
}

bool ja2n_adult_content() {
  const char *e = getenv("JA2N_ADULT_CONTENT");
  return truthy(e ? e : ja2n_native_ini("adult_content", "0"));
}

bool ja2n_sector_autosave() {
  const char *e = getenv("JA2N_SECTOR_AUTOSAVE");
  if (e && *e) return truthy(e);
  const char *in = getenv("JA2N_INPUT");
  if (in && *in) return false;
  return truthy(ja2n_native_ini("sector_autosave", "1"));
}

std::string ja2n_font_candidate(const char *file) {
  const char *e = getenv("JA2N_FONTSET"); std::string set = e ? e : ja2n_native_ini("fontset");
  if (set.empty() || !file) return "";
  const char *b1 = strrchr(file, '\\'), *b2 = strrchr(file, '/');
  const char *b = !b1 ? b2 : !b2 ? b1 : b1 > b2 ? b1 : b2; b = b ? b + 1 : file;
  while (!set.empty() && (set.back() == '\\' || set.back() == '/')) set.pop_back();
  return set + "\\" + b;
}

void ja2n_font_loaded(const char *file, unsigned glyphs, const unsigned short *table, unsigned n) {
  static int check = -1; if (check < 0) { const char *e = getenv("JA2N_FONTCHECK"); check = e && atoi(e); }
  if (!check) return;
  // GetIndex() returns the table position of a character as its glyph index, so positions >= glyphs
  // are characters this font cannot draw.
  // Zero entries are unused slots (the native build zeroes the table tail).
  std::string missing; unsigned short_n = 0;
  for (unsigned i = glyphs; table && i < n; ++i) {
    if (!table[i]) continue;
    if (++short_n <= 12) { char b[16]; snprintf(b, sizeof b, " U+%04X", table[i]); missing += b; }
  }
  if (short_n)
    fprintf(stderr, "[ja2n] fontcheck %s: %u glyphs, table %u slots (SHORT: no glyph for %u chars:%s%s)\n", file,
            glyphs, n, short_n, missing.c_str(), short_n > 12 ? " ..." : "");
  else
    fprintf(stderr, "[ja2n] fontcheck %s: %u glyphs, table %u slots, ok\n", file, glyphs, n);
}

namespace ja2n {
const char *lang_status_name(LangStatus s) {
  switch (s) { case LangStatus::Absent: return "absent"; case LangStatus::Unverified: return "unverified";
  case LangStatus::Mismatch: return "mismatch"; default: return "verified"; }
}

bool parse_lang_manifest(const std::string &text, LangManifest *m, std::string *err) {
  *m = LangManifest(); std::istringstream in(text); std::string line; int n = 0;
  while (std::getline(in, line)) {
    ++n;
    for (size_t h = line.find('#'); h != std::string::npos; h = line.find('#', h + 1))  // '#' at start or after blank
      if (h == 0 || line[h - 1] == ' ' || line[h - 1] == '\t') { line.erase(h); break; }
    line = trim(line);
    if (line.empty()) continue;
    size_t eq = line.find('='), sp = line.find_first_of(" \t");
    if (eq != std::string::npos && (sp == std::string::npos || eq < sp)) {
      std::string k = line.substr(0, eq), v = trim(line.substr(eq + 1));
      if (k == "lang") m->lang = v; else if (k == "name") m->name = v; else if (k == "marker") m->marker = v;
      else if (k == "marker_sha256") {
        bool hex = v.size() == 64 && std::all_of(v.begin(), v.end(), [](char c) { return isxdigit((unsigned char)c); });
        if (!hex) { *err = "line " + std::to_string(n) + ": bad marker_sha256"; return false; }
        m->marker_sha256 = v; std::transform(v.begin(), v.end(), m->marker_sha256.begin(), ::tolower);
      } else { *err = "line " + std::to_string(n) + ": unknown key " + k; return false; }
      continue;
    }
    if (sp == std::string::npos) { *err = "line " + std::to_string(n) + ": expected '<sha256|-> <path>'"; return false; }
    LangEntry e{line.substr(0, sp), trim(line.substr(sp))};
    bool hex = e.sha256.size() == 64 && std::all_of(e.sha256.begin(), e.sha256.end(), [](char c) { return isxdigit((unsigned char)c); });
    if (e.sha256 != "-" && !hex) { *err = "line " + std::to_string(n) + ": bad sha256"; return false; }
    std::transform(e.sha256.begin(), e.sha256.end(), e.sha256.begin(), ::tolower);
    m->entries.push_back(e);
  }
  if (m->lang.empty() || m->marker.empty()) { *err = "missing lang= or marker="; return false; }
  return true;
}

LangResult classify_lang(const std::string &data_dir, const LangManifest &m) {
  LangResult r{m.lang, LangStatus::Absent, {}};
  auto resolve = [&](const std::string &rel) { return ja2_ci_path(data_dir + "/" + rel); };
  if (!exists(resolve(m.marker))) { r.notes.push_back("marker " + m.marker + " not found"); return r; }
  if (!m.marker_sha256.empty() && sha256_file(resolve(m.marker)) != m.marker_sha256) {
    r.notes.push_back("marker " + m.marker + " is another build (hash differs)"); return r;
  }
  bool missing = false, unhashed = false, mismatch = false; int hashed = 0;
  for (const LangEntry &e : m.entries) {
    std::string p = resolve(e.path);
    if (!exists(p)) { missing = true; r.notes.push_back("missing " + e.path); continue; }
    if (e.sha256 == "-") { unhashed = true; continue; }
    ++hashed; std::string h = sha256_file(p);
    if (h != e.sha256) { mismatch = true; r.notes.push_back("hash differs: " + e.path); }
  }
  r.status = mismatch ? LangStatus::Mismatch : missing || unhashed || !hashed ? LangStatus::Unverified : LangStatus::Verified;
  if (unhashed) r.notes.push_back("manifest has files without a hash yet (fill with ja2n-langcheck make)");
  return r;
}

std::vector<LangResult> detect_languages(const std::string &data_dir, const std::string &manifest_dir) {
  std::vector<LangResult> out; std::set<std::string> names;
  if (DIR *d = opendir(manifest_dir.c_str())) {
    while (dirent *e = readdir(d)) { std::string n = e->d_name; if (n.size() > 7 && n.compare(n.size() - 7, 7, ".sha256") == 0) names.insert(n); }
    closedir(d);
  }
  for (const std::string &n : names) {
    std::ifstream f(manifest_dir + "/" + n); std::stringstream ss; ss << f.rdbuf();
    LangManifest m; std::string err;
    if (!parse_lang_manifest(ss.str(), &m, &err)) { out.push_back({n, LangStatus::Unverified, {"manifest error: " + err}}); continue; }
    out.push_back(classify_lang(data_dir, m));
  }
  return out;
}
}

// H-14-Vis-F7/F9/F11: the GOG (Buka) RU FONTS.SLF fonts are NOT in 1.13 translation-table glyph order
// (that mismatch rendered Unicode Cyrillic as soup, H-14-Vis-F6). Live-verified layout (both sizes):
// glyph 0 = blank (Buka fonts show '@' at 0x20), full ASCII 0x20-0x7E at identity codes, uppercase
// Cyrillic U+0410..U+042F at 0x80..0x9F. F7's dumped claim of а-я at 0xA0..0xBF in the 198-glyph
// fonts (plus Yo/yo/No at 0xC0-0xC2) was settled by the F11 live A/B on the f10 install: with that
// mapping the typed Иван rendered soup through the library FONT14ARIAL, with the uppercase
// degradation below it renders clean ИВАН (atlas zoom reads wavered - one even claimed stylized
// а-я - but the screen, not the dump, is ground truth). Both sizes degrade lowercase to the
// verified uppercase row, exactly like the 160-glyph menu fonts (F9 atlas: CP437 symbol row at
// 0x00-0x1F, no lowercase). The static IMP form labels garble identically under BOTH mappings:
// that is a separate defect - their text source delivers CP1251 bytes (H-14-Vis-F12), not a font
// slot problem. The loose 1.13 SCI fonts (229 glyphs) keep the global table order.
bool ja2n_buka_font_order(unsigned glyphs) {
#if defined(RUSSIAN)
  return glyphs == 198 || glyphs == 160;  // both Buka orders live-verified/re-derived (F9)
#else
  (void)glyphs;
  return false;
#endif
}

unsigned ja2n_buka_glyph(unsigned glyphs, unsigned ch) {
  (void)glyphs;  // H-14-Vis-F11: one layout for both Buka sizes (198 and 160 share every verified row)
  if (ch == 0x20) return 0;  // H-14-Vis-F8b: Buka library fonts show '@' at 0x20, glyph 0 is the blank
  if (ch >= 0x20 && ch <= 0x7E) return ch;  // full ASCII identity in both sets (F9: menu fonts carry Latin too)
  if (ch >= 0x0410 && ch <= 0x042F) return ch - 0x390;  // А-Я -> 0x80-0x9F (both sets, live-verified)
  if (ch >= 0x0430 && ch <= 0x044F) return ch - 0x3B0;  // а-я -> degrade to А-Я (no lowercase slots in either size, F11)
  if (ch == 0x0401 || ch == 0x0451) return 0x85;  // Ё/ё -> Е (no trusted Yo slot, F11)
  return 0;  // №/umlauts/etc: not in the Buka sets - draw glyph 0
}

// H-14-Vis-F12: CP1251 high half -> Unicode, the authoritative Microsoft table (unicode.org
// CP1251.TXT) cross-verified byte-for-byte against glibc AND libiconv iconv(3) - all three agree
// on every byte except 0x98, which CP1251 leaves UNDEFINED; it keeps its identity value here
// (Buka text never uses it; a stray byte lands on the C1 control row and draws glyph 0).
// The Buka EDT files store their text as these bytes widened to CHAR16 (see ja2n_lang.h), so
// DecodeString widens them; the а-я rows then degrade to uppercase in the Buka fonts (F11).
unsigned ja2n_cp1251_wide(unsigned ch) {
  static const unsigned short cp1251[128] = {
    0x0402, 0x0403, 0x201A, 0x0453, 0x201E, 0x2026, 0x2020, 0x2021,  // 0x80-0x87
    0x20AC, 0x2030, 0x0409, 0x2039, 0x040A, 0x040C, 0x040B, 0x040F,  // 0x88-0x8F
    0x0452, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,  // 0x90-0x97
    0x0098, 0x2122, 0x0459, 0x203A, 0x045A, 0x045C, 0x045B, 0x045F,  // 0x98 undefined -> identity
    0x00A0, 0x040E, 0x045E, 0x0408, 0x00A4, 0x0490, 0x00A6, 0x00A7,  // 0xA0-0xA7
    0x0401, 0x00A9, 0x0404, 0x00AB, 0x00AC, 0x00AD, 0x00AE, 0x0407,  // 0xA8-0xAF
    0x00B0, 0x00B1, 0x0406, 0x0456, 0x0491, 0x00B5, 0x00B6, 0x00B7,  // 0xB0-0xB7
    0x0451, 0x2116, 0x0454, 0x00BB, 0x0458, 0x0405, 0x0455, 0x0457,  // 0xB8-0xBF
    0x0410, 0x0411, 0x0412, 0x0413, 0x0414, 0x0415, 0x0416, 0x0417,  // 0xC0-0xC7 А-З
    0x0418, 0x0419, 0x041A, 0x041B, 0x041C, 0x041D, 0x041E, 0x041F,  // 0xC8-0xCF И-П
    0x0420, 0x0421, 0x0422, 0x0423, 0x0424, 0x0425, 0x0426, 0x0427,  // 0xD0-0xD7 Р-Ч
    0x0428, 0x0429, 0x042A, 0x042B, 0x042C, 0x042D, 0x042E, 0x042F,  // 0xD8-0xDF Ш-Я
    0x0430, 0x0431, 0x0432, 0x0433, 0x0434, 0x0435, 0x0436, 0x0437,  // 0xE0-0xE7 а-з
    0x0438, 0x0439, 0x043A, 0x043B, 0x043C, 0x043D, 0x043E, 0x043F,  // 0xE8-0xEF и-п
    0x0440, 0x0441, 0x0442, 0x0443, 0x0444, 0x0445, 0x0446, 0x0447,  // 0xF0-0xF7 р-ч
    0x0448, 0x0449, 0x044A, 0x044B, 0x044C, 0x044D, 0x044E, 0x044F,  // 0xF8-0xFF ш-я
  };
  return ch >= 0x80 && ch <= 0xFF ? cp1251[ch - 0x80] : ch;
}
