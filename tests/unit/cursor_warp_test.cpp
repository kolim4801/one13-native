// B-D13a/b: synthetic DirectDraw frame, native SDL warp and Win32 mouse hook.
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "win_api.h"
#include "ddraw.h"

// Supply the game-loop lock used by the overlays in the standalone test.
CRITICAL_SECTION *ja2n_game_loop_cs() {
  static CRITICAL_SECTION lock{};
  return &lock;
}
bool ja2n_sgp_is_shut_down() { return true; }
bool ja2n_sgp_has_active_clock_workers() { return false; }

namespace {
constexpr int kFrameWidth = 640;
constexpr int kFrameHeight = 480;

POINT motion;
int moves;

LRESULT mouse_hook(int, WPARAM msg, LPARAM data) {
  if (msg == WM_MOUSEMOVE) {
    motion = reinterpret_cast<const MOUSEHOOKSTRUCTEX *>(data)->pt;
    ++moves;
  }
  return 0;
}

void pump() {
  MSG msg{};
  PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE);
}

bool check_warp(int x, int y, const SDL_Rect &viewport) {
  moves = 0;
  assert(SetCursorPos(x, y));
  pump();
  int wx, wy;
  SDL_GetMouseState(&wx, &wy);
  POINT cursor{};
  assert(GetCursorPos(&cursor));
  printf("warp (%d,%d): window (%d,%d), %d motion event(s) at (%ld,%ld), cursor (%ld,%ld)\n",
         x, y, wx, wy, moves, long(motion.x), long(motion.y), long(cursor.x), long(cursor.y));
  // Test the half-open window bounds of the logical pixel with integer arithmetic.
  const int px = (wx - viewport.x) * kFrameWidth;
  const int py = (wy - viewport.y) * kFrameHeight;
  return x * viewport.w <= px && px < (x + 1) * viewport.w &&
         y * viewport.h <= py && py < (y + 1) * viewport.h &&
         moves > 0 && motion.x == x && motion.y == y && cursor.x == x && cursor.y == y;
}
} // namespace

int main() {
  // Defaults for the headless suite. An explicit presenter/video driver can be
  // supplied to exercise the same round trip on another SDL backend.
  SDL_setenv("SDL_VIDEODRIVER", "dummy", 0);
  SDL_setenv("JA2N_PRESENT", "sdl", 0);
  SDL_setenv("JA2N_RENDER_DRIVER", "software", 0);
  SDL_setenv("JA2N_SCALE", "2", 1);

  HWND hwnd = CreateWindowExA(0, nullptr, "Cursor warp test", 0, 0, 0, kFrameWidth, kFrameHeight,
                             nullptr, nullptr, nullptr, nullptr);
  assert(hwnd);
  SDL_Window *window = nullptr;
  SDL_Event event;
  while (!window && SDL_PollEvent(&event)) {
    if (event.type == SDL_WINDOWEVENT) window = SDL_GetWindowFromID(event.window.windowID);
  }
  assert(window);
  SDL_Renderer *renderer = SDL_GetRenderer(window);
  if (strcmp(SDL_getenv("JA2N_PRESENT"), "gles") == 0) {
    assert(!renderer && SDL_GL_GetCurrentContext());
  } else {
    SDL_RendererInfo info{};
    assert(renderer && SDL_GetRendererInfo(renderer, &info) == 0 && (info.flags & SDL_RENDERER_SOFTWARE));
  }

  LPDIRECTDRAW dd = nullptr;
  LPDIRECTDRAWSURFACE frame = nullptr;
  DDSURFACEDESC desc{};
  desc.dwFlags = DDSD_CAPS;
  desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
  assert(DirectDrawCreate(nullptr, &dd, nullptr) == DD_OK);
  assert(IDirectDraw2_SetDisplayMode(dd, kFrameWidth, kFrameHeight, 16, 0, 0) == DD_OK);
  assert(IDirectDraw2_CreateSurface(dd, &desc, &frame, nullptr) == DD_OK);
  DDBLTFX fill{};
  fill.dwFillColor = 0x07e0;
  assert(IDirectDrawSurface2_Blt(frame, nullptr, nullptr, nullptr, DDBLT_COLORFILL, &fill) == DD_OK);

  HHOOK hook = SetWindowsHookExA(WH_MOUSE, mouse_hook, nullptr, 0);
  assert(hook);
  const struct {
    int width, height;
    SDL_Rect viewport;
  } cases[] = {
    {1280, 1024, {0, 32, 1280, 960}}, // 2x, top and bottom bars
    {1408,  960, {64, 0, 1280, 960}}, // 2x, side bars
    {1024,  720, {32, 0,  960, 720}}, // 1.5x, side bars
  };
  const SDL_Point pixels[] = {
    {0, 0}, {kFrameWidth - 1, 0}, {0, kFrameHeight - 1},
    {kFrameWidth - 1, kFrameHeight - 1}, {97, 401}, {320, 240},
  };

  bool ok = true;
  for (const auto &test : cases) {
    SDL_SetWindowSize(window, test.width, test.height);
    pump();
    int width, height;
    SDL_GetWindowSize(window, &width, &height);
    printf("window %dx%d, expected %dx%d\n", width, height, test.width, test.height);
    assert(width == test.width && height == test.height);
    for (const auto &pixel : pixels) ok &= check_warp(pixel.x, pixel.y, test.viewport);
  }

  UnhookWindowsHookEx(hook);
  IDirectDrawSurface2_Release(frame);
  IDirectDraw2_Release(dd);
  DestroyWindow(hwnd);
  DeleteCriticalSection(ja2n_game_loop_cs());
  SDL_Quit();
  return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
