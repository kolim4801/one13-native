// JA2 Native Port: game controller input (BACKLOG I-1, I-2 per-GUID controls.ini), see pad.h. Own code.
#include "pad.h"
#include "pad_mapper.h"
#include "pad_profile.h"
#include "pad_overlay.h"
#include "coop.h"
#ifdef JA2_SDL
#include "win_api.h"
#endif
#ifdef __ELF__
#ifdef JA2_SDL
CRITICAL_SECTION *ja2n_game_loop_cs() __attribute__((weak));
#endif
// CO-10 lockout feedback (badge flash + blip) lives in sdl_win.cpp; weak so pad_map_test links pad.cpp alone
void ja2n_coop_feedback(int locked_player, int holder) __attribute__((weak));
// CO-9 enemy/AI turn query (coop_game.cpp, reads the tactical status); weak for the same reason
int ja2n_coop_ai_turn() __attribute__((weak));
bool ja2n_coop_pairing_options(bool open, const char16_t *start) __attribute__((weak));
// CO-10-Rest hand-over toast (sdl_win.cpp, present-time overlay like the badge): the new holder's colour as
// a bar top-centre, so everyone sees whose turn it is. Weak for the same reason; called on a real change.
void ja2n_coop_toast(int holder) __attribute__((weak));
#define JA2N_HAVE_FN(fn) ((fn) != nullptr)
#else
#ifdef JA2_SDL
CRITICAL_SECTION *ja2n_game_loop_cs();
#endif
void ja2n_coop_feedback(int locked_player, int holder);
int ja2n_coop_ai_turn();
bool ja2n_coop_pairing_options(bool open, const char16_t *start);
void ja2n_coop_toast(int holder);
#define JA2N_HAVE_FN(fn) (true)
#endif
#include "path_ci.h"

void ja2_ci_path_invalidate_parent(const std::string &path);
#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>
#include <sys/stat.h>
#include <vector>
#include "win_types.h"

#ifdef _WIN32
#include <io.h>
#include <process.h>
#include <share.h>
#include <sys/stat.h>
// Import the host APIs without mixing Windows SDK types with win_types.h.
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned int, unsigned long, const char *, int, wchar_t *, int);
extern "C" __declspec(dllimport) BOOL __stdcall MoveFileExW(
    const wchar_t *, const wchar_t *, unsigned long);
struct PadLockRegion {
  uintptr_t internal, internal_high;
  unsigned long offset, offset_high;
  HANDLE event;
};
extern "C" __declspec(dllimport) BOOL __stdcall LockFileEx(
    HANDLE, unsigned long, unsigned long, unsigned long, unsigned long, PadLockRegion *);

static std::wstring wide_path(const std::string &name) {
  constexpr unsigned int cp_utf8 = 65001;
  constexpr unsigned long mb_err_invalid_chars = 8;
  int count = MultiByteToWideChar(cp_utf8, mb_err_invalid_chars, name.c_str(), -1, nullptr, 0);
  if (!count) return {};
  std::wstring wide(count, L'\0');
  if (!MultiByteToWideChar(cp_utf8, mb_err_invalid_chars, name.c_str(), -1, &wide[0], count)) return {};
  return wide;
}
#else
#include <sys/file.h>
#include <unistd.h>
#endif

bool ja2n_pad_mapper_at_startup = false;

namespace ja2n_pad {
// Claw default (CLAW-CONTROLS.md scheme): base layer and hold-RB layer.
const char *default_map_text() {
  return
    "base.a=mouse:left\n" "base.righttrigger=mouse:left\n" "base.lefttrigger=mouse:right\n"
    "base.b=key:Escape\n" "base.x=key:`\n" "base.y=key:R\n"
    "base.dpup=key:PageUp\n" "base.dpdown=key:PageDown\n" "base.dpleft=wheel:up\n" "base.dpright=wheel:down\n"
    "base.leftshoulder=hold:Shift\n" "base.rightshoulder=layer:rb\n"
    "base.back=key:M\n" "base.start=key:Escape\n" "base.guide=coop:handover\n" "base.leftstick=key:/\n" "base.rightstick=key:Z\n"
    "rb.y=key:D\n" "rb.x=key:Alt+R\n" "rb.b=key:B\n" "rb.a=key:Return\n" "rb.start=coop:handover\n"
    "rb.dpup=key:Tab\n" "rb.dpdown=key:J\n" "rb.dpleft=key:Alt+S\n" "rb.dpright=key:Ctrl+S\n"
    "rb.leftstick=key:=\n" "rb.rightstick=key:L\n" "rb.leftshoulder=hold:Ctrl\n" "rb.back=hold:Alt\n"
    "rb.lefttrigger=mouse:right\n" "rb.righttrigger=mouse:left\n" "rb.rightshoulder=layer:rb\n";
}
static std::string trim(std::string s) {
  size_t first = s.find_first_not_of(" \t\r\n\v\f");
  if (first == std::string::npos) return "";
  return s.substr(first, s.find_last_not_of(" \t\r\n\v\f") - first + 1);
}
static void strip_bom(std::string &line) {
  if (line.compare(0, 3, "\xef\xbb\xbf") == 0) line.erase(0, 3);
}
static int input_from(const std::string &n) {
  if (n == "lefttrigger") return IN_LT;
  if (n == "righttrigger") return IN_RT;
  SDL_GameControllerButton b = SDL_GameControllerGetButtonFromString(n.c_str());
  return b == SDL_CONTROLLER_BUTTON_INVALID ? -1 : (int)b;
}
static std::string input_name(int i) {
  if (i == IN_LT) return "lefttrigger";
  if (i == IN_RT) return "righttrigger";
  const char *s = SDL_GameControllerGetStringForButton((SDL_GameControllerButton)i); return s ? s : "";
}
static const char *mod_name(int m) { return m == MOD_SHIFT ? "Shift" : m == MOD_CTRL ? "Ctrl" : "Alt"; }
static int mod_from(const std::string &s) { return s == "Shift" ? MOD_SHIFT : s == "Ctrl" ? MOD_CTRL : s == "Alt" ? MOD_ALT : 0; }

bool parse_binding(const std::string &s, Binding *b) {
  Binding r; size_t c = s.find(':'); std::string k = s.substr(0, c), v = c == std::string::npos ? "" : s.substr(c + 1);
  if (s == "none") r.kind = NONE;
  else if (k == "mouse") { r.kind = MOUSE; if (v == "left") r.code = SDL_BUTTON_LEFT; else if (v == "right") r.code = SDL_BUTTON_RIGHT; else return false; }
  else if (k == "wheel") { r.kind = WHEEL; if (v == "up") r.code = 1; else if (v == "down") r.code = -1; else return false; }
  else if (k == "layer") { if (v != "rb") return false; r.kind = LAYER; }
  else if (k == "coop") { if (v != "handover") return false; r.kind = COOP_HANDOVER; }
  else if (k == "hold") { r.kind = HOLD; r.mods = mod_from(v); if (!r.mods) return false; }
  else if (k == "key") {
    r.kind = KEY;
    for (;;) { size_t p = v.find('+'); if (p == std::string::npos || p == 0) break; int m = mod_from(v.substr(0, p)); if (!m) break; r.mods |= m; v = v.substr(p + 1); }
    r.code = SDL_GetKeyFromName(v.c_str()); if (r.code == SDLK_UNKNOWN) return false;
  } else return false;
  *b = r; return true;
}
std::string format_binding(const Binding &b) {
  switch (b.kind) {
  case MOUSE: return b.code == SDL_BUTTON_LEFT ? "mouse:left" : "mouse:right";
  case WHEEL: return b.code > 0 ? "wheel:up" : "wheel:down";
  case LAYER: return "layer:rb";
  case COOP_HANDOVER: return "coop:handover";
  case HOLD: return std::string("hold:") + mod_name(b.mods);
  case KEY: { std::string s = "key:"; for (int m : {MOD_ALT, MOD_CTRL, MOD_SHIFT}) if (b.mods & m) s += std::string(mod_name(m)) + "+"; return s + SDL_GetKeyName(b.code); }
  default: return "none";
  }
}
int parse_map(const char *text, Map *m, std::string *err) {
  std::istringstream in(text ? text : ""); std::string line; int n = 0;
  while (std::getline(in, line)) {
    strip_bom(line);
    line = trim(line);
    if (line.empty() || line[0] == ';' || line[0] == '#' || line[0] == '[') continue;
    size_t dot = line.find('.'), eq = line.find('=');
    if (dot == std::string::npos || eq == std::string::npos || eq < dot) { if (err) *err += "bad line: " + line + "\n"; continue; }
    std::string layer = trim(line.substr(0, dot)), in_n = trim(line.substr(dot + 1, eq - dot - 1)); Binding b;
    int i = input_from(in_n);
    if ((layer != "base" && layer != "rb") || i < 0 || !parse_binding(trim(line.substr(eq + 1)), &b)) { if (err) *err += "bad binding: " + line + "\n"; continue; }
    (layer == "base" ? m->base : m->rb)[i] = b; ++n;
  }
  return n;
}
std::string format_map(const Map &m) {
  // Emit every input of both layers, NONE included (as "=none"): the map after load_controls is the
  // full effective map, and a section is authoritative, so an unbinding must be written explicitly or
  // it would be lost when the built-in/[default] bindings are re-seeded on the next load.
  std::string s;
  for (int l = 0; l < 2; ++l)
    for (int i = 0; i < IN_COUNT; ++i) {
      std::string n = input_name(i); if (n.empty()) continue; // input with no SDL name (unreachable)
      s += (l ? "rb." : "base.") + n + "=" + format_binding((l ? m.rb : m.base)[i]) + "\n";
    }
  return s;
}
static std::string lower(std::string s) { for (auto &c : s) c = (char)tolower((unsigned char)c); return s; }
// Returns the section name (lowercased) if `line` is a "[name]" header, else "" with *is_header=false.
static std::string section_header(const std::string &line, bool *is_header) {
  size_t s = line.find_first_not_of(" \t");
  if (s == std::string::npos || line[s] != '[') { *is_header = false; return ""; }
  *is_header = true; size_t e = line.find(']', s);
  return e == std::string::npos ? "" : lower(trim(line.substr(s + 1, e - s - 1)));
}
int load_controls(const char *ini, const char *guid, Map *m, std::string *err, const char *player_profile) {
  *m = Map(); parse_map(default_map_text(), m, nullptr); // built-in defaults, then layer user sections
  std::string want = guid ? lower(guid) : "";
  const std::string player = player_profile ? lower(player_profile) : "";
  std::string def_body, guid_body, player_body; std::istringstream in(ini ? ini : ""); std::string line, cur;
  while (std::getline(in, line)) {
    strip_bom(line);
    bool hdr; std::string name = section_header(line, &hdr);
    if (hdr) { cur = name; continue; }
    if (cur == "default") { def_body += line; def_body += '\n'; }
    else if (!want.empty() && cur == want) { guid_body += line; guid_body += '\n'; }
    else if (!player.empty() && cur == player) { player_body += line; player_body += '\n'; }
  }
  int n = parse_map(def_body.c_str(), m, err);
  n += parse_map(guid_body.c_str(), m, err);
  n += parse_map(player_body.c_str(), m, err);
  return n;
}
static bool is_comment(const std::string &line) {
  size_t s = line.find_first_not_of(" \t");
  return s != std::string::npos && (line[s] == ';' || line[s] == '#');
}
std::string save_controls(const char *ini, const char *guid, const Map &m) {
  std::string want = (guid && *guid) ? lower(guid) : "default", body = format_map(m), out;
  std::istringstream in(ini ? ini : ""); std::string line, kept; bool in_target = false, wrote = false;
  // While inside the target section we drop its old binding lines but keep its comments (pad.h contract);
  // the fresh body is emitted when the section ends (next header or EOF), after the kept comments.
  while (std::getline(in, line)) {
    strip_bom(line);
    while (!line.empty() && line.back() == '\r') line.pop_back();
    bool hdr; std::string name = section_header(line, &hdr);
    if (hdr) {
      if (in_target) { out += kept; out += body; kept.clear(); in_target = false; } // flush old target
      if (name == want) { in_target = true; wrote = true; out += line + "\n"; continue; }
      out += line + "\n"; continue;
    }
    if (in_target) { if (is_comment(line)) kept += line + "\n"; continue; } // keep comments, drop bindings
    out += line + "\n";
  }
  if (in_target) { out += kept; out += body; }       // target was the last section in the file
  if (!wrote) { if (!out.empty() && out.back() != '\n') out += "\n"; out += "[" + want + "]\n" + body; }
  return out;
}
// Write `data` to a unique sibling file, then flush, close and rename over `path`.
// Never truncates the live file on failure; returns false (and removes the temp) if anything went wrong.
bool write_file_atomic(const std::string &path, const std::string &data) {
#ifdef _WIN32
  static std::atomic<unsigned long long> counter{0};
  const std::string tmp = path + ".tmp." + std::to_string(_getpid()) + "." +
      std::to_string(counter.fetch_add(1, std::memory_order_relaxed));
  constexpr unsigned long movefile_replace_existing = 1;
  std::wstring wide = wide_path(path), wide_tmp = wide_path(tmp);
  if (wide.empty() || wide_tmp.empty()) return false;
  int fd = _wopen(wide_tmp.c_str(), _O_WRONLY | _O_CREAT | _O_EXCL | _O_BINARY,
                  _S_IREAD | _S_IWRITE);
  if (fd < 0) return false;
  FILE *f = _fdopen(fd, "wb");
  if (!f) {
    _close(fd);
    _wremove(wide_tmp.c_str());
    return false;
  }
#else
  std::string tmp = path + ".tmp.XXXXXX";
  int fd = mkstemp(&tmp[0]);
  if (fd < 0) return false;
  FILE *f = fdopen(fd, "wb");
  if (!f) {
    close(fd);
    remove(tmp.c_str());
    return false;
  }
#endif
  bool ok = fwrite(data.data(), 1, data.size(), f) == data.size();
  if (fflush(f) != 0) ok = false;
  if (fclose(f) != 0) ok = false;                    // close can surface deferred write errors
#ifdef _WIN32
  if (ok && MoveFileExW(wide_tmp.c_str(), wide.c_str(), movefile_replace_existing)) return true;
  _wremove(wide_tmp.c_str());
#else
  if (ok && rename(tmp.c_str(), path.c_str()) == 0) return true;
  remove(tmp.c_str());
#endif
  return false;
}
} // namespace ja2n_pad

