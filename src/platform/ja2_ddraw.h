// ja2_ddraw.h - native-side access to the memory DirectDraw surfaces (ja2_ddraw.cpp). Own code.
#pragma once
#include <stdint.h>
// Calls fn with the primary surface pixels (RGB565, pitch = w * 2) under the surface lock.
// Returns false when no primary surface exists yet. Full-frame read (used for screenshots).
bool ja2_ddraw_read_primary(void (*fn)(const uint16_t *px, int w, int h, void *user), void *user);
// Presenter upload (B-D20): like ja2_ddraw_read_primary but also hands fn the accumulated dirty
// rectangle of the primary (in surface pixels), under the presenter lock, so sdl_win.cpp uploads only
// the rows/rects the game actually redrew (reuses the per-row dirty compare in copy_rect / Flip, D-031
// rev. 2). dw == 0 || dh == 0 means nothing in the picture changed since the last upload (e.g. only
// the cursor moved); the texture is left untouched. fn returns true when the upload succeeded: the dirty
// rectangle is then cleared. On a failed upload (fn returns false) the dirty rectangle is KEPT so the
// next present retries the lost rows (B-D20/P-7). Return value: 0 no primary surface, 1 uploaded (dirty
// consumed), 2 upload failed (dirty kept; the caller must not acknowledge the frame generation).
int ja2_ddraw_present_primary(bool (*fn)(const uint16_t *px, int w, int h,
                                         int dx, int dy, int dw, int dh, void *user), void *user);
// Change counter: differs from the last read value when the primary or cursor surface may have changed
// (blit/lock/flip). The presenter skips frames when it is unchanged (D-031).
unsigned ja2_ddraw_frame_gen();
extern unsigned g_dd_cause[8]; // JA2N_PACING=1 diagnostics: why the picture was marked changed
// Cursor overlay (D-031): RefreshScreen hands the mouse cursor surface and hotspot to the presenter instead
// of blitting it into the frame, so the cursor is drawn live at the current mouse position.
void ja2_ddraw_set_cursor(void *surface, int w, int h, int hot_x, int hot_y, bool visible);
// Calls fn with the cursor pixels (RGB565, pitch in pixels) and its colour key under the surface lock.
// Returns false when no cursor is visible.
bool ja2_ddraw_read_cursor(void (*fn)(const uint16_t *px, int pitch, int w, int h, int hot_x, int hot_y,
                                      uint16_t key, void *user), void *user);
