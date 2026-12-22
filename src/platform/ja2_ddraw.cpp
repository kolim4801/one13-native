// ja2_ddraw.cpp - memory-surface implementation of our DirectDraw-shaped API (include/ddraw.h). Own code.
// 16 bpp RGB565 surfaces in plain memory; sdl_win.cpp presents the primary via ja2_ddraw_read_primary().
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <atomic>
#include <mutex>
#include <vector>
#if defined(__aarch64__)
#include <arm_neon.h>
#elif defined(__SSE2__)
#include <emmintrin.h>
#endif
#include "include/ddraw.h"
#include "ja2_ddraw.h"

const GUID IID_IDirectDraw2 = {0x4a32a201, 0, 0, {0}};
const GUID IID_IDirectDrawSurface2 = {0x4a32a202, 0, 0, {0}};

struct JA2DDObject { int refs = 1; DWORD width = 640, height = 480, bpp = 16; };
struct JA2DDPalette { int refs = 1; PALETTEENTRY e[256]; };
struct JA2DDClipper { int refs = 1; };
struct JA2DDSurface {
  int refs = 1; DWORD w = 0, h = 0, caps = 0; LONG pitch = 0; std::vector<uint16_t> px; int locks = 0; std::vector<uint16_t> snap; // snap: pixels at Lock, compared at Unlock (D-031 rev. 2)
  bool hasKey = false; DDCOLORKEY key{}; JA2DDPalette *pal = nullptr; JA2DDSurface *attached = nullptr; JA2DDObject *dd = nullptr;
};
// The primary surface is read by the presenter on the main thread while the game loop may run on the
// HIGHSPEED_TIMER thread; Flip and Release of the primary take this lock (plain blits do not: tearing only).
static std::recursive_mutex g_primary_m;
static JA2DDSurface *g_primary = nullptr;
// Change counter (D-031 rev. 2): bumped whenever the primary or the cursor surface may have changed, so the
// presenter only uploads and presents a frame when something was drawn (the game's own dirty-rect model).
static std::atomic<unsigned> g_gen{0};
unsigned ja2_ddraw_frame_gen() { return g_gen.load(std::memory_order_relaxed); }
// Dirty bounding box of the primary vs. what the presenter last uploaded (B-D20): accumulated from the
// per-row compares in copy_rect and Flip, consumed and cleared by ja2_ddraw_present_primary. Half-open
// [l,r)x[t,b) in primary pixels; empty when l>=r || t>=b. All of dirty_union/reset/full and the matching
// ++g_gen publish run under g_primary_m: the primary-writing blit paths now take the lock too (B-D20/P-7
// #1), so an accumulating update can no longer be erased by a concurrent present/reset under JA2N_HISPEED.
static int g_dirty_l = 0, g_dirty_t = 0, g_dirty_r = 0, g_dirty_b = 0;
static inline void dirty_reset() { g_dirty_l = g_dirty_t = g_dirty_r = g_dirty_b = 0; }
static inline void dirty_union(int l, int t, int r, int b) {
  if (!g_primary) return;
  int W = (int)g_primary->w, H = (int)g_primary->h;
  if (l < 0) l = 0; if (t < 0) t = 0; if (r > W) r = W; if (b > H) b = H;
  if (l >= r || t >= b) return;
  if (g_dirty_l >= g_dirty_r || g_dirty_t >= g_dirty_b) { g_dirty_l = l; g_dirty_t = t; g_dirty_r = r; g_dirty_b = b; return; }
  if (l < g_dirty_l) g_dirty_l = l; if (t < g_dirty_t) g_dirty_t = t;
  if (r > g_dirty_r) g_dirty_r = r; if (b > g_dirty_b) g_dirty_b = b;
}
static inline void dirty_full() { if (g_primary) dirty_union(0, 0, (int)g_primary->w, (int)g_primary->h); }
bool ja2_ddraw_read_primary(void (*fn)(const uint16_t *px, int w, int h, void *user), void *user) {
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  if (!g_primary || g_primary->px.empty()) return false;
  fn(g_primary->px.data(), (int)g_primary->w, (int)g_primary->h, user); return true; }
