// Unit test for the controller cheat sheet and virtual keyboard. Own code.
#include "pad_overlay.h"

#include <SDL.h>
#include <cstdio>
#include <vector>
#include <string>

using namespace ja2n::pad_overlay;

static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

static void check_cell(const OverlayController &overlay, int row, int col, const char *label) {
  CHECK(overlay.vkb_row() == row && overlay.vkb_col() == col);
  CHECK(std::string(overlay.vkb_selected_label()) == label);
}

static void tap(OverlayController &overlay, SDL_GameControllerButton button, int count = 1) {
  for (int i = 0; i < count; ++i) {
    CHECK(overlay.handle_vkb_button(button, true, 100));
    // Submit and cancel can close the keyboard on button down.
    if (overlay.vkb_open()) CHECK(overlay.handle_vkb_button(button, false, 100));
  }
}

static void keyboard() {
  using Button = SDL_GameControllerButton;
  constexpr Button up = SDL_CONTROLLER_BUTTON_DPAD_UP, down = SDL_CONTROLLER_BUTTON_DPAD_DOWN;
  constexpr Button left = SDL_CONTROLLER_BUTTON_DPAD_LEFT, right = SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
  constexpr Button activate = SDL_CONTROLLER_BUTTON_A;

  std::vector<EmittedEvent> events;
  OverlayController overlay;
  overlay.set_emitter([](const EmittedEvent &event, void *ctx) {
    static_cast<std::vector<EmittedEvent> *>(ctx)->push_back(event);
  }, &events);

  auto expect_event = [&](EmittedEvent::Kind kind, char ch = 0) {
    CHECK(events.size() == 1 && events[0].kind == kind && events[0].ch == ch);
    events.clear();
  };
  auto type_cell = [&](int row, int col, const char *label, char ch) {
    check_cell(overlay, row, col, label);
    tap(overlay, activate);
    expect_event(EmittedEvent::CHAR_TAP, ch);
  };

  CHECK(!overlay.visible() && !overlay.cheat_visible() && !overlay.vkb_open());
  overlay.open_vkb(100);
  CHECK(overlay.visible() && overlay.vkb_open() && overlay.vkb_shift());
  check_cell(overlay, 0, 0, "1");
  tap(overlay, up);
  check_cell(overlay, 3, 0, "SHF");
  tap(overlay, left);
  check_cell(overlay, 3, 10, "ESC");
  tap(overlay, right);
  check_cell(overlay, 3, 0, "SHF");
  tap(overlay, down);
  check_cell(overlay, 0, 0, "1");

  tap(overlay, down);
  type_cell(1, 0, "Q", 'Q');
  tap(overlay, SDL_CONTROLLER_BUTTON_Y);
  CHECK(!overlay.vkb_shift());
  type_cell(1, 0, "q", 'q');
  tap(overlay, down, 2);
  check_cell(overlay, 3, 0, "SHF");
  tap(overlay, activate);
  CHECK(overlay.vkb_shift() && events.empty());

  tap(overlay, left, 3);
  type_cell(3, 8, "SPC", ' ');
  tap(overlay, right);
  tap(overlay, up);
  type_cell(2, 9, "_", '_');
  tap(overlay, right);
  type_cell(2, 10, ".", '.');
  tap(overlay, up);
  type_cell(1, 10, "-", '-');
  tap(overlay, up);
  check_cell(overlay, 0, 10, "BS");
  tap(overlay, right);
  int col = 0;
  for (char digit : std::string("1234567890")) {
    const char label[] = {digit, '\0'};
    type_cell(0, col, label, digit);
    tap(overlay, right);
    ++col;
  }

  tap(overlay, SDL_CONTROLLER_BUTTON_X);
  expect_event(EmittedEvent::BACKSPACE_KEY);
  check_cell(overlay, 0, 10, "BS");
  tap(overlay, activate);
  expect_event(EmittedEvent::BACKSPACE_KEY);
  tap(overlay, up);
  tap(overlay, left);
  check_cell(overlay, 3, 9, "OK");
  tap(overlay, activate);
  expect_event(EmittedEvent::RETURN_KEY);
  CHECK(!overlay.visible() && !overlay.vkb_open());

  overlay.toggle_vkb(100);
  CHECK(overlay.vkb_open() && overlay.vkb_shift());
  check_cell(overlay, 0, 0, "1");
  tap(overlay, SDL_CONTROLLER_BUTTON_START);
  expect_event(EmittedEvent::RETURN_KEY);
  CHECK(!overlay.vkb_open());

  overlay.open_vkb(100);
  tap(overlay, SDL_CONTROLLER_BUTTON_B);
  CHECK(!overlay.vkb_open() && events.empty());

  overlay.open_vkb(100);
  tap(overlay, up);
  tap(overlay, left);
  check_cell(overlay, 3, 10, "ESC");
  tap(overlay, activate);
  expect_event(EmittedEvent::ESCAPE_KEY);
  CHECK(!overlay.vkb_open() && events.empty());

  overlay.toggle_vkb(100);
  CHECK(overlay.vkb_open());
  overlay.toggle_vkb(100);
  CHECK(!overlay.vkb_open() && events.empty());
}