using namespace ja2n_pad;
namespace {
// The game loop can enter here with its critical section already held.
// Take that section before g_pad_mtx whenever both are needed.
std::recursive_mutex g_pad_mtx;
using PadLock = std::unique_lock<std::recursive_mutex>;

struct GameLoopLock {
#ifdef JA2_SDL
  CRITICAL_SECTION *cs;
  explicit GameLoopLock(bool needed = true)
      : cs(needed && JA2N_HAVE_FN(ja2n_game_loop_cs) ? ja2n_game_loop_cs() : nullptr) {
    if (cs) EnterCriticalSection(cs);
  }
  ~GameLoopLock() { if (cs) LeaveCriticalSection(cs); }
#else
  explicit GameLoopLock(bool = true) {}
  ~GameLoopLock() {}
#endif
};

std::string g_input = "pad,touch,mouse,keyboard"; bool g_input_read = false;
bool g_pad_on = false; Map g_map; std::string g_controls_ini;
bool g_pad_focused = true;

bool read_controls_file(const std::string &path, std::string &text) {
  text.clear();
#ifdef _WIN32
  std::wstring wide = wide_path(path);
  if (wide.empty()) return false;
  FILE *f = _wfopen(wide.c_str(), L"rb");
#else
  FILE *f = fopen(path.c_str(), "rb");
#endif
  if (!f) return errno == ENOENT;
  char buffer[4096];
  while (size_t n = fread(buffer, 1, sizeof buffer, f)) text.append(buffer, n);
  const bool ok = !ferror(f);
  fclose(f);
  return ok;
}
unsigned g_controls_revision = 0;
template <typename Stat>
void controls_mtime(const Stat &st, long long &seconds, long &nanoseconds) {
#if defined(_WIN32)
  seconds = st.st_mtime; nanoseconds = 0;
#elif defined(__APPLE__)
  seconds = st.st_mtimespec.tv_sec; nanoseconds = st.st_mtimespec.tv_nsec;
#else
  seconds = st.st_mtim.tv_sec; nanoseconds = st.st_mtim.tv_nsec;
#endif
}
template <typename Stat>
bool controls_same_stat(const Stat &a, const Stat &b) {
  long long am, bm; long an, bn;
  controls_mtime(a, am, an); controls_mtime(b, bm, bn);
  if (a.st_dev != b.st_dev || a.st_ino != b.st_ino || a.st_size != b.st_size ||
      am != bm || an != bn) return false;
#if defined(_WIN32)
  return a.st_ctime == b.st_ctime;
#elif defined(__APPLE__)
  return a.st_ctimespec.tv_sec == b.st_ctimespec.tv_sec && a.st_ctimespec.tv_nsec == b.st_ctimespec.tv_nsec;
#else
  return a.st_ctim.tv_sec == b.st_ctim.tv_sec && a.st_ctim.tv_nsec == b.st_ctim.tv_nsec;
#endif
}
bool reload_controls_cached(const std::string &path, std::string &text, bool force = false) {
#ifdef _WIN32
  struct _stat64 before{}, after{};
  const std::wstring wide = wide_path(path);
  if (wide.empty()) return false;
  wchar_t *absolute = _wfullpath(nullptr, wide.c_str(), 0);
  std::wstring absolute_path = absolute ? absolute : L"";
  free(absolute);
  static std::wstring cached_path;
  const bool have_before = _wstat64(wide.c_str(), &before) == 0;
#else
  struct stat before{}, after{};
  std::string absolute_path;
  char *absolute = realpath(path.c_str(), nullptr);
  if (absolute) {
    absolute_path = absolute;
    free(absolute);
  } else if (!path.empty() && path[0] != '/') {
    char *cwd = getcwd(nullptr, 0);
    if (cwd) {
      absolute_path = std::string(cwd) + "/" + path;
      free(cwd);
    }
  }
  const bool have_before = stat(path.c_str(), &before) == 0;
  static std::string cached_path;
#endif
  static std::string cached_text;
  static bool valid = false;
  static unsigned cached_revision = 0;
#ifdef _WIN32
  static struct _stat64 cached_stat{};
#else
  static struct stat cached_stat{};
#endif
  const bool unchanged = have_before && !absolute_path.empty() && valid && cached_revision == g_controls_revision &&
                         absolute_path == cached_path && controls_same_stat(before, cached_stat);
  if (!force && unchanged) { text = cached_text; return true; }
  valid = false;
  if (!read_controls_file(path, text)) return false;
#ifdef _WIN32
  const bool have_after = have_before && _wstat64(wide.c_str(), &after) == 0;
#else
  const bool have_after = have_before && stat(path.c_str(), &after) == 0;
#endif
  const bool stable = have_after && !absolute_path.empty() && controls_same_stat(before, after);
  if (stable) {
    cached_path = absolute_path; cached_text = text; cached_revision = g_controls_revision;
    cached_stat = after;
    valid = true;
  }
  return true;
}
int load_map_for(const char *guid, Map &map, int player = 0) {

  char key[JA2N_PAD_PROFILE_KEY_SIZE];
  const char *profile = player && ja2n_pad_profile_key(key, guid, player) ? key : nullptr;
  std::string err; int n = load_controls(g_controls_ini.c_str(), guid, &map, &err, profile);
  if (!err.empty()) fprintf(stderr, "[ja2n] pad: controls.ini: %s", err.c_str());
  return n;
}
// Each connected pad carries its OWN map (loaded for its GUID), so two controllers with different
// controls.ini sections don't clobber each other the way a single shared map would.
struct Pad {
  SDL_GameController *gc; SDL_JoystickID id; bool rb; Binding held[IN_COUNT]; bool trig[2]; Map map; std::string guid;
  ja2n::pad_overlay::GlyphStyle glyph_style = ja2n::pad_overlay::GLYPH_XBOX;
  ja2n::pad_overlay::HoldBackState back_hold;
  Binding back_pending_binding{};
  bool stick[2]{}; // LEFTSTICK, RIGHTSTICK
  bool stick_committed[2]{};
  bool chord_consumed = false;
  bool stick_pending = false;
  int stick_pending_btn = -1;
  Uint32 stick_pending_ms = 0;
  Binding stick_pending_binding{};
  Uint32 last_rumble_ms = 0;
  Uint32 last_pairing_hint = 0;
  int last_rumble_power = 0;
};
std::map<SDL_JoystickID, Pad> g_pads;
std::atomic<unsigned> g_pad_count{0};
struct RumbleRequest {
  int low_pct, high_pct;
  unsigned int duration_ms;
  int target_player;
};
std::vector<RumbleRequest> g_pending_rumbles;
constexpr size_t kMaxPendingRumbles = 32;
SDL_threadID g_pad_thread = 0;
int g_pending_toast = 0;
int g_feedback_player = 0, g_feedback_holder = 0;
bool g_hide_cheat = false, g_clear_vkb = false, g_close_vkb = false;
Map g_pending_overlay_bindings;
bool g_overlay_bindings_pending = false;
SDL_Joystick *g_vpad[ja2n::coop::kMaxPlayers] = {};
bool g_coop = false; ja2n::coop::Arbiter g_arb;
bool g_loading = false;
SDL_JoystickID g_cheat_owner = -1;

void coop_toast(int holder) {
  g_pending_toast = holder;
  ja2n_pad_rumble(10, 28, 55, holder);
}

// Declare before both locks so callbacks run after they have been released.
struct FlushPadFeedback {
  ~FlushPadFeedback() {
    PadLock lock(g_pad_mtx);
    if (SDL_ThreadID() != g_pad_thread) return;
    const int toast = g_pending_toast;
    const int player = g_feedback_player, holder = g_feedback_holder;
    g_pending_toast = g_feedback_player = g_feedback_holder = 0;
    lock.unlock();
    if (player && JA2N_HAVE_FN(ja2n_coop_feedback)) ja2n_coop_feedback(player, holder);
    if (toast && JA2N_HAVE_FN(ja2n_coop_toast)) ja2n_coop_toast(toast);
  }
};

void sync_overlay_bindings(const Map &m) {
  if (SDL_ThreadID() != g_pad_thread) {
    g_pending_overlay_bindings = m;
    g_overlay_bindings_pending = true;
    return;
  }
  std::vector<ja2n::pad_overlay::BindingSummary> bindings;
  for (int i = 0; i < IN_COUNT; ++i) {
    std::string name = input_name(i);
    if (name.empty()) continue;
    bindings.push_back({std::move(name), format_binding(m.base[i]), format_binding(m.rb[i])});
  }
  auto &overlay = ja2n_pad_overlay_controller();
  overlay.set_bindings(std::move(bindings));
  overlay.set_coop(g_coop, g_arb.holder());
  g_overlay_bindings_pending = false;
}

void flush_pad_overlay() {
  auto &overlay = ja2n_pad_overlay_controller();
  if (g_hide_cheat) overlay.hide_cheat();
  if (g_close_vkb) overlay.close_vkb();
  else if (g_clear_vkb) overlay.clear_vkb_navigation();
  g_hide_cheat = g_close_vkb = g_clear_vkb = false;
  if (g_overlay_bindings_pending) sync_overlay_bindings(g_pending_overlay_bindings);
}
std::atomic<int> g_pending_select{0}; // deferred tactical merc select on co-op hand-over (BUG #2)
SDL_JoystickID g_pairing_request = -1;
float g_px = -1, g_py = -1; Uint32 g_last = 0; int g_arrows = 0; // bit 0..3 = up, down, left, right held
constexpr SDL_Keycode kArrowKeys[] = {SDLK_UP, SDLK_DOWN, SDLK_LEFT, SDLK_RIGHT};

struct Mapper {
  bool open = false, redraw = false, modified = false, rb = false, capture_key = false;
  Ja2nPadMapperHit pressed{JA2N_MAPPER_NONE, 0};
  int input = 0, x = 0, y = 0;
  int player = 0;
  SDL_JoystickID reconnect_pad = -1;
  int reconnect_player = 0;
  bool team_open = false;
  int merc = 0, destination = 0;
  Ja2nPadMapperTeam team;
  std::string guid;
  Map draft;
  Ja2nPadMapperStatus status = Ja2nPadMapperStatus::Clear;
};
Mapper g_mapper;

unsigned pairing_slots(const Pad &pad) {
  return g_coop && !g_arb.player_of(pad.id) ? g_arb.reconnect_mask(pad.guid) : 0;
}

std::u16string pairing_button(const Pad &pad, const char *input) {
  const auto label = ja2n::pad_overlay::button_label(input, pad.glyph_style);
  return std::u16string(label.begin(), label.end()); // SDL button labels use ASCII
}

bool gameplay_pad(const Pad &pad) {
  return !g_coop || (g_arb.pad_allowed(pad.id) && !pairing_slots(pad));
}

template <typename ReadSetting> void read_native_cfg(ReadSetting read_setting) {
  std::ifstream f(ja2_ci_path("Ja2.ini")); std::string line; bool native = false;
  while (std::getline(f, line)) {
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
    if (!line.empty() && line[0] == '[') {  // exactly [Native], optionally followed by whitespace or a ; / # comment
      native = !strncasecmp(line.c_str(), "[Native]", 8) && (line.size() == 8 || strchr(" \t;#", line[8]));
      continue; }
    size_t e = line.find('='); if (!native || e == std::string::npos) continue;
    std::string k = line.substr(0, e), v = line.substr(e + 1);
    while (!k.empty() && (k.back() == ' ' || k.back() == '\t')) k.pop_back();
    while (!v.empty() && (v[0] == ' ' || v[0] == '\t')) v.erase(0, 1);
    read_setting(k, v);
  }
}
void read_input_cfg() {
  if (g_input_read) return;
  g_input_read = true;
  read_native_cfg([](const std::string &k, const std::string &v) {
    if (!strcasecmp(k.c_str(), "input")) g_input = v;
    else if (!strcasecmp(k.c_str(), "coop")) g_coop = v == "1" || !strcasecmp(v.c_str(), "on") || !strcasecmp(v.c_str(), "true");
  });
  if (const char *c = getenv("JA2N_COOP")) g_coop = atoi(c) != 0;
  for (auto &c : g_input) c = (char)tolower((unsigned char)c);
}
void push_key(SDL_Keycode k, bool down) {
  SDL_Event e{}; e.type = down ? SDL_KEYDOWN : SDL_KEYUP; e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
  e.key.keysym.sym = k; e.key.keysym.scancode = SDL_GetScancodeFromKey(k); SDL_PushEvent(&e);
}
SDL_Keycode mod_key(int m) { return m == MOD_SHIFT ? SDLK_LSHIFT : m == MOD_CTRL ? SDLK_LCTRL : SDLK_LALT; }
void push_mouse(int button, bool down) {
  SDL_Event e{}; e.type = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP; e.button.button = (Uint8)button;
  e.button.state = down ? SDL_PRESSED : SDL_RELEASED; e.button.clicks = 1; e.button.which = SDL_TOUCH_MOUSEID - 1; // Controller click, resolved by the SDL window shim.
  SDL_PushEvent(&e);
}
bool shared_hold(const Binding &owner, Kind kind, int value) {
  for (const auto &kv : g_pads)
    for (const Binding &held : kv.second.held)
      if (&held != &owner && held.kind == kind && (kind == HOLD ? held.mods : held.code) == value) return true;
  return false;
}
void act_binding(Pad &p, int in, Binding b, bool down) {
  if (down) p.held[in] = b; else p.held[in] = Binding();
  switch (b.kind) {
  case MOUSE: if (!shared_hold(p.held[in], MOUSE, b.code)) push_mouse(b.code, down); break;
  case HOLD: if (!shared_hold(p.held[in], HOLD, b.mods)) push_key(mod_key(b.mods), down); break;
  case WHEEL: if (down) { SDL_Event e{}; e.type = SDL_MOUSEWHEEL; e.wheel.y = b.code; SDL_PushEvent(&e); } break;
  case LAYER:
    p.rb = down;
    for (const Binding &held : p.held) p.rb |= held.kind == LAYER;
    break;
  case COOP_HANDOVER:
    if (!down || !g_coop) break;
    if (g_arb.dialog()) fprintf(stderr, "[ja2n] coop: hand-over refused, P%d's dialog is open\n", g_arb.holder());
    else { int was = g_arb.holder(), now = g_arb.handover();
           fprintf(stderr, "[ja2n] coop: hand-over -> P%d\n", now);
           if (now != was) { coop_toast(now); g_pending_select.store(now); } }
    break;
  case KEY:
    if (!down) break;
    for (int m : {MOD_CTRL, MOD_ALT, MOD_SHIFT})
      if ((b.mods & m) && shared_hold(p.held[in], HOLD, m)) b.mods &= ~m;
    for (int m : {MOD_CTRL, MOD_ALT, MOD_SHIFT}) if (b.mods & m) push_key(mod_key(m), true);
    push_key(b.code, true); push_key(b.code, false);
    for (int m : {MOD_SHIFT, MOD_ALT, MOD_CTRL}) if (b.mods & m) push_key(mod_key(m), false);
    break;
  default: break;
  }
}
void act(Pad &p, int in, bool down) {
  // Release what was pressed, even if the layer changed.
  act_binding(p, in, down ? (p.rb ? p.map.rb : p.map.base)[in] : p.held[in], down);
}
void sync_pad_layer(Pad &p) {
  p.rb = false;
  for (int i = 0; i < IN_COUNT; ++i) {
    if (p.held[i].kind == LAYER) p.rb = true;
    if (p.map.base[i].kind != LAYER) continue;
    const bool pressed = i < SDL_CONTROLLER_BUTTON_MAX
        ? SDL_GameControllerGetButton(p.gc, static_cast<SDL_GameControllerButton>(i)) != 0
        : p.trig[i == IN_RT];
    if (pressed) {
      p.held[i] = p.map.base[i];
      p.rb = true;
    }
  }
}
void sync_all_pad_layers() {
  for (auto &kv : g_pads) {
    if (g_coop && !g_arb.pad_allowed(kv.first)) continue;
    sync_pad_layer(kv.second);
  }
}
void flush_pending_stick(Pad &p) {
  if (!p.stick_pending) return;
  const int b = p.stick_pending_btn;
  const Binding binding = p.stick_pending_binding;
  p.stick_pending = false;
  p.stick_pending_btn = -1;
  if (binding.kind != NONE) act_binding(p, b, binding, true);
  p.stick_committed[b == SDL_CONTROLLER_BUTTON_RIGHTSTICK] = true;
}

void release_pad(Pad &p) {
  p.stick_pending = false;
  p.stick_pending_btn = -1;
  p.stick_committed[0] = p.stick_committed[1] = false;
  p.stick[0] = p.stick[1] = p.chord_consumed = false;
  p.back_pending_binding = Binding();
  if (p.back_hold.shown && g_cheat_owner == p.id) g_cheat_owner = -1;
  if (SDL_ThreadID() == g_pad_thread) {
    auto &overlay = ja2n_pad_overlay_controller();
    p.back_hold.cancel(overlay);
    overlay.release_vkb_pad(p.id, SDL_GetTicks());
  } else {
    // Game-thread mapper entry and rebind release every pad.
    g_hide_cheat |= p.back_hold.shown;
    g_clear_vkb = true;
    p.back_hold = {};
  }
  for (int i = 0; i < IN_COUNT; ++i)
    if (p.held[i].kind != NONE) act(p, i, false);
}

void release_locked_pads() {
  if (!g_coop) return;
  for (auto &kv : g_pads)
    if (!gameplay_pad(kv.second)) release_pad(kv.second);
}

void set_arrows(int arrows) {
  for (int i = 0; i < 4; ++i)
    if (((arrows ^ g_arrows) >> i) & 1) push_key(kArrowKeys[i], (arrows >> i) & 1);
  g_arrows = arrows;
}

void close_virtual_pads() {
  PadLock lock(g_pad_mtx);
  g_pending_rumbles.clear();
  if (!SDL_WasInit(SDL_INIT_JOYSTICK)) return;
  for (SDL_Joystick *&joystick : g_vpad) {
    if (!joystick) continue;
    SDL_JoystickID id = SDL_JoystickInstanceID(joystick);
    auto it = g_pads.find(id);
    if (it != g_pads.end()) {
      SDL_GameControllerClose(it->second.gc);
      g_pads.erase(it);
      g_pad_count.store((unsigned)g_pads.size(), std::memory_order_release);
    }
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
      if (SDL_JoystickGetDeviceInstanceID(i) != id) continue;
      SDL_JoystickDetachVirtual(i);
      break;
    }
    SDL_JoystickClose(joystick);
    joystick = nullptr;
  }
}

