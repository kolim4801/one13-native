// Unit test for the controller mapping text format (src/platform/pad.*, BACKLOG I-1/I-2). Own code.
// Build and run with tests/unit/run.sh.
#include "pad.h"
#include "pad_mapper.h"
#include "pad_overlay.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <glob.h>
#include <sstream>
#include <sys/stat.h>
#ifndef _WIN32
#include <sys/wait.h>
#endif
#include <unistd.h>
#include <vector>
using namespace ja2n_pad;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)
static bool same(const Binding &a, const Binding &b) { return a.kind == b.kind && a.code == b.code && a.mods == b.mods; }

static std::string read_controls_fixture(const char *path = "Controls.ini") {
  std::ifstream file(path);
  std::ostringstream text;
  text << file.rdbuf();
  return text.str();
}

static void pump_pad_events(std::vector<SDL_Event> &actions) {
  for (int pass = 0; pass < 2; ++pass) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (ja2n_pad_event(event)) continue;
      if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP || event.type == SDL_MOUSEMOTION ||
          event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP || event.type == SDL_MOUSEWHEEL)
        actions.push_back(event);
    }
  }
}

static constexpr char controller_db[] = "gamecontrollerdb.txt";

static int attach_db_joystick() {
  return SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_UNKNOWN, 0, 3, 0);
}

static bool write_controller_db() {
  // Discover the SDL-generated GUID before pad initialization, then leave the device detached.
  const int index = attach_db_joystick();
  if (index < 0) return false;
  CHECK(!SDL_IsGameController(index));
  char guid[33];
  SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(index), guid, sizeof guid);
  if (SDL_JoystickDetachVirtual(index) != 0) return false;

  // Swap the physical B (1) and X (2) buttons for this GUID.
  std::ofstream file(controller_db);
  file << guid << ",JA2N swapped buttons,b:b2,x:b1,platform:" << SDL_GetPlatform() << ",\n";
  file.close();
  return file && SDL_setenv("SDL_GAMECONTROLLERCONFIG_FILE", controller_db, 1) == 0;
}

static void controller_db_hotplug() {
  const int index = attach_db_joystick();
  CHECK(index >= 0);
  if (index < 0) return;
  CHECK(SDL_IsGameController(index));
  SDL_Joystick *joystick = SDL_JoystickOpen(index);
  CHECK(joystick != nullptr);
  if (joystick) {
    const SDL_JoystickID id = SDL_JoystickInstanceID(joystick);
    CHECK(id >= 0 && SDL_GameControllerFromInstanceID(id) == nullptr);
    std::vector<SDL_Event> actions;
    pump_pad_events(actions);
    CHECK(actions.empty() && SDL_GameControllerFromInstanceID(id) != nullptr);

    auto check_button = [&](int button, SDL_Keycode key) {
      CHECK(SDL_JoystickSetVirtualButton(joystick, button, SDL_PRESSED) == 0);
      pump_pad_events(actions);
      CHECK(SDL_JoystickSetVirtualButton(joystick, button, SDL_RELEASED) == 0);
      pump_pad_events(actions);
      CHECK(actions.size() == 2 && actions[0].type == SDL_KEYDOWN && actions[1].type == SDL_KEYUP &&
            actions[0].key.keysym.sym == key && actions[1].key.keysym.sym == key);
      actions.clear();
    };
    check_button(SDL_CONTROLLER_BUTTON_B, SDLK_BACKQUOTE);
    check_button(SDL_CONTROLLER_BUTTON_X, SDLK_ESCAPE);
    SDL_JoystickClose(joystick);
  }
  CHECK(SDL_JoystickDetachVirtual(index) == 0);
  std::vector<SDL_Event> actions;
  pump_pad_events(actions);
  CHECK(actions.empty());
}

static void controller_hotplug() {
  std::vector<SDL_Event> actions;
  auto check_bindings = [&](bool down) {
    pump_pad_events(actions);
    const Uint8 state = down ? SDL_PRESSED : SDL_RELEASED;
    CHECK(actions.size() == 2);
    CHECK(std::count_if(actions.begin(), actions.end(), [&](const SDL_Event &event) {
      return event.type == (down ? SDL_KEYDOWN : SDL_KEYUP) && event.key.state == state &&
             event.key.keysym.sym == SDLK_LSHIFT && event.key.keysym.scancode == SDL_SCANCODE_LSHIFT;
    }) == 1);
    CHECK(std::count_if(actions.begin(), actions.end(), [&](const SDL_Event &event) {
      return event.type == (down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP) &&
             event.button.state == state && event.button.button == SDL_BUTTON_LEFT;
    }) == 1);
    actions.clear();
  };
  auto set_buttons = [](SDL_Joystick *joystick, Uint8 state) {
    CHECK(SDL_JoystickSetVirtualButton(joystick, SDL_CONTROLLER_BUTTON_LEFTSHOULDER, state) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, SDL_CONTROLLER_BUTTON_A, state) == 0);
  };

  SDL_JoystickID previous_id = -1;
  for (bool reconnect : {false, true}) {
    const int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,
                                                 SDL_CONTROLLER_AXIS_MAX, SDL_CONTROLLER_BUTTON_MAX, 0);
    CHECK(index >= 0);
    if (index < 0) return;
    SDL_Joystick *joystick = SDL_JoystickOpen(index);
    CHECK(joystick != nullptr);
    if (!joystick) {
      SDL_JoystickDetachVirtual(index);
      return;
    }
    const SDL_JoystickID id = SDL_JoystickInstanceID(joystick);
    CHECK(id >= 0 && id != previous_id);
    previous_id = id;
    pump_pad_events(actions);
    CHECK(actions.empty());
    set_buttons(joystick, SDL_PRESSED);
    check_bindings(true);

    if (reconnect) {
      set_buttons(joystick, SDL_RELEASED);
      check_bindings(false);
    }
    // SDL can recenter held buttons before reporting removal. Exercise removal's own cleanup.
    const Uint8 up_events = SDL_EventState(SDL_CONTROLLERBUTTONUP, reconnect ? SDL_QUERY : SDL_IGNORE);
    CHECK(SDL_JoystickDetachVirtual(index) == 0);
    CHECK(!SDL_JoystickGetAttached(joystick));
    if (reconnect) {
      pump_pad_events(actions);
      CHECK(actions.empty());
    } else {
      check_bindings(false);
      SDL_EventState(SDL_CONTROLLERBUTTONUP, up_events);
    }
    SDL_JoystickClose(joystick);
  }
}

