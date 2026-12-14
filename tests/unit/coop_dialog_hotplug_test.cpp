// CO-7a/CO-9a: SDL hotplug and turn gating with headless tactical and dialog fixtures.
#include "Types.h"
#include "Overhead.h"
#include "screenids.h"
#include "coop.h"
#include "pad.h"
#include "pad_mapper.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

ja2n::coop::Arbiter *ja2n_coop_arbiter(); // pad.cpp, also used by the game glue
int ja2n_coop_take_pending_select();
void ja2n_coop_merc_selected(int profile);

static std::vector<int> g_toasts;
void ja2n_coop_toast(int holder) { g_toasts.push_back(holder); }

// Engine state read by the production ja2n_coop_ai_turn() in coop_game.cpp.
UINT32 guiCurrentScreen = GAME_SCREEN;
TacticalStatusType gTacticalStatus{};
UINT8 gbPlayerNum = OUR_TEAM;

namespace {
void check(bool ok, const char *message) {
  if (ok) return;
  std::fprintf(stderr, "FAIL: %s\n", message);
  std::exit(EXIT_FAILURE);
}

void check_sdl(bool ok, const char *operation) {
  if (ok) return;
  std::fprintf(stderr, "FAIL: %s: %s\n", operation, SDL_GetError());
  std::exit(EXIT_FAILURE);
}

struct VirtualPad {
  int index;
  SDL_Joystick *joystick;
  SDL_JoystickID id;
};

VirtualPad attach() {
  const int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,
                                             SDL_CONTROLLER_AXIS_MAX, SDL_CONTROLLER_BUTTON_MAX, 0);
  check_sdl(index >= 0, "attach virtual controller");
  SDL_Joystick *joystick = SDL_JoystickOpen(index);
  check_sdl(joystick != nullptr, "open virtual controller");
  const SDL_JoystickID id = SDL_JoystickInstanceID(joystick);
  check_sdl(id >= 0, "get virtual controller instance ID");
  return {index, joystick, id};
}

void detach(const VirtualPad &pad) {
  int found = -1;
  for (int i = 0; i < SDL_NumJoysticks(); ++i)
    if (SDL_JoystickGetDeviceInstanceID(i) == pad.id) { found = i; break; }
  check(found >= 0, "find attached virtual controller by instance ID");
  check_sdl(SDL_JoystickDetachVirtual(found) == 0, "detach virtual controller");
}

void pump(std::vector<SDL_KeyboardEvent> &keys) {
  // A pad event can enqueue a key event behind SDL's end-of-poll sentinel.
  for (int pass = 0; pass < 2; ++pass) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) keys.push_back(event.key);
      else ja2n_pad_event(event);
    }
  }
}

std::vector<SDL_KeyboardEvent> press(const VirtualPad &pad, SDL_GameControllerButton button) {
  std::vector<SDL_KeyboardEvent> keys;
  check_sdl(SDL_JoystickSetVirtualButton(pad.joystick, button, SDL_PRESSED) == 0, "press virtual button");
  pump(keys);
  check_sdl(SDL_JoystickSetVirtualButton(pad.joystick, button, SDL_RELEASED) == 0, "release virtual button");
  pump(keys);
  return keys;
}

bool key_tap(const std::vector<SDL_KeyboardEvent> &keys, SDL_Keycode key) {
  return keys.size() == 2 && keys[0].type == SDL_KEYDOWN && keys[0].keysym.sym == key &&
         keys[1].type == SDL_KEYUP && keys[1].keysym.sym == key;
}
} // namespace