static void navigation_repeat() {
  OverlayController overlay;
  constexpr uint32_t t = 100;
  constexpr auto right = SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
  overlay.open_vkb(t);
  CHECK(overlay.handle_vkb_button(right, true, t));
  check_cell(overlay, 0, 1, "2");
  overlay.tick_vkb(t + 239);
  check_cell(overlay, 0, 1, "2");
  overlay.tick_vkb(t + 240);
  check_cell(overlay, 0, 2, "3");
  overlay.tick_vkb(t + 350);
  check_cell(overlay, 0, 3, "4");
  CHECK(overlay.handle_vkb_button(right, false, t + 351));
  overlay.tick_vkb(t + 500);
  check_cell(overlay, 0, 3, "4");

  constexpr uint32_t stick_time = t + 600;
  overlay.handle_vkb_stick(1, 0, stick_time);
  check_cell(overlay, 0, 4, "5");
  overlay.handle_vkb_stick(0, 0, stick_time + 1);
  overlay.tick_vkb(stick_time + 350);
  check_cell(overlay, 0, 4, "5");

  constexpr uint32_t disconnect_time = t + 1000;
  CHECK(overlay.handle_vkb_button(right, true, disconnect_time));
  check_cell(overlay, 0, 5, "6");
  overlay.clear_vkb_navigation();
  overlay.tick_vkb(disconnect_time + 1000);
  CHECK(overlay.vkb_col() == 5);

  constexpr uint32_t stick_disconnect_time = disconnect_time + 1100;
  overlay.handle_vkb_stick(1, 0, stick_disconnect_time);
  check_cell(overlay, 0, 6, "7");
  overlay.clear_vkb_navigation();
  overlay.tick_vkb(stick_disconnect_time + 1000);
  CHECK(overlay.vkb_col() == 6);

  // Overlapping held D-pad directions resume on release.
  constexpr auto left = SDL_CONTROLLER_BUTTON_DPAD_LEFT;
  constexpr uint32_t stack_time = stick_disconnect_time + 2200;
  CHECK(overlay.handle_vkb_button(right, true, stack_time));
  check_cell(overlay, 0, 7, "8");
  CHECK(overlay.handle_vkb_button(left, true, stack_time + 40));
  check_cell(overlay, 0, 6, "7");
  overlay.tick_vkb(stack_time + 280);
  check_cell(overlay, 0, 5, "6");
  CHECK(overlay.handle_vkb_button(left, false, stack_time + 290));
  overlay.tick_vkb(stack_time + 530);
  check_cell(overlay, 0, 6, "7");
  CHECK(overlay.handle_vkb_button(right, false, stack_time + 540));
  overlay.tick_vkb(stack_time + 900);
  check_cell(overlay, 0, 6, "7");
}

static void multi_pad_navigation() {
  OverlayController overlay;
  constexpr auto right = SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
  constexpr auto left = SDL_CONTROLLER_BUTTON_DPAD_LEFT;
  constexpr uint32_t t = 1000;
  overlay.open_vkb(t);
  CHECK(overlay.handle_vkb_button(right, true, t, 1));
  CHECK(overlay.handle_vkb_button(left, true, t + 40, 2));
  check_cell(overlay, 0, 0, "1");
  overlay.release_vkb_pad(1, t + 60);
  CHECK(overlay.handle_vkb_button(left, false, t + 100, 2));
  overlay.tick_vkb(t + 1000);
  check_cell(overlay, 0, 0, "1");

  constexpr uint32_t same_direction = t + 2000;
  CHECK(overlay.handle_vkb_button(right, true, same_direction, 1));
  CHECK(overlay.handle_vkb_button(right, true, same_direction + 40, 2));
  check_cell(overlay, 0, 2, "3");
  overlay.release_vkb_pad(1, same_direction + 60);
  overlay.tick_vkb(same_direction + 280);
  check_cell(overlay, 0, 3, "4");
  overlay.tick_vkb(same_direction + 390);
  check_cell(overlay, 0, 4, "5");
  CHECK(overlay.handle_vkb_button(right, false, same_direction + 400, 2));
  overlay.tick_vkb(same_direction + 1000);
  check_cell(overlay, 0, 4, "5");
}

