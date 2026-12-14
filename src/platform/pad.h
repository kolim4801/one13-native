// JA2 Native Port: game controller input (BACKLOG I-1, I-2 groundwork; D-033, D-034). Own code.
// SDL GameController events are turned into the mouse/keyboard events the game already understands
// (pushed as SDL events, so sdl_win.cpp's pump() translates them to Win32 messages as usual).
// Default mapping = the Claw scheme (base layer + hold-RB layer). Mappings are text, one binding per line:
//   <layer>.<input>=<binding>   layer: base|rb   input: SDL controller button name (a, b, x, y, back, start,
//   leftstick, rightstick, leftshoulder, rightshoulder, dpup, dpdown, dpleft, dpright) or lefttrigger/righttrigger
//   binding: mouse:left|right  key:[Alt+|Ctrl+|Shift+]<SDL key name>  hold:Shift|Ctrl|Alt  wheel:up|down
//            layer:rb  none
// Sticks: left stick = arrow keys, right stick = pointer (slower while RB is held).
#pragma once
#include <SDL.h>
#include <string>

namespace ja2n_pad {
enum Kind { NONE, MOUSE, KEY, HOLD, WHEEL, LAYER, COOP_HANDOVER };  // COOP_HANDOVER: "coop:handover" (CO-7)
struct Binding { Kind kind = NONE; int code = 0; int mods = 0; }; // MOUSE: SDL_BUTTON_*; KEY/HOLD: SDL_Keycode; WHEEL: +1/-1
enum { MOD_SHIFT = 1, MOD_CTRL = 2, MOD_ALT = 4 };
enum { IN_LT = SDL_CONTROLLER_BUTTON_MAX, IN_RT, IN_COUNT };
struct Map { Binding base[IN_COUNT], rb[IN_COUNT]; };

const char *default_map_text();
// Parses mapping text over *m (unknown lines are reported in *err and skipped). Returns the number of bindings set.
int parse_map(const char *text, Map *m, std::string *err);
std::string format_map(const Map &m); // inverse of parse_map (for the mapper and the unit test)
bool parse_binding(const std::string &s, Binding *b);
std::string format_binding(const Binding &b);

// controls.ini (profile dir) is an INI with an optional [default] section and one [<GUID>] section per
// controller. load_controls resets *m, seeds the built-in defaults, then layers the [default] section and
// finally the [guid] section (nullptr/empty guid = just [default]); bad lines go to *err and are skipped.
// Returns the number of user bindings applied from ini_text (0 = pure built-in/default fallback).
int load_controls(const char *ini_text, const char *guid, Map *m, std::string *err,
                  const char *player_profile = nullptr);
// Returns new ini text with the section for `guid` (nullptr/empty = [default]) replaced by format_map(m).
// Other sections and comments (including comments inside the target section) are preserved; a missing
// section is appended.
std::string save_controls(const char *ini_text, const char *guid, const Map &m);
// Writes `data` to `path` atomically (temp file + rename), never truncating the live file on error.
// Returns false if the file could not be fully written and renamed into place.
bool write_file_atomic(const std::string &path, const std::string &data);
}

// Called by sdl_win.cpp
bool ja2n_input_enabled(const char *cls);      // [Native] input= in Ja2.ini (pad,touch,mouse,keyboard; default all)
bool ja2n_pad_rumble_enabled();               // [Native] rumble= (default on), overridden by JA2N_RUMBLE
void ja2n_pad_set_focused(bool focused);
void ja2n_pad_rumble(int low_pct, int high_pct, unsigned int duration_ms, int target_player = 0);
void ja2n_pad_init();                          // SDL_INIT_GAMECONTROLLER when "pad" is enabled; loads controls.ini
bool ja2n_pad_event(const SDL_Event &e);       // true if consumed
void ja2n_pad_update(int cur_x, int cur_y, int w, int h); // per pump: stick -> pointer/arrow keys
// Reset the live maps (shared + every connected pad) to the built-in defaults,
// or persist the live map of the connected controller with that GUID (else the shared map) to controls.ini
// under that GUID (nullptr/empty = the [default] section). Returns false if the file can't be written.
void ja2n_pad_reset_default();
bool ja2n_pad_save(const char *guid);
// Handle editor shortcuts on key-down while its options panel is open.
void ja2n_pad_mapper_key(const SDL_KeyboardEvent &key);
void ja2n_pad_mapper_click(int x, int y, bool down);
// Local co-op gate (BACKLOG CO-7, docs/plan/coop.md section 7): off by default; [Native] coop=1 in Ja2.ini or
// JA2N_COOP=1. Off = pad input exactly as before. On: an unbound pad's first press joins it (ja2n::coop::Arbiter);
// with >= 2 connected players only the holder's buttons/triggers/sticks pass (releases always pass, so nothing
// sticks); a locked-out press is dropped, logged and answered with a badge flash + blip (CO-10, sdl_win.cpp). Keyboard/mouse/touch are shared.
bool ja2n_coop_enabled();
int ja2n_coop_holder();                       // current holder player id (1..6)
int ja2n_coop_handover();                     // cycle to the next connected player; returns the new holder
void ja2n_coop_dialog(int open);              // MessageBoxScreen.cpp: a message box opened/closed (dialog ownership)
void ja2n_coop_modal(int source, int open);   // another modal UI (Arbiter::DialogSource, 1 = sector-exit menu) opened/closed
// Test hook: JA2N_VPAD=<n> attaches n (1..6) SDL virtual game controllers; JA2N_INPUT pad:/axis: actions drive
// them (optional 3rd field = pad number, default 1).
int ja2n_vpad_button(const char *name);       // SDL button index or -1
int ja2n_vpad_axis(const char *name);         // SDL axis index or -1
void ja2n_vpad_set(bool axis, int index, int value, int pad = 1);
