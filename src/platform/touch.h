// JA2 Native Port: touch input (BACKLOG I-4, PLAN G6, decision D-037b). Own code.
// SDL touch events (SDL_FINGERDOWN/MOTION/UP, normalized window coords) drive a gesture state machine
// that pushes the mouse events the game already understands (windowID 0 = synthetic, like pad.cpp's,
// so sdl_win.cpp's pump() translates them as usual). Gestures per PLAN G6:
//   tap = left click; long-press (>= 450 ms) or 2-finger tap = right click; 1-finger drag = left drag;
//   2-finger drag = pan (relative pointer motion - the view scrolls once the pointer reaches an edge);
//   pinch is recognised but deliberately a no-op in R1 (no zoom in 1.13 at 640x480) - it must never
//   leak a 2-finger-tap right click.
// Touch is shared/never owned (D-037b): it drives the current co-op holder, no arbiter gate.
// SDL's own touch<->mouse synthesis is disabled (SDL_HINT_TOUCH_MOUSE_EVENTS/MOUSE_TOUCH_EVENTS=0), so
// this state machine is the ONLY touch->mouse path - gated by [Native] input= ("touch" listed, default).
#pragma once
#include <SDL.h>

void ja2n_touch_init();                    // after SDL_Init: hints off + [Native] input=touch gate
bool ja2n_touch_event(const SDL_Event &e); // true if a SDL_FINGERDOWN/MOTION/UP event was consumed
// Sizes only, BEFORE the finger events are polled: they map through the letterbox with the CURRENT
// window/renderer sizes, not the ones cached when the last update() ran (resize freshness). pump()
// calls this at its start, then ja2n_touch_update() after the poll (timer + cursor anchor).
void ja2n_touch_sizes(int win_w, int win_h, int log_w, int log_h, bool integer_scale, bool stretch = false);
// Per pump, AFTER the finger events were polled (so a queued FINGERUP beats the long-press timer):
// the window/logical sizes for the letterbox map, the game cursor (cur_x/cur_y: pan anchors its
// relative pointer there, like ja2n_pad_update) plus `now` (SDL_GetTicks) so the long-press can fire
// between finger events. Test hook: drive it with a virtual clock.
void ja2n_touch_update(int win_w, int win_h, int log_w, int log_h, bool integer_scale, int cur_x, int cur_y, Uint32 now, bool stretch = false);
// Long-press feedback (PLAN G6 "small ring at the finger"): true while a one-finger press is maturing
// into (or has just fired) a long-press; *progress grows 0..1 from press to the 450 ms mark.
bool ja2n_touch_ring(int *x, int *y, float *progress);
// Test hook: clear all gesture state (releases a held left drag, zeroes the pointer). Production never
// calls this; the unit test uses it between scenarios.
void ja2n_touch_reset(bool push_release = true);
// Pure: normalized touch coords -> logical pixels through the letterboxed viewport (SDL logical-size
// math, integer scale included; works in window units - the drawable aspect is the same, HiDPI ratios
// cancel out). Letterbox bars clamp to the nearest edge, like the mouse path. false = degenerate sizes.
bool ja2n_touch_map_point(float nx, float ny, int win_w, int win_h, int log_w, int log_h,
                          bool integer_scale, float *lx, float *ly, bool stretch = false);
