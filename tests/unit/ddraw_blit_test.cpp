// Unit tests for DirectDraw surface stretched/keyed blits in ja2_ddraw.cpp.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include "ddraw.h"
#include "ja2_ddraw.h"

namespace {
struct PrimarySnapshot {
  int w = 0, h = 0, dx = 0, dy = 0, dw = 0, dh = 0;
  std::vector<uint16_t> px;
};

bool capture_present(const uint16_t *px, int w, int h, int dx, int dy, int dw, int dh, void *user) {
  auto *s = static_cast<PrimarySnapshot *>(user);
  s->w = w; s->h = h; s->dx = dx; s->dy = dy; s->dw = dw; s->dh = dh;
  s->px.assign(px, px + (size_t)w * h);
  return true;
}

LPDIRECTDRAWSURFACE2 make_surface(LPDIRECTDRAW2 dd, DWORD w, DWORD h, bool primary = false) {
  DDSURFACEDESC d{};
  d.dwFlags = primary ? (DDSD_CAPS | DDSD_BACKBUFFERCOUNT) : (DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT);
  d.ddsCaps.dwCaps = primary ? (DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX) : DDSCAPS_OFFSCREENPLAIN;
  if (!primary) { d.dwWidth = w; d.dwHeight = h; }
  if (primary) d.dwBackBufferCount = 1;
  LPDIRECTDRAWSURFACE s = nullptr;
  assert(IDirectDraw2_CreateSurface(dd, &d, &s, nullptr) == DD_OK && s);
  return s;
}

void fill_surface(LPDIRECTDRAWSURFACE2 s, uint16_t color) {
  DDBLTFX fx{};
  fx.dwFillColor = color;
  assert(IDirectDrawSurface2_Blt(s, nullptr, nullptr, nullptr, DDBLT_COLORFILL, &fx) == DD_OK);
}

uint16_t get_px(LPDIRECTDRAWSURFACE2 s, int x, int y) {
  DDSURFACEDESC d{};
  assert(IDirectDrawSurface2_Lock(s, nullptr, &d, 0, nullptr) == DD_OK);
  uint16_t v = *(const uint16_t *)((const uint8_t *)d.lpSurface + (size_t)y * d.lPitch + x * 2);
  IDirectDrawSurface2_Unlock(s, nullptr);
  return v;
}

void set_px(LPDIRECTDRAWSURFACE2 s, int x, int y, uint16_t v) {
  DDSURFACEDESC d{};
  assert(IDirectDrawSurface2_Lock(s, nullptr, &d, 0, nullptr) == DD_OK);
  *(uint16_t *)((uint8_t *)d.lpSurface + (size_t)y * d.lPitch + x * 2) = v;
  IDirectDrawSurface2_Unlock(s, nullptr);
}
} // namespace