int ja2_ddraw_present_primary(bool (*fn)(const uint16_t *px, int w, int h, int dx, int dy, int dw, int dh, void *user), void *user) {
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  if (!g_primary || g_primary->px.empty()) return 0;
  int W = (int)g_primary->w, H = (int)g_primary->h;
  int dx = g_dirty_l, dy = g_dirty_t, dw = g_dirty_r - g_dirty_l, dh = g_dirty_b - g_dirty_t;
  if (dw <= 0 || dh <= 0) { dx = dy = dw = dh = 0; } // nothing in the picture changed (e.g. cursor only)
  bool ok = fn(g_primary->px.data(), W, H, dx, dy, dw, dh, user);
  if (ok) dirty_reset();       // consume the dirty rect only on a successful upload; keep it to retry on failure (P-7 #2)
  return ok ? 1 : 2; }
unsigned g_dd_cause[8]; // JA2N_PACING diagnostics: 0 lock 1 fill 2 bltfast->back 3 blt->back 4 back->primary 5 other->primary/cursor 6 cursor param 7 flip
static JA2DDSurface *g_cursor = nullptr; static int g_cur_w = 0, g_cur_h = 0, g_cur_hx = 0, g_cur_hy = 0;
void ja2_ddraw_set_cursor(void *surface, int w, int h, int hot_x, int hot_y, bool visible) {
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  JA2DDSurface *c = visible ? (JA2DDSurface *)surface : nullptr;
  if (c != g_cursor || w != g_cur_w || h != g_cur_h || hot_x != g_cur_hx || hot_y != g_cur_hy) { ++g_gen; ++g_dd_cause[6]; }
  g_cursor = c; g_cur_w = w; g_cur_h = h; g_cur_hx = hot_x; g_cur_hy = hot_y; }
// D-031 rev. 2 dirty tracking: g_gen changes when the visible picture (primary or cursor) changes. The back buffer
// counts as dirty only when a write changes its pixels (the engine re-copies unchanged dirty regions every frame on
// some screens) and the write is not the same-position primary -> back sync copy after a flip (changes nothing
// visible; an offset scroll copy counts). Lock and colour fills count as writes. A Flip/Blt of a clean back buffer
// is skipped, so the presenter sees no new frame.
static bool g_back_dirty = true;
static int g_back_diff_t = 0, g_back_diff_b = 0;
static inline void back_diff_full() { g_back_diff_t = 0; g_back_diff_b = g_primary ? (int)g_primary->h : 0; }
static inline bool is_back(JA2DDSurface *d) { return g_primary && d == g_primary->attached; }
static inline void touched(JA2DDSurface *d, JA2DDSurface *src = nullptr) {
  if (!d) return;
  if (g_primary && d == g_primary->attached) { if (!src) { g_back_dirty = true; ++g_dd_cause[1]; } return; } // Lock / colour fill; copies: see BltFast/Blt
  if (d == g_primary && g_primary && src && src == g_primary->attached) { if (g_back_dirty) { ++g_gen; ++g_dd_cause[4]; g_back_dirty = false; } return; }
  if (d == g_primary || d == g_cursor) { ++g_gen; ++g_dd_cause[5]; } }
bool ja2_ddraw_read_cursor(void (*fn)(const uint16_t *, int, int, int, int, int, uint16_t, void *), void *user) {
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  if (!g_cursor || g_cursor->px.empty()) return false;
  int w = std::min(g_cur_w, (int)g_cursor->w), h = std::min(g_cur_h, (int)g_cursor->h); if (w <= 0 || h <= 0) return false;
  fn(g_cursor->px.data(), (int)g_cursor->w, w, h, g_cur_hx, g_cur_hy, (uint16_t)(g_cursor->hasKey ? g_cursor->key.dwColorSpaceLowValue : 0), user);
  return true; }

