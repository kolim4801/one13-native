// JA2 Native Port: native controller cheat sheet and virtual keyboard. Own code.
#pragma once

#include <SDL.h>
#include <array>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace ja2n {
namespace pad_overlay {

enum GlyphStyle { GLYPH_XBOX, GLYPH_PLAYSTATION, GLYPH_NINTENDO };
std::string button_label(const std::string &name, GlyphStyle style);

struct BindingSummary {
  std::string input;
  std::string base_action;
  std::string rb_action;
};

struct EmittedEvent {
  enum Kind { CHAR_TAP, RETURN_KEY, BACKSPACE_KEY, ESCAPE_KEY };
  Kind kind = CHAR_TAP;
  char ch = 0;
};

class OverlayController {
public:
  using EmitFn = void (*)(const EmittedEvent &ev, void *ctx);

  void set_emitter(EmitFn fn, void *ctx);
  void set_bindings(std::vector<BindingSummary> bindings);
  void set_coop(bool enabled, int holder = 1);
  void set_glyph_style(GlyphStyle style);
  GlyphStyle glyph_style() const { return glyph_style_; }

  bool visible() const { return cheat_visible_ || vkb_open_ || toast_visible_; }
  bool cheat_visible() const { return cheat_visible_; }
  bool vkb_open() const { return vkb_open_; }
  unsigned generation() const { return generation_; }

  void show_toast(const std::string &msg, uint32_t now_ms, uint32_t duration_ms = 1800);
  void tick_toast(uint32_t now_ms);
  bool toast_active() const { return toast_visible_; }

  void open_vkb(uint32_t now_ms);
  void close_vkb();
  void clear_vkb_navigation();
  void toggle_vkb(uint32_t now_ms);
  void show_cheat(uint32_t now_ms);
  void hide_cheat();

  bool handle_vkb_button(SDL_GameControllerButton btn, bool down, uint32_t now_ms, int pad_id = 0);
  void release_vkb_pad(int pad_id, uint32_t now_ms);
  void handle_vkb_stick(int dx, int dy, uint32_t now_ms);
  void tick_vkb(uint32_t now_ms);

  int vkb_row() const { return row_; }
  int vkb_col() const { return col_; }
  bool vkb_shift() const { return vkb_shift_; }
  const char *vkb_selected_label() const;
  const uint32_t *render_argb(int lw, int lh, int *out_w, int *out_h, int *out_x, int *out_y);

private:
  struct Navigation {
    int dx = 0, dy = 0;
    uint32_t next_ms = 0;
    bool active() const { return dx || dy; }
  };

  void move(int dx, int dy);
  void toggle_shift();
  void activate();
  void emit(EmittedEvent::Kind kind, char ch = 0) const;

  EmitFn emitter_ = nullptr;
  void *emitter_ctx_ = nullptr;
  std::vector<BindingSummary> bindings_;
  std::vector<uint32_t> pixels_;
  bool cheat_visible_ = false, vkb_open_ = false, vkb_shift_ = true, coop_ = false;
  GlyphStyle glyph_style_ = GLYPH_XBOX;
  bool toast_visible_ = false;
  std::string toast_message_;
  uint32_t toast_start_ = 0, toast_until_ = 0;
  int holder_ = 1, row_ = 0, col_ = 0;
  unsigned generation_ = 0;
  Navigation dpad_, stick_;
  struct DpadEntry { int pad_id = 0, dx = 0, dy = 0; };
  std::vector<DpadEntry> dpad_stack_;
};

struct HoldBackState {
  bool held = false, shown = false;
  uint32_t down_ms = 0;
  int pad_id = -1;

  void on_back(bool down, int pad_id, uint32_t now_ms, OverlayController &ovl, bool &emit_quick_tap);
  void tick(uint32_t now_ms, OverlayController &ovl);
  void cancel(OverlayController &ovl);
};

} // namespace pad_overlay
} // namespace ja2n

ja2n::pad_overlay::OverlayController &ja2n_pad_overlay_controller();
void ja2n_pad_overlay_push_sdl_event(const ja2n::pad_overlay::EmittedEvent &ev, void *);
bool ja2n_pad_overlay_visible();
unsigned ja2n_pad_overlay_generation();
void ja2n_pad_overlay_toast(const char *msg);
const uint32_t *ja2n_pad_overlay_pixels(int lw, int lh, int *w, int *h, int *x, int *y);
void ja2n_pad_vkb_toggle();
bool ja2n_pad_vkb_active();