int main() {
  gTacticalStatus.uiFlags = TURNBASED | INCOMBAT;
  gTacticalStatus.ubCurrentTeam = gbPlayerNum;
  SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
  SDL_setenv("JA2N_COOP", "1", 1);
  SDL_setenv("JA2N_VPAD", "0", 1);
  SDL_SetHintWithPriority(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1", SDL_HINT_OVERRIDE);
  check_sdl(SDL_Init(SDL_INIT_VIDEO) == 0, "initialize SDL dummy video");
  ja2n_pad_init();

  const VirtualPad first = attach();
  const VirtualPad second = attach();
  std::vector<SDL_KeyboardEvent> keys;
  pump(keys);
  check(keys.empty(), "connecting pads must not produce key input");
  ja2n_pad_reset_default();
  check(key_tap(press(first, SDL_CONTROLLER_BUTTON_DPAD_UP), SDLK_PAGEUP),
        "P1 must be able to send gameplay input on the player turn");
  check(press(second, SDL_CONTROLLER_BUTTON_DPAD_UP).empty(), "P2's joining press must not send gameplay input");
  const auto *arbiter = ja2n_coop_arbiter();
  check(arbiter && arbiter->connected() == 2 && arbiter->player_of(first.id) == 1 &&
        arbiter->player_of(second.id) == 2 && ja2n_coop_holder() == 1,
        "both players must join and P1 must hold control");

  gTacticalStatus.ubCurrentTeam = ENEMY_TEAM;
  check(press(first, SDL_CONTROLLER_BUTTON_DPAD_UP).empty(), "the enemy turn must block P1's gameplay input");
  check(press(second, SDL_CONTROLLER_BUTTON_DPAD_UP).empty(), "the enemy turn must block P2's gameplay input");
  check(arbiter->ai_turn(), "pad dispatch must pick up the tactical enemy turn");

  // Keep GAME_SCREEN active to exercise the dialog exception to the enemy-turn gate.
  ja2n_coop_dialog(1);
  check(press(second, SDL_CONTROLLER_BUTTON_B).empty(), "the enemy-turn dialog must block P2's Escape");
  check(key_tap(press(first, SDL_CONTROLLER_BUTTON_B), SDLK_ESCAPE),
        "P1 must be able to dismiss the dialog during the enemy turn");
  ja2n_coop_dialog(0);
  check(press(first, SDL_CONTROLLER_BUTTON_DPAD_UP).empty(), "closing the dialog must restore the enemy-turn lock");

  gTacticalStatus.ubCurrentTeam = gbPlayerNum;
  check(key_tap(press(first, SDL_CONTROLLER_BUTTON_DPAD_UP), SDLK_PAGEUP),
        "the player turn must restore P1's gameplay input");
  check(press(second, SDL_CONTROLLER_BUTTON_DPAD_UP).empty(), "P2 must still be locked out on P1's turn");
  check(!arbiter->ai_turn() && ja2n_coop_holder() == 1, "the player turn must clear the lock and preserve the holder");

  ja2n_coop_dialog(1);
  check(press(second, SDL_CONTROLLER_BUTTON_B).empty(), "P2 must be locked out of P1's dialog");
  detach(first);
  pump(keys);
  check(keys.empty(), "unplugging P1 must not produce key input");
  check(arbiter->dialog() && arbiter->connected() == 1 && arbiter->player_of(first.id) == 0 &&
        arbiter->player_of(second.id) == 2 && ja2n_coop_holder() == 2,
        "unplugging P1 must transfer the open dialog to P2");

  // The fixture dismisses the box on Escape, as the game's Yes/No message box does.
  check(key_tap(press(second, SDL_CONTROLLER_BUTTON_B), SDLK_ESCAPE), "P2 must be able to dismiss the dialog");
  ja2n_coop_dialog(0);
  check(!arbiter->dialog() && ja2n_coop_holder() == 2, "P2 must retain control after the dialog closes");
  check(key_tap(press(second, SDL_CONTROLLER_BUTTON_DPAD_UP), SDLK_PAGEUP),
        "P2 must still be able to send gameplay input");

  // Zero-config built-in co-op hand-over (BUG #1, #2, #3): Guide and RB+Start cycle holder,
  // fire toast, and queue tactical selection of the new holder's merc.
  // Virtual controllers share a GUID. Reconnecting pads confirm their slot before they can emit input.
  const VirtualPad third = attach();
  pump(keys);
  check(press(third, SDL_CONTROLLER_BUTTON_DPAD_UP).empty() && !arbiter->player_of(third.id),
        "unconfirmed P1 must not emit gameplay input or take a slot");
  ja2n_pad_mapper_open(0, 0);
  check(press(third, SDL_CONTROLLER_BUTTON_A).empty(), "the first press identifies the device");
  Ja2nPadMapperView view;
  check(ja2n_pad_mapper_view(view) && view.reconnect_slots == 1u && view.reconnect_player == 1,
        "PAD must show only P1 as available on the returning controller");
  check(press(second, SDL_CONTROLLER_BUTTON_A).empty() && !arbiter->player_of(third.id),
        "a different controller must not confirm the requested slot");
  check(press(third, SDL_CONTROLLER_BUTTON_A).empty(), "confirmed P1 does not emit a gameplay action");
  ja2n_pad_mapper_close();
  check(ja2n_coop_holder() == 2 && arbiter->player_of(third.id) == 1, "third pad restores P1 while P2 holds");
  ja2n_coop_merc_selected(51); // P2 claims merc 51 while holding
  ja2n_coop_take_pending_select(); // drain any prior pending select
  g_toasts.clear();
  check(press(second, SDL_CONTROLLER_BUTTON_GUIDE).empty(), "default Guide handover must not emit keys");
  check(ja2n_coop_holder() == 1, "Guide must hand control from P2 to P1 without controls.ini");
  check(ja2n_coop_take_pending_select() == 1, "Guide handover must queue pending tactical select for P1");
  check(g_toasts.size() == 1 && g_toasts[0] == 1, "Guide handover must trigger P1 toast");

  check_sdl(SDL_JoystickSetVirtualButton(third.joystick, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_PRESSED) == 0, "hold RB");
  pump(keys);
  check(press(third, SDL_CONTROLLER_BUTTON_START).empty(), "default RB+Start handover must not emit keys");
  check_sdl(SDL_JoystickSetVirtualButton(third.joystick, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_RELEASED) == 0, "release RB");
  pump(keys);
  check(ja2n_coop_holder() == 2, "RB+Start must hand control back to P2 without controls.ini");
  check(ja2n_coop_take_pending_select() == 2, "RB+Start handover must queue pending tactical select for P2");
  check(g_toasts.size() == 2 && g_toasts[1] == 2, "RB+Start handover must trigger P2 toast");

  // Unplugging the active holder P2 must hand over to P1, toast P1, and queue select for P1.
  detach(second);
  pump(keys);
  check(ja2n_coop_holder() == 1, "unplugging P2 must hand control to P1");
  check(ja2n_coop_take_pending_select() == 1, "holder unplug must queue pending tactical select for P1");
  check(g_toasts.size() == 3 && g_toasts[2] == 1, "holder unplug must trigger P1 toast");

  // Selecting merc 54 owned by restored P2 triggers toast on holder change.
  const VirtualPad fourth = attach();
  pump(keys);
  ja2n_pad_mapper_open(0, 0);
  press(fourth, SDL_CONTROLLER_BUTTON_A);
  check(ja2n_pad_mapper_view(view) && view.reconnect_slots == 2u, "only P2 is available");
  press(fourth, SDL_CONTROLLER_BUTTON_A);
  ja2n_pad_mapper_close();
  check(press(fourth, SDL_CONTROLLER_BUTTON_DPAD_UP).empty(), "restored P2 locked out while P1 holds");
  check(arbiter->player_of(fourth.id) == 2 && ja2n_coop_holder() == 1, "fourth pad restores P2 while P1 holds");
  check(press(third, SDL_CONTROLLER_BUTTON_GUIDE).empty(), "P1 -> P2");
  check(ja2n_coop_holder() == 2, "Guide must hand control from P1 to P2");
  ja2n_coop_merc_selected(54); // P2 claims merc 54
  g_toasts.clear();
  ja2n_coop_merc_selected(54); // re-selecting own merc
  check(g_toasts.empty(), "reselecting own merc must not re-toast");
  check(press(fourth, SDL_CONTROLLER_BUTTON_GUIDE).empty(), "P2 -> P1");
  check(ja2n_coop_holder() == 1, "Guide must hand control back to P1");
  ja2n_coop_merc_selected(52); // P1 claims merc 52
  g_toasts.clear();
  ja2n_coop_merc_selected(54); // selecting P2's merc while P1 holds must hand over and toast P2
  check(ja2n_coop_holder() == 2, "selecting another connected player's merc hands over control");
  check(g_toasts.size() == 1 && g_toasts[0] == 2, "merc-select handover must toast new holder (BUG #3)");

  detach(third);
  detach(fourth);
  pump(keys);
  const VirtualPad returning_p1 = attach();
  const VirtualPad returning_p2 = attach();
  pump(keys);
  check(arbiter->connected() == 0, "plugging in identical pads must leave both slots open");
  ja2n_pad_mapper_open(0, 0);
  press(returning_p2, SDL_CONTROLLER_BUTTON_START);
  press(returning_p2, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
  check(ja2n_pad_mapper_view(view) && view.reconnect_slots == 3u && view.reconnect_player == 2,
        "P2 can select their own slot ahead of P1");
  press(returning_p2, SDL_CONTROLLER_BUTTON_A);
  press(returning_p1, SDL_CONTROLLER_BUTTON_A);
  check(ja2n_pad_mapper_view(view) && view.reconnect_slots == 1u && view.reconnect_player == 1,
        "the remaining slot also needs confirmation");
  press(returning_p1, SDL_CONTROLLER_BUTTON_A);
  ja2n_pad_mapper_close();
  check(arbiter->player_of(returning_p1.id) == 1 && arbiter->player_of(returning_p2.id) == 2 &&
        arbiter->owner(52) == 1 && arbiter->owner(54) == 2, "neither reconnect order nor press order swaps merc owners");

  SDL_JoystickClose(first.joystick);
  SDL_JoystickClose(second.joystick);
  SDL_JoystickClose(third.joystick);
  SDL_JoystickClose(fourth.joystick);
  SDL_JoystickClose(returning_p1.joystick);
  SDL_JoystickClose(returning_p2.joystick);
  SDL_Quit();
  return EXIT_SUCCESS;
}