HRESULT DirectDrawCreate(GUID *, LPDIRECTDRAW *dd, IUnknown *) { *dd = new JA2DDObject; return DD_OK; }
HRESULT DirectDrawCreateClipper(DWORD, LPDIRECTDRAWCLIPPER *c, IUnknown *) { *c = new JA2DDClipper; return DD_OK; }
HRESULT IDirectDraw_QueryInterface(LPDIRECTDRAW dd, REFIID, LPVOID *out) { dd->refs++; *out = dd; return DD_OK; }
ULONG IDirectDraw2_Release(LPDIRECTDRAW2 dd) { if (!dd) return 0; int r = --dd->refs; if (!r) delete dd; return r; }
HRESULT IDirectDraw2_SetCooperativeLevel(LPDIRECTDRAW2, HWND, DWORD) { return DD_OK; }
HRESULT IDirectDraw2_SetDisplayMode(LPDIRECTDRAW2 dd, DWORD w, DWORD h, DWORD bpp, DWORD, DWORD) { dd->width = w; dd->height = h; dd->bpp = bpp; return DD_OK; }
HRESULT IDirectDraw2_RestoreDisplayMode(LPDIRECTDRAW2) { return DD_OK; }
HRESULT IDirectDraw2_CreateSurface(LPDIRECTDRAW2 dd, LPDDSURFACEDESC d, LPDIRECTDRAWSURFACE *out, IUnknown *) {
  JA2DDSurface *s = new JA2DDSurface; s->dd = dd; s->caps = (d->dwFlags & DDSD_CAPS) ? d->ddsCaps.dwCaps : 0;
  bool primary = (s->caps & DDSCAPS_PRIMARYSURFACE) != 0;
  s->w = (d->dwFlags & DDSD_WIDTH) && !primary ? d->dwWidth : dd->width;
  s->h = (d->dwFlags & DDSD_HEIGHT) && !primary ? d->dwHeight : dd->height;
  s->pitch = (LONG)(s->w * 2); s->px.assign((size_t)s->w * s->h + 1, 0);
  if (primary && (d->dwFlags & DDSD_BACKBUFFERCOUNT) && d->dwBackBufferCount) {
    DDSURFACEDESC bd{}; bd.dwFlags = DDSD_WIDTH | DDSD_HEIGHT; bd.dwWidth = s->w; bd.dwHeight = s->h;
    LPDIRECTDRAWSURFACE b; IDirectDraw2_CreateSurface(dd, &bd, &b, nullptr); b->caps = DDSCAPS_BACKBUFFER; s->attached = b; }
  if (primary) { std::lock_guard<std::recursive_mutex> l(g_primary_m); g_primary = s; back_diff_full(); ++g_gen; dirty_full(); }
  *out = s; return DD_OK; }
HRESULT IDirectDraw2_CreatePalette(LPDIRECTDRAW2, DWORD, LPPALETTEENTRY e, LPDIRECTDRAWPALETTE *out, IUnknown *) {
  JA2DDPalette *p = new JA2DDPalette; if (e) memcpy(p->e, e, sizeof p->e); else memset(p->e, 0, sizeof p->e); *out = p; return DD_OK; }
HRESULT IDirectDraw2_CreateClipper(LPDIRECTDRAW2, DWORD, LPDIRECTDRAWCLIPPER *out, IUnknown *) { *out = new JA2DDClipper; return DD_OK; }

static void fill_desc(JA2DDSurface *s, LPDDSURFACEDESC d) {
  DWORD size = d->dwSize; memset(d, 0, sizeof *d); d->dwSize = size ? size : sizeof *d;
  d->dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | DDSD_PITCH | DDSD_PIXELFORMAT;
  d->dwWidth = s->w; d->dwHeight = s->h; d->lPitch = s->pitch; d->ddsCaps.dwCaps = s->caps;
  d->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT); d->ddpfPixelFormat.dwFlags = DDPF_RGB; d->ddpfPixelFormat.dwRGBBitCount = 16;
  d->ddpfPixelFormat.dwRBitMask = 0xF800; d->ddpfPixelFormat.dwGBitMask = 0x07E0; d->ddpfPixelFormat.dwBBitMask = 0x001F; }
HRESULT IDirectDrawSurface_QueryInterface(LPDIRECTDRAWSURFACE s, REFIID, LPVOID *out) { s->refs++; *out = s; return DD_OK; }
ULONG IDirectDrawSurface2_Release(LPDIRECTDRAWSURFACE2 s) {
  if (!s) return 0; std::lock_guard<std::recursive_mutex> l(g_primary_m);
  int r = --s->refs;
  if (!r) {
    if (s == g_primary) g_primary = nullptr;
    if (s == g_cursor) { g_cursor = nullptr; ++g_gen; ++g_dd_cause[6]; }
    if (s->attached) IDirectDrawSurface2_Release(s->attached);
    delete s;
  }
  return r;
}
HRESULT IDirectDrawSurface2_Lock(LPDIRECTDRAWSURFACE2 s, LPRECT r, LPDDSURFACEDESC d, DWORD, HANDLE) {
  // A Lock of the back buffer, primary or cursor snapshots it; Unlock marks a change only if the pixels changed
  // (RefreshScreen / the cursor code lock them every frame, mostly without changing anything).
  if (is_back(s) || s == g_primary || s == g_cursor) { if (is_back(s) || s == g_primary) back_diff_full(); if (s->locks++ == 0) s->snap = s->px; } else touched(s);
  fill_desc(s, d); uint8_t *p = (uint8_t *)s->px.data(); if (r) p += r->top * s->pitch + r->left * 2; d->lpSurface = p; return DD_OK; }
