// JA2 Native Port: [Native] scale=/filter= of Ja2.ini -> JA2N_SCALE/JA2N_SCALE_QUALITY seeds (H-2
// follow-up to B-D20/P-7). Own code. The installer preset (installer/preset/default.ini-patch)
// writes both keys; sdl_win.cpp reads them once at window creation and seeds the env hooks below
// BEFORE their getenv() reads. Env wins: an already-exported JA2N_SCALE/JA2N_SCALE_QUALITY is never
// overwritten (test/automation settings survive). Ignored by the Windows build (no [Native] reader).
#pragma once
#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>
#ifdef _WIN32
extern "C" int ja2_win32_setenv(const char *name, const char *val);
inline void ja2n_setenv_no_overwrite(const char *k, const char *v) {
  if (!getenv(k)) ja2_win32_setenv(k, v);
}
#else
inline void ja2n_setenv_no_overwrite(const char *k, const char *v) { setenv(k, v, 0); }
#endif

// [Native] filter= -> SDL hint digit: "0"/nearest, "1"/linear, "2"/best (names or digits, case-
// insensitive). nullptr = absent/unknown value: keep the "1" default in sdl_win.cpp.
inline const char *ja2n_filter_hint(const char *v) {
  if (!v || !*v) return nullptr;
  if (!strcasecmp(v, "0") || !strcasecmp(v, "nearest")) return "0";
  if (!strcasecmp(v, "1") || !strcasecmp(v, "linear")) return "1";
  if (!strcasecmp(v, "2") || !strcasecmp(v, "best")) return "2";
  return nullptr;
}

// [Native] scale= as a plain integer window multiplier (>= 1); 0 = not a plain number ("fit", "",
// trailing junk, < 1, > INT_MAX / ERANGE - never a truncated long->int cast) - the caller then
// falls back to fit/default. Values arrive pre-trimmed.
inline int ja2n_scale_number(const char *v) {
  if (!v || !*v) return 0;
  errno = 0; char *e = nullptr; long n = strtol(v, &e, 10);
  if (e == v || *e || n < 1 || errno == ERANGE || n > INT_MAX) return 0;
  return (int)n;
}

// "fit"/"auto": largest integer window scale that still fits the desktop (>= 1; smaller than 1x is
// never chosen). Integer steps keep the pixel-sharp window model of the JA2N_SCALE env hook.
inline bool ja2n_scale_is_fit(const char *v) { return v && (!strcasecmp(v, "fit") || !strcasecmp(v, "auto")); }
inline int ja2n_fit_scale(int w, int h, int dw, int dh) {
  if (w < 1) w = 1; if (h < 1) h = 1;
  int s = dw / w; if (dh / h < s) s = dh / h;
  return s < 1 ? 1 : s;
}

// Seeds setenv(JA2N_SCALE_QUALITY, hint) / setenv(JA2N_SCALE, n) from the [Native] values unless the
// env var is already exported (env wins; overwrite=0). dw/dh = desktop size for fit= (0/0 or a mode
// smaller than the game -> scale 1, never below). Logs one [ja2n] line per seeded variable.
inline void ja2n_seed_scale_env(const char *filter_v, const char *scale_v, int w, int h, int dw, int dh) {
  if (!getenv("JA2N_SCALE_QUALITY")) {
    const char *hint = ja2n_filter_hint(filter_v);
    if (hint) { ja2n_setenv_no_overwrite("JA2N_SCALE_QUALITY", hint); fprintf(stderr, "[ja2n] [Native] filter=%s -> JA2N_SCALE_QUALITY=%s\n", filter_v, hint); }
  }
  if (!getenv("JA2N_SCALE")) {
    char b[16];
    int n = ja2n_scale_number(scale_v), fit = 0;
    if (!n && ja2n_scale_is_fit(scale_v)) { n = ja2n_fit_scale(w, h, dw, dh); fit = 1; }
    if (n > 0) {
      snprintf(b, sizeof b, "%d", n);
      ja2n_setenv_no_overwrite("JA2N_SCALE", b);
      if (fit) fprintf(stderr, "[ja2n] [Native] scale=%s -> JA2N_SCALE=%s (fit %dx%d into %dx%d)\n", scale_v, b, w, h, dw, dh);
      else fprintf(stderr, "[ja2n] [Native] scale=%s -> JA2N_SCALE=%s\n", scale_v, b);
    }
  }
}

inline bool ja2n_parse_bool(const char *v, bool *out) {
  if (!v || !*v) return false;
  if (!strcmp(v, "1") || !strcasecmp(v, "true") || !strcasecmp(v, "yes") || !strcasecmp(v, "on")) { *out = true; return true; }
  if (!strcmp(v, "0") || !strcasecmp(v, "false") || !strcasecmp(v, "no") || !strcasecmp(v, "off")) { *out = false; return true; }
  return false;
}

// Fullscreen policy: explicit JA2N_FULLSCREEN env wins (even when test hooks are set); otherwise
// honour [Native] fullscreen= unless test-window hooks (JA2N_SCALE/SCREENSHOT/EXIT_AFTER_MS) are active.
inline bool ja2n_want_fullscreen(const char *env_v, const char *ini_v, bool test_windowed) {
  bool b = false;
  if (env_v && *env_v && ja2n_parse_bool(env_v, &b)) return b;
  if (!test_windowed && ja2n_parse_bool(ini_v, &b)) return b;
  return false;
}

// Text-input policy (H-14 vs Wayland auto-OSK): explicit JA2N_TEXT_INPUT env wins, then
// [Native] text_input=, then SDL_ENABLE_SCREEN_KEYBOARD=0; on Wayland fullscreen default off so
// auto-OSK daemons (e.g. wvkbd --auto) do not cover the game, while desktop/X11 stays on.
inline bool ja2n_want_text_input(const char *env_v, const char *ini_v, const char *osk_env, bool wayland_fullscreen) {
  bool b = false;
  if (env_v && *env_v && ja2n_parse_bool(env_v, &b)) return b;
  if (ja2n_parse_bool(ini_v, &b)) return b;
  if (osk_env && !strcmp(osk_env, "0")) return false;
  return !wayland_fullscreen;
}

// Opt-in edge-to-edge fullscreen stretch (default off -> preserve 4:3/aspect with letterbox).
inline bool ja2n_want_stretch(const char *env_v, const char *ini_v) {
  bool b = false;
  if (env_v && *env_v && ja2n_parse_bool(env_v, &b)) return b;
  if (ja2n_parse_bool(ini_v, &b)) return b;
  return false;
}

// Opt-in integer scaling and CRT scanlines; valid env values override [Native] settings.
inline bool ja2n_want_integer_scale(const char *env_v, const char *ini_v) {
  bool b = false;
  if (env_v && *env_v && ja2n_parse_bool(env_v, &b)) return b;
  if (ja2n_parse_bool(ini_v, &b)) return b;
  return false;
}
inline bool ja2n_want_crt(const char *env_v, const char *ini_v) {
  bool b = false;
  if (env_v && *env_v && ja2n_parse_bool(env_v, &b)) return b;
  if (ja2n_parse_bool(ini_v, &b)) return b;
  return false;
}