static void pad_state_machine_regressions(std::vector<SDL_Event> &actions) {
  auto clear_events = [&]() {
    pump_pad_events(actions);
    actions.clear();
  };
  auto has_key_tap = [&](SDL_Keycode key) {
    return actions.size() == 2 && actions[0].type == SDL_KEYDOWN && actions[1].type == SDL_KEYUP &&
           actions[0].key.keysym.sym == key && actions[1].key.keysym.sym == key;
  };
  auto reload_controls = []() {
    // Refresh the cached file before opening the second pad (and again after cleanup).
    ja2n_pad_mapper_open(0, 0);
    SDL_KeyboardEvent key{};
    key.keysym.sym = SDLK_r;
    ja2n_pad_mapper_key(key);
    ja2n_pad_mapper_close();
  };
  ja2n_pad_reset_default();
  clear_events();

  // 1. L3 held >120 ms commits base.leftstick (/) and blocks R3 VKB chord.
  SDL_Delay(5);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_PRESSED);
  pump_pad_events(actions);
  CHECK(actions.empty());
  SDL_Delay(135);
  ja2n_pad_update(0, 0, 640, 480);
  pump_pad_events(actions);
  CHECK(actions.size() == 2 && actions[0].type == SDL_KEYDOWN && actions[1].type == SDL_KEYUP &&
        actions[0].key.keysym.sym == SDLK_SLASH && actions[1].key.keysym.sym == SDLK_SLASH);
  actions.clear();
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_PRESSED);
  pump_pad_events(actions);
  CHECK(!ja2n_pad_vkb_active() && has_key_tap(SDLK_z));
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_RELEASED);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_RELEASED);
  clear_events();

  // 2. L3 then RB within 120 ms, release L3 early -> captured base.leftstick (/).
  SDL_Delay(5);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_RELEASED);
  pump_pad_events(actions);
  CHECK(has_key_tap(SDLK_SLASH));
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_RELEASED);
  clear_events();

  // 3. Back quick-tap while pressing RB mid-tap emits captured base.back (M).
  SDL_Delay(5);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_BACK, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_BACK, SDL_RELEASED);
  pump_pad_events(actions);
  CHECK(has_key_tap(SDLK_m));
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_RELEASED);
  clear_events();

  // 4. Pad 2's distinct bindings must not replace pad 1's active cheat sheet on hotplug or Back tap/hold.
  SDL_VirtualJoystickDesc desc{};
  desc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
  desc.type = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
  desc.naxes = SDL_CONTROLLER_AXIS_MAX;
  desc.nbuttons = SDL_CONTROLLER_BUTTON_MAX;
  desc.vendor_id = 0x1209;
  desc.product_id = 0x4a02;
  desc.name = "JA2N cheat sheet regression pad";
  const int index2 = SDL_JoystickAttachVirtualEx(&desc);
  CHECK(index2 >= 0);
  if (index2 >= 0) {
    char guid2[33];
    const SDL_JoystickGUID first_guid = SDL_JoystickGetDeviceGUID(0);
    const SDL_JoystickGUID second_guid = SDL_JoystickGetDeviceGUID(index2);
    SDL_JoystickGetGUIDString(second_guid, guid2, sizeof guid2);
    CHECK(SDL_memcmp(&first_guid, &second_guid, sizeof first_guid) != 0);
    const std::string saved_controls = read_controls_fixture();
    CHECK(write_file_atomic("Controls.ini", saved_controls + "\n[" + guid2 + "]\nbase.a=key:F9\n"));
    reload_controls();
    SDL_Joystick *joy2 = SDL_JoystickOpen(index2);
    CHECK(joy2 != nullptr);
    clear_events();
    if (joy2) {
      CHECK(SDL_JoystickSetVirtualButton(joy2, SDL_CONTROLLER_BUTTON_A, SDL_PRESSED) == 0);
      pump_pad_events(actions);
      CHECK(SDL_JoystickSetVirtualButton(joy2, SDL_CONTROLLER_BUTTON_A, SDL_RELEASED) == 0);
      pump_pad_events(actions);
      CHECK(has_key_tap(SDLK_F9));
      actions.clear();
    }
    SDL_Delay(5);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_BACK, SDL_PRESSED);
    pump_pad_events(actions);
    SDL_Delay(315);
    ja2n_pad_update(0, 0, 640, 480);
    CHECK(ja2n_pad_overlay_controller().cheat_visible());
    auto &overlay = ja2n_pad_overlay_controller();
    const unsigned gen_before = overlay.generation();
    // Reconnect the same distinct profile while pad 1 still owns the visible sheet.
    if (joy2) SDL_JoystickClose(joy2);
    CHECK(SDL_JoystickDetachVirtual(index2) == 0);
    pump_pad_events(actions);
    const int hotplug_index2 = SDL_JoystickAttachVirtualEx(&desc);
    CHECK(hotplug_index2 >= 0);
    pump_pad_events(actions);
    CHECK(overlay.cheat_visible());
    CHECK(overlay.generation() == gen_before);
    joy2 = hotplug_index2 >= 0 ? SDL_JoystickOpen(hotplug_index2) : nullptr;
    CHECK(joy2 != nullptr);
    if (joy2) {
      CHECK(SDL_JoystickSetVirtualButton(joy2, SDL_CONTROLLER_BUTTON_BACK, SDL_PRESSED) == 0);
      pump_pad_events(actions);
      CHECK(SDL_JoystickSetVirtualButton(joy2, SDL_CONTROLLER_BUTTON_BACK, SDL_RELEASED) == 0);
      pump_pad_events(actions);
      CHECK(ja2n_pad_overlay_controller().cheat_visible());
      CHECK(ja2n_pad_overlay_controller().generation() == gen_before);

      SDL_Delay(5);
      CHECK(SDL_JoystickSetVirtualButton(joy2, SDL_CONTROLLER_BUTTON_BACK, SDL_PRESSED) == 0);
      pump_pad_events(actions);
      SDL_Delay(315);
      ja2n_pad_update(0, 0, 640, 480);
      CHECK(ja2n_pad_overlay_controller().cheat_visible());
      CHECK(ja2n_pad_overlay_controller().generation() == gen_before);
      CHECK(SDL_JoystickSetVirtualButton(joy2, SDL_CONTROLLER_BUTTON_BACK, SDL_RELEASED) == 0);
      pump_pad_events(actions);
      CHECK(ja2n_pad_overlay_controller().cheat_visible());
      CHECK(ja2n_pad_overlay_controller().generation() == gen_before);
      SDL_JoystickClose(joy2);
    }
    if (hotplug_index2 >= 0) CHECK(SDL_JoystickDetachVirtual(hotplug_index2) == 0);
    clear_events();
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_BACK, SDL_RELEASED);
    clear_events();
    CHECK(!ja2n_pad_overlay_controller().cheat_visible());
    CHECK(write_file_atomic("Controls.ini", saved_controls));
    reload_controls();
  }

  // 5. Holding RB across L3+R3 VKB open and B close restores the RB layer cleanly.
  SDL_Delay(5);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_PRESSED);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_PRESSED);
  pump_pad_events(actions);
  CHECK(ja2n_pad_vkb_active());
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_RELEASED);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_RELEASED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_B, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_B, SDL_RELEASED);
  clear_events();
  CHECK(!ja2n_pad_vkb_active());
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_A, SDL_PRESSED);
  pump_pad_events(actions);
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_A, SDL_RELEASED);
  pump_pad_events(actions);
  CHECK(has_key_tap(SDLK_RETURN));
  actions.clear();
  ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_RELEASED);
  clear_events();
}

