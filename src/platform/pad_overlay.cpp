// JA2 Native Port: native controller cheat sheet and virtual keyboard. Own code.
#include "pad_overlay.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <utility>

namespace ja2n {
namespace pad_overlay {
namespace {

constexpr int kRows = 4, kCols = 11;
constexpr uint32_t kInitialMs = 240, kRepeatMs = 110, kHoldMs = 300;

constexpr const char *kKeys[kRows][kCols] = {
  {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "BS"},
  {"Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "-"},
  {"A", "S", "D", "F", "G", "H", "J", "K", "L", "_", "."},
  {"SHF", "Z", "X", "C", "V", "B", "N", "M", "SPC", "OK", "ESC"},
};
constexpr const char *kLower[] = {
  "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",
  "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
};

const char *key_label(int row, int col, bool shift) {
  const char *key = kKeys[row][col];
  if (!shift && key[1] == '\0' && key[0] >= 'A' && key[0] <= 'Z')
    return kLower[key[0] - 'A'];
  return key;
}

} // namespace

std::string button_label(const std::string &name, GlyphStyle style) {
  static const struct { const char *name, *xbox, *playstation, *nintendo; } labels[] = {
    {"a", "A", "Cross", "B"}, {"b", "B", "Circle", "A"},
    {"x", "X", "Square", "Y"}, {"y", "Y", "Triangle", "X"},
    {"leftshoulder", "LB", "L1", "L"}, {"rightshoulder", "RB", "R1", "R"},
    {"lefttrigger", "LT", "L2", "ZL"}, {"righttrigger", "RT", "R2", "ZR"},
    {"leftstick", "L3", "L3", "L3"}, {"rightstick", "R3", "R3", "R3"},
    {"back", "Back", "Share", "-"}, {"start", "Start", "Options", "+"},
    {"guide", "Guide", "PS", "Home"}, {"dpup", "D-Up", "D-Up", "D-Up"},
    {"dpdown", "D-Down", "D-Down", "D-Down"}, {"dpleft", "D-Left", "D-Left", "D-Left"},
    {"dpright", "D-Right", "D-Right", "D-Right"}, {"misc1", "Capture", "Capture", "Capture"},
    {"paddle1", "P1", "P1", "P1"}, {"paddle2", "P2", "P2", "P2"},
    {"paddle3", "P3", "P3", "P3"}, {"paddle4", "P4", "P4", "P4"},
    {"touchpad", "Touchpad", "Touchpad", "Touchpad"},
  };
  for (const auto &label : labels) {
    if (name != label.name) continue;
    return style == GLYPH_PLAYSTATION ? label.playstation :
           style == GLYPH_NINTENDO ? label.nintendo : label.xbox;
  }
  return name;
}

namespace {

std::string format_action(const std::string &action, GlyphStyle style) {
  if (action == "mouse:left") return "Left Click";
  if (action == "mouse:right") return "Right Click";
  if (action == "wheel:up") return "Scroll Up";
  if (action == "wheel:down") return "Scroll Down";
  if (action.compare(0, 5, "hold:") == 0) return "Hold " + action.substr(5);
  if (action == "coop:handover") return "Co-op Handover";
  if (action == "layer:rb") return "Hold " + button_label("rightshoulder", style) + " Layer";
  if (action == "key:Return") return "Enter";
  if (action == "key:Escape") return "Esc";
  if (action == "key:PageUp") return "PgUp";
  if (action == "key:PageDown") return "PgDn";
  if (action.compare(0, 4, "key:") == 0) return action.substr(4);
  return action;
}

} // namespace

void OverlayController::set_emitter(EmitFn fn, void *ctx) {
  emitter_ = fn;
  emitter_ctx_ = ctx;
}

void OverlayController::set_bindings(std::vector<BindingSummary> bindings) {
  const bool same = std::equal(bindings.begin(), bindings.end(), bindings_.begin(), bindings_.end(),
      [](const BindingSummary &a, const BindingSummary &b) {
        return a.input == b.input && a.base_action == b.base_action && a.rb_action == b.rb_action;
      });
  if (same) return;
  bindings_ = std::move(bindings);
  ++generation_;
}

void OverlayController::set_coop(bool enabled, int holder) {
  if (coop_ == enabled && holder_ == holder) return;
  const bool badge_changed = coop_ || enabled;
  coop_ = enabled;
  holder_ = holder;
  if (badge_changed) ++generation_;
}

void OverlayController::set_glyph_style(GlyphStyle style) {
  if (glyph_style_ == style) return;
  glyph_style_ = style;
  ++generation_;
}

void OverlayController::show_toast(const std::string &msg, uint32_t now_ms, uint32_t duration_ms) {
  toast_message_ = msg;
  toast_start_ = now_ms;
  // Wrap-safe deadlines require durations below half the SDL tick range.
  toast_until_ = toast_start_ + std::min(duration_ms, uint32_t{0x7fffffffu});
  toast_visible_ = true;
  ++generation_;
}

void OverlayController::tick_toast(uint32_t now_ms) {
  if (!toast_visible_ || (uint32_t)(now_ms - toast_until_) >= 0x80000000u) return;
  toast_visible_ = false;
  ++generation_;
}

void OverlayController::open_vkb(uint32_t) {
  if (vkb_open_) return;
  cheat_visible_ = false;
  vkb_open_ = vkb_shift_ = true;
  row_ = col_ = 0;
  clear_vkb_navigation();
  ++generation_;
}

void OverlayController::close_vkb() {
  if (!vkb_open_) return;
  vkb_open_ = false;
  clear_vkb_navigation();
  ++generation_;
}

void OverlayController::toggle_vkb(uint32_t now_ms) {
  if (vkb_open_) close_vkb();
  else open_vkb(now_ms);
}

void OverlayController::clear_vkb_navigation() {
  dpad_stack_.clear();
  dpad_ = {};
  stick_ = {};
}

void OverlayController::show_cheat(uint32_t) {
  if (vkb_open_ || cheat_visible_) return;
  cheat_visible_ = true;
  ++generation_;
}

void OverlayController::hide_cheat() {
  if (!cheat_visible_) return;
  cheat_visible_ = false;
  ++generation_;
}

const char *OverlayController::vkb_selected_label() const {
  return key_label(row_, col_, vkb_shift_);
}

void OverlayController::move(int dx, int dy) {
  col_ = (col_ + dx + kCols) % kCols;
  row_ = (row_ + dy + kRows) % kRows;
  ++generation_;
}

void OverlayController::toggle_shift() {
  vkb_shift_ = !vkb_shift_;
  ++generation_;
}

void OverlayController::emit(EmittedEvent::Kind kind, char ch) const {
  if (emitter_) emitter_({kind, ch}, emitter_ctx_);
}

void OverlayController::activate() {
  const char *key = vkb_selected_label();
  if (std::strcmp(key, "BS") == 0) emit(EmittedEvent::BACKSPACE_KEY);
  else if (std::strcmp(key, "SHF") == 0) toggle_shift();
  else if (std::strcmp(key, "SPC") == 0) emit(EmittedEvent::CHAR_TAP, ' ');
  else if (std::strcmp(key, "OK") == 0) {
    emit(EmittedEvent::RETURN_KEY);
    close_vkb();
  } else if (std::strcmp(key, "ESC") == 0) {
    emit(EmittedEvent::ESCAPE_KEY);
    close_vkb();
  } else emit(EmittedEvent::CHAR_TAP, key[0]);
}

bool OverlayController::handle_vkb_button(SDL_GameControllerButton btn, bool down, uint32_t now_ms, int pad_id) {
  if (!vkb_open_) return false;
  int dx = 0, dy = 0;
  switch (btn) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP: dy = -1; break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: dy = 1; break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: dx = -1; break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: dx = 1; break;
    default: break;
  }
  if (dx || dy) {
    dpad_stack_.erase(std::remove_if(dpad_stack_.begin(), dpad_stack_.end(),
        [=](const DpadEntry &entry) {
          return entry.pad_id == pad_id && entry.dx == dx && entry.dy == dy;
        }), dpad_stack_.end());
    if (down) {
      dpad_stack_.push_back({pad_id, dx, dy});
      move(dx, dy);
      dpad_ = {dx, dy, now_ms + kInitialMs};
    } else if (dpad_stack_.empty()) {
      dpad_ = {};
    } else {
      const auto &top = dpad_stack_.back();
      if (dpad_.dx != top.dx || dpad_.dy != top.dy)
        dpad_ = {top.dx, top.dy, now_ms + kInitialMs};
    }
    return true;
  }
  if (!down) return true;
  switch (btn) {
    case SDL_CONTROLLER_BUTTON_A: activate(); break;
    case SDL_CONTROLLER_BUTTON_X: emit(EmittedEvent::BACKSPACE_KEY); break;
    case SDL_CONTROLLER_BUTTON_Y: toggle_shift(); break;
    case SDL_CONTROLLER_BUTTON_START: emit(EmittedEvent::RETURN_KEY); close_vkb(); break;
    case SDL_CONTROLLER_BUTTON_B:
    case SDL_CONTROLLER_BUTTON_BACK: close_vkb(); break;
    default: break;
  }
  return true;
}

void OverlayController::release_vkb_pad(int pad_id, uint32_t now_ms) {
  dpad_stack_.erase(std::remove_if(dpad_stack_.begin(), dpad_stack_.end(),
      [=](const DpadEntry &entry) { return entry.pad_id == pad_id; }), dpad_stack_.end());
  if (dpad_stack_.empty()) {
    dpad_ = {};
  } else {
    const auto &top = dpad_stack_.back();
    if (dpad_.dx != top.dx || dpad_.dy != top.dy)
      dpad_ = {top.dx, top.dy, now_ms + kInitialMs};
  }
}

void OverlayController::handle_vkb_stick(int dx, int dy, uint32_t now_ms) {
  if (!vkb_open_) return;
  dx = (dx > 0) - (dx < 0);
  dy = (dy > 0) - (dy < 0);
  if (!dx && !dy) {
    stick_ = {};
    return;
  }
  if (!stick_.active()) {
    move(dx, dy);
    stick_.next_ms = now_ms + kInitialMs;
  }
  stick_.dx = dx;
  stick_.dy = dy;
}

void OverlayController::tick_vkb(uint32_t now_ms) {
  if (!vkb_open_) return;
  Navigation &nav = dpad_.active() ? dpad_ : stick_;
  // SDL tick deadlines wrap. The repeat intervals are far below half the tick range.
  if (!nav.active() || now_ms - nav.next_ms >= 0x80000000u) return;
  move(nav.dx, nav.dy);
  nav.next_ms = now_ms + kRepeatMs;
}

void HoldBackState::on_back(bool down, int id, uint32_t now_ms, OverlayController &ovl, bool &emit_quick_tap) {
  emit_quick_tap = false;
  if (down) {
    if (!held) {
      held = true;
      pad_id = id;
      down_ms = now_ms;
    }
  } else if (held && pad_id == id) {
    emit_quick_tap = !shown && now_ms - down_ms < kHoldMs;
    cancel(ovl);
  }
}

void HoldBackState::tick(uint32_t now_ms, OverlayController &ovl) {
  if (!held || shown || now_ms - down_ms < kHoldMs) return;
  ovl.show_cheat(now_ms);
  shown = ovl.cheat_visible();
}

void HoldBackState::cancel(OverlayController &ovl) {
  if (shown) ovl.hide_cheat();
  *this = {};
}

namespace {

// Seven 5-bit rows per glyph in base 32, with an empty eighth row. The
// packed glyph uses byte 0 for the top row and bit 0 for the left pixel.
constexpr const char *kGlyphRows[] = {
  // 0x20: space and punctuation
  "0000000", "4444404", "aa00000", "aava vaa", "4fkeh u4", "op248j3", "c i k8la d", "4400000",
  "2488842", "8422248", "0alel a0", "044v440", "0000448", "000v000", "0000004", "112488g",
  // 0x30: digits and punctuation
  "ehjlphe", "4c4444e", "eh1248v", "u1241he", "26aiv22", "vg u11he", "68guhhe", "v124888",
  "ehhehhe", "ehhf12c", "0040040", "0040048", "248g842", "00v0v00", "8421248", "eh12404",
  // 0x40: @ and uppercase
  "ehnllge", "ehhvhhh", "uhhuhhu", "ehggghe", "sihhhis", "vgguggv", "vgguggg", "ehgnhhf",
  "hhhvhhh", "e44444e", "72222ic", "hikokih", "ggggggv", "hrllhhh", "hpljhhh", "ehhhhhe",
  "uhhuggg", "ehhhlid", "uhhukih", "fgge11u", "v444444", "hhhhhhe", "hhhhha4", "hhhl l rh",
  "hha4ahh", "hha4444", "v1248gv", "e88888e", "gg84211", "e22222e", "4ah0000", "000000v",
  // 0x60: backtick and lowercase
  "8400000", "00e1fhf", "gguhhhu", "00ehghe", "11fhhhf", "00ehvge", "698s888", "00fhf1e",
  "gguhhhh", "40c444e", "206222c", "gghikih", "c44444e", "00qllll", "00uhhhh", "00ehhhe",
  "00uhugg", "00fhf11", "00mhggg", "00fge1u", "88s8896", "00hhhhf", "00hhha4", "00hhll a",
  "00ha4ah", "00hhf1e", "00v248v", "248o842", "4444444", "8423248", "0009i00",
};

std::array<uint64_t, 95> make_font() {
  std::array<uint64_t, 95> font{};
  static_assert(sizeof(kGlyphRows) / sizeof(kGlyphRows[0]) == font.size(),
                "Expected one glyph per printable ASCII character");
  for (size_t i = 0; i < font.size(); ++i) {
    unsigned y = 0;
    for (const char *p = kGlyphRows[i]; *p; ++p) {
      const char c = *p;
      if (c == ' ') continue;
      const unsigned row = c <= '9' ? c - '0' : c - 'a' + 10;
      for (unsigned x = 0; x < 5; ++x)
        if (row & (16u >> x)) font[i] |= uint64_t{1} << (8 * y + x + 1);
      ++y;
    }
  }
  return font;
}

uint64_t glyph_for(unsigned char c) {
  static const auto kFont = make_font();
  if (c < 0x20 || c > 0x7e) c = '?';
  return kFont[c - 0x20];
}

constexpr uint32_t kPanel = 0xEE14181E, kGold = 0xFFD4A84F, kInk = 0xFFF0EAE0;
constexpr uint32_t kDarkInk = 0xFF14181E, kMuted = 0xFFB7BFCB;

struct Canvas {
  int w, h;
  std::vector<uint32_t> &pixels;