void mapper_select(const Pad &pad) {
  g_mapper.player = g_coop ? g_arb.player_of(pad.id) : 0;
  g_mapper.guid = pad.guid;
  g_mapper.draft = pad.map;
  g_mapper.modified = false;
  g_mapper.status = Ja2nPadMapperStatus::Clear;
  g_mapper.pressed = {JA2N_MAPPER_NONE, 0};
  g_mapper.redraw = true;
}

void open_pad(int index) {
  if (!SDL_IsGameController(index)) return;
  SDL_GameController *gc = SDL_GameControllerOpen(index); if (!gc) return;
  SDL_JoystickID id = SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(gc));
  if (id < 0 || g_pads.count(id)) { SDL_GameControllerClose(gc); return; }
  Pad p{}; p.gc = gc; p.id = id;
#if SDL_VERSION_ATLEAST(2, 0, 12)
  switch (SDL_GameControllerGetType(gc)) {
    case SDL_CONTROLLER_TYPE_PS3:
    case SDL_CONTROLLER_TYPE_PS4:
#if SDL_VERSION_ATLEAST(2, 0, 14)
    case SDL_CONTROLLER_TYPE_PS5:
#endif
      p.glyph_style = ja2n::pad_overlay::GLYPH_PLAYSTATION;
      break;
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO:
#if SDL_VERSION_ATLEAST(2, 24, 0)
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
#endif
      p.glyph_style = ja2n::pad_overlay::GLYPH_NINTENDO;
      break;
    default: break;
  }