static void coop_vkb_navigation_isolation() {
#ifndef _WIN32
  std::fflush(nullptr);
  const pid_t pid = fork();
  CHECK(pid >= 0);
  if (pid == 0) {
    int child_fails = 0;
    auto ccheck = [&](bool cond) { if (!cond) ++child_fails; };
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    SDL_setenv("JA2N_COOP", "1", 1);
    SDL_setenv("JA2N_VPAD", "2", 1);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    ccheck(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) == 0);
    ja2n_pad_init();
    std::vector<SDL_Event> actions;
    pump_pad_events(actions);
    ja2n_pad_reset_default();
    for (int pad : {1, 2}) {
      ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_UP, SDL_PRESSED, pad);
      pump_pad_events(actions);
      ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_UP, SDL_RELEASED, pad);
      pump_pad_events(actions);
    }
    actions.clear();
    SDL_Delay(5);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_PRESSED, 1);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_PRESSED, 1);
    pump_pad_events(actions);
    ccheck(ja2n_pad_vkb_active());
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_RELEASED, 1);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_RELEASED, 1);
    pump_pad_events(actions);

    auto &ovl = ja2n_pad_overlay_controller();
    ccheck(ovl.vkb_col() == 0);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_RIGHT, SDL_PRESSED, 1);
    pump_pad_events(actions);
    ccheck(ovl.vkb_col() == 1);

    // Locked-out P2 press during P1's VKB session must not wipe P1's repeat navigation.
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_DOWN, SDL_PRESSED, 2);
    pump_pad_events(actions);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_DOWN, SDL_RELEASED, 2);
    pump_pad_events(actions);

    SDL_Delay(260);
    ja2n_pad_update(0, 0, 640, 480);
    ccheck(ovl.vkb_col() >= 2);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_RIGHT, SDL_RELEASED, 1);
    pump_pad_events(actions);
    SDL_Quit();
    _exit(child_fails ? 1 : 0);
  }
  int status = 0;
  pid_t waited = -1;
  do { waited = waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
  CHECK(waited == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0);
#endif
}

static void coop_stick_handover_lockout() {
#ifndef _WIN32
  const char *tmp = getenv("TMPDIR");
  std::string path = std::string(tmp && *tmp ? tmp : ".") + "/ja2n-pad-handover-XXXXXX";
  if (!mkdtemp(&path[0])) { CHECK(false); return; }
  std::fflush(nullptr);
  const pid_t pid = fork();
  CHECK(pid >= 0);
  if (pid == 0) {
    if (chdir(path.c_str()) != 0) _exit(1);
    if (!write_file_atomic("Controls.ini",
        "[default]\nbase.leftstick=coop:handover\nbase.rightstick=key:z\n")) _exit(1);
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    SDL_setenv("JA2N_COOP", "1", 1);
    SDL_setenv("JA2N_VPAD", "2", 1);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    CHECK(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) == 0);
    ja2n_pad_init();
    std::vector<SDL_Event> actions;
    pump_pad_events(actions);
    CHECK(ja2n_coop_enabled());
    for (int pad : {1, 2}) {
      ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_UP, SDL_PRESSED, pad);
      pump_pad_events(actions);
      ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_DPAD_UP, SDL_RELEASED, pad);
      pump_pad_events(actions);
    }
    CHECK(ja2n_coop_holder() == 1);
    actions.clear();
    SDL_Delay(5);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_PRESSED, 1);
    pump_pad_events(actions);
    SDL_Delay(135);
    // R3 must flush L3's handover before any update can commit the pending stick.
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_PRESSED, 1);
    pump_pad_events(actions);
    CHECK(ja2n_coop_holder() == 2);
    CHECK(!ja2n_pad_vkb_active());
    ja2n_pad_update(0, 0, 640, 480);
    pump_pad_events(actions);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_RELEASED, 1);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_RELEASED, 1);
    pump_pad_events(actions);

    // P1 remains locked out after releasing both sticks.
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_PRESSED, 1);
    pump_pad_events(actions);
    SDL_Delay(135);
    ja2n_pad_update(0, 0, 640, 480);
    pump_pad_events(actions);
    ja2n_vpad_set(false, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_RELEASED, 1);
    pump_pad_events(actions);
    CHECK(ja2n_coop_holder() == 2);
    CHECK(std::none_of(actions.begin(), actions.end(), [](const SDL_Event &event) {
      return (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) && event.key.keysym.sym == SDLK_z;
    }));
    SDL_Quit();
    _exit(fails ? 1 : 0);
  }
  if (pid > 0) {
    int status = 0;
    pid_t waited = -1;
    do { waited = waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
    CHECK(waited == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0);
  }
  CHECK(remove((path + "/Controls.ini").c_str()) == 0);
  CHECK(rmdir(path.c_str()) == 0);
#endif
}