HRESULT IDirectDrawSurface2_Unlock(LPDIRECTDRAWSURFACE2 s, LPVOID) {
  if (!s || s->locks <= 0 || --s->locks > 0) return DD_OK;
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  int W = (int)s->w, H = (int)s->h, t = 0, b = H;
  bool comparable = s->snap.size() == s->px.size();
  if (comparable) {
    while (t < H && !memcmp(&s->snap[(size_t)t * W], &s->px[(size_t)t * W], (size_t)W * 2)) ++t;
    if (t < H) while (b > t + 1 && !memcmp(&s->snap[(size_t)(b - 1) * W], &s->px[(size_t)(b - 1) * W], (size_t)W * 2)) --b;
  }
  if (!comparable || t < H) {
    ++g_dd_cause[0];
    if (is_back(s) || s == g_primary) back_diff_full();
    if (is_back(s)) g_back_dirty = true;
    else { ++g_gen; if (s == g_primary) { if (comparable) dirty_union(0, t, W, b); else dirty_full(); } }
  }
  return DD_OK; }
HRESULT IDirectDrawSurface2_Restore(LPDIRECTDRAWSURFACE2) { return DD_OK; }
HRESULT IDirectDrawSurface2_GetSurfaceDesc(LPDIRECTDRAWSURFACE2 s, LPDDSURFACEDESC d) { fill_desc(s, d); return DD_OK; }
HRESULT IDirectDrawSurface2_GetCaps(LPDIRECTDRAWSURFACE2 s, LPDDSCAPS c) { c->dwCaps = s->caps; return DD_OK; }

static bool clip(JA2DDSurface *d, JA2DDSurface *s, LONG &dx, LONG &dy, RECT &sr) {
  if (sr.left < 0) { dx -= sr.left; sr.left = 0; } if (sr.top < 0) { dy -= sr.top; sr.top = 0; }
  if (sr.right > (LONG)s->w) sr.right = s->w; if (sr.bottom > (LONG)s->h) sr.bottom = s->h;
  if (dx < 0) { sr.left -= dx; dx = 0; } if (dy < 0) { sr.top -= dy; dy = 0; }
  if (dx + (sr.right - sr.left) > (LONG)d->w) sr.right = sr.left + (d->w - dx);
  if (dy + (sr.bottom - sr.top) > (LONG)d->h) sr.bottom = sr.top + (d->h - dy);
  return sr.right > sr.left && sr.bottom > sr.top; }