#endif
  char guid[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(SDL_GameControllerGetJoystick(gc)), guid, sizeof guid);
  const int player = g_coop ? g_arb.pad_added(id, guid) : 0;
  int n = load_map_for(guid, p.map, player);
  p.guid = guid; g_pads[id] = p;
  g_pad_count.store((unsigned)g_pads.size(), std::memory_order_release);
  if (g_mapper.open) {
    if ((!g_coop || player) && (g_mapper.guid.empty() ||
        (player && g_mapper.player == player && !g_mapper.modified)))
      mapper_select(p);
    g_mapper.redraw = true;
  }
  fprintf(stderr, "[ja2n] pad: connected %s (GUID %s, %d bindings from controls.ini)\n", SDL_GameControllerName(gc), guid, n);
  if (player) fprintf(stderr, "[ja2n] coop: pad %d restored as P%d\n", (int)id, player);
  if (pairing_slots(p)) fprintf(stderr, "[ja2n] coop: pad %d requires slot confirmation\n", (int)id);
  if (g_cheat_owner == -1 && !ja2n_pad_overlay_controller().cheat_visible()) {
    sync_overlay_bindings(p.map);
    ja2n_pad_overlay_controller().set_glyph_style(p.glyph_style);
  }
  release_locked_pads();
}
// CO-9: follow the engine's current team (interrupts included) so an enemy turn locks every pad.
bool coop_query_turn() {
  return JA2N_HAVE_FN(ja2n_coop_ai_turn) && ja2n_coop_enabled() && ja2n_coop_ai_turn() != 0;
}

void coop_sync_turn(bool on) {
  if (!g_coop) return;
  if (on == g_arb.ai_turn()) return;
  g_arb.set_ai_turn(on);
  if (on) fprintf(stderr, "[ja2n] coop: enemy turn, pads locked\n");
  else fprintf(stderr, "[ja2n] coop: enemy turn over, P%d holds\n", g_arb.holder());
}
// Co-op gate for one press/release of pad p. Releases always pass (act() releases only what was pressed).
bool coop_gate(Pad &p, bool down, bool ai_turn) {
  if (!g_coop || !down) return true;
  coop_sync_turn(ai_turn);
  release_locked_pads();
  int pl = g_arb.player_of(p.id);
  if (!pl) {
    if (pairing_slots(p)) return false;
    pl = g_arb.pad_button(p.id, p.guid);
    if (!pl) {
      fprintf(stderr, "[ja2n] coop: pad %d refused (all %d player slots taken)\n", (int)p.id, ja2n::coop::kMaxPlayers);
      return false;
    }
    fprintf(stderr, "[ja2n] coop: pad %d joined as P%d (%d connected)\n", (int)p.id, pl, g_arb.connected());
    load_map_for(p.guid.c_str(), p.map, pl);
    release_locked_pads();
    if (!g_arb.pass_through()) return false; // the joining press of a 2nd+ player only joins
  }
  if (g_arb.pad_allowed(p.id)) return true;
  if (g_arb.ai_turn()) fprintf(stderr, "[ja2n] coop: P%d locked out (enemy turn)\n", pl);
  else fprintf(stderr, "[ja2n] coop: P%d locked out (holder P%d)\n", pl, g_arb.holder());
  g_feedback_player = pl;
  g_feedback_holder = g_arb.holder();
  ja2n_pad_rumble(35, 15, 70, pl);
  return false;
}

// Called only by the SDL pump, with the controller handles protected by g_pad_mtx.
void dispatch_pad_rumbles(Uint32 now) {
  if (g_pad_on && g_pad_focused) {
    for (const RumbleRequest &request : g_pending_rumbles) {
      const int target = request.target_player > 0 ? request.target_player : g_arb.holder();
      const int power = request.low_pct + request.high_pct;
      for (auto &kv : g_pads) {
        if (g_coop && g_arb.player_of(kv.first) != target) continue;
        Pad &pad = kv.second;
        if (now - pad.last_rumble_ms < 80u && power <= pad.last_rumble_power) continue;
        pad.last_rumble_ms = now;
        pad.last_rumble_power = power;
#if SDL_VERSION_ATLEAST(2, 0, 9)
        SDL_GameControllerRumble(pad.gc, static_cast<Uint16>(request.low_pct * 65535 / 100),
                                 static_cast<Uint16>(request.high_pct * 65535 / 100), request.duration_ms);
#endif
      }
    }
  }
  g_pending_rumbles.clear();
}
} // namespace

bool ja2n_pad_rumble_enabled() {
  auto read_bool = [](const char *value, bool fallback) {
    if (!strcasecmp(value, "1") || !strcasecmp(value, "on") ||
        !strcasecmp(value, "true") || !strcasecmp(value, "yes")) return true;
    if (!strcasecmp(value, "0") || !strcasecmp(value, "off") ||
        !strcasecmp(value, "false") || !strcasecmp(value, "no")) return false;
    return fallback;
  };
  // Pulses are infrequent: re-read the current profile instead of caching a relative path across chdir.
  bool enabled = true;
  read_native_cfg([&](const std::string &k, const std::string &v) {
    if (!strcasecmp(k.c_str(), "rumble")) enabled = read_bool(v.c_str(), enabled);
  });
  if (const char *value = getenv("JA2N_RUMBLE")) enabled = read_bool(value, enabled);
  return enabled;
}
void ja2n_pad_set_focused(bool focused) {
  PadLock lock(g_pad_mtx);
  g_pad_focused = focused;
  if (!focused) {
    g_pending_rumbles.clear();
    for (auto &kv : g_pads) {
      release_pad(kv.second);
      kv.second.trig[0] = kv.second.trig[1] = false;
    }
    set_arrows(0);
    g_last = 0;
    g_px = g_py = -1;
  }
}
void ja2n_pad_rumble(int low_pct, int high_pct, unsigned int duration_ms, int target_player) {
  low_pct = std::min(std::max(low_pct, 0), 100);
  high_pct = std::min(std::max(high_pct, 0), 100);
  duration_ms = std::min(duration_ms, 450u);
  if (!duration_ms || (!low_pct && !high_pct) ||
      !g_pad_count.load(std::memory_order_acquire)) return;
  PadLock lock(g_pad_mtx);
  if (!g_pad_on || !g_pad_focused || g_pending_rumbles.size() >= kMaxPendingRumbles ||
      !ja2n_pad_rumble_enabled()) return;
  g_pending_rumbles.push_back({low_pct, high_pct, duration_ms, target_player});
  if (SDL_ThreadID() == g_pad_thread) dispatch_pad_rumbles(SDL_GetTicks());
}

bool ja2n_input_enabled(const char *cls) {
  PadLock lock(g_pad_mtx);
  read_input_cfg(); std::string s = "," + g_input + ","; for (auto &c : s) if (c == ' ') c = ',';
  return s.find("," + std::string(cls) + ",") != std::string::npos;
}
static void load_bundled_controller_db() {
  char *base = SDL_GetBasePath();
  const std::string base_path = base ? base : "";
  SDL_free(base);

  const std::string candidates[] = {
    ja2_ci_path("gamecontrollerdb.txt"),
    base_path.empty() ? "" : base_path + "gamecontrollerdb.txt",
    base_path.empty() ? "" : base_path + "../installer/gamecontrollerdb.txt",
    base_path.empty() ? "" : base_path + "installer/gamecontrollerdb.txt",
  };
  for (const auto &cand : candidates) {
    if (cand.empty()) continue;
    SDL_RWops *file = SDL_RWFromFile(cand.c_str(), "rb");
    if (!file) continue;

    int n = SDL_GameControllerAddMappingsFromRW(file, 1);
    if (n >= 0) {
      fprintf(stderr, "[ja2n] pad db: loaded %d mappings from %s\n", n, cand.c_str());
      return;
    }
    fprintf(stderr, "[ja2n] pad db: failed to load %s: %s\n", cand.c_str(), SDL_GetError());
  }
}