static void rumble_config() {
  const char *tmp = getenv("TMPDIR");
  std::string path = std::string(tmp && *tmp ? tmp : ".") + "/ja2n-rumble-cfg-XXXXXX";
  char *original = getcwd(nullptr, 0);
  if (!original || !mkdtemp(&path[0]) || chdir(path.c_str()) != 0) {
    CHECK(false); free(original); return;
  }
  const char *env = getenv("JA2N_RUMBLE");
  const bool had_env = env != nullptr;
  const std::string saved_env = env ? env : "";
  unsetenv("JA2N_RUMBLE");
  CHECK(ja2n_pad_rumble_enabled()); // absent INI defaults to on
  for (const char *ini : {"0", "1"}) {
    CHECK(write_file_atomic("Ja2.ini", std::string("[Other]\nrumble=0\n[Native]\nrumble=") + ini + "\n"));
    CHECK(ja2n_pad_rumble_enabled() == (ini[0] == '1'));
    for (const char *value : {"0", "off", "false", "no", "OFF", "1", "on", "true", "yes", "TRUE"}) {
      SDL_setenv("JA2N_RUMBLE", value, 1);
      const bool expected = !strcmp(value, "1") || !strcasecmp(value, "on") ||
                            !strcasecmp(value, "true") || !strcasecmp(value, "yes");
      CHECK(ja2n_pad_rumble_enabled() == expected);
    }
    SDL_setenv("JA2N_RUMBLE", "invalid", 1);
    CHECK(ja2n_pad_rumble_enabled() == (ini[0] == '1'));
    unsetenv("JA2N_RUMBLE");
  }
  CHECK(write_file_atomic("Ja2.ini", "[Native]\nrumble=0\n"));
  CHECK(mkdir("profile", 0700) == 0);
  CHECK(write_file_atomic("profile/ja2.INI", "[Native]\nrumble=1\n"));
  CHECK(!ja2n_pad_rumble_enabled());
  CHECK(chdir("profile") == 0);
  CHECK(ja2n_pad_rumble_enabled()); // different CWD and INI casing
  CHECK(chdir("..") == 0);
  CHECK(!ja2n_pad_rumble_enabled());
  CHECK(remove("profile/ja2.INI") == 0);
  CHECK(rmdir("profile") == 0);
  CHECK(remove("Ja2.ini") == 0);
  CHECK(ja2n_pad_rumble_enabled());
  ja2n_pad_set_focused(false);
  ja2n_pad_rumble(-10, 200, 999); // safe before pad initialization
  ja2n_pad_set_focused(true);
  ja2n_pad_rumble(20, 20, 50);
  if (had_env) SDL_setenv("JA2N_RUMBLE", saved_env.c_str(), 1);
  else unsetenv("JA2N_RUMBLE");
  CHECK(chdir(original) == 0);
  CHECK(rmdir(path.c_str()) == 0);
  free(original);
}

#if SDL_VERSION_ATLEAST(2, 24, 0) && !defined(_WIN32)
// Tactical entry points implemented in pad.cpp (normally declared by coop_game's callers).
void ja2n_coop_merc_selected(int profile);

struct RumbleProbe {
  int pulses = 0, stops = 0;
  Uint16 low = 0, high = 0;
  static int SDLCALL rumble(void *data, Uint16 low, Uint16 high) {
    auto &probe = *static_cast<RumbleProbe *>(data);
    if (low || high) ++probe.pulses;
    else ++probe.stops;
    probe.low = low; probe.high = high;
    return 0;
  }
};