// Returns true if any destination pixel changed (the bool is only tracked when want_change; the back
// buffer uses it, D-031 rev. 2). When chRect != nullptr it is filled with the bounding box of the rows
// that actually changed, in destination pixels (empty rect if none) - used to accumulate the primary
// dirty rectangle for the presenter (B-D20). chRect is computed independently of want_change, so the
// gen/present timing above is unchanged.
static bool copy_rect(JA2DDSurface *d, LONG dx, LONG dy, JA2DDSurface *s, RECT sr, bool keyed,
                      bool want_change = false, RECT *chRect = nullptr) {
  if (chRect) *chRect = RECT{0, 0, 0, 0};
  if (!clip(d, s, dx, dy, sr)) return false; uint16_t key = (uint16_t)s->key.dwColorSpaceLowValue; bool ch = false;
  LONG cl = 0, ct = 0, cr = 0, cb = 0; bool any = false; // changed bbox in dest pixels
  bool same_buf = (d == s || (!d->px.empty() && d->px.data() == s->px.data()));
  bool rev_y = same_buf && dy > sr.top;
  bool rev_x = same_buf && dy == sr.top && dx > sr.left;
  LONG h = sr.bottom - sr.top;
  for (LONG row = 0; row < h; ++row) {
    LONG y = rev_y ? (sr.bottom - 1 - row) : (sr.top + row);
    LONG ddy = dy + y - sr.top;
    uint16_t *dp = &d->px[(size_t)ddy * d->w + dx]; const uint16_t *sp = &s->px[(size_t)y * s->w + sr.left];
    LONG n = sr.right - sr.left;
    if (!keyed) {
      bool compare = (want_change && !ch) || chRect;
      int differs = compare ? memcmp(dp, sp, (size_t)n * 2) : 1;
      if (compare && !differs) continue;
      if (compare && differs) { // keep the early-out when no bbox is needed
        if (want_change) ch = true;
        if (chRect) { LONG a = dx, b = dx + n; if (!any) { cl = a; cr = b; ct = ddy; cb = ddy + 1; any = true; } else { if (a < cl) cl = a; if (b > cr) cr = b; if (ddy < ct) ct = ddy; if (ddy + 1 > cb) cb = ddy + 1; } }
      }
      if (same_buf) memmove(dp, sp, (size_t)n * 2); else memcpy(dp, sp, (size_t)n * 2);
    } else {
      LONG rl = -1, rr = -1;
      LONG step = 0;
      for (; step < n;) {
        if (!rev_x && step + 8 <= n) {
          bool all_key = false;
#if defined(__aarch64__)
          uint16x8_t eq = vceqq_u16(vld1q_u16(sp + step), vdupq_n_u16(key));
          all_key = vminvq_u16(eq) == 0xFFFF;
#elif defined(__SSE2__)
          __m128i eq = _mm_cmpeq_epi16(_mm_loadu_si128((const __m128i *)(sp + step)), _mm_set1_epi16((short)key));
          all_key = _mm_movemask_epi8(eq) == 0xFFFF;
#endif
          if (all_key) { step += 8; continue; }
        }
        if (!rev_x && step + 4 <= n) {
          uint64_t v, keys = UINT64_C(0x0001000100010001) * key; memcpy(&v, sp + step, 8);
          if (v == keys) { step += 4; continue; }
        }
        LONG i = rev_x ? (n - 1 - step) : step;
        if (sp[i] != key) { if (dp[i] != sp[i]) { ch = true; if (rl < 0 || i < rl) rl = i; if (rr < 0 || i > rr) rr = i; } dp[i] = sp[i]; }
        ++step;
      }
      if (chRect && rl >= 0) { LONG a = dx + rl, b = dx + rr + 1; if (!any) { cl = a; cr = b; ct = ddy; cb = ddy + 1; any = true; } else { if (a < cl) cl = a; if (b > cr) cr = b; if (ddy < ct) ct = ddy; if (ddy + 1 > cb) cb = ddy + 1; } }
    } }
  if (chRect && any) *chRect = RECT{cl, ct, cr, cb};
  return ch; }
// Bilinear-free nearest-neighbour stretched blit matching IDirectDrawSurface::Blt scaling.
static bool stretch_rect(JA2DDSurface *d, RECT D, JA2DDSurface *s, RECT S, bool keyed,
                         bool want_change = false, RECT *chRect = nullptr) {
  if (chRect) *chRect = RECT{0, 0, 0, 0};
  if (S.left < 0) S.left = 0; if (S.top < 0) S.top = 0;
  if (S.right > (LONG)s->w) S.right = (LONG)s->w;
  if (S.bottom > (LONG)s->h) S.bottom = (LONG)s->h;
  LONG sw = S.right - S.left, sh = S.bottom - S.top, dw = D.right - D.left, dh = D.bottom - D.top;
  if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return false;
  LONG dx0 = std::max<LONG>(0, D.left), dy0 = std::max<LONG>(0, D.top);
  LONG dx1 = std::min<LONG>((LONG)d->w, D.right), dy1 = std::min<LONG>((LONG)d->h, D.bottom);
  if (dx0 >= dx1 || dy0 >= dy1) return false;
  std::vector<uint16_t> self_copy;
  const uint16_t *src_base = s->px.data();
  if (d == s) { self_copy = s->px; src_base = self_copy.data(); }
  uint16_t key = (uint16_t)s->key.dwColorSpaceLowValue;
  LONG span = dx1 - dx0;
  int sx_buf[2048]; std::vector<int> sx_heap;
  if (span > 2048) sx_heap.resize((size_t)span);
  int *sx_map = span <= 2048 ? sx_buf : sx_heap.data();
  for (LONG i = 0; i < span; ++i) {
    LONG sx = S.left + (LONG)(((int64_t)(dx0 + i - D.left) * sw) / dw);
    sx_map[(size_t)i] = (sx >= 0 && sx < (LONG)s->w) ? (int)sx : -1;
  }
  bool ch = false, any = false;
  LONG cl = 0, ct = 0, cr = 0, cb = 0;
  for (LONG y = dy0; y < dy1; ++y) {
    LONG sy = S.top + (LONG)(((int64_t)(y - D.top) * sh) / dh);
    if (sy < 0 || sy >= (LONG)s->h) continue;
    uint16_t *dp = &d->px[(size_t)y * d->w + dx0];
    const uint16_t *sp = src_base + (size_t)sy * s->w;
    LONG rl = -1, rr = -1;
    bool track = want_change || chRect;
    for (LONG i = 0; i < span; ++i) {
      int sx = sx_map[(size_t)i];
      if (sx < 0) continue;
      uint16_t v = sp[sx];
      if (keyed && v == key) continue;
      if (track && dp[i] != v) { ch = true; if (rl < 0) rl = i; rr = i; }
      dp[i] = v;
    }
    if (chRect && rl >= 0) {
      LONG a = dx0 + rl, b = dx0 + rr + 1;
      if (!any) { cl = a; cr = b; ct = y; cb = y + 1; any = true; }
      else { if (a < cl) cl = a; if (b > cr) cr = b; if (y < ct) ct = y; if (y + 1 > cb) cb = y + 1; }
    }
  }
  if (chRect && any) *chRect = RECT{cl, ct, cr, cb};
  return ch; }