void ja2n_pad_init() {
  GameLoopLock game_lock(ja2n_coop_enabled());
  PadLock lock(g_pad_mtx);
  if (g_pad_on) return;
  g_pad_thread = SDL_ThreadID();
  if (!reload_controls_cached(ja2_ci_path("controls.ini"), g_controls_ini)) {
    fprintf(stderr, "[ja2n] pad: read failed controls.ini\n");
    g_controls_ini.clear();
  }
  load_map_for(nullptr, g_map); // built-in defaults overlaid with [default] until a controller's GUID is known
  const bool pad_enabled = ja2n_input_enabled("pad");
  sync_overlay_bindings(g_map);
  const char *vkb_open = getenv("JA2N_VKB_OPEN");
  if (vkb_open && atoi(vkb_open) != 0)
    ja2n_pad_overlay_controller().open_vkb(SDL_GetTicks());
  if (!pad_enabled) { fprintf(stderr, "[ja2n] pad: disabled by [Native] input=%s\n", g_input.c_str()); return; }
  if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) != 0) { fprintf(stderr, "[ja2n] pad: %s\n", SDL_GetError()); return; }
  load_bundled_controller_db();
  if (const char *db = getenv("SDL_GAMECONTROLLERCONFIG_FILE")) SDL_GameControllerAddMappingsFromFile(db);
  if (g_coop) fprintf(stderr, "[ja2n] coop: on (up to %d players, first press joins)\n", ja2n::coop::kMaxPlayers);
  int nv = getenv("JA2N_VPAD") ? atoi(getenv("JA2N_VPAD")) : 0;
  if (nv > 0) std::atexit(close_virtual_pads);
  for (int k = 0; k < nv && k < ja2n::coop::kMaxPlayers; ++k) {
    int i = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, SDL_CONTROLLER_AXIS_MAX, SDL_CONTROLLER_BUTTON_MAX, 0);
    g_vpad[k] = i >= 0 ? SDL_JoystickOpen(i) : nullptr;
    fprintf(stderr, "[ja2n] pad: virtual controller %d %s\n", k + 1, g_vpad[k] ? "attached" : SDL_GetError());
    if (i >= 0 && !g_vpad[k]) SDL_JoystickDetachVirtual(i);
  }
  g_pad_on = true; for (int i = 0; i < SDL_NumJoysticks(); ++i) open_pad(i);
}
// Resets the shared map AND every connected pad's own map (input dispatch uses Pad::map).
void ja2n_pad_reset_default() {
  GameLoopLock game_lock(ja2n_coop_enabled());
  PadLock lock(g_pad_mtx);
  load_controls(nullptr, nullptr, &g_map, nullptr);
  for (auto &kv : g_pads) kv.second.map = g_map;
  sync_overlay_bindings(g_map);
}
namespace {
bool guid_eq(const std::string &a, const char *b) {
  if (a.size() != strlen(b)) return false;
  for (size_t i = 0; i < a.size(); ++i) if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
  return true;
}
// The live map to persist: the connected pad with that GUID, else the shared map ([default] or no pad connected).
const Map &live_map_for(const char *guid) {
  if (guid && *guid) for (auto &kv : g_pads) if (guid_eq(kv.second.guid, guid)) return kv.second.map;
  return g_map;
}
bool save_map_for(const char *guid, const Map &map) {
  ja2_ci_path_invalidate_parent("controls.ini");
  std::string path = ja2_ci_path("controls.ini");
  // Keep the sibling lock file in place across atomic replacements.
  const std::string lock_path = path + ".lock";
  struct LockFile {
    int fd = -1;
    ~LockFile() {
      if (fd < 0) return;
#ifdef _WIN32
      _close(fd);
#else
      close(fd);
#endif
    }
  } lock;
#ifdef _WIN32
  const std::wstring wide_lock = wide_path(lock_path);
  if (wide_lock.empty()) return false;
  lock.fd = _wsopen(wide_lock.c_str(), _O_RDWR | _O_CREAT | _O_NOINHERIT,
                    _SH_DENYNO, _S_IREAD | _S_IWRITE);
  PadLockRegion region{};
  constexpr unsigned long lockfile_exclusive_lock = 2;
  if (lock.fd < 0 || !LockFileEx(reinterpret_cast<HANDLE>(_get_osfhandle(lock.fd)),
                                 lockfile_exclusive_lock, 0, 1, 0, &region))
    return false;
#else
  lock.fd = open(lock_path.c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600);
  if (lock.fd < 0) return false;
  int result;
  do {
    result = flock(lock.fd, LOCK_EX);
  } while (result < 0 && errno == EINTR);
  if (result < 0) return false;
#endif
  std::string current;
  if (!read_controls_file(path, current)) {
    fprintf(stderr, "[ja2n] pad: read failed %s\n", path.c_str());
    return false;
  }
  std::string out = save_controls(current.c_str(), guid, map); // re-read to keep other sections
  if (!write_file_atomic(path, out)) { fprintf(stderr, "[ja2n] pad: write failed %s\n", path.c_str()); return false; }
  g_controls_ini = out; ++g_controls_revision; ja2_ci_path_invalidate_parent("controls.ini"); // the new file may have just appeared in the dir listing
  return true;
}

void mapper_apply() {
  for (auto &kv : g_pads) {
    Pad &pad = kv.second;
    if (pad.guid != g_mapper.guid || (g_mapper.player && g_arb.player_of(pad.id) != g_mapper.player))
      continue;
    pad.map = g_mapper.draft;
  }
  if (!g_coop || g_mapper.player == g_arb.holder())
    sync_overlay_bindings(g_mapper.draft);
  g_mapper.modified = false;
}

void mapper_next_controller() {
  if (g_pads.empty()) return;
  if (g_mapper.modified) {
    g_mapper.status = Ja2nPadMapperStatus::SwitchUnsaved;
    return;
  }
  if (g_coop) {
    for (int step = 1; step <= ja2n::coop::kMaxPlayers; ++step) {
      const int player = (g_mapper.player + step - 1) % ja2n::coop::kMaxPlayers + 1;
      const auto *slot = g_arb.player(player);
      if (!slot) continue;
      auto next = g_pads.find(slot->instance);
      if (next != g_pads.end()) {
        mapper_select(next->second);
        return;
      }
    }
    return;
  }
  // Cycle distinct GUIDs. Identical controllers share a saved profile.
  std::map<std::string, const Pad *> profiles;
  for (const auto &kv : g_pads) profiles.emplace(kv.second.guid, &kv.second);
  auto next = profiles.upper_bound(g_mapper.guid);
  if (next == profiles.end()) next = profiles.begin();
  if (next->first == g_mapper.guid) return;
  mapper_select(*next->second);
}

Binding &mapper_binding() {
  return (g_mapper.rb ? g_mapper.draft.rb : g_mapper.draft.base)[g_mapper.input];
}

const std::vector<std::string> &mapper_presets() {
  static const auto presets = [] {
    std::vector<std::string> choices{"none", "mouse:left", "mouse:right"};
    Map defaults;
    load_controls(nullptr, nullptr, &defaults, nullptr);
    for (const auto *layer : {&defaults.base, &defaults.rb})
      for (const Binding &binding : *layer) {
        std::string choice = format_binding(binding);
        if (std::find(choices.begin(), choices.end(), choice) == choices.end())
          choices.push_back(choice);
      }
    if (std::find(choices.begin(), choices.end(), "coop:handover") == choices.end())
      choices.push_back("coop:handover");
    return choices;
  }();
  return presets;
}

void mapper_change_binding(int direction) {
  const auto &choices = mapper_presets();
  const int count = choices.size();
  auto current = std::find(choices.begin(), choices.end(), format_binding(mapper_binding()));
  int choice = current == choices.end()
    ? (direction > 0 ? 0 : count - 1)
    : (current - choices.begin() + direction + count) % count;
  parse_binding(choices[choice], &mapper_binding());
  g_mapper.modified = true;
  g_mapper.status = Ja2nPadMapperStatus::Clear;
}

int mapper_row_count() {
  return g_mapper.team_open ? static_cast<int>(g_mapper.team.mercs.size()) :
         g_mapper.guid.empty() ? 0 : static_cast<int>(IN_COUNT);
}

int &mapper_row() { return g_mapper.team_open ? g_mapper.merc : g_mapper.input; }

unsigned mapper_connected() {
  unsigned mask = 0;
  for (int id = 1; id <= ja2n::coop::kMaxPlayers; ++id) {
    const auto *player = g_arb.player(id);
    if (player && player->instance >= 0) mask |= 1u << (id - 1);
  }
  return mask;
}

void mapper_page(int direction) {
  if (g_mapper.capture_key) return;
  const int first = (mapper_row() / Ja2nPadMapperView::rows + direction) * Ja2nPadMapperView::rows;
  if (first < 0 || first >= mapper_row_count()) return;
  mapper_row() = first;
  g_mapper.redraw = true;
}

void mapper_toggle_team() {
  if (g_mapper.capture_key || !g_coop || g_mapper.team.mercs.empty()) return;
  g_mapper.team_open = !g_mapper.team_open;
  g_mapper.status = Ja2nPadMapperStatus::Clear;
  g_mapper.redraw = true;
}

void mapper_start_reconnect(const Pad &pad, unsigned slots) {
  g_mapper.reconnect_pad = pad.id;
  g_mapper.reconnect_player = ja2n_pad_mapper_next_player(0, 1, slots);
  g_mapper.pressed = {JA2N_MAPPER_NONE, 0};
  g_mapper.redraw = true;
}

void mapper_cancel_reconnect() {
  g_mapper.reconnect_pad = -1;
  g_mapper.reconnect_player = 0;
  g_mapper.redraw = true;
}

void mapper_reconnect_button(Pad &pad, SDL_GameControllerButton button) {
  const unsigned slots = pairing_slots(pad);
  if (button == SDL_CONTROLLER_BUTTON_B || !slots) {
    mapper_cancel_reconnect();
    return;
  }
  switch (button) {
  case SDL_CONTROLLER_BUTTON_DPAD_UP: case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
    g_mapper.reconnect_player = ja2n_pad_mapper_next_player(g_mapper.reconnect_player,
        button == SDL_CONTROLLER_BUTTON_DPAD_UP ? -1 : 1, slots);
    g_mapper.redraw = true;
    break;
  case SDL_CONTROLLER_BUTTON_A: {
    const int player = g_mapper.reconnect_player;
    if (!g_arb.confirm_reconnect(pad.id, pad.guid, player)) break;
    load_map_for(pad.guid.c_str(), pad.map, player);
    if (!g_mapper.modified && !g_mapper.capture_key && !g_mapper.team_open) mapper_select(pad);
    mapper_cancel_reconnect();
    g_mapper.status = Ja2nPadMapperStatus::Reconnected;
    release_locked_pads();
    fprintf(stderr, "[ja2n] coop: pad %d confirmed as P%d\n", (int)pad.id, player);
    break; }
  default: break;
  }
}

bool mapper_can_assign(int profile, bool *selected) {
  return g_mapper.team.can_change && g_arb.connected() && !g_arb.dialog() && !g_arb.ai_turn() &&
         g_mapper.team.can_change(profile, g_mapper.team.tactical, selected);
}

void mapper_assign(bool unassign) {
  const int profile = g_mapper.team.mercs[g_mapper.merc].profile;
  if (unassign && !g_arb.owner(profile)) return;
  bool selected = false;
  if (!mapper_can_assign(profile, &selected)) {
    g_mapper.status = Ja2nPadMapperStatus::AssignmentBlocked;
    return;
  }
  const int owner = unassign ? 0 : g_mapper.destination;
  if ((!unassign && !owner) || !g_arb.assign_owner(profile, owner)) {
    g_mapper.status = Ja2nPadMapperStatus::PickPlayer;
    return;
  }
  g_mapper.status = unassign ? Ja2nPadMapperStatus::Unassigned : Ja2nPadMapperStatus::Assigned;
  fprintf(stderr, "[ja2n] coop: assigned merc %d to %d in mapper\n", profile, owner);
  if (selected && owner) {
    const int before = g_arb.holder();
    const int now = g_arb.merc_selected(profile);
    if (now != before) {
      release_locked_pads();
      coop_toast(now);
    }
  }
}

void mapper_team_button(SDL_GameControllerButton button) {
  switch (button) {
  case SDL_CONTROLLER_BUTTON_DPAD_UP: g_mapper.merc = std::max(0, g_mapper.merc - 1); break;
  case SDL_CONTROLLER_BUTTON_DPAD_DOWN: g_mapper.merc = std::min(mapper_row_count() - 1, g_mapper.merc + 1); break;
  case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
  case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
    g_mapper.destination = ja2n_pad_mapper_next_player(g_mapper.destination,
        button == SDL_CONTROLLER_BUTTON_DPAD_LEFT ? -1 : 1, mapper_connected());
    break;
  case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: mapper_page(-1); break;
  case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: mapper_page(1); break;
  case SDL_CONTROLLER_BUTTON_A: mapper_assign(false); break;
  case SDL_CONTROLLER_BUTTON_X: mapper_assign(true); break;
  case SDL_CONTROLLER_BUTTON_B:
  case SDL_CONTROLLER_BUTTON_BACK: mapper_toggle_team(); break;
  default: break;
  }
}

void mapper_capture_key() {
  if (g_mapper.guid.empty()) return;
  g_mapper.capture_key = g_mapper.redraw = true;
  g_mapper.status = Ja2nPadMapperStatus::CaptureKey;
}

void mapper_button(SDL_GameControllerButton button) {
  g_mapper.redraw = true;
  g_mapper.pressed = {JA2N_MAPPER_NONE, 0};
  if (g_mapper.team_open) {
    mapper_team_button(button);
    return;
  }
  if (button == SDL_CONTROLLER_BUTTON_A) {
    mapper_toggle_team();
    return;
  }
  if (button == SDL_CONTROLLER_BUTTON_B) {
    if (g_mapper.capture_key) {
      g_mapper.capture_key = false;
      g_mapper.status = Ja2nPadMapperStatus::Clear;
    } else ja2n_pad_mapper_close();
    return;
  }
  if (g_mapper.guid.empty() || g_mapper.capture_key) return;

  switch (button) {
  case SDL_CONTROLLER_BUTTON_DPAD_UP:
    g_mapper.input = std::max(0, g_mapper.input - 1);
    break;
  case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
    g_mapper.input = std::min(IN_COUNT - 1, g_mapper.input + 1);
    break;
  case SDL_CONTROLLER_BUTTON_DPAD_LEFT: mapper_change_binding(-1); break;
  case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: mapper_change_binding(1); break;
  case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: g_mapper.rb = false; break;
  case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: g_mapper.rb = true; break;
  case SDL_CONTROLLER_BUTTON_BACK: mapper_next_controller(); break;
  case SDL_CONTROLLER_BUTTON_X: {
    char profile[JA2N_PAD_PROFILE_KEY_SIZE];
    if (ja2n_pad_profile_key(profile, g_mapper.guid.c_str(), g_mapper.player) &&
        save_map_for(profile, g_mapper.draft)) {
      mapper_apply();
      g_mapper.status = Ja2nPadMapperStatus::Saved;
    } else g_mapper.status = Ja2nPadMapperStatus::SaveFailed;
    break;
  }
  case SDL_CONTROLLER_BUTTON_START: {
    ja2_ci_path_invalidate_parent("controls.ini");
    std::string text;
    if (reload_controls_cached(ja2_ci_path("controls.ini"), text, true)) {
      g_controls_ini = std::move(text);
      load_map_for(g_mapper.guid.c_str(), g_mapper.draft, g_mapper.player);
      mapper_apply();
      g_mapper.status = Ja2nPadMapperStatus::Reloaded;
    } else g_mapper.status = Ja2nPadMapperStatus::ReloadFailed;
    break;
  }
  case SDL_CONTROLLER_BUTTON_Y:
    load_controls(nullptr, nullptr, &g_mapper.draft, nullptr);
    g_mapper.modified = true;
    g_mapper.status = Ja2nPadMapperStatus::Defaults;
    break;
  default: break;
  }
}
} // namespace

bool ja2n_pad_save(const char *guid) {
  PadLock lock(g_pad_mtx);
  return save_map_for(guid, live_map_for(guid));
}