static void rumble_virtual_controllers(bool coop) {
  std::fflush(nullptr);
  const pid_t pid = fork();
  CHECK(pid >= 0);
  if (pid == 0) {
    const int initial_fails = fails;
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    SDL_setenv("JA2N_COOP", coop ? "1" : "0", 1);
    SDL_setenv("JA2N_VPAD", "0", 1);
    SDL_setenv("JA2N_RUMBLE", "1", 1);
    CHECK(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) == 0);
    ja2n_pad_init();
    RumbleProbe probes[2];
    SDL_JoystickID ids[2] = {-1, -1};
    int indexes[2];
    for (int i = 0; i < 2; ++i) {
      SDL_VirtualJoystickDesc desc{};
      desc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
      desc.type = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
      desc.naxes = SDL_CONTROLLER_AXIS_MAX;
      desc.nbuttons = SDL_CONTROLLER_BUTTON_MAX;
      desc.name = "JA2N rumble test";
      desc.userdata = &probes[i];
      desc.Rumble = RumbleProbe::rumble;
      indexes[i] = SDL_JoystickAttachVirtualEx(&desc);
      CHECK(indexes[i] >= 0);
      if (indexes[i] < 0) _exit(1);
      ids[i] = SDL_JoystickGetDeviceInstanceID(indexes[i]);
    }
    std::vector<SDL_Event> actions;
    pump_pad_events(actions);
    if (coop) {
      for (SDL_JoystickID id : ids) {
        SDL_Event event{};
        event.type = SDL_CONTROLLERBUTTONDOWN;
        event.cbutton.which = id;
        event.cbutton.button = SDL_CONTROLLER_BUTTON_DPAD_UP;
        CHECK(ja2n_pad_event(event));
        event.type = SDL_CONTROLLERBUTTONUP;
        CHECK(ja2n_pad_event(event));
      }
      CHECK(ja2n_coop_holder() == 1);
    }
    ja2n_pad_rumble(-10, -20, 50);
    ja2n_pad_rumble(0, 0, 50);
    ja2n_pad_rumble(10, 20, 0);
    ja2n_pad_set_focused(false);
    ja2n_pad_rumble(10, 20, 50);
    ja2n_pad_set_focused(true);
    SDL_setenv("JA2N_RUMBLE", "0", 1);
    ja2n_pad_rumble(10, 20, 50);
    CHECK(probes[0].pulses == 0 && probes[1].pulses == 0);
    SDL_setenv("JA2N_RUMBLE", "1", 1);
    ja2n_pad_rumble(10, 20, 450);
    CHECK(probes[0].pulses == 1 && probes[0].low == 6553 && probes[0].high == 13107);
    CHECK(probes[1].pulses == (coop ? 0 : 1));
    ja2n_pad_rumble(20, 10, 450); // equal power and weaker pulses are throttled
    ja2n_pad_rumble(5, 10, 450);
    CHECK(probes[0].pulses == 1);
    ja2n_pad_rumble(25, 30, 450); // stronger pulse replaces immediately
    CHECK(probes[0].pulses == 2 && probes[0].low == 16383 && probes[0].high == 19660);
    if (coop) {
      ja2n_pad_rumble(10, 20, 450, 2); // per-pad throttle, explicit target
      CHECK(probes[1].pulses == 1);
    }
    SDL_Delay(85);
    ja2n_pad_rumble(-5, 150, 999); // clamp intensity and duration; weaker pulse after window
    CHECK(probes[0].pulses == 3 && probes[0].low == 0 && probes[0].high == 65535);
    SDL_Delay(85);
    ja2n_pad_rumble(150, -5, 999);
    CHECK(probes[0].pulses == 4 && probes[0].low == 65535 && probes[0].high == 0);
    SDL_Delay(480);
    SDL_JoystickUpdate();
    CHECK(probes[0].stops > 0 && probes[0].low == 0 && probes[0].high == 0);
    if (coop) {
      auto button = [&](int player, Uint8 code, bool down) {
        SDL_Event event{};
        event.type = down ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP;
        event.cbutton.which = ids[player - 1];
        event.cbutton.button = code;
        CHECK(ja2n_pad_event(event));
      };
      int p1 = probes[0].pulses, p2 = probes[1].pulses;
      ja2n_coop_merc_selected(42); // P1 claims a merc for the later selection handover
      button(1, SDL_CONTROLLER_BUTTON_GUIDE, true);
      button(1, SDL_CONTROLLER_BUTTON_GUIDE, false);
      CHECK(ja2n_coop_holder() == 2 && probes[1].pulses == ++p2);
      CHECK(probes[1].low == 6553 && probes[1].high == 18349);
      button(1, SDL_CONTROLLER_BUTTON_DPAD_UP, true); // lockout works without the weak UI callback
      button(1, SDL_CONTROLLER_BUTTON_DPAD_UP, false);
      CHECK(probes[0].pulses == ++p1 && probes[0].low == 22937 && probes[0].high == 9830);
      button(1, SDL_CONTROLLER_BUTTON_DPAD_UP, true);
      button(1, SDL_CONTROLLER_BUTTON_DPAD_UP, false);
      CHECK(probes[0].pulses == p1); // lockout repetition is throttled
      SDL_Delay(85);
      SDL_JoystickUpdate(); // SDL coalesces identical motor values until the old pulse expires
      button(2, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, true);
      button(2, SDL_CONTROLLER_BUTTON_START, true);
      button(2, SDL_CONTROLLER_BUTTON_START, false);
      button(2, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, false);
      CHECK(ja2n_coop_holder() == 1 && probes[0].pulses == ++p1);
      CHECK(ja2n_coop_handover() == 2 && probes[1].pulses == ++p2);
      SDL_Delay(85);
      SDL_JoystickUpdate();
      ja2n_coop_merc_selected(42);
      CHECK(ja2n_coop_holder() == 1 && probes[0].pulses == ++p1);
      ja2n_coop_merc_selected(42);
      CHECK(probes[0].pulses == p1); // selecting the current holder's merc has no pulse
      ja2n_coop_modal(0, 1);
      CHECK(ja2n_coop_handover() == 1 && probes[0].pulses == p1 && probes[1].pulses == p2);
      ja2n_coop_modal(0, 0);
    }
    for (int i = 1; i >= 0; --i) CHECK(SDL_JoystickDetachVirtual(indexes[i]) == 0);
    pump_pad_events(actions);
    ja2n_pad_rumble(30, 30, 50); // disconnected controllers are safe
    SDL_Quit();
    _exit(fails == initial_fails ? 0 : 1);
  }
  int status = 0;
  pid_t waited;
  do { waited = waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
  CHECK(waited == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0);
}
#endif