static void hold_back() {
  OverlayController overlay;
  HoldBackState back;
  bool emit_quick_tap = false;

  back.on_back(true, 0, 100, overlay, emit_quick_tap);
  back.tick(250, overlay);
  CHECK(!overlay.cheat_visible());
  back.on_back(false, 0, 250, overlay, emit_quick_tap);
  CHECK(emit_quick_tap && !overlay.cheat_visible());

  back.on_back(true, 0, 500, overlay, emit_quick_tap);
  back.tick(800, overlay);
  CHECK(overlay.cheat_visible());
  back.on_back(false, 0, 900, overlay, emit_quick_tap);
  CHECK(!emit_quick_tap && !overlay.cheat_visible());
}

static void check_render(OverlayController &overlay, int lw, int lh) {
  int w = 0, h = 0, x = 0, y = 0;
  const uint32_t *pixels = overlay.render_argb(lw, lh, &w, &h, &x, &y);
  CHECK(pixels != nullptr);
  CHECK(w > 0 && h > 0 && w <= lw && h <= lh);
  CHECK(x >= 0 && y >= 0 && x + w <= lw && y + h <= lh);
  if (!pixels || w <= 0 || h <= 0 || w > lw || h > lh) return;

  constexpr uint32_t gold = 0xFFD4A84F, ink = 0xFFF0EAE0, panel = 0xEE14181E;
  CHECK(pixels[0] == gold && pixels[w * h - 1] == gold);
  bool has_ink = false, has_panel = false;
  for (int i = 0; i < w * h; ++i) {
    has_ink |= pixels[i] == ink;
    has_panel |= pixels[i] == panel;
  }
  CHECK(has_ink && has_panel);
}

static void rendering() {
  OverlayController overlay;
  overlay.set_bindings({{"A", "Confirm", "Interact"}, {"rightshoulder", "Layer RB", "Cycle"}});
  overlay.set_coop(true, 2);

  auto has_color = [](const uint32_t *pixels, int w, int x0, int y0, int x1, int y1, uint32_t color) {
    for (int y = y0; y < y1; ++y)
      for (int x = x0; x < x1; ++x)
        if (pixels[y * w + x] == color) return true;
    return false;
  };

  overlay.open_vkb(100);
  check_render(overlay, 640, 480);
  {
    int w = 0, h = 0, x = 0, y = 0;
    const uint32_t *pixels = overlay.render_argb(640, 480, &w, &h, &x, &y);
    CHECK(w == 508 && h == 196);
    CHECK(pixels && has_color(pixels, w, 14, h - 24, 300, h - 16, 0xFFB7BFCB));
  }
  check_render(overlay, 320, 240);

  overlay.close_vkb();
  overlay.show_cheat(200);
  check_render(overlay, 640, 480);
  {
    int w = 0, h = 0, x = 0, y = 0;
    const uint32_t *pixels = overlay.render_argb(640, 480, &w, &h, &x, &y);
    CHECK(w == 560 && h == 320);
    // Two bindings occupy one row in each column; rightshoulder is labelled RB.
    CHECK(pixels && has_color(pixels, w, 284, 40, 300, 48, 0xFFD4A84F));
  }
  check_render(overlay, 320, 240);
}

static std::vector<uint32_t> snapshot(OverlayController &overlay, int expected_w, int expected_h) {
  int w = 0, h = 0, x = 0, y = 0;
  const uint32_t *pixels = overlay.render_argb(640, 480, &w, &h, &x, &y);
  CHECK(pixels && w == expected_w && h == expected_h);
  return pixels ? std::vector<uint32_t>(pixels, pixels + w * h) : std::vector<uint32_t>();
}

