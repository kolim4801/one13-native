// JA2 Native Port: direct GLES2 presenter (BACKLOG P-1/P-7, B-D20). Own code.
// The game's 16-bit RGB565 back buffer is uploaded as a GL_RGB / GL_UNSIGNED_SHORT_5_6_5 texture (no CPU
// colour conversion; SDL's own GLES2 renderer has no RGB565 format and would convert every dirty pixel to
// ARGB8888) and scaled by the GPU with letterboxing. GL entry points come from SDL_GL_GetProcAddress, so the
// binary has no link-time GL/GLES dependency; any failure returns false and sdl_win.cpp falls back to the
// SDL_Renderer chain (accelerated -> software). Used only on the main thread.
#pragma once
#ifdef JA2_SDL
#include <SDL.h>
#include <stdint.h>
#include "side_fields.h"

// Create a GLES 2.0 context on win (which must have SDL_WINDOW_OPENGL), load the GL functions and build the
// shaders. lw x lh = logical (game) size. linear = bilinear scale filter. Logs one "[ja2n] renderer gles2-direct" line.
bool gp_init(SDL_Window *win, int lw, int lh, bool linear, bool vsync, bool stretch = false, bool integer_scale = false, bool crt = false);
bool gp_prepare_xbr(); // load once on the current context
void gp_set_visual(bool linear, bool stretch, bool integer_scale, bool crt, bool xbr = false);
void gp_set_monitor_curve(bool enabled);
bool gp_monitor_curve_active();
void gp_shutdown();
bool gp_has_frame();  // a game frame has been uploaded
// Upload rows [dy, dy+dh) of the w x h RGB565 frame px (row stride w). (Re)creates the texture on a size change
// (then uploads the whole frame). dw/dh <= 0 = nothing changed. false on GL error (caller retries next present).
bool gp_upload(const uint16_t *px, int w, int h, int dx, int dy, int dw, int dh);
// Cursor overlay: w x h ARGB8888 pixels (alpha 0 = transparent), row stride w.
void gp_cursor(const uint32_t *argb, int w, int h);
// Optional ARGB8888 overlay at logical (x, y), drawn below the cursor. Returns false on failure.
bool gp_overlay(const uint32_t *argb, int w, int h, int x, int y, bool visible);
// Draw separately scaled RGB565 textures in the next frame's side fields, or hide them.
bool gp_side_fields(const Ja2SideLayout &layout, const Ja2SideFrame *frame);
// Draw the frame, then optional badge squares (logical coords, RGB565 colours), the I-4 touch long-press
// ring (tr_n fill rects, RGB565), CO-10-Rest co-op marks (mk_n fill rects, one RGB565 colour each) and the
// cursor at logical (cx, cy) if cur_visible; swap. badge = false skips the squares, tr_n/mk_n <= 0 the rest.
void gp_render(const Ja2SideLayout &layout, bool cur_visible, int cx, int cy, bool badge, const SDL_Rect &ring, uint16_t ring_c, const SDL_Rect &fill, uint16_t fill_c,
               int tr_n = 0, const SDL_Rect *tr = nullptr, uint16_t tr_c = 0xFFFF,
               int mk_n = 0, const SDL_Rect *mk = nullptr, const uint16_t *mk_c = nullptr);
// Test hook: the next gp_render saves the drawn drawable (before the swap) as a BMP at path.
void gp_read_back(const char *path);
void gp_logical_size(int *lw, int *lh);
// Window coordinates (SDL event units) <-> logical game coordinates, matching the letterboxed viewport.
void gp_window_to_logical(int wx, int wy, int *lx, int *ly);
void gp_logical_to_window(int lx, int ly, int *wx, int *wy);
#endif