void ja2n_pad_mapper_open(int x, int y, Ja2nPadMapperTeam team) {
  GameLoopLock game_lock(ja2n_coop_enabled());
  PadLock lock(g_pad_mtx);
  g_mapper = Mapper();
  g_mapper.x = x;
  g_mapper.y = y;
  g_mapper.team = std::move(team);
  g_mapper.open = g_mapper.redraw = true;
  if (!g_pads.empty()) mapper_next_controller();
  for (auto &kv : g_pads) release_pad(kv.second);
  const auto request = g_pads.find(g_pairing_request);
  if (request != g_pads.end()) {
    if (const unsigned slots = pairing_slots(request->second)) mapper_start_reconnect(request->second, slots);
  }
  g_pairing_request = -1;
  g_cheat_owner = -1;
  g_hide_cheat = g_close_vkb = true;
  if (SDL_ThreadID() == g_pad_thread) flush_pad_overlay();
  set_arrows(0);
  g_last = 0;
}

void ja2n_pad_mapper_close() {
  PadLock lock(g_pad_mtx);
  g_mapper = Mapper();
}
bool ja2n_pad_mapper_active() {
  PadLock lock(g_pad_mtx);
  return g_mapper.open;
}
bool ja2n_pad_mapper_reconnect_requested() {
  PadLock lock(g_pad_mtx);
  return g_pairing_request >= 0;
}

bool ja2n_pad_mapper_view(Ja2nPadMapperView &view) {
  GameLoopLock game_lock(ja2n_coop_enabled());
  PadLock lock(g_pad_mtx);
  if (!g_mapper.open || !g_mapper.redraw) return false;
  g_mapper.redraw = false;
  view.guid = g_mapper.guid;
  view.controller.clear();
  view.status = g_mapper.status;
  view.modified = g_mapper.modified;
  view.player = g_mapper.player;
  view.pressed = g_mapper.pressed.action;
  view.capture_key = g_mapper.capture_key;
  view.rb = g_mapper.rb;
  view.selected = mapper_row();
  view.total = mapper_row_count();
  view.first = (view.selected / view.rows) * view.rows;
  view.coop = g_coop;
  view.holder = 0;
  view.awaiting_join = false;
  view.team_available = g_coop && !g_mapper.team.mercs.empty();
  view.team_open = g_mapper.team_open;
  view.destination = g_mapper.destination;
  view.can_assign = view.can_unassign = false;
  view.slots = {};
  view.reconnect_slots = 0;
  view.reconnect_player = 0;
  view.reconnect_controller.clear();
  view.awaiting_reconnect = false;
  const auto reconnect = g_pads.find(g_mapper.reconnect_pad);
  if (reconnect != g_pads.end()) {
    view.reconnect_slots = pairing_slots(reconnect->second);
    if (view.reconnect_slots) {
      view.reconnect_player = g_mapper.reconnect_player;
      if (const char *name = SDL_GameControllerName(reconnect->second.gc)) view.reconnect_controller = name;
      view.reconnect_confirm = pairing_button(reconnect->second, "a");
      view.reconnect_cancel = pairing_button(reconnect->second, "b");
    }
  }
  if (g_coop) {
    using State = Ja2nPadMapperView::SlotState;
    for (int id = 1; id <= ja2n::coop::kMaxPlayers; ++id) {
      const auto *player = g_arb.player(id);
      auto &slot = view.slots[id - 1];
      if (!player) continue;
      slot.state = player->instance >= 0 ? State::Connected : State::Disconnected;
      if (slot.state == State::Connected && g_arb.holder() == id)
        view.holder = id;
    }
    const auto meta = g_arb.save_meta();
    for (const auto &owner : meta.owners)
      ++view.slots[owner.second - 1].mercs;
    const bool free_slot = std::any_of(view.slots.begin(), view.slots.end(),
        [](const auto &slot) { return slot.state == State::Free; });
    for (const auto &entry : g_pads) {
      const auto &pad = entry.second;
      if (g_arb.player_of(pad.id)) continue;
      if (pairing_slots(pad)) view.awaiting_reconnect = true;
      else if (free_slot) view.awaiting_join = true;
    }
  }
  if (view.reconnect_slots) return true;
  if (view.team_open) {
    for (int row = 0; row < view.rows && view.first + row < view.total; ++row) {
      const auto &merc = g_mapper.team.mercs[view.first + row];
      view.mercs[row] = {merc.name, g_arb.owner(merc.profile)};
    }
    const int profile = g_mapper.team.mercs[g_mapper.merc].profile;
    bool selected = false;
    if (mapper_can_assign(profile, &selected)) {
      const auto *destination = g_arb.player(view.destination);
      view.can_assign = destination && destination->instance >= 0;
      view.can_unassign = g_arb.owner(profile) != 0;
    }
    return true;
  }
  if (view.guid.empty()) {
    if (view.status != Ja2nPadMapperStatus::Reconnected)
      view.status = !g_pad_on ? Ja2nPadMapperStatus::Disabled :
                    view.awaiting_reconnect ? Ja2nPadMapperStatus::Clear :
                    g_coop && !g_pads.empty() ? Ja2nPadMapperStatus::Join :
                    Ja2nPadMapperStatus::Connect;
    return true;
  }
  auto device = std::find_if(g_pads.begin(), g_pads.end(),
    [](const auto &entry) { return g_mapper.player ? g_arb.player_of(entry.first) == g_mapper.player :
                                                   entry.second.guid == g_mapper.guid; });
  if (device != g_pads.end()) {
    const char *name = SDL_GameControllerName(device->second.gc);
    if (name) view.controller = name;
  }
  const auto &layer = view.rb ? g_mapper.draft.rb : g_mapper.draft.base;
  for (int row = 0; row < view.rows && view.first + row < IN_COUNT; ++row) {
    const int input = view.first + row;
    view.bindings[row] = {input_name(input), format_binding(layer[input])};
  }
  return true;
}

void ja2n_pad_mapper_key(const SDL_KeyboardEvent &key) {
  GameLoopLock game_lock(ja2n_coop_enabled());
  PadLock lock(g_pad_mtx);
  if (!g_mapper.open) return;
  const auto sym = key.keysym.sym;
  if (g_mapper.reconnect_pad >= 0) {
    if (sym == SDLK_ESCAPE) mapper_cancel_reconnect();
    return;
  }
  if (key.repeat && (g_mapper.capture_key || (sym != SDLK_UP && sym != SDLK_DOWN))) return;
  if (g_mapper.pressed.action != JA2N_MAPPER_NONE) {
    g_mapper.pressed = {JA2N_MAPPER_NONE, 0};
    g_mapper.redraw = true;
  }
  if (g_mapper.capture_key) {
    if (sym == SDLK_ESCAPE) {
      mapper_button(SDL_CONTROLLER_BUTTON_B);
      return;
    }
    if (sym == SDLK_LSHIFT || sym == SDLK_RSHIFT || sym == SDLK_LCTRL ||
        sym == SDLK_RCTRL || sym == SDLK_LALT || sym == SDLK_RALT) return;
    int mods = 0;
    if (key.keysym.mod & KMOD_SHIFT) mods |= MOD_SHIFT;
    if (key.keysym.mod & KMOD_CTRL) mods |= MOD_CTRL;
    if (key.keysym.mod & KMOD_ALT) mods |= MOD_ALT;
    Binding binding;
    if (parse_binding(format_binding({KEY, sym, mods}), &binding) && binding.code == sym) {
      mapper_binding() = binding;
      g_mapper.modified = true;
      g_mapper.capture_key = false;
      g_mapper.status = Ja2nPadMapperStatus::Clear;
    } else g_mapper.status = Ja2nPadMapperStatus::UnsupportedKey;
    g_mapper.redraw = true;
    return;
  }
  if (g_mapper.team_open) {
    switch (sym) {
    case SDLK_UP: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_UP); break;
    case SDLK_DOWN: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_DOWN); break;
    case SDLK_LEFT: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT); break;
    case SDLK_RIGHT: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT); break;
    case SDLK_PAGEUP: mapper_page(-1); break;
    case SDLK_PAGEDOWN: mapper_page(1); break;
    case SDLK_RETURN: case SDLK_KP_ENTER: mapper_button(SDL_CONTROLLER_BUTTON_A); break;
    case SDLK_DELETE: mapper_button(SDL_CONTROLLER_BUTTON_X); break;
    case SDLK_t: case SDLK_ESCAPE: mapper_toggle_team(); break;
    default: break;
    }
    return;
  }
  switch (sym) {
  case SDLK_UP: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_UP); break;
  case SDLK_DOWN: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_DOWN); break;
  case SDLK_LEFT: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT); break;
  case SDLK_RIGHT: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT); break;
  case SDLK_l: mapper_button(g_mapper.rb ? SDL_CONTROLLER_BUTTON_LEFTSHOULDER : SDL_CONTROLLER_BUTTON_RIGHTSHOULDER); break;
  case SDLK_TAB: mapper_button(SDL_CONTROLLER_BUTTON_BACK); break;
  case SDLK_s: mapper_button(SDL_CONTROLLER_BUTTON_X); break;
  case SDLK_r: mapper_button(SDL_CONTROLLER_BUTTON_START); break;
  case SDLK_d: mapper_button(SDL_CONTROLLER_BUTTON_Y); break;
  case SDLK_ESCAPE: mapper_button(SDL_CONTROLLER_BUTTON_B); break;
  case SDLK_PAGEUP: mapper_page(-1); break;
  case SDLK_PAGEDOWN: mapper_page(1); break;
  case SDLK_k: mapper_capture_key(); break;
  case SDLK_t: mapper_toggle_team(); break;
  default: break;
  }
}