static void mapper_round_trip() {
  const char *tmp = getenv("TMPDIR");
  std::string path = std::string(tmp && *tmp ? tmp : ".") + "/ja2n-pad-XXXXXX";
  char *original = getcwd(nullptr, 0);
  if (!original || !mkdtemp(&path[0]) || chdir(path.c_str()) != 0) {
    CHECK(false);
    free(original);
    return;
  }

  const std::string shared = "[default]\nbase.a=key:F2\n";
  const std::string other = "[0300000000000000000000000000ffff]\n; keep me\nbase.a=key:F6\n";
  CHECK(write_file_atomic("Controls.ini", shared + other));
  SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
  SDL_setenv("JA2N_COOP", "0", 1);
  SDL_setenv("JA2N_VPAD", "1", 1);
  SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
  // Initialize SDL before setting the database path so the test exercises the game's loader.
  unsetenv("SDL_GAMECONTROLLERCONFIG_FILE");
  unsetenv("SDL_GAMECONTROLLERCONFIG");
  CHECK(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) == 0);
  CHECK(write_controller_db());
  ja2n_pad_init();
  std::vector<SDL_Event> actions;
  pump_pad_events(actions);
  auto press = [&](SDL_GameControllerButton button) {
    actions.clear();
    ja2n_vpad_set(false, button, 1);
    pump_pad_events(actions);
    ja2n_vpad_set(false, button, 0);
    pump_pad_events(actions);
  };
  auto click_is = [&](Uint8 button) {
    return actions.size() == 2 && actions[0].type == SDL_MOUSEBUTTONDOWN &&
           actions[1].type == SDL_MOUSEBUTTONUP && actions[0].button.button == button &&
           actions[1].button.button == button;
  };
  auto view_a_is = [](const char *binding, bool modified) {
    Ja2nPadMapperView view;
    return ja2n_pad_mapper_view(view) && view.selected == SDL_CONTROLLER_BUTTON_A &&
           view.bindings[0].input == "a" && view.bindings[0].binding == binding && view.modified == modified;
  };

  ja2n_pad_overlay_controller().open_vkb(SDL_GetTicks());
  CHECK(ja2n_pad_vkb_active() && ja2n_pad_overlay_visible());
  ja2n_pad_mapper_open(0, 0);
  CHECK(!ja2n_pad_vkb_active() && !ja2n_pad_overlay_visible());
  ja2n_pad_mapper_close();

  ja2n_pad_mapper_open(0, 0);
  Ja2nPadMapperView view;
  CHECK(ja2n_pad_mapper_view(view) && view.guid.size() == 32);
  const auto guid = view.guid;
  CHECK(view.bindings[0].binding == "key:F2");
  const auto tap = [](Ja2nPadMapperRect rect) {
    const int x = rect.x + rect.w / 2, y = rect.y + rect.h / 2;
    ja2n_pad_mapper_click(x, y, true);
    ja2n_pad_mapper_click(x, y, false);
  };
  tap(ja2n_pad_mapper_button_rect(JA2N_MAPPER_LAYER));
  CHECK(ja2n_pad_mapper_view(view) && view.rb);
  tap(ja2n_pad_mapper_button_rect(JA2N_MAPPER_NEXT_PAGE));
  CHECK(ja2n_pad_mapper_view(view) && view.first == Ja2nPadMapperView::rows);
  tap(ja2n_pad_mapper_button_rect(JA2N_MAPPER_PREV_PAGE));
  tap(ja2n_pad_mapper_binding_rect(1));
  CHECK(ja2n_pad_mapper_view(view) && view.selected == 1);
  tap(ja2n_pad_mapper_binding_rect(0));
  tap(ja2n_pad_mapper_button_rect(JA2N_MAPPER_LAYER));
  CHECK(ja2n_pad_mapper_view(view) && !view.rb && view.selected == 0);
  const auto next_value = ja2n_pad_mapper_button_rect(JA2N_MAPPER_NEXT_VALUE);
  ja2n_pad_mapper_click(next_value.x, next_value.y, true);
  ja2n_pad_mapper_click(next_value.x + next_value.w, next_value.y, false);
  CHECK(view_a_is("key:F2", false));
  tap(next_value);
  CHECK(actions.empty() && view_a_is("none", true));
  press(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
  CHECK(actions.empty() && view_a_is("mouse:left", true));
  press(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
  CHECK(actions.empty() && view_a_is("mouse:right", true));

  // Renaming a file over a directory fails even as root.
  CHECK(rename("Controls.ini", "Controls.ini.bak") == 0);
  CHECK(mkdir("Controls.ini", 0700) == 0);
  press(SDL_CONTROLLER_BUTTON_X);
  CHECK(actions.empty() && read_controls_fixture("Controls.ini.bak") == shared + other);
  CHECK(ja2n_pad_mapper_view(view) && view.modified && view.status == Ja2nPadMapperStatus::SaveFailed);
  glob_t leftovers{};
  CHECK(glob("Controls.ini.tmp*", 0, nullptr, &leftovers) == GLOB_NOMATCH);
  globfree(&leftovers);
  CHECK(rmdir("Controls.ini") == 0);
  CHECK(rename("Controls.ini.bak", "Controls.ini") == 0);

  // The old fixed temporary path can exist without blocking the retry.
  CHECK(mkdir("Controls.ini.tmp", 0700) == 0);
  tap(ja2n_pad_mapper_button_rect(JA2N_MAPPER_SAVE));
  CHECK(actions.empty() && view_a_is("mouse:right", false));
  CHECK(rmdir("Controls.ini.tmp") == 0);
  const auto saved = read_controls_fixture();
  CHECK(saved.find(shared + other) == 0 && saved.find("[" + guid + "]\nbase.a=mouse:right\n") != std::string::npos);
  press(SDL_CONTROLLER_BUTTON_B);
  CHECK(actions.empty() && !ja2n_pad_mapper_active());
  press(SDL_CONTROLLER_BUTTON_A);
  CHECK(click_is(SDL_BUTTON_RIGHT));

  ja2n_pad_mapper_open(0, 0);
  press(SDL_CONTROLLER_BUTTON_DPAD_LEFT);
  CHECK(view_a_is("mouse:left", true));
  tap(ja2n_pad_mapper_button_rect(JA2N_MAPPER_RELOAD));
  CHECK(actions.empty() && view_a_is("mouse:right", false));

  // Reload must read the file again and apply an external change to this GUID.
  Map edited;
  load_controls(saved.c_str(), guid.c_str(), &edited, nullptr);
  CHECK(parse_binding("key:F3", &edited.base[SDL_CONTROLLER_BUTTON_A]));
  CHECK(write_file_atomic("Controls.ini", save_controls(saved.c_str(), guid.c_str(), edited)));
  press(SDL_CONTROLLER_BUTTON_START);
  CHECK(view_a_is("key:F3", false));
  press(SDL_CONTROLLER_BUTTON_B);
  press(SDL_CONTROLLER_BUTTON_A);
  CHECK(actions.size() == 2 && actions[0].type == SDL_KEYDOWN && actions[1].type == SDL_KEYUP &&
        actions[0].key.keysym.sym == SDLK_F3 && actions[1].key.keysym.sym == SDLK_F3);

  ja2n_pad_mapper_open(0, 0);
  press(SDL_CONTROLLER_BUTTON_Y);
  CHECK(actions.empty() && view_a_is("mouse:left", true));
  press(SDL_CONTROLLER_BUTTON_X);
  CHECK(actions.empty() && view_a_is("mouse:left", false));
  press(SDL_CONTROLLER_BUTTON_START);
  CHECK(view_a_is("mouse:left", false));
  const auto reset = read_controls_fixture();
  CHECK(reset.find(shared + other) == 0 && reset.find("[" + guid + "]\nbase.a=mouse:left\n") != std::string::npos);
  press(SDL_CONTROLLER_BUTTON_B);
  press(SDL_CONTROLLER_BUTTON_A);
  CHECK(click_is(SDL_BUTTON_LEFT));
  pad_state_machine_regressions(actions);
  controller_hotplug();
  controller_db_hotplug();
  ja2n_pad_rumble(20, 30, 55); // ordinary SDL virtual pads may have no rumble backend
  SDL_Quit();
  unsetenv("SDL_GAMECONTROLLERCONFIG_FILE");
  CHECK(remove(controller_db) == 0);
  CHECK(remove("Controls.ini") == 0);
  CHECK(remove("Controls.ini.lock") == 0);
  CHECK(chdir(original) == 0);
  CHECK(rmdir(path.c_str()) == 0);
  free(original);
}

static void mapper_text_backing() {
  constexpr std::size_t stride = 648;
  constexpr uint16_t darkness = 0x2104;
  constexpr uint16_t warm = 0xfda0;
  std::vector<uint16_t> background(stride * 480, darkness);
  const auto pixel = [&](std::size_t x, std::size_t y) -> uint16_t & {
    return background[y * stride + x];
  };
  pixel(24, 8) = pixel(34, 73) = pixel(601, 411) = warm;
  pixel(23, 8) = pixel(214, 73) = pixel(602, 411) = pixel(270, 412) = warm;
  ja2n_pad_mapper_shade_text_background(background.data(), stride);
  const auto shaded = pixel(24, 8);
  CHECK(shaded != warm && shaded != 0 && (shaded & 31) == 0);
  CHECK((shaded >> 11) < (warm >> 11));
  CHECK(pixel(34, 73) == shaded && pixel(601, 411) == shaded);
  CHECK(pixel(23, 8) == warm && pixel(214, 73) == warm);
  CHECK(pixel(602, 411) == warm && pixel(270, 412) == warm);
  CHECK(pixel(100, 100) == darkness);

  std::fill(background.begin(), background.end(), warm);
  ja2n_pad_mapper_shade_text_background(background.data(), stride);
  CHECK(pixel(0, 0) < warm);
  CHECK(pixel(0, 0) > pixel(34, 73));
  CHECK(pixel(640, 73) == warm);
}

int main() {
  mapper_text_backing();
  { Binding h; CHECK(parse_binding("coop:handover", &h) && h.kind == COOP_HANDOVER && format_binding(h) == "coop:handover");
    CHECK(!parse_binding("coop:other", &h)); } // CO-7
  // Deduplicated preset cycling check via mapper DPAD_LEFT/RIGHT from unbound base.back
  Map m; std::string err;
  int n = parse_map(default_map_text(), &m, &err);
  CHECK(err.empty()); CHECK(n == 33);
  CHECK(m.base[SDL_CONTROLLER_BUTTON_A].kind == MOUSE && m.base[SDL_CONTROLLER_BUTTON_A].code == SDL_BUTTON_LEFT);
  CHECK(m.base[IN_LT].kind == MOUSE && m.base[IN_LT].code == SDL_BUTTON_RIGHT);
  CHECK(m.base[SDL_CONTROLLER_BUTTON_RIGHTSHOULDER].kind == LAYER);
  CHECK(m.base[SDL_CONTROLLER_BUTTON_LEFTSHOULDER].kind == HOLD && m.base[SDL_CONTROLLER_BUTTON_LEFTSHOULDER].mods == MOD_SHIFT);
  CHECK(m.rb[SDL_CONTROLLER_BUTTON_DPAD_LEFT].kind == KEY && m.rb[SDL_CONTROLLER_BUTTON_DPAD_LEFT].code == SDLK_s && m.rb[SDL_CONTROLLER_BUTTON_DPAD_LEFT].mods == MOD_ALT);
  CHECK(m.base[SDL_CONTROLLER_BUTTON_X].code == SDLK_BACKQUOTE && m.base[SDL_CONTROLLER_BUTTON_DPAD_UP].code == SDLK_PAGEUP);
  CHECK(m.base[SDL_CONTROLLER_BUTTON_GUIDE].kind == COOP_HANDOVER);
  CHECK(m.rb[SDL_CONTROLLER_BUTTON_START].kind == COOP_HANDOVER);
  // round trip: format -> parse gives the same map. format_map now emits every slot (NONE as "=none"),
  // so the re-parsed count is both layers fully populated (2*IN_COUNT), not just the 33 non-NONE bindings.
  Map m2; CHECK(parse_map(format_map(m).c_str(), &m2, &err) == 2 * IN_COUNT);
  for (int i = 0; i < IN_COUNT; ++i) { CHECK(same(m.base[i], m2.base[i])); CHECK(same(m.rb[i], m2.rb[i])); }
  // user overrides on top of the default, bad lines reported and skipped, comments/sections ignored
  err.clear();
  CHECK(parse_map("[030000005e0400008e02000014010000]\n; comment\nbase.a=key:Ctrl+Shift+F1\r\nbase.zz=key:A\nrb.y=bogus\nbase.b=none\n", &m2, &err) == 2);
  CHECK(m2.base[SDL_CONTROLLER_BUTTON_A].kind == KEY && m2.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F1 && m2.base[SDL_CONTROLLER_BUTTON_A].mods == (MOD_CTRL | MOD_SHIFT));
  CHECK(m2.base[SDL_CONTROLLER_BUTTON_B].kind == NONE);
  CHECK(!err.empty());
  CHECK(format_binding(m2.base[SDL_CONTROLLER_BUTTON_A]) == "key:Ctrl+Shift+F1");

  // --- controls.ini: per-GUID sections, [default] fallback, built-in fallback (I-2) ---
  const char *gA = "030000005e0400008e02000014010000";            // lowercase on disk
  const char *gB = "0300000000000000000000000000ffff";            // a different controller
  Map def; parse_map(default_map_text(), &def, nullptr);          // the built-in map, for comparison
  // empty controls.ini -> built-in defaults, zero user bindings applied
  Map mi; err.clear();
  CHECK(load_controls("", gA, &mi, &err) == 0); CHECK(err.empty());
  for (int i = 0; i < IN_COUNT; ++i) { CHECK(same(mi.base[i], def.base[i])); CHECK(same(mi.rb[i], def.rb[i])); }
  // [default] section plus a per-GUID override; the GUID header is matched case-insensitively
  const char *ini =
    "; controls.ini\n"
    "[default]\nbase.a=key:F2\n"
    "[030000005E0400008E02000014010000]\nbase.a=key:F3\nrb.y=none\n";
  err.clear();
  CHECK(load_controls(ini, gA, &mi, &err) == 3); CHECK(err.empty());
  CHECK(mi.base[SDL_CONTROLLER_BUTTON_A].kind == KEY && mi.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F3); // GUID beats [default]
  CHECK(mi.rb[SDL_CONTROLLER_BUTTON_Y].kind == NONE);                                                     // unbound by its section
  CHECK(load_controls(ini, gB, &mi, &err) == 1 && mi.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F2);      // unknown GUID -> [default]
  CHECK(load_controls(ini, nullptr, &mi, &err) == 1 && mi.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F2); // no GUID -> [default]
  // Two players using identical controllers retain their own changes and inherit shared bindings.
  const std::string first_profile = std::string("p1:") + gA;
  const std::string second_profile = std::string("p2:") + gA;
  const std::string players = std::string(ini) + "[" + first_profile + "]\nbase.a=key:F4\n" +
      "[" + second_profile + "]\nbase.a=key:F5\n";
  Map first, second;
  CHECK(load_controls(players.c_str(), gA, &first, nullptr, first_profile.c_str()) == 4);
  CHECK(load_controls(players.c_str(), gA, &second, nullptr, second_profile.c_str()) == 4);
  CHECK(first.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F4 && first.rb[SDL_CONTROLLER_BUTTON_Y].kind == NONE);
  CHECK(second.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F5 && second.rb[SDL_CONTROLLER_BUTTON_Y].kind == NONE);
  CHECK(parse_binding("key:F6", &first.base[SDL_CONTROLLER_BUTTON_A]));
  const auto saved_players = save_controls(players.c_str(), first_profile.c_str(), first);
  CHECK(load_controls(saved_players.c_str(), gA, &second, nullptr, second_profile.c_str()) == 4);
  CHECK(second.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F5);
  load_controls(saved_players.c_str(), gA, &mi, nullptr);
  CHECK(mi.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F3);
  // a bad line inside a section is reported and skipped, the rest loads
  err.clear();
  CHECK(load_controls("[default]\nbase.a=bogus\nbase.b=key:F4\n", gA, &mi, &err) == 1); CHECK(!err.empty());
  // save: round trips through load for the same GUID
  std::string saved = save_controls("", gA, def);
  CHECK(saved.find("[030000005e0400008e02000014010000]") != std::string::npos);
  Map mr; CHECK(load_controls(saved.c_str(), gA, &mr, &err) == 2 * IN_COUNT); // every slot written back
  for (int i = 0; i < IN_COUNT; ++i) { CHECK(same(mr.base[i], def.base[i])); CHECK(same(mr.rb[i], def.rb[i])); }
  // save only replaces the target section; unrelated sections are preserved verbatim
  std::string two = save_controls(ini, gB, def);
  CHECK(two.find("[default]") != std::string::npos);                              // kept
  CHECK(two.find("[030000005E0400008E02000014010000]") != std::string::npos);    // kept (original case)
  CHECK(two.find("[0300000000000000000000000000ffff]") != std::string::npos);    // appended target

  // --- I-2 review fixes ---
  // (1) an explicit unbinding survives save + reload against the BUILT-IN default (which binds base.a)
  Map mu; parse_map(default_map_text(), &mu, nullptr);
  CHECK(mu.base[SDL_CONTROLLER_BUTTON_A].kind != NONE);                           // default binds A
  mu.base[SDL_CONTROLLER_BUTTON_A] = Binding();                                   // user unbinds it
  std::string su = save_controls("", gA, mu);
  CHECK(su.find("base.a=none") != std::string::npos);                             // written as an unbinding
  Map mv; load_controls(su.c_str(), gA, &mv, &err);
  CHECK(mv.base[SDL_CONTROLLER_BUTTON_A].kind == NONE);                           // NOT re-seeded from the default
  // (1b) and against a [default] binding: unbinding for a GUID must beat the [default] section
  const char *ini_d = "[default]\nbase.a=key:F2\n";
  Map md; load_controls(ini_d, gA, &md, &err);
  CHECK(md.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F2);                        // inherited from [default]
  md.base[SDL_CONTROLLER_BUTTON_A] = Binding();                                   // unbind for this controller
  std::string sd = save_controls(ini_d, gA, md);
  CHECK(sd.find("[default]") != std::string::npos);                              // [default] preserved
  Map me2; load_controls(sd.c_str(), gA, &me2, &err);
  CHECK(me2.base[SDL_CONTROLLER_BUTTON_A].kind == NONE);                          // not F2

  // (2) two GUIDs with different sections load into independent maps (per-pad, not one shared map)
  const char *ini2 =
    "[030000005e0400008e02000014010000]\nbase.a=key:F5\n"
    "[0300000000000000000000000000ffff]\nbase.a=key:F6\n";
  Map ma, mb;
  load_controls(ini2, gA, &ma, &err); load_controls(ini2, gB, &mb, &err);
  CHECK(ma.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F5);
  CHECK(mb.base[SDL_CONTROLLER_BUTTON_A].code == SDLK_F6);
  CHECK(ma.base[SDL_CONTROLLER_BUTTON_A].code != mb.base[SDL_CONTROLLER_BUTTON_A].code);

  // (4) comments inside the target section are preserved (pad.h contract), old bindings replaced
  const char *ini_c = "[030000005e0400008e02000014010000]\n; keep me\nbase.a=key:F7\n; and me too\n";
  std::string sc = save_controls(ini_c, gA, def);
  CHECK(sc.find("; keep me") != std::string::npos);
  CHECK(sc.find("; and me too") != std::string::npos);
  CHECK(sc.find("key:F7") == std::string::npos);                                 // old binding gone

  // (3) write_file_atomic: fails (without truncating) on an unwritable path, succeeds + writes content otherwise
  CHECK(!write_file_atomic("/nonexistent-dir-ja2n/controls.ini", "x"));
  const std::string tmp = "padtest_atomic.ini";
  CHECK(write_file_atomic(tmp, "hello\nworld\n"));
  { std::ifstream rf(tmp, std::ios::binary); std::stringstream ss; ss << rf.rdbuf(); CHECK(ss.str() == "hello\nworld\n"); }
  remove(tmp.c_str()); remove((tmp + ".tmp").c_str());

  rumble_config();
#if SDL_VERSION_ATLEAST(2, 24, 0) && !defined(_WIN32)
  rumble_virtual_controllers(false);
  rumble_virtual_controllers(true);
#endif
  coop_vkb_navigation_isolation();
  coop_stick_handover_lockout();
  mapper_round_trip();
  printf("pad_map_test: %s (%d failures)\n", fails ? "FAIL" : "ok", fails);
  return fails ? 1 : 0;
}