  void rect(int x, int y, int width, int height, uint32_t color) {
    const int left = std::max(0, std::min(x, w));
    const int right = std::max(0, std::min(x + width, w));
    for (int row = std::max(y, 0); row < std::min(y + height, h); ++row)
      std::fill_n(pixels.data() + row * w + left, right - left, color);
  }

  void text(int x, int y, const std::string &str, uint32_t color, int scale = 1, int limit = 0) {
    const int advance = 8 * scale;
    const int right = limit ? limit : w;
    for (unsigned char c : str) {
      if (x + advance > right) break;
      const uint64_t glyph = glyph_for(c);
      for (int row = 0; row < 8; ++row)
        for (int col = 0; col < 8; ++col)
          if (glyph & (uint64_t{1} << (row * 8 + col)))
            rect(x + col * scale, y + row * scale, scale, scale, color);
      x += advance;
    }
  }
};

} // namespace

const uint32_t *OverlayController::render_argb(int lw, int lh, int *out_w, int *out_h, int *out_x, int *out_y) {
  *out_w = *out_h = *out_x = *out_y = 0;
  if (!visible() || lw <= 0 || lh <= 0) return nullptr;

  const bool toast_only = !vkb_open_ && !cheat_visible_ && toast_visible_;
  const int w = toast_only ? 24 + static_cast<int>(std::min(toast_message_.size(), size_t{67})) * 8 :
                            vkb_open_ ? 508 : 560;
  const int h = toast_only ? 26 : vkb_open_ ? 196 : 320;
  const int width = std::min(w, lw), height = std::min(h, lh);
  *out_w = width; *out_h = height;
  *out_x = (lw - width) / 2;
  *out_y = toast_only ? std::min(14, lh - height) :
           vkb_open_ ? std::max(0, lh - height - 12) : (lh - height) / 2;

  pixels_.assign(w * h, kGold);
  Canvas canvas{w, h, pixels_};
  canvas.rect(2, 2, w - 4, h - 4, kPanel);

  if (toast_only) {
    canvas.text(12, 9, toast_message_, kInk, 1, w - 12);
  } else if (vkb_open_) {
    canvas.text(12, 12, "VIRTUAL KEYBOARD", kGold, 2);
    canvas.text(w - 88, 16, vkb_shift_ ? "SHIFT ON" : "SHIFT OFF", kInk);
    for (int row = 0; row < kRows; ++row) {
      for (int col = 0; col < kCols; ++col) {
        const std::string label = key_label(row, col, vkb_shift_);
        const bool active = row == row_ && col == col_;
        const bool special = label.size() > 1 && label != "SPC";
        const int x = 24 + col * 42, y = 38 + row * 32;
        canvas.rect(x, y, 40, 28, active ? kGold : special ? 0xFF433824 : 0xFF292F38);
        const int scale = label.size() > 2 ? 1 : 2;
        canvas.text(x + (40 - static_cast<int>(label.size()) * 8 * scale) / 2,
                    y + (28 - 8 * scale) / 2, label, active ? kDarkInk : special ? kGold : kInk, scale);
      }
    }
    canvas.text(14, h - 24, "D-PAD/STICK:MOVE  " + button_label("a", glyph_style_) +
                ":TYPE  " + button_label("x", glyph_style_) + ":BS", kMuted);
    canvas.text(14, h - 12, button_label("y", glyph_style_) + ":SHIFT  " +
                button_label("start", glyph_style_) + ":OK  " + button_label("b", glyph_style_) + ":CLOSE", kMuted);
  } else {
    canvas.text(12, 12, "CONTROLLER CHEAT SHEET", kGold, 2);
    if (coop_) canvas.text(404, 16, "CO-OP HOLDER P" + std::to_string(holder_), kGold);
    constexpr int first_y = 40, footer_y = 300, min_row_h = 16;
    constexpr size_t max_rows = (footer_y - first_y) / min_row_h;
    std::vector<const BindingSummary *> bound;
    for (const auto &binding : bindings_) {
      const bool base_empty = binding.base_action.empty() || binding.base_action == "none";
      const bool rb_empty = binding.rb_action.empty() || binding.rb_action == "none";
      if (!base_empty || !rb_empty) bound.push_back(&binding);
    }
    const size_t count = std::min(bound.size(), max_rows * 2);
    const size_t rows = (count + 1) / 2;
    const int pitch = rows ? std::min(24, (footer_y - first_y) / static_cast<int>(rows)) : 24;
    for (size_t i = 0; i < count; ++i) {
      const int x = i < rows ? 12 : 284, y = first_y + static_cast<int>(i % rows) * pitch;
      const BindingSummary &binding = *bound[i];
      const int action_x = x + 112;
      canvas.text(x, y, button_label(binding.input, glyph_style_), kGold, 1, action_x - 8);
      canvas.text(action_x, y, format_action(binding.base_action, glyph_style_), kInk, 1, x + 264);
      canvas.text(action_x, y + 8, button_label("rightshoulder", glyph_style_) + ": " +
                  format_action(binding.rb_action, glyph_style_), kMuted, 1, x + 264);
    }
    canvas.text(12, footer_y, "HOLD " + button_label("back", glyph_style_) +
                ":CHEAT SHEET  L3+R3:KEYBOARD  " + button_label("guide", glyph_style_) + "/" +
                button_label("rightshoulder", glyph_style_) + (glyph_style_ == GLYPH_NINTENDO ? " & " : "+") +
                button_label("start", glyph_style_) +
                ":CO-OP", kMuted);
  }

  // Shrink the complete panel to fit smaller logical framebuffers.
  if (width != w || height != h) {
    for (int y = 0; y < height; ++y)
      for (int x = 0; x < width; ++x)
        pixels_[y * width + x] = pixels_[(y * (h - 1) / std::max(1, height - 1)) * w
                                        + x * (w - 1) / std::max(1, width - 1)];
    pixels_.resize(width * height);
  }
  return pixels_.data();
}

} // namespace pad_overlay
} // namespace ja2n

