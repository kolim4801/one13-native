// JA2 native port: touch input state machine (BACKLOG I-4, PLAN G6, D-037b). See touch.h. Own code.
#include "touch.h"
#include "pad.h" // ja2n_input_enabled ([Native] input=)
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
constexpr Uint32 kLongPressMs = 450;   // G6: long-press >= 450 ms = right click
constexpr float kSlopPx = 10.f;        // logical px a finger may travel before a tap becomes a drag
constexpr float kPanSlopPx = 24.f;     // logical px the 2-finger centroid may travel before it pans
constexpr float kPinchBand = 0.25f;    // +/-25% finger distance = pinch (recognised, no-op in R1)
constexpr Uint32 kTwoTapMaxMs = 500;   // both fingers down+up within this = 2-finger tap (right click)

// Sizes cached by ja2n_touch_update (pump runs before any finger event of the frame is mapped).
int g_win_w = 640, g_win_h = 480, g_log_w = 640, g_log_h = 480; bool g_iscale = false, g_stretch = false;
bool g_on = false;

struct Finger { SDL_TouchID tid; SDL_FingerID id; float x, y, sx, sy, sm; }; // sx/sy = press origin, sm = max excursion
// Finger identity is the (touchId, fingerId) PAIR: finger ids are only unique per touch device, and
// two devices (touchscreen + pen) reusing the same id must not end or hijack each other's gestures.
static bool fis(const Finger &f, SDL_TouchID t, SDL_FingerID i) { return f.tid == t && f.id == i; }
enum Mode { M_NONE, M_PENDING, M_DRAG, M_LONG, M_TWO, M_DEAD };
// M_PENDING: one finger down, still a tap candidate (long-press timer running, ring feedback)
// M_DRAG:    slop exceeded -> left button held, motion follows the finger
// M_LONG:    long-press fired the right click; wait for the lift, no further events
// M_TWO:     two fingers down (2-finger tap / pinch / pan); M_DEAD: leftover finger after it ended
Mode g_mode = M_NONE;
Finger g_f[2]; Uint32 g_t0 = 0;             // first finger down, including for two-finger gestures
                                            // M_DEAD: g_f[0] = the finger still down (only its lift ends)
float g_start_x = 0, g_start_y = 0;         // tap origin (1-finger) / centroid origin (2-finger)
float g_cent_x = 0, g_cent_y = 0, g_dist = 0, g_dnow = 0, g_ddev = 0; // centroid, start/current distance, max deviation
bool g_pinched = false, g_pan = false, g_dirty[2] = {false, false}; // finger moved since the last pinch check
bool g_two_click = false;                   // 2-finger gesture passed the POSITION criteria at the first lift
float g_lift_x = 0, g_lift_y = 0;           // first lift position for the deferred tap centroid
float g_ptr_x = 0, g_ptr_y = 0;             // pointer position the generated mouse events carry
float g_ring_p = 0;                         // cached ring progress (update() clock, not event stamps)

void push_motion(float x, float y) {
  g_ptr_x = x; g_ptr_y = y;
  SDL_Event e{}; e.type = SDL_MOUSEMOTION; e.motion.which = SDL_TOUCH_MOUSEID; e.motion.x = (int)(x + 0.5f); e.motion.y = (int)(y + 0.5f);
  SDL_PushEvent(&e);
}
void push_button(int button, bool down) {
  SDL_Event e{}; e.type = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP; e.button.which = SDL_TOUCH_MOUSEID; e.button.button = (Uint8)button;
  e.button.state = down ? SDL_PRESSED : SDL_RELEASED; e.button.clicks = 1;
  e.button.x = (int)(g_ptr_x + 0.5f); e.button.y = (int)(g_ptr_y + 0.5f); SDL_PushEvent(&e);
}
} // namespace

bool ja2n_touch_map_point(float nx, float ny, int win_w, int win_h, int log_w, int log_h,
                          bool integer_scale, float *lx, float *ly, bool stretch) {
  if (win_w <= 0 || win_h <= 0 || log_w <= 0 || log_h <= 0) return false;
  float x, y;
  if (stretch) {
    x = nx * log_w; y = ny * log_h;
  } else {
    float s = std::min((float)win_w / log_w, (float)win_h / log_h);
    if (integer_scale && s >= 1.f) s = std::floor(s);   // SDL_RenderSetIntegerScale semantics
    float vw = log_w * s, vh = log_h * s;               // letterboxed viewport, centered (logical size)
    float ox = (win_w - vw) / 2, oy = (win_h - vh) / 2;
    x = (nx * win_w - ox) / s; y = (ny * win_h - oy) / s;
  }
  *lx = std::max(0.f, std::min(x, (float)(log_w - 1))); // bars clamp to the edge, like the mouse path
  *ly = std::max(0.f, std::min(y, (float)(log_h - 1)));
  return true;
}