// Compare every foreground pixel, including the final character, against plain
// text rendered in an action cell. This keeps the checks independent of font data.
static void check_text(const std::vector<uint32_t> &pixels, int w, int x, int y,
                       const std::string &text, uint32_t color) {
  CHECK(x + static_cast<int>(text.size()) * 8 <= w - 2);
  if (pixels.empty()) return;
  for (size_t offset = 0; offset < text.size(); offset += 16) {
    const std::string chunk = text.substr(offset, 16);
    OverlayController reference;
    reference.set_bindings({{"", chunk, "key:Q"}});
    reference.show_cheat(0);
    const auto expected = snapshot(reference, 560, 320);
    for (int row = 0; row < 8; ++row)
      for (size_t col = 0; col < chunk.size() * 8; ++col)
        CHECK((pixels[(y + row) * w + x + offset * 8 + col] == color) ==
              (expected[(40 + row) * 560 + 124 + col] == 0xFFF0EAE0));
  }
}

static void glyphs_and_actions() {
  static const struct { const char *input, *labels[3]; } buttons[] = {
    {"a", {"A", "Cross", "B"}}, {"b", {"B", "Circle", "A"}},
    {"x", {"X", "Square", "Y"}}, {"y", {"Y", "Triangle", "X"}},
    {"leftshoulder", {"LB", "L1", "L"}}, {"rightshoulder", {"RB", "R1", "R"}},
    {"lefttrigger", {"LT", "L2", "ZL"}}, {"righttrigger", {"RT", "R2", "ZR"}},
    {"leftstick", {"L3", "L3", "L3"}}, {"rightstick", {"R3", "R3", "R3"}},
    {"back", {"Back", "Share", "-"}}, {"start", {"Start", "Options", "+"}},
    {"guide", {"Guide", "PS", "Home"}}, {"dpup", {"D-Up", "D-Up", "D-Up"}},
    {"dpdown", {"D-Down", "D-Down", "D-Down"}}, {"dpleft", {"D-Left", "D-Left", "D-Left"}},
    {"dpright", {"D-Right", "D-Right", "D-Right"}}, {"misc1", {"Capture", "Capture", "Capture"}},
    {"paddle1", {"P1", "P1", "P1"}}, {"paddle2", {"P2", "P2", "P2"}},
    {"paddle3", {"P3", "P3", "P3"}}, {"paddle4", {"P4", "P4", "P4"}},
    {"touchpad", {"Touchpad", "Touchpad", "Touchpad"}}, {"custom", {"custom", "custom", "custom"}},
  };
  static const struct { const char *action, *label; } actions[] = {
    {"mouse:left", "Left Click"}, {"mouse:right", "Right Click"},
    {"wheel:up", "Scroll Up"}, {"wheel:down", "Scroll Down"}, {"hold:Ctrl", "Hold Ctrl"},
    {"coop:handover", "Co-op Handover"}, {"key:Return", "Enter"}, {"key:Escape", "Esc"},
    {"key:PageUp", "PgUp"}, {"key:PageDown", "PgDn"}, {"key:Ctrl+S", "Ctrl+S"},
    {"none", "none"}, {"", ""}, {"custom", "custom"},
  };
  const char *prefixes[] = {"RB: ", "R1: ", "R: "};
  const char *layers[] = {"Hold RB Layer", "Hold R1 Layer", "Hold R Layer"};
  const char *cheat_footers[] = {
    "HOLD Back:CHEAT SHEET  L3+R3:KEYBOARD  Guide/RB+Start:CO-OP",
    "HOLD Share:CHEAT SHEET  L3+R3:KEYBOARD  PS/R1+Options:CO-OP",
    "HOLD -:CHEAT SHEET  L3+R3:KEYBOARD  Home/R & +:CO-OP",
  };
  const char *vkb_footers[][2] = {
    {"D-PAD/STICK:MOVE  A:TYPE  X:BS", "Y:SHIFT  Start:OK  B:CLOSE"},
    {"D-PAD/STICK:MOVE  Cross:TYPE  Square:BS", "Triangle:SHIFT  Options:OK  Circle:CLOSE"},
    {"D-PAD/STICK:MOVE  B:TYPE  Y:BS", "X:SHIFT  +:OK  A:CLOSE"},
  };
  OverlayController overlay;
  CHECK(overlay.glyph_style() == GLYPH_XBOX);
  for (GlyphStyle style : {GLYPH_XBOX, GLYPH_PLAYSTATION, GLYPH_NINTENDO}) {
    unsigned generation = overlay.generation();
    const bool changed = overlay.glyph_style() != style;
    overlay.set_glyph_style(style);
    CHECK(overlay.glyph_style() == style);
    CHECK(overlay.generation() == generation + (changed ? 1 : 0));
    generation = overlay.generation();
    overlay.set_glyph_style(style);
    CHECK(overlay.generation() == generation);
    overlay.show_cheat(0);
    for (const auto &button : buttons) {
      overlay.set_bindings({{button.input, "key:Return", "layer:rb"}});
      const auto pixels = snapshot(overlay, 560, 320);
      check_text(pixels, 560, 12, 40, button.labels[style], 0xFFD4A84F);
      check_text(pixels, 560, 124, 48, std::string(prefixes[style]) + layers[style], 0xFFB7BFCB);
    }
    for (const auto &action : actions) {
      overlay.set_bindings({{"a", action.action, "key:Q"}});
      check_text(snapshot(overlay, 560, 320), 560, 124, 40, action.label, 0xFFF0EAE0);
      overlay.set_bindings({{"a", "key:Q", action.action}});
      check_text(snapshot(overlay, 560, 320), 560, 124, 48,
                 std::string(prefixes[style]) + action.label, 0xFFB7BFCB);
    }
    overlay.set_bindings({{"a", "layer:rb", "none"}});
    auto pixels = snapshot(overlay, 560, 320);
    check_text(pixels, 560, 124, 40, layers[style], 0xFFF0EAE0);
    check_text(pixels, 560, 12, 300, cheat_footers[style], 0xFFB7BFCB);
    overlay.open_vkb(0);
    pixels = snapshot(overlay, 508, 196);
    check_text(pixels, 508, 14, 172, vkb_footers[style][0], 0xFFB7BFCB);
    check_text(pixels, 508, 14, 184, vkb_footers[style][1], 0xFFB7BFCB);
    overlay.close_vkb();
  }
}