namespace {

void push_key(SDL_Keycode key, bool down, SDL_Keymod mod) {
  SDL_Event ev{};
  ev.type = down ? SDL_KEYDOWN : SDL_KEYUP;
  ev.key.state = down ? SDL_PRESSED : SDL_RELEASED;
  ev.key.keysym.sym = key;
  ev.key.keysym.scancode = SDL_GetScancodeFromKey(key);
  ev.key.keysym.mod = mod;
  SDL_PushEvent(&ev);
}

} // namespace

ja2n::pad_overlay::OverlayController &ja2n_pad_overlay_controller() {
  static auto controller = [] {
    ja2n::pad_overlay::OverlayController overlay;
    overlay.set_emitter(ja2n_pad_overlay_push_sdl_event, nullptr);
    return overlay;
  }();
  return controller;
}

void ja2n_pad_overlay_push_sdl_event(const ja2n::pad_overlay::EmittedEvent &ev, void *) {
  using ja2n::pad_overlay::EmittedEvent;
  SDL_Keycode key = SDLK_UNKNOWN;
  bool shift = false;
  switch (ev.kind) {
    case EmittedEvent::BACKSPACE_KEY: key = SDLK_BACKSPACE; break;
    case EmittedEvent::RETURN_KEY: key = SDLK_RETURN; break;
    case EmittedEvent::ESCAPE_KEY: key = SDLK_ESCAPE; break;
    case EmittedEvent::CHAR_TAP:
      if (ev.ch >= 'A' && ev.ch <= 'Z') {
        key = SDLK_a + (ev.ch - 'A');
        shift = true;
      } else if (ev.ch == '_') {
        key = SDLK_MINUS;
        shift = true;
      } else if ((ev.ch >= 'a' && ev.ch <= 'z') || (ev.ch >= '0' && ev.ch <= '9') ||
                 ev.ch == '-' || ev.ch == '.' || ev.ch == ' ') {
        key = ev.ch; // SDL keycodes for these keys are their ASCII values.
      }
      break;
  }
  if (key == SDLK_UNKNOWN) return;
  const SDL_Keymod mod = shift ? KMOD_LSHIFT : KMOD_NONE;
  if (shift) push_key(SDLK_LSHIFT, true, mod);
  push_key(key, true, mod);
  if (ev.kind == EmittedEvent::CHAR_TAP) {
    SDL_Event text{};
    text.type = SDL_TEXTINPUT;
    text.text.text[0] = ev.ch;
    SDL_PushEvent(&text);
  }
  push_key(key, false, mod);
  if (shift) push_key(SDLK_LSHIFT, false, KMOD_NONE);
}

bool ja2n_pad_overlay_visible() { return ja2n_pad_overlay_controller().visible(); }
unsigned ja2n_pad_overlay_generation() { return ja2n_pad_overlay_controller().generation(); }
void ja2n_pad_overlay_toast(const char *msg) {
  ja2n_pad_overlay_controller().show_toast(msg ? msg : "", SDL_GetTicks());
}
const uint32_t *ja2n_pad_overlay_pixels(int lw, int lh, int *w, int *h, int *x, int *y) {
  return ja2n_pad_overlay_controller().render_argb(lw, lh, w, h, x, y);
}
void ja2n_pad_vkb_toggle() { ja2n_pad_overlay_controller().toggle_vkb(SDL_GetTicks()); }
bool ja2n_pad_vkb_active() { return ja2n_pad_overlay_controller().vkb_open(); }
