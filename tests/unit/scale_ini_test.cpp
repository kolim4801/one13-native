// Unit test for the [Native] scale=/filter= -> JA2N_SCALE/JA2N_SCALE_QUALITY seeding
// (src/platform/scale_ini.h, H-2 follow-up to B-D20/P-7; consumer: sdl_win.cpp CreateWindowExA).
// Own code. Build: c++ -std=c++17 -I src/platform tests/unit/scale_ini_test.cpp
#include "scale_ini.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)
static bool env_is(const char *k, const char *v) { const char *e = getenv(k); return e && !strcmp(e, v); }

int main() {
  // filter= -> hint digit (names and digits, case-insensitive)
  CHECK(ja2n_filter_hint("linear") && !strcmp(ja2n_filter_hint("linear"), "1"));
  CHECK(ja2n_filter_hint("LINEAR") && !strcmp(ja2n_filter_hint("LINEAR"), "1"));
  CHECK(ja2n_filter_hint("nearest") && !strcmp(ja2n_filter_hint("nearest"), "0"));
  CHECK(ja2n_filter_hint("Best") && !strcmp(ja2n_filter_hint("Best"), "2"));
  CHECK(ja2n_filter_hint("0") && !strcmp(ja2n_filter_hint("0"), "0"));
  CHECK(ja2n_filter_hint("2") && !strcmp(ja2n_filter_hint("2"), "2"));
  CHECK(ja2n_filter_hint("") == nullptr);            // absent/empty: keep the "1" default
  CHECK(ja2n_filter_hint(nullptr) == nullptr);
  CHECK(ja2n_filter_hint("bilinear") == nullptr);    // unknown name: no seed

  // scale= as a plain integer (>= 1, whole string); 0 = not a plain number
  CHECK(ja2n_scale_number("2") == 2);
  CHECK(ja2n_scale_number("1") == 1);
  CHECK(ja2n_scale_number("4") == 4);
  CHECK(ja2n_scale_number("0") == 0);                // below 1x rejected
  CHECK(ja2n_scale_number("-2") == 0);
  CHECK(ja2n_scale_number("2x") == 0);               // trailing junk rejected
  CHECK(ja2n_scale_number("4294967297") == 0);       // 2^32+1 would truncate to 1: rejected
  CHECK(ja2n_scale_number("99999999999999999999") == 0); // ERANGE: rejected
  CHECK(ja2n_scale_number("fit") == 0);
  CHECK(ja2n_scale_number("") == 0);
  CHECK(ja2n_scale_number(nullptr) == 0);

  // fit=/auto= + largest integer scale that fits the desktop (never below 1)
  CHECK(ja2n_scale_is_fit("fit") && ja2n_scale_is_fit("AUTO"));
  CHECK(!ja2n_scale_is_fit("2") && !ja2n_scale_is_fit("") && !ja2n_scale_is_fit(nullptr));
  CHECK(ja2n_fit_scale(640, 480, 1920, 1080) == 2);  // width would allow 3x, height caps at 2x
  CHECK(ja2n_fit_scale(640, 480, 1280, 960) == 2);
  CHECK(ja2n_fit_scale(640, 480, 2560, 1440) == 3);
  CHECK(ja2n_fit_scale(640, 480, 640, 480) == 1);
  CHECK(ja2n_fit_scale(800, 600, 640, 480) == 1);    // desktop smaller than the game: stay at 1x
  CHECK(ja2n_fit_scale(640, 480, 0, 0) == 1);        // no desktop mode: degrade to 1x

  // seeding: both vars from the installer preset (filter=linear, scale=fit)
  unsetenv("JA2N_SCALE_QUALITY"); unsetenv("JA2N_SCALE");
  ja2n_seed_scale_env("linear", "fit", 640, 480, 1920, 1080);
  CHECK(env_is("JA2N_SCALE_QUALITY", "1"));
  CHECK(env_is("JA2N_SCALE", "2"));

  // env wins: already-exported vars are never overwritten
  setenv("JA2N_SCALE_QUALITY", "0", 1); setenv("JA2N_SCALE", "3", 1);
  ja2n_seed_scale_env("best", "1", 640, 480, 1920, 1080);
  CHECK(env_is("JA2N_SCALE_QUALITY", "0"));
  CHECK(env_is("JA2N_SCALE", "3"));

  // unknown/empty ini values seed nothing (defaults stay in force in sdl_win.cpp)
  unsetenv("JA2N_SCALE_QUALITY"); unsetenv("JA2N_SCALE");
  ja2n_seed_scale_env("bilinear", "2x", 640, 480, 1920, 1080);
  CHECK(!getenv("JA2N_SCALE_QUALITY") && !getenv("JA2N_SCALE"));
  ja2n_seed_scale_env("", "", 640, 480, 1920, 1080);
  CHECK(!getenv("JA2N_SCALE_QUALITY") && !getenv("JA2N_SCALE"));

  // independent seeding: number scale without a filter value, and vice versa
  unsetenv("JA2N_SCALE_QUALITY"); unsetenv("JA2N_SCALE");
  ja2n_seed_scale_env("", "3", 640, 480, 1920, 1080);
  CHECK(!getenv("JA2N_SCALE_QUALITY") && env_is("JA2N_SCALE", "3"));
  unsetenv("JA2N_SCALE_QUALITY"); unsetenv("JA2N_SCALE");
  ja2n_seed_scale_env("nearest", "", 640, 480, 1920, 1080);
  CHECK(env_is("JA2N_SCALE_QUALITY", "0") && !getenv("JA2N_SCALE"));

  // fullscreen policy: env wins over test_windowed and INI; INI applies only when not test_windowed
  CHECK(!ja2n_want_fullscreen(nullptr, "", false));
  CHECK(!ja2n_want_fullscreen("", nullptr, false));
  CHECK(ja2n_want_fullscreen(nullptr, "1", false));
  CHECK(ja2n_want_fullscreen(nullptr, "true", false));
  CHECK(!ja2n_want_fullscreen(nullptr, "0", false));
  CHECK(!ja2n_want_fullscreen(nullptr, "1", true));   // test hooks suppress INI fullscreen
  CHECK(ja2n_want_fullscreen("1", "0", true));       // explicit env overrides both INI and test hooks
  CHECK(!ja2n_want_fullscreen("0", "1", false));     // explicit env=0 forces windowed over INI=1
  CHECK(ja2n_want_fullscreen("invalid", "1", false)); // unrecognized env falls back to INI

  // text-input policy: desktop/X11 default on; Wayland fullscreen default off (no auto-OSK popup)
  CHECK(ja2n_want_text_input(nullptr, "", nullptr, false));
  CHECK(!ja2n_want_text_input(nullptr, "", nullptr, true));
  CHECK(!ja2n_want_text_input(nullptr, "", "0", false));
  CHECK(ja2n_want_text_input(nullptr, "1", nullptr, true));      // INI text_input=1 overrides Wayland fullscreen
  CHECK(!ja2n_want_text_input("0", "1", nullptr, false));        // explicit env=0 overrides INI=1
  CHECK(ja2n_want_text_input("1", "0", "0", true));              // explicit env=1 overrides INI, osk=0, and Wayland fullscreen

  // stretch policy: default off; env overrides INI
  CHECK(!ja2n_want_stretch(nullptr, ""));
  CHECK(!ja2n_want_stretch("", nullptr));
  CHECK(ja2n_want_stretch(nullptr, "1"));
  CHECK(ja2n_want_stretch(nullptr, "true"));
  CHECK(!ja2n_want_stretch("0", "1"));
  CHECK(ja2n_want_stretch("1", "0"));
  CHECK(ja2n_want_stretch("invalid", "1"));

  for (auto want : {ja2n_want_integer_scale, ja2n_want_crt}) {
    CHECK(!want(nullptr, nullptr));
    CHECK(!want("", ""));
    CHECK(!want("unknown", "unknown"));
    CHECK(!want(nullptr, "unknown"));
    CHECK(!want("unknown", nullptr));
    for (const char *yes : {"1", "on", "yes", "true", "ON", "Yes", "TRUE"}) {
      CHECK(want(nullptr, yes));
      CHECK(want("", yes));
      CHECK(want("unknown", yes));
      CHECK(want(yes, "unknown"));
      for (const char *no : {"0", "off", "no", "false", "OFF", "No", "FALSE"}) {
        CHECK(!want(nullptr, no));
        CHECK(!want("", no));
        CHECK(!want("unknown", no));
        CHECK(want(yes, no));
        CHECK(!want(no, yes));
      }
    }
  }

  printf("scale_ini_test: %s (%d fails)\n", fails ? "FAIL" : "ok", fails);
  return fails ? 1 : 0;
}