HRESULT IDirectDrawSurface2_BltFast(LPDIRECTDRAWSURFACE2 d, DWORD x, DWORD y, LPDIRECTDRAWSURFACE2 s, LPRECT sr, DWORD trans) {
  if (!d || !s) return DDERR_INVALIDPARAMS; RECT r = sr ? *sr : RECT{0, 0, (LONG)s->w, (LONG)s->h};
  bool keyed = (trans & DDBLTFAST_SRCCOLORKEY) && s->hasKey;
  if (is_back(d)) { // dirty only if pixels change, and not for the same-position primary -> back sync copy after a flip
    bool primary_sync = s == g_primary && !keyed && r.left == (LONG)x && r.top == (LONG)y;
    LONG dx = (LONG)x, dy = (LONG)y;
    if (primary_sync) {
      if (g_back_diff_t >= g_back_diff_b) return DD_OK;
      if (r.top < g_back_diff_t) { dy += g_back_diff_t - r.top; r.top = g_back_diff_t; }
      if (r.bottom > g_back_diff_b) r.bottom = g_back_diff_b;
    }
    if (copy_rect(d, dx, dy, s, r, keyed, !primary_sync) && !primary_sync) { g_back_dirty = true; ++g_dd_cause[2]; }
    if (!primary_sync) back_diff_full();
    return DD_OK; }
  if (d != g_primary && d != g_cursor) { touched(d, s); copy_rect(d, (LONG)x, (LONG)y, s, r, keyed); return DD_OK; } // other offscreen surface
  // Writing the primary or cursor: hold the presenter lock so the pixel copy and the dirty-rect/gen
  // publish are atomic against ja2_ddraw_present_primary (B-D20/P-7 #1: no lost updates under HISPEED).
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  if (d == g_primary) back_diff_full();
  if (d == g_primary && is_back(s)) { // back -> primary sync blit (windowed present): capture its changed rows as dirty
    touched(d, s); RECT cr; copy_rect(d, (LONG)x, (LONG)y, s, r, keyed, false, &cr);
    dirty_union(cr.left, cr.top, cr.right, cr.bottom); return DD_OK; }
  RECT cr; bool ch = copy_rect(d, (LONG)x, (LONG)y, s, r, keyed, true, d == g_primary ? &cr : nullptr);
  if (d == g_primary) { if (cr.right > cr.left && cr.bottom > cr.top) { dirty_union(cr.left, cr.top, cr.right, cr.bottom); ++g_gen; ++g_dd_cause[5]; } } // grew the dirty rect -> present
  else if (ch) { ++g_gen; ++g_dd_cause[5]; } // cursor
  return DD_OK; }