void ja2n_pad_mapper_click(int x, int y, bool down) {
  GameLoopLock game_lock(ja2n_coop_enabled());
  PadLock lock(g_pad_mtx);
  if (!g_mapper.open) return;
  const int first = (mapper_row() / Ja2nPadMapperView::rows) * Ja2nPadMapperView::rows;
  const auto hit = ja2n_pad_mapper_hit(x - g_mapper.x, y - g_mapper.y,
      mapper_row_count() - first, g_coop, g_coop && !g_mapper.team.mercs.empty(), g_mapper.team_open);
  const auto pressed = g_mapper.pressed;
  g_mapper.pressed = {JA2N_MAPPER_NONE, 0};
  if (g_mapper.reconnect_pad >= 0) {
    const auto pad = g_pads.find(g_mapper.reconnect_pad);
    if (down) {
      if (hit.action == JA2N_MAPPER_CLOSE || hit.action == JA2N_MAPPER_PLAYER) g_mapper.pressed = hit;
      g_mapper.redraw = true;
      return;
    }
    if (hit.action != pressed.action || hit.row != pressed.row) return;
    if (hit.action == JA2N_MAPPER_CLOSE) mapper_cancel_reconnect();
    else if (hit.action == JA2N_MAPPER_PLAYER && pad != g_pads.end() &&
             (pairing_slots(pad->second) & (1u << hit.row))) {
      g_mapper.reconnect_player = hit.row + 1;
      g_mapper.redraw = true;
    }
    return;
  }
  if (down) {
    if (hit.action == JA2N_MAPPER_CLOSE || (!g_mapper.capture_key &&
        (hit.action == JA2N_MAPPER_TEAM || hit.action == JA2N_MAPPER_PLAYER || g_mapper.team_open)) ||
        (!g_mapper.guid.empty() && !g_mapper.capture_key))
      g_mapper.pressed = hit;
    g_mapper.redraw |= pressed.action != g_mapper.pressed.action || pressed.row != g_mapper.pressed.row;
    return;
  }
  if (pressed.action == JA2N_MAPPER_NONE) return;
  g_mapper.redraw = true;
  if (hit.action != pressed.action || hit.row != pressed.row) return;

  switch (hit.action) {
  case JA2N_MAPPER_CLOSE:
    if (g_mapper.team_open) ja2n_pad_mapper_close();
    else mapper_button(SDL_CONTROLLER_BUTTON_B);
    break;
  case JA2N_MAPPER_TEAM: mapper_toggle_team(); break;
  case JA2N_MAPPER_ASSIGN: mapper_assign(false); break;
  case JA2N_MAPPER_UNASSIGN: mapper_assign(true); break;
  case JA2N_MAPPER_LAYER:
    mapper_button(g_mapper.rb ? SDL_CONTROLLER_BUTTON_LEFTSHOULDER : SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
    break;
  case JA2N_MAPPER_CONTROLLER: mapper_button(SDL_CONTROLLER_BUTTON_BACK); break;
  case JA2N_MAPPER_SAVE: mapper_button(SDL_CONTROLLER_BUTTON_X); break;
  case JA2N_MAPPER_RELOAD: mapper_button(SDL_CONTROLLER_BUTTON_START); break;
  case JA2N_MAPPER_DEFAULTS: mapper_button(SDL_CONTROLLER_BUTTON_Y); break;
  case JA2N_MAPPER_PREV_PAGE: mapper_page(-1); break;
  case JA2N_MAPPER_NEXT_PAGE: mapper_page(1); break;
  case JA2N_MAPPER_PREV_VALUE: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT); break;
  case JA2N_MAPPER_NEXT_VALUE: mapper_button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT); break;
  case JA2N_MAPPER_KEY: mapper_capture_key(); break;
  case JA2N_MAPPER_BINDING: mapper_row() = first + hit.row; break;
  case JA2N_MAPPER_PLAYER: {
    const auto *player = g_arb.player(hit.row + 1);
    if (g_mapper.team_open) {
      if (player && player->instance >= 0) g_mapper.destination = player->id;
      break;
    }
    if (!player || player->id == g_mapper.player || g_mapper.capture_key) break;
    const auto next = g_pads.find(player->instance);
    if (next == g_pads.end()) break;
    if (g_mapper.modified) g_mapper.status = Ja2nPadMapperStatus::SwitchUnsaved;
    else mapper_select(next->second);
    break;
  }
  default: break;
  }
}

bool ja2n_pad_event(const SDL_Event &e) {
  if (e.type < SDL_CONTROLLERAXISMOTION || e.type > SDL_CONTROLLERDEVICEREMOVED) return false;
  FlushPadFeedback feedback;
  GameLoopLock game_lock(ja2n_coop_enabled());
  const bool reads_turn = e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP ||
      (e.type == SDL_CONTROLLERAXISMOTION &&
       (e.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT || e.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT));
  const bool ai_turn = reads_turn && coop_query_turn();
  PadLock lock(g_pad_mtx);
  const SDL_threadID thread = SDL_ThreadID();
  if (g_pad_thread && g_pad_thread != thread) return false;
  g_pad_thread = thread;
  flush_pad_overlay();
  if (!g_pad_on) return false;
  if (!g_pad_focused && (e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP ||
                         e.type == SDL_CONTROLLERAXISMOTION)) return true;
  switch (e.type) {
  case SDL_CONTROLLERDEVICEADDED: open_pad(e.cdevice.which); return true;
  case SDL_CONTROLLERDEVICEREMOVED: {
    if (g_pairing_request == e.cdevice.which) g_pairing_request = -1;
    if (g_mapper.reconnect_pad == e.cdevice.which) mapper_cancel_reconnect();
    for (SDL_Joystick *&joystick : g_vpad) {
      if (!joystick || SDL_JoystickInstanceID(joystick) != e.cdevice.which) continue;
      SDL_JoystickClose(joystick);
      joystick = nullptr;
    }
    auto it = g_pads.find(e.cdevice.which);
    if (it == g_pads.end()) {
      ja2n_pad_overlay_controller().release_vkb_pad(e.cdevice.which, SDL_GetTicks());
      return true;
    }
    release_pad(it->second);
    if (g_coop) {  // holder's pad left: hand over to the next connected player so the others are not locked out (D-037d)
      int pl = g_arb.player_of(it->first); g_arb.pad_removed(it->first);
      if (pl && pl == g_arb.holder() && g_arb.handover(true) != pl) {
        int now = g_arb.holder();
        fprintf(stderr, "[ja2n] coop: P%d left, holder now P%d\n", pl, now);
        coop_toast(now);
        g_pending_select.store(now);
      }
    }
    SDL_GameControllerClose(it->second.gc); g_pads.erase(it);
    g_pad_count.store((unsigned)g_pads.size(), std::memory_order_release);
    if (g_pads.empty()) set_arrows(0);
    if (g_mapper.open) g_mapper.redraw = true;
    fprintf(stderr, "[ja2n] pad: disconnected\n"); return true; }
  case SDL_CONTROLLERBUTTONDOWN: case SDL_CONTROLLERBUTTONUP: {
    auto it = g_pads.find(e.cbutton.which); if (it == g_pads.end()) return true;
    bool down = e.type == SDL_CONTROLLERBUTTONDOWN;
    const Uint32 ev_ms = e.cbutton.timestamp ? e.cbutton.timestamp : SDL_GetTicks();
    auto &overlay = ja2n_pad_overlay_controller();
    const auto button = static_cast<SDL_GameControllerButton>(e.cbutton.button);
    if (g_mapper.open) {
      if (!down) return true;
      if (g_mapper.reconnect_pad >= 0) {
        if (g_mapper.reconnect_pad == it->first) mapper_reconnect_button(it->second, button);
        return true;
      }
      if (const unsigned slots = pairing_slots(it->second)) {
        if (!g_mapper.capture_key) mapper_start_reconnect(it->second, slots);
        return true;
      }
      if (g_coop && !g_arb.player_of(it->first)) {
        // The joining press identifies the device; it is never interpreted as an edit or a save.
        const int player = g_arb.pad_button(it->first, it->second.guid);
        if (player) {
          load_map_for(it->second.guid.c_str(), it->second.map, player);
          fprintf(stderr, "[ja2n] coop: pad %d joined as P%d in mapper\n", (int)it->first, player);
          if (!g_mapper.modified && !g_mapper.capture_key) mapper_select(it->second);
          else g_mapper.redraw = true;
        }
        return true;
      }
      if (g_mapper.team_open && !g_arb.pad_allowed(it->first)) return true;
      if (g_coop && !g_mapper.team_open && g_mapper.player != g_arb.player_of(it->first)) {
        if (!g_mapper.modified && !g_mapper.capture_key) mapper_select(it->second);
        return true;
      }
      mapper_button(button);
      return true;
    }
    if (pairing_slots(it->second)) {
      if (down && g_pairing_request < 0 && JA2N_HAVE_FN(ja2n_coop_pairing_options)) {
        const SDL_JoystickID id = it->first;
        const bool open = (button == SDL_CONTROLLER_BUTTON_START || !g_arb.connected()) &&
            !g_arb.dialog() && !g_loading;
        if (open) {
          // Options can enter the recursive game-loop section and call back into the pad mapper.
          lock.unlock();
          const bool opened = ja2n_coop_pairing_options(true, nullptr);
          lock.lock();
          it = g_pads.find(id);
          if (it == g_pads.end()) return true;
          if (opened) {
            g_pairing_request = id;
            return true;
          }
        }
        if (!it->second.last_pairing_hint || ev_ms - it->second.last_pairing_hint >= 2000u) {
          it->second.last_pairing_hint = ev_ms;
          const auto start = pairing_button(it->second, "start");
          lock.unlock();
          ja2n_coop_pairing_options(false, start.c_str());
        }
      }
      return true;
    }
    if (e.cbutton.button == SDL_CONTROLLER_BUTTON_BACK && !down &&
        it->second.back_hold.held) {
      bool emit_tap = false;
      it->second.back_hold.on_back(false, it->first, ev_ms, overlay, emit_tap);
      if (g_cheat_owner == it->first && !overlay.cheat_visible()) g_cheat_owner = -1;
      coop_sync_turn(ai_turn);
      if (emit_tap && (!g_coop || g_arb.pad_allowed(it->first))) {
        const Binding tap = it->second.back_pending_binding;
        act_binding(it->second, SDL_CONTROLLER_BUTTON_BACK, tap, true);
        act_binding(it->second, SDL_CONTROLLER_BUTTON_BACK, tap, false);
      }
      it->second.back_pending_binding = Binding();
      release_locked_pads();
      return true;
    }
    if (e.cbutton.button < SDL_CONTROLLER_BUTTON_MAX && coop_gate(it->second, down, ai_turn)) {
      Pad &pad = it->second;
      if (button == SDL_CONTROLLER_BUTTON_LEFTSTICK || button == SDL_CONTROLLER_BUTTON_RIGHTSTICK) {
        const int sidx = button == SDL_CONTROLLER_BUTTON_RIGHTSTICK ? 1 : 0;
        pad.stick[sidx] = down;
        if (!down) pad.stick_committed[sidx] = false;
        if (pad.chord_consumed) {
          if (pad.held[button].kind != NONE) act(pad, button, false);
          if (!pad.stick[0] && !pad.stick[1]) pad.chord_consumed = false;
          return true;
        }
        if (down && pad.stick[0] && pad.stick[1]) {
          const bool other_committed = pad.stick_committed[1 - sidx];
          const bool timed_out = pad.stick_pending && (Uint32)(ev_ms - pad.stick_pending_ms) >= 120u;
          if (!other_committed && (!pad.stick_pending || !timed_out)) {
            for (auto &kv : g_pads) {
              kv.second.stick_pending = false;
              kv.second.stick_pending_btn = -1;
              kv.second.back_hold.cancel(overlay);
              kv.second.back_pending_binding = Binding();
            }
            g_cheat_owner = -1;
            release_pad(pad);
            pad.stick[0] = pad.stick[1] = true;
            pad.chord_consumed = true;
            set_arrows(0);
            const bool was_vkb = overlay.vkb_open();
            overlay.set_glyph_style(pad.glyph_style);
            overlay.toggle_vkb(ev_ms);
            if (was_vkb && !overlay.vkb_open()) sync_all_pad_layers();
            return true;
          }
          if (pad.stick_pending) {
            flush_pending_stick(pad);
            release_locked_pads();
            if (g_coop && !g_arb.pad_allowed(pad.id)) return true;
          }
          if (!ja2n_pad_vkb_active()) {
            act(pad, button, true);
            pad.stick_committed[sidx] = true;
            release_locked_pads();
            return true;
          }
        }
        if (!down && pad.stick_pending && pad.stick_pending_btn == button) {
          const Binding pending_b = pad.stick_pending_binding;
          pad.stick_pending = false;
          pad.stick_pending_btn = -1;
          if (!ja2n_pad_vkb_active()) {
            act_binding(pad, button, pending_b, true);
            act_binding(pad, button, pending_b, false);
            release_locked_pads();
          }
          return true;
        }
        if (down && !ja2n_pad_vkb_active()) {
          const Binding b = (pad.rb ? pad.map.rb : pad.map.base)[button];
          if (b.kind != HOLD && b.kind != LAYER) {
            pad.stick_pending = true;
            pad.stick_pending_btn = button;
            pad.stick_pending_ms = ev_ms;
            pad.stick_pending_binding = b;
            return true;
          }
        }
      }
      if (ja2n_pad_vkb_active()) {
        if (!down && pad.held[button].kind != NONE) act(pad, button, false);
        overlay.handle_vkb_button(button, down, ev_ms, pad.id);
        if (!overlay.vkb_open()) {
          sync_all_pad_layers();
        }
        return true;
      }
      const auto back_kind = pad.map.base[SDL_CONTROLLER_BUTTON_BACK].kind;
      if (button == SDL_CONTROLLER_BUTTON_BACK && down &&
          !pad.rb && back_kind != HOLD && back_kind != LAYER) {
        bool emit_tap = false;
        pad.back_pending_binding = pad.map.base[SDL_CONTROLLER_BUTTON_BACK];
        pad.back_hold.on_back(true, it->first, ev_ms, overlay, emit_tap);
        return true;
      }
      act(pad, button, down);
      if (down && (button == SDL_CONTROLLER_BUTTON_LEFTSTICK || button == SDL_CONTROLLER_BUTTON_RIGHTSTICK))
        pad.stick_committed[button == SDL_CONTROLLER_BUTTON_RIGHTSTICK] = true;
      release_locked_pads();
    }
    return true; }
  case SDL_CONTROLLERAXISMOTION: {
    auto it = g_pads.find(e.caxis.which); if (it == g_pads.end()) return true;
    int t = e.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? 0 : e.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT ? 1 : -1;
    if (t >= 0) {
      Pad &pad = it->second;
      bool on = e.caxis.value > (pad.trig[t] ? 8000 : 16000); // hysteresis
      if (on != pad.trig[t]) {
        pad.trig[t] = on;
        const int input = t ? IN_RT : IN_LT;
        const bool releasing = !on && pad.held[input].kind != NONE;
        if (!g_mapper.open && (releasing || !ja2n_pad_vkb_active()) && coop_gate(pad, on, ai_turn)) {
          act(pad, input, on);
          release_locked_pads();
        }
      }
    }
    return true; }
  default: return false;
  }
}
void ja2n_pad_update(int cur_x, int cur_y, int w, int h) {
  FlushPadFeedback feedback;
  GameLoopLock game_lock(ja2n_coop_enabled());
  const bool ai_turn = coop_query_turn();
  PadLock lock(g_pad_mtx);
  const SDL_threadID thread = SDL_ThreadID();
  if (g_pad_thread && g_pad_thread != thread) return;
  g_pad_thread = thread;
  flush_pad_overlay();
  const Uint32 now = SDL_GetTicks();
  dispatch_pad_rumbles(now);
  auto &overlay = ja2n_pad_overlay_controller();
  overlay.tick_toast(now);
  if (!g_pad_focused) return;
  if (g_mapper.open) { g_last = 0; set_arrows(0); return; }
  if (!g_pads.empty()) {
    coop_sync_turn(ai_turn);
    release_locked_pads();
  }
  if (g_pads.empty()) overlay.clear_vkb_navigation();
  if (g_cheat_owner != -1 && (!overlay.cheat_visible() || !g_pads.count(g_cheat_owner)))
    g_cheat_owner = -1;
  for (auto &kv : g_pads) {
    if (!gameplay_pad(kv.second)) continue;
    if (g_cheat_owner != -1 && g_cheat_owner != kv.first) continue;
    const bool was_shown = kv.second.back_hold.shown;
    kv.second.back_hold.tick(now, overlay);
    if (kv.second.back_hold.shown) {
      if (!was_shown || g_cheat_owner != kv.first) sync_overlay_bindings(kv.second.map);
      overlay.set_glyph_style(kv.second.glyph_style);
      g_cheat_owner = kv.first;
    }
  }
  overlay.set_coop(g_coop, g_arb.holder());
  const bool vkb = ja2n_pad_vkb_active();
  if (!vkb && (!g_pad_on || g_pads.empty())) { g_last = 0; set_arrows(0); return; }
  if (!vkb) {
    for (auto &kv : g_pads) {
      if (!gameplay_pad(kv.second)) continue;
      if (kv.second.stick_pending && (Uint32)(now - kv.second.stick_pending_ms) >= 120u) {
        flush_pending_stick(kv.second);
        release_locked_pads();
      }
    }
  }
  float dt = g_last ? (now - g_last) / 1000.0f : 0; g_last = now; if (dt > 0.1f) dt = 0.1f;
  if (g_px < 0 || std::fabs(g_px - cur_x) >= 1 || std::fabs(g_py - cur_y) >= 1) { g_px = (float)cur_x; g_py = (float)cur_y; } // mouse/touch moved it
  float vx = 0, vy = 0; int arrows = 0; bool slow = false;
  for (auto &kv : g_pads) {
    if (!gameplay_pad(kv.second)) continue;
    SDL_GameController *gc = kv.second.gc; slow |= kv.second.rb;
    auto ax = [&](SDL_GameControllerAxis a) { float v = SDL_GameControllerGetAxis(gc, a) / 32767.0f; return std::fabs(v) < 0.15f ? 0.0f : v; };
    float rx = ax(SDL_CONTROLLER_AXIS_RIGHTX), ry = ax(SDL_CONTROLLER_AXIS_RIGHTY);
    vx += rx * std::fabs(rx); vy += ry * std::fabs(ry); // squared curve: small deflection = fine movement
    float lx = ax(SDL_CONTROLLER_AXIS_LEFTX), ly = ax(SDL_CONTROLLER_AXIS_LEFTY);
    arrows |= (ly < -0.5f ? 1 : 0) | (ly > 0.5f ? 2 : 0) | (lx < -0.5f ? 4 : 0) | (lx > 0.5f ? 8 : 0);
  }
  if (vkb) {
    const int dx = !!(arrows & 8) - !!(arrows & 4);
    const int dy = !!(arrows & 2) - !!(arrows & 1);
    overlay.handle_vkb_stick(dx, dy, now);
    overlay.tick_vkb(now);
    set_arrows(0);
    g_last = 0;
    return;
  }
  const float speed = (slow ? 0.4f : 1.0f) * 900.0f; // game pixels per second at full deflection
  if (vx != 0 || vy != 0) {
    g_px = std::min(std::max(g_px + vx * speed * dt, 0.0f), (float)(w - 1)); g_py = std::min(std::max(g_py + vy * speed * dt, 0.0f), (float)(h - 1));
    if ((int)g_px != cur_x || (int)g_py != cur_y) { SDL_Event e{}; e.type = SDL_MOUSEMOTION; e.motion.x = (int)g_px; e.motion.y = (int)g_py; SDL_PushEvent(&e); }
  }
  set_arrows(arrows);
}