static void unbound_rows() {
  OverlayController overlay;
  overlay.show_cheat(0);
  const auto empty = snapshot(overlay, 560, 320);
  std::vector<BindingSummary> bindings = {
    {"a", "none", "none"}, {"b", "", ""}, {"x", "none", ""}, {"y", "", "none"},
  };
  overlay.set_bindings(bindings);
  CHECK(snapshot(overlay, 560, 320) == empty);
  const std::vector<BindingSummary> bound = {
    {"a", "key:Return", "none"}, {"b", "", "mouse:left"},
    {"x", "none", "key:Q"}, {"y", "key:Escape", ""},
  };
  overlay.set_bindings(bound);
  const auto expected = snapshot(overlay, 560, 320);
  // Filtering must happen before the row limit and column layout are applied.
  bindings.insert(bindings.end(), 36, {"guide", "none", "none"});
  for (const auto &binding : bound) {
    bindings.push_back(binding);
    bindings.push_back({"back", "", "none"});
  }
  overlay.set_bindings(bindings);
  CHECK(snapshot(overlay, 560, 320) == expected);
}

static void toasts() {
  OverlayController overlay;
  CHECK(!overlay.toast_active());
  unsigned generation = overlay.generation();
  overlay.tick_toast(0);
  CHECK(overlay.generation() == generation);
  overlay.show_toast("PAD READY", 100);
  CHECK(overlay.toast_active() && overlay.visible() && !overlay.vkb_open() && !overlay.cheat_visible());
  CHECK(overlay.generation() == ++generation);
  CHECK(!overlay.handle_vkb_button(SDL_CONTROLLER_BUTTON_A, true, 100));
  int w = 0, h = 0, x = 0, y = 0;
  CHECK(overlay.render_argb(640, 480, &w, &h, &x, &y));
  CHECK(w == 96 && h == 26 && x == (640 - w) / 2 && y == 14);
  const auto pixels = snapshot(overlay, 96, 26);
  CHECK(pixels.front() == 0xFFD4A84F && pixels.back() == 0xFFD4A84F);
  check_text(pixels, 96, 12, 9, "PAD READY", 0xFFF0EAE0);
  check_render(overlay, 32, 20);
  overlay.tick_toast(1899);
  CHECK(overlay.toast_active() && overlay.generation() == generation);
  overlay.tick_toast(1900);
  CHECK(!overlay.toast_active() && !overlay.visible() && overlay.generation() == ++generation);
  CHECK(!overlay.render_argb(640, 480, &w, &h, &x, &y));
  CHECK(w == 0 && h == 0 && x == 0 && y == 0);
  overlay.tick_toast(1901);
  CHECK(overlay.generation() == generation);

  overlay.show_toast("OLD", 0xfffffff0u, 32);
  generation = overlay.generation();
  overlay.tick_toast(0xffffffffu);
  overlay.tick_toast(15);
  CHECK(overlay.toast_active() && overlay.generation() == generation);
  overlay.tick_toast(16);
  CHECK(!overlay.toast_active() && overlay.generation() == generation + 1);
  overlay.show_toast("OLD", 20, 10);
  generation = overlay.generation();
  overlay.show_toast("NEW", 25, 100);
  CHECK(overlay.generation() == generation + 1);
  overlay.tick_toast(30);
  CHECK(overlay.toast_active());
  check_text(snapshot(overlay, 48, 26), 48, 12, 9, "NEW", 0xFFF0EAE0);

  overlay.show_cheat(30);
  const auto cheat = snapshot(overlay, 560, 320);
  overlay.open_vkb(40);
  const auto keyboard_pixels = snapshot(overlay, 508, 196);
  overlay.tick_toast(125);
  CHECK(!overlay.toast_active() && overlay.vkb_open() && overlay.visible());
  CHECK(snapshot(overlay, 508, 196) == keyboard_pixels);
  overlay.close_vkb();
  overlay.show_cheat(130);
  CHECK(snapshot(overlay, 560, 320) == cheat);
  overlay.show_toast("HIDDEN", 130, 0);
  generation = overlay.generation();
  overlay.tick_toast(130);
  CHECK(overlay.generation() == generation + 1 && !overlay.toast_active() && overlay.cheat_visible());
  overlay.hide_cheat();
  CHECK(!overlay.visible());

  ja2n_pad_overlay_toast("HUD READY");
  auto &global = ja2n_pad_overlay_controller();
  CHECK(global.toast_active() && !ja2n_pad_vkb_active());
  global.tick_toast(SDL_GetTicks() + 1800);
  CHECK(!global.toast_active());
}