int main() {
  LPDIRECTDRAW raw_dd = nullptr;
  LPDIRECTDRAW2 dd = nullptr;
  assert(DirectDrawCreate(nullptr, &raw_dd, nullptr) == DD_OK);
  assert(IDirectDraw_QueryInterface(raw_dd, IID_IDirectDraw2, (LPVOID *)&dd) == DD_OK);
  assert(IDirectDraw2_SetDisplayMode(dd, 160, 120, 16, 0, 0) == DD_OK);

  LPDIRECTDRAWSURFACE2 prim = make_surface(dd, 160, 120, true);
  fill_surface(prim, 0x0000);
  PrimarySnapshot init_snap{};
  assert(ja2_ddraw_present_primary(capture_present, &init_snap) == 1);

  // 1. 2x upscale matching AimMembers 48x43 -> 96x86
  LPDIRECTDRAWSURFACE2 src48 = make_surface(dd, 48, 43);
  fill_surface(src48, 0x001F);
  set_px(src48, 0, 0, 0xF800);
  set_px(src48, 47, 42, 0x07E0);
  RECT sr{0, 0, 48, 43}, dr{10, 12, 106, 98};
  assert(IDirectDrawSurface2_Blt(prim, &dr, src48, &sr, DDBLT_WAIT, nullptr) == DD_OK);
  for (int y = 0; y < 86; y++) {
    for (int x = 0; x < 96; x++) {
      uint16_t want = (x < 2 && y < 2) ? 0xF800 : (x >= 94 && y >= 84) ? 0x07E0 : 0x001F;
      assert(get_px(prim, 10 + x, 12 + y) == want);
    }
  }
  assert(get_px(prim, 9, 12) == 0x0000 && get_px(prim, 106, 97) == 0x0000);
  PrimarySnapshot stretch_snap{};
  assert(ja2_ddraw_present_primary(capture_present, &stretch_snap) == 1);
  assert(stretch_snap.dx == 10 && stretch_snap.dy == 12 && stretch_snap.dw == 96 && stretch_snap.dh == 86);

  // 2. Downscale + DDBLT_KEYSRC color key transparency
  LPDIRECTDRAWSURFACE2 src40 = make_surface(dd, 40, 20);
  DDCOLORKEY ck{0xF81F, 0xF81F};
  assert(IDirectDrawSurface2_SetColorKey(src40, 0, &ck) == DD_OK);
  fill_surface(src40, 0xF81F);
  for (int y = 0; y < 20; y++)
    for (int x = 20; x < 40; x++)
      set_px(src40, x, y, 0xFFE0);
  LPDIRECTDRAWSURFACE2 dst20 = make_surface(dd, 20, 10);
  fill_surface(dst20, 0x1234);
  RECT s2{0, 0, 40, 20}, d2{0, 0, 20, 10};
  assert(IDirectDrawSurface2_Blt(dst20, &d2, src40, &s2, DDBLT_KEYSRC, nullptr) == DD_OK);
  for (int y = 0; y < 10; y++)
    for (int x = 0; x < 20; x++)
      assert(get_px(dst20, x, y) == (x < 10 ? 0x1234 : 0xFFE0));

  // 3. Partial off-screen destination clip preserves scale mapping
  LPDIRECTDRAWSURFACE2 src4 = make_surface(dd, 4, 4);
  fill_surface(src4, 0x1111);
  for (int y = 0; y < 4; y++)
    for (int x = 2; x < 4; x++)
      set_px(src4, x, y, 0x2222);
  LPDIRECTDRAWSURFACE2 dst12 = make_surface(dd, 12, 12);
  fill_surface(dst12, 0x9999);
  RECT s3{0, 0, 4, 4}, d3{-4, -4, 4, 4}; // 8x8 stretched rect, only [0,4)x[0,4) intersects
  assert(IDirectDrawSurface2_Blt(dst12, &d3, src4, &s3, 0, nullptr) == DD_OK);
  for (int y = 0; y < 4; y++)
    for (int x = 0; x < 4; x++)
      assert(get_px(dst12, x, y) == 0x2222);
  assert(get_px(dst12, 4, 0) == 0x9999 && get_px(dst12, 0, 4) == 0x9999);

  // 4. Self-blit stretch (d == s) does not corrupt source while stretching rightwards
  LPDIRECTDRAWSURFACE2 self = make_surface(dd, 16, 8);
  fill_surface(self, 0x0000);
  for (int y = 0; y < 4; y++)
    for (int x = 0; x < 4; x++)
      set_px(self, x, y, 0xABCD);
  RECT s4{0, 0, 4, 4}, d4{2, 0, 10, 8};
  assert(IDirectDrawSurface2_Blt(self, &d4, self, &s4, 0, nullptr) == DD_OK);
  for (int y = 0; y < 8; y++)
    for (int x = 2; x < 10; x++)
      assert(get_px(self, x, y) == 0xABCD);

  IDirectDrawSurface2_Release(self);
  IDirectDrawSurface2_Release(dst12);
  IDirectDrawSurface2_Release(src4);
  IDirectDrawSurface2_Release(dst20);
  IDirectDrawSurface2_Release(src40);
  IDirectDrawSurface2_Release(src48);
  IDirectDrawSurface2_Release(prim);
  IDirectDraw2_Release(dd);
  printf("ddraw_blit_test: all passed\n");
  return 0;
}