int ja2n_vpad_button(const char *name) { SDL_GameControllerButton b = SDL_GameControllerGetButtonFromString(name); return b == SDL_CONTROLLER_BUTTON_INVALID ? -1 : (int)b; }
int ja2n_vpad_axis(const char *name) { SDL_GameControllerAxis a = SDL_GameControllerGetAxisFromString(name); return a == SDL_CONTROLLER_AXIS_INVALID ? -1 : (int)a; }
void ja2n_vpad_set(bool axis, int index, int value, int pad) {
  PadLock lock(g_pad_mtx);
  SDL_Joystick *j = pad >= 1 && pad <= ja2n::coop::kMaxPlayers ? g_vpad[pad - 1] : nullptr; if (!j) return;
  if (axis) SDL_JoystickSetVirtualAxis(j, index, (Sint16)value); else SDL_JoystickSetVirtualButton(j, index, (Uint8)value);
}
bool ja2n_coop_enabled() {
  PadLock lock(g_pad_mtx);
  read_input_cfg();
  return g_coop;
}
// Engine callers hold the game-loop section while using the returned arbiter.
ja2n::coop::Arbiter *ja2n_coop_arbiter() {
  PadLock lock(g_pad_mtx);
  read_input_cfg();
  return g_coop ? &g_arb : nullptr;
}
void ja2n_coop_rebind() {  // CO-12: pads opened before a save was loaded take their reserved slots now
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (!g_coop) return;
  g_pairing_request = -1;
  for (auto &kv : g_pads) {
    int player = g_arb.player_of(kv.first);
    if (!player) player = g_arb.pad_added(kv.first, kv.second.guid, true);
    release_pad(kv.second);
    load_map_for(kv.second.guid.c_str(), kv.second.map, player);
    if (player) fprintf(stderr, "[ja2n] coop: pad %d restored as P%d\n", (int)kv.first, player);
    else if (pairing_slots(kv.second)) fprintf(stderr, "[ja2n] coop: pad %d requires slot confirmation\n", (int)kv.first);
  }
  g_arb.fix_holder();
}
int ja2n_coop_holder() {
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  return g_arb.holder();
}
int ja2n_coop_handover() {
  FlushPadFeedback feedback;
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  const int before = g_arb.holder();
  const int holder = g_coop ? g_arb.handover() : before;
  if (holder != before) coop_toast(holder);
  return holder;
}
int ja2n_coop_take_pending_select() { return g_pending_select.exchange(0); }
void ja2n_coop_modal(int source, int open) {
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (g_arb.dialog(source) == (open != 0)) return;
  g_arb.set_dialog(open != 0, source);
  static const char *const kName[] = {"dialog", "sector-exit menu"};
  if (g_coop) fprintf(stderr, "[ja2n] coop: %s %s (P%d)\n", source >= 0 && source <= 1 ? kName[source] : "modal",
                      open ? "opened, belongs to" : "closed", g_arb.holder());
}
// CO-8 merc ownership, called from the tactical select, hire/recruit and death/leave paths
void ja2n_coop_loading(int on) {
  PadLock lock(g_pad_mtx);
  g_loading = on != 0;  // LoadSavedGame until the owners are restored
}
void ja2n_coop_merc_selected(int profile) {
  FlushPadFeedback feedback;
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (!g_coop || g_loading) return;  // a select made while loading must not act on the previous game's owners
  int o = g_arb.owner(profile), before = g_arb.holder(), h = g_arb.merc_selected(profile);
  if (g_arb.owner(profile) != o && g_arb.owner(profile) == h) fprintf(stderr, "[ja2n] coop: P%d claimed merc %d\n", h, profile);
  else if (h != before) {
    fprintf(stderr, "[ja2n] coop: merc %d belongs to P%d, control handed over\n", profile, h);
    coop_toast(h);
  }
}
void ja2n_coop_merc_joined(int profile) {
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (!g_coop) return;
  g_arb.merc_joined(profile);
  if (int o = g_arb.owner(profile)) fprintf(stderr, "[ja2n] coop: merc %d hired for P%d\n", profile, o);
}
void ja2n_coop_merc_left(int profile) {
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (!g_coop || !g_arb.owner(profile)) return;
  g_arb.merc_left(profile);
  fprintf(stderr, "[ja2n] coop: merc %d left, owner freed\n", profile);
}
int ja2n_coop_item_move_ok(int from_profile, int to_profile) {
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (!g_coop || g_arb.item_move_ok(from_profile, to_profile)) return 1;
  fprintf(stderr, "[ja2n] coop: item move refused, merc %d (P%d) -> merc %d (P%d)\n", from_profile,
          g_arb.owner(from_profile), to_profile, g_arb.owner(to_profile));
  return 0;
}
int ja2n_coop_item_move_quiet(int from_profile, int to_profile) {  // CO-8: same rule without the log line (UI enable state)
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  return !g_coop || g_arb.item_move_ok(from_profile, to_profile);
}
int ja2n_coop_imp_allowed(int filled, int base, int slots, const int *profiles, int n) {  // CO-11
  GameLoopLock game_lock;
  PadLock lock(g_pad_mtx);
  if (!g_coop) return filled < base;
  bool ok = g_arb.imp_allowed(filled, base, slots, std::vector<int>(profiles, profiles + (n > 0 ? n : 0)));
  if (!g_arb.pass_through())
    fprintf(stderr, "[ja2n] coop: I.M.P. %s for P%d (%d of %d in use, one per player)\n", ok ? "allowed" : "refused", g_arb.holder(), filled, slots);
  return ok;
}
void ja2n_coop_dialog(int open) { ja2n_coop_modal(ja2n::coop::Arbiter::kMessageBox, open); }