namespace {
Uint32 elapsed(Uint32 now) {
  return SDL_TICKS_PASSED(now, g_t0) ? now - g_t0 : 0;
}

bool map_finger(const SDL_Event &e, float *lx, float *ly) {
  return ja2n_touch_map_point(e.tfinger.x, e.tfinger.y, g_win_w, g_win_h, g_log_w, g_log_h, g_iscale, lx, ly, g_stretch);
}
void fire_long_press() { // M_PENDING held past kLongPressMs: right click in place (ring stays at 1)
  push_motion(g_f[0].x, g_f[0].y);
  push_button(SDL_BUTTON_RIGHT, true); push_button(SDL_BUTTON_RIGHT, false);
  g_mode = M_LONG; g_ring_p = 1.f;
  fprintf(stderr, "[ja2n] touch: long-press right at %d,%d\n", (int)(g_ptr_x + 0.5f), (int)(g_ptr_y + 0.5f));
}

bool finger_event(const SDL_Event &e, Uint32 now) {
  float x, y; if (!map_finger(e, &x, &y)) return true; // degenerate sizes: swallow, nothing to map to
  SDL_TouchID tid = e.tfinger.touchId; SDL_FingerID id = e.tfinger.fingerId;
  if (e.type == SDL_FINGERDOWN) {
    if (g_mode == M_NONE) {
      g_f[0] = {tid, id, x, y, x, y, 0.f}; g_start_x = x; g_start_y = y; g_t0 = now; g_ring_p = 0; g_mode = M_PENDING;
    } else if (g_mode == M_PENDING && g_f[0].tid == tid && !fis(g_f[0], tid, id)) { // a second finger of
      // the SAME touch device joins a still press -> 2-finger gesture; another device's finger never
      // joins (2-finger gestures are one-device; ids collide across devices)
      if (elapsed(now) >= kLongPressMs) { fire_long_press(); } // delayed pump: the hold already outlasted
      // 450 ms, the long-press has won and the late second finger joins nothing (swallowed in M_LONG)
      else {
      g_f[1] = {tid, id, x, y, x, y, 0.f};
      g_cent_x = (g_f[0].x + x) / 2; g_cent_y = (g_f[0].y + y) / 2;
      g_dist = g_dnow = std::hypot(x - g_f[0].x, y - g_f[0].y);
      g_start_x = g_cent_x; g_start_y = g_cent_y; // g_t0 KEEPS the FIRST finger's contact time: the
      // 2-tap window (kTwoTapMaxMs) bounds the whole gesture from the first touch, not from the second
      g_pinched = g_pan = false; g_ddev = 0; g_dirty[0] = g_dirty[1] = false; // no pinch flags carried over
      g_mode = M_TWO;
      }
    }
    return true; // any other finger (on a drag/long/dead gesture, or a third): ignored
  }
  if (e.type == SDL_FINGERMOTION) {
    if ((g_mode == M_PENDING || g_mode == M_DRAG || g_mode == M_LONG) && fis(g_f[0], tid, id)) {
      if (g_mode == M_PENDING && elapsed(now) >= kLongPressMs) {
        // delayed events (no update() ran in between): the hold already outlasted the 450 ms, so the
        // long-press wins over a drag engage even though the finger also moved (review fix)
        g_f[0].x = x; g_f[0].y = y; fire_long_press();
      } else if (g_mode == M_PENDING && std::hypot(x - g_start_x, y - g_start_y) > kSlopPx) {
        // 1-finger drag = left drag: the button goes down on the TOUCHED object (the press origin),
        // then the cursor follows the finger - a down at the slop point would grab beside the target
        push_motion(g_start_x, g_start_y); push_button(SDL_BUTTON_LEFT, true); push_motion(x, y);
        g_mode = M_DRAG;
      } else if (g_mode == M_DRAG) push_motion(x, y);
      g_f[0].x = x; g_f[0].y = y; // the ring follows the finger while PENDING/LONG
    } else if (g_mode == M_DEAD && fis(g_f[0], tid, id)) { // the remaining gesture finger may still slide
      g_f[0].sm = std::max(g_f[0].sm, std::hypot(x - g_f[0].sx, y - g_f[0].sy));
      g_f[0].x = x; g_f[0].y = y; // tracked silently: a slide here cancels the deferred tap
    } else if (g_mode == M_TWO && (fis(g_f[0], tid, id) || fis(g_f[1], tid, id))) {
      int fi = fis(g_f[1], tid, id); // which of the two fingers moved (interleaved per-finger motions)
      g_f[fi].x = x; g_f[fi].y = y; g_dirty[fi] = true;
      g_f[fi].sm = std::max(g_f[fi].sm, std::hypot(x - g_f[fi].sx, y - g_f[fi].sy)); // max excursion
      float cx = (g_f[0].x + g_f[1].x) / 2, cy = (g_f[0].y + g_f[1].y) / 2;
      float d = g_dnow = std::hypot(g_f[1].x - g_f[0].x, g_f[1].y - g_f[0].y);
      if (g_dist > 1) g_ddev = std::max(g_ddev, std::fabs(d / g_dist - 1)); // max distance deviation: a
      // one-sided micro-pinch out-and-back (deviation above the band, excursion below the slop) is
      // recorded even though the both-moved judgement never ran - it must not end as a 2-finger tap
      // Pan AND pinch are only judged once BOTH fingers moved, and a pan step is only EMITTED for a
      // completed pair: an interleaved stream moves one finger at a time, and its half-step alone is
      // no evidence either way - it can halve/double the distance without being a pinch, and it walks
      // the centroid without being a pan (a one-finger spread stays pointer-still; a pinch beginning
      // after a pan never moves the pointer - its first half-step is held back, the pair completes,
      // the distance check fires and the pending delta is dropped). The engage step emits nothing.
      if (!g_pinched && g_dirty[0] && g_dirty[1]) {
        g_dirty[0] = g_dirty[1] = false;
        if (g_dist > 1 && std::fabs(d / g_dist - 1) > kPinchBand) g_pinched = true; // recognised, no-op (R1)
        else {
          if (!g_pan && std::hypot(cx - g_start_x, cy - g_start_y) > kPanSlopPx) g_pan = true;
          else if (g_pan) { // 2-finger drag = pan: pointer follows the COMBINED pair delta
            float px = std::max(0.f, std::min(g_ptr_x + cx - g_cent_x, (float)(g_log_w - 1)));
            float py = std::max(0.f, std::min(g_ptr_y + cy - g_cent_y, (float)(g_log_h - 1)));
            if (px != g_ptr_x || py != g_ptr_y) push_motion(px, py);
          }
          g_cent_x = cx; g_cent_y = cy; // pair completed: the next pair's delta starts here
        }
      } // g_dist stays the gesture-start distance: the pinch reference
    }
    return true; // motion of an ignored finger
  }
  // SDL_FINGERUP
  if (g_mode == M_PENDING && fis(g_f[0], tid, id)) {
    if (std::hypot(x - g_start_x, y - g_start_y) > kSlopPx) { // lift FAR from the press, no motion seen:
      // treat it as the drag it is - down on the TOUCHED object, release where the finger left. Never
      // a tap or long-press at the distant lift position (review fix, like the 2-finger path).
      push_motion(g_start_x, g_start_y); push_button(SDL_BUTTON_LEFT, true); push_motion(x, y);
      push_button(SDL_BUTTON_LEFT, false);
    } else if (elapsed(now) >= kLongPressMs) { // the pump stalled: down+up of a real >= 450 ms hold in one poll
      g_f[0].x = x; g_f[0].y = y; fire_long_press(); // the hold happened -> right click, not a left tap
    } else { // quick tap = left click
      push_motion(x, y); push_button(SDL_BUTTON_LEFT, true); push_button(SDL_BUTTON_LEFT, false);
    }
    g_mode = M_NONE;
  } else if (g_mode == M_DRAG && fis(g_f[0], tid, id)) {
    push_motion(x, y); // the lift position ends the drag where the finger really left the screen
    push_button(SDL_BUTTON_LEFT, false); g_mode = M_NONE;
  } else if (g_mode == M_LONG && fis(g_f[0], tid, id)) {
    g_mode = M_NONE; // long-press already clicked; nothing on the lift
  } else if (g_mode == M_TWO && (fis(g_f[0], tid, id) || fis(g_f[1], tid, id))) {
    // the first lift only RECORDS the decision: the lift position itself counts (a jump without a
    // final motion event must not be judged on stale data), and the click is DEFERRED - kTwoTapMaxMs
    // bounds BOTH lifts, so the second finger resting for seconds is no quick 2-finger tap.
    int fi = fis(g_f[1], tid, id);
    g_f[fi].x = x; g_f[fi].y = y;
    g_f[fi].sm = std::max(g_f[fi].sm, std::hypot(x - g_f[fi].sx, y - g_f[fi].sy));
    g_dnow = std::hypot(g_f[1].x - g_f[0].x, g_f[1].y - g_f[0].y);
    if (g_dist > 1) g_ddev = std::max(g_ddev, std::fabs(g_dnow / g_dist - 1)); // the lift jump counts too
    // position criteria: no distance deviation EVER above the pinch band (mid-stream or one-sided),
    // no pan, both fingers in place (max excursion from each press origin)
    bool slid = g_f[0].sm > kSlopPx || g_f[1].sm > kSlopPx;
    g_two_click = !g_pinched && g_ddev <= kPinchBand && !g_pan && !slid;
    g_lift_x = x; g_lift_y = y;
    if (fi == 0) g_f[0] = g_f[1]; // canonical slot: the finger still down (identity pair included)
    g_mode = M_DEAD; // dead until IT lifts; another device's finger with the same id changes nothing
  } else if (g_mode == M_DEAD && fis(g_f[0], tid, id)) {
    // second lift: its END position counts too (a jump without a final motion is no tap in place);
    // fire the deferred 2-finger tap only if it lifted IN TIME and tapped IN PLACE
    g_f[0].sm = std::max(g_f[0].sm, std::hypot(x - g_f[0].sx, y - g_f[0].sy));
    g_dnow = std::hypot(x - g_lift_x, y - g_lift_y);
    if (g_dist > 1) g_ddev = std::max(g_ddev, std::fabs(g_dnow / g_dist - 1));
    if (g_two_click && g_ddev <= kPinchBand && g_f[0].sm <= kSlopPx && elapsed(now) <= kTwoTapMaxMs) {
      push_motion((g_lift_x + x) / 2, (g_lift_y + y) / 2);
      push_button(SDL_BUTTON_RIGHT, true); push_button(SDL_BUTTON_RIGHT, false);
    }
    g_mode = M_NONE;
  }
  return true;
}
} // namespace