HRESULT IDirectDrawSurface2_Blt(LPDIRECTDRAWSURFACE2 d, LPRECT dr, LPDIRECTDRAWSURFACE2 s, LPRECT sr, DWORD flags, LPDDBLTFX fx) {
  if (!d) return DDERR_INVALIDPARAMS; RECT D = dr ? *dr : RECT{0, 0, (LONG)d->w, (LONG)d->h};
  bool prim = (d == g_primary || d == g_cursor); // primary/cursor writes serialise with the presenter (B-D20/P-7 #1)
  std::unique_lock<std::recursive_mutex> lk(g_primary_m, std::defer_lock); if (prim) lk.lock();
  if (flags & DDBLT_COLORFILL) {
    if (d == g_primary || is_back(d)) back_diff_full();
    touched(d, nullptr); // colour fill: back buffer -> g_back_dirty, primary/cursor -> ++g_gen
    uint16_t c = fx ? (uint16_t)fx->dwFillColor : 0;
    LONG x0 = std::max<LONG>(0, D.left), x1 = std::min<LONG>((LONG)d->w, D.right);
    LONG y0 = std::max<LONG>(0, D.top), y1 = std::min<LONG>((LONG)d->h, D.bottom);
    if (x0 < x1 && y0 < y1) for (LONG y = y0; y < y1; ++y) {
      uint16_t *row = &d->px[(size_t)y * d->w + x0]; LONG n = x1 - x0;
      if (!c) memset(row, 0, (size_t)n * 2);
      else {
        uint64_t fill = UINT64_C(0x0001000100010001) * c; LONG x = 0;
        for (; x + 4 <= n; x += 4) memcpy(row + x, &fill, sizeof fill);
        for (; x < n; ++x) row[x] = c;
      }
    }
    if (d == g_primary) dirty_union(D.left, D.top, D.right, D.bottom); // conservative: the whole filled rect
    return DD_OK; }
  if (!s) return DDERR_INVALIDPARAMS; RECT S = sr ? *sr : RECT{0, 0, (LONG)s->w, (LONG)s->h};
  bool keyed = (flags & DDBLT_KEYSRC) && s->hasKey;
  bool stretch = ((D.right - D.left) != (S.right - S.left)) || ((D.bottom - D.top) != (S.bottom - S.top));
  auto do_copy = [&](bool want_ch, RECT *cr) -> bool {
    return stretch ? stretch_rect(d, D, s, S, keyed, want_ch, cr)
                   : copy_rect(d, D.left, D.top, s, S, keyed, want_ch, cr);
  };
  if (is_back(d)) {
    bool primary_sync = s == g_primary && !stretch && !keyed && S.left == D.left && S.top == D.top;
    if (primary_sync) {
      if (g_back_diff_t >= g_back_diff_b) return DD_OK;
      if (S.top < g_back_diff_t) { D.top += g_back_diff_t - S.top; S.top = g_back_diff_t; }
      if (S.bottom > g_back_diff_b) S.bottom = g_back_diff_b;
    }
    if (do_copy(!primary_sync, nullptr) && !primary_sync) { g_back_dirty = true; ++g_dd_cause[3]; }
    if (!primary_sync) back_diff_full();
    return DD_OK; }
  if (!prim) { touched(d, s); do_copy(false, nullptr); return DD_OK; } // other offscreen surface
  if (d == g_primary) back_diff_full();
  if (d == g_primary && is_back(s)) { // back -> primary sync blit
    touched(d, s); RECT cr; do_copy(false, &cr);
    dirty_union(cr.left, cr.top, cr.right, cr.bottom); return DD_OK; }
  RECT cr; bool ch = do_copy(true, d == g_primary ? &cr : nullptr);
  if (d == g_primary) { if (cr.right > cr.left && cr.bottom > cr.top) { dirty_union(cr.left, cr.top, cr.right, cr.bottom); ++g_gen; ++g_dd_cause[5]; } } // grew the dirty rect -> present (P-7 #5)
  else if (ch) { ++g_gen; ++g_dd_cause[5]; } // cursor
  return DD_OK; }
HRESULT IDirectDrawSurface2_Flip(LPDIRECTDRAWSURFACE2 s, LPDIRECTDRAWSURFACE2, DWORD) {
  std::lock_guard<std::recursive_mutex> l(g_primary_m);
  if (s && s->attached && g_back_dirty) {
    JA2DDSurface *bk = s->attached; // becomes the new primary; its diff from the shown frame is the dirty rect (B-D20)
    if (s == g_primary && bk->px.size() == s->px.size() && s->w == bk->w) {
      int W = (int)s->w, H = (int)s->h, t = 0, b = H;
      while (t < H && !memcmp(&s->px[(size_t)t * W], &bk->px[(size_t)t * W], (size_t)W * 2)) ++t;
      if (t < H) while (b > t + 1 && !memcmp(&s->px[(size_t)(b - 1) * W], &bk->px[(size_t)(b - 1) * W], (size_t)W * 2)) --b;
      else b = t;
      g_back_diff_t = t; g_back_diff_b = b;
      s->px.swap(bk->px); if (b > t) dirty_union(0, t, W, b);
    } else { s->px.swap(bk->px); back_diff_full(); dirty_full(); }
    ++g_gen; ++g_dd_cause[7]; g_back_dirty = false; }
  return DD_OK; }