static void check_sdl_events(EmittedEvent emitted, SDL_Keycode key, bool shifted = false) {
  ja2n_pad_overlay_push_sdl_event(emitted, nullptr);
  auto expect_key = [](Uint32 type, SDL_Keycode sym, SDL_Keymod mod) {
    SDL_Event event{};
    CHECK(SDL_PollEvent(&event) == 1 && event.type == type &&
          event.key.keysym.sym == sym && event.key.keysym.mod == mod);
  };

  const SDL_Keymod mod = shifted ? KMOD_LSHIFT : KMOD_NONE;
  if (shifted) expect_key(SDL_KEYDOWN, SDLK_LSHIFT, mod);
  expect_key(SDL_KEYDOWN, key, mod);
  if (emitted.kind == EmittedEvent::CHAR_TAP) {
    SDL_Event event{};
    CHECK(SDL_PollEvent(&event) == 1 && event.type == SDL_TEXTINPUT &&
          event.text.text[0] == emitted.ch && event.text.text[1] == '\0');
  }
  expect_key(SDL_KEYUP, key, mod);
  if (shifted) expect_key(SDL_KEYUP, SDLK_LSHIFT, KMOD_NONE);
  SDL_Event extra{};
  CHECK(SDL_PollEvent(&extra) == 0);
}

static void sdl_emitter() {
  const int result = SDL_Init(SDL_INIT_EVENTS);
  CHECK(result == 0);
  if (result == 0) {
    check_sdl_events({EmittedEvent::CHAR_TAP, 'A'}, SDLK_a, true);
    check_sdl_events({EmittedEvent::CHAR_TAP, '_'}, SDLK_MINUS, true);
    check_sdl_events({EmittedEvent::BACKSPACE_KEY}, SDLK_BACKSPACE);
    check_sdl_events({EmittedEvent::RETURN_KEY}, SDLK_RETURN);
    check_sdl_events({EmittedEvent::ESCAPE_KEY}, SDLK_ESCAPE);
  }
  SDL_Quit();
}

int main() {
  keyboard();
  navigation_repeat();
  multi_pad_navigation();
  hold_back();
  rendering();
  glyphs_and_actions();
  unbound_rows();
  toasts();
  sdl_emitter();
  return fails ? 1 : 0;
}