void ja2n_touch_sizes(int win_w, int win_h, int log_w, int log_h, bool integer_scale, bool stretch) {
  if (win_w != g_win_w || win_h != g_win_h || log_w != g_log_w || log_h != g_log_h ||
      integer_scale != g_iscale || stretch != g_stretch) ja2n_touch_reset();
  g_win_w = win_w; g_win_h = win_h; g_log_w = log_w; g_log_h = log_h; g_iscale = integer_scale; g_stretch = stretch;
}
void ja2n_touch_init() {
  // SDL's own touch<->mouse synthesis off: this state machine is the only touch->mouse path (gated by
  // [Native] input=), so a tap can never arrive twice - once synthesized, once from the gesture layer.
  SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
  SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
  if (!ja2n_input_enabled("touch")) { fprintf(stderr, "[ja2n] touch: disabled by [Native] input=\n"); return; }
  g_on = true;
}
bool ja2n_touch_event(const SDL_Event &e) {
  if (!g_on) return false;
  if (e.type != SDL_FINGERDOWN && e.type != SDL_FINGERMOTION && e.type != SDL_FINGERUP) return false;
  if (SDL_Window *window = SDL_GetWindowFromID(e.tfinger.windowID)) {
    int w = 0, h = 0;
    if (SDL_Renderer *renderer = SDL_GetRenderer(window)) SDL_GetRendererOutputSize(renderer, &w, &h);
    else if (SDL_GetWindowFlags(window) & SDL_WINDOW_OPENGL) SDL_GL_GetDrawableSize(window, &w, &h);
    if (w <= 0 || h <= 0) SDL_GetWindowSize(window, &w, &h);
    ja2n_touch_sizes(w, h, g_log_w, g_log_h, g_iscale, g_stretch);
  }
  return finger_event(e, e.tfinger.timestamp);
}
void ja2n_touch_update(int win_w, int win_h, int log_w, int log_h, bool integer_scale, int cur_x, int cur_y, Uint32 now, bool stretch) {
  ja2n_touch_sizes(win_w, win_h, log_w, log_h, integer_scale, stretch);
  // the pan's relative pointer anchors at the game cursor (mouse/pad may have moved it), like ja2n_pad_update
  if (std::fabs(g_ptr_x - cur_x) >= 1 || std::fabs(g_ptr_y - cur_y) >= 1) { g_ptr_x = (float)cur_x; g_ptr_y = (float)cur_y; }
  if (g_mode == M_PENDING) {
    g_ring_p = std::min(1.f, elapsed(now) / (float)kLongPressMs);
    if (g_ring_p >= 1.f) fire_long_press(); // fires between finger events (no motion while holding)
  }
}
bool ja2n_touch_ring(int *x, int *y, float *progress) {
  if (g_mode != M_PENDING && g_mode != M_LONG) return false;
  if (x) *x = (int)(g_f[0].x + 0.5f);
  if (y) *y = (int)(g_f[0].y + 0.5f);
  if (progress) *progress = g_ring_p;
  return true;
}
void ja2n_touch_reset(bool push_release) {
  if (push_release && g_mode == M_DRAG) push_button(SDL_BUTTON_LEFT, false); // no stuck button across test scenarios
  g_mode = M_NONE; g_ptr_x = g_ptr_y = 0; g_ring_p = 0;
  g_two_click = g_pinched = g_pan = false; g_dirty[0] = g_dirty[1] = false;
}