HRESULT IDirectDrawSurface2_SetPalette(LPDIRECTDRAWSURFACE2 s, LPDIRECTDRAWPALETTE p) { s->pal = p; return DD_OK; }
HRESULT IDirectDrawSurface2_GetPalette(LPDIRECTDRAWSURFACE2 s, LPDIRECTDRAWPALETTE *p) { *p = s->pal; return s->pal ? DD_OK : DDERR_NOPALETTEATTACHED; }
HRESULT IDirectDrawSurface2_SetClipper(LPDIRECTDRAWSURFACE2, LPDIRECTDRAWCLIPPER) { return DD_OK; }
HRESULT IDirectDrawSurface2_SetColorKey(LPDIRECTDRAWSURFACE2 s, DWORD, LPDDCOLORKEY k) { s->hasKey = k != nullptr; if (k) s->key = *k; return DD_OK; }
HRESULT IDirectDrawSurface2_GetColorKey(LPDIRECTDRAWSURFACE2 s, DWORD, LPDDCOLORKEY k) { if (!s->hasKey) return DDERR_NOCOLORKEY; *k = s->key; return DD_OK; }
HRESULT IDirectDrawSurface2_GetDC(LPDIRECTDRAWSURFACE2, HDC *dc) { *dc = nullptr; return DDERR_UNSUPPORTED; }
HRESULT IDirectDrawSurface2_ReleaseDC(LPDIRECTDRAWSURFACE2, HDC) { return DD_OK; }
HRESULT IDirectDrawSurface2_GetDDInterface(LPDIRECTDRAWSURFACE2 s, LPVOID *dd) { *dd = s->dd; return DD_OK; }
HRESULT IDirectDrawSurface2_GetAttachedSurface(LPDIRECTDRAWSURFACE2 s, LPDDSCAPS, LPDIRECTDRAWSURFACE2 *out) {
  if (!s->attached) return DDERR_NOTFOUND; s->attached->refs++; *out = s->attached; return DD_OK; }
HRESULT IDirectDrawSurface2_AddAttachedSurface(LPDIRECTDRAWSURFACE2 s, LPDIRECTDRAWSURFACE2 c) { c->refs++; s->attached = c; return DD_OK; }
HRESULT IDirectDrawSurface2_DeleteAttachedSurface(LPDIRECTDRAWSURFACE2 s, DWORD, LPDIRECTDRAWSURFACE2 c) {
  if (s->attached == c && c) { s->attached = nullptr; IDirectDrawSurface2_Release(c); } return DD_OK; }
ULONG IDirectDrawPalette_Release(LPDIRECTDRAWPALETTE p) { if (!p) return 0; int r = --p->refs; if (!r) delete p; return r; }
HRESULT IDirectDrawPalette_SetEntries(LPDIRECTDRAWPALETTE p, DWORD, DWORD st, DWORD n, LPPALETTEENTRY e) {
  if (st > 256 || n > 256 - st) return DDERR_INVALIDPARAMS;
  if (n == 0) return DD_OK;
  memcpy(p->e + st, e, n * sizeof *e); return DD_OK; }
HRESULT IDirectDrawPalette_GetEntries(LPDIRECTDRAWPALETTE p, DWORD, DWORD st, DWORD n, LPPALETTEENTRY e) {
  if (st > 256 || n > 256 - st) return DDERR_INVALIDPARAMS;
  if (n == 0) return DD_OK;
  memcpy(e, p->e + st, n * sizeof *e); return DD_OK; }
ULONG IDirectDrawClipper_Release(LPDIRECTDRAWCLIPPER c) { if (!c) return 0; int r = --c->refs; if (!r) delete c; return r; }
HRESULT IDirectDrawClipper_SetHWnd(LPDIRECTDRAWCLIPPER, DWORD, HWND) { return DD_OK; }
HRESULT IDirectDrawClipper_SetClipList(LPDIRECTDRAWCLIPPER, LPRGNDATA, DWORD) { return DD_OK; }
