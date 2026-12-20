// T-1a: run the real scripted input pump against synthetic screens and SDL ticks.
#include <SDL.h>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <sys/wait.h>
#include <unistd.h>
#include "screenids.h"
#include "win_api.h"

unsigned int guiCurrentScreen = MAINMENU_SCREEN;

CRITICAL_SECTION *ja2n_game_loop_cs() {
  static CRITICAL_SECTION lock{};
  return &lock;
}
bool ja2n_sgp_is_shut_down() { return true; }
bool ja2n_sgp_has_active_clock_workers() { return false; }

namespace {
constexpr Uint32 kWindowStart = 1000;
constexpr Uint32 kWaitAt = 100;
constexpr Uint32 kTimeoutAt = kWaitAt + 20000;
Uint32 ticks = kWindowStart;

void check(bool ok, const char *message) {
  if (ok) return;
  std::fprintf(stderr, "FAIL at window time %u ms: %s\n", ticks - kWindowStart, message);
  std::_Exit(EXIT_FAILURE);
}

int SDLCALL watch_keys(void *, SDL_Event *event) {
  // Also observe SDL events that may be pushed just before an exit, before PeekMessage can see them.
  if (event->type == SDL_KEYDOWN || event->type == SDL_KEYUP) {
    const auto key = event->key.keysym.sym;
    if (key == SDLK_F2 || key == SDLK_F3)
      check(guiCurrentScreen == GAME_SCREEN, "script pushed a follow-up key before GAME_SCREEN");
  }
  return 1;
}

HWND start_window() {
  SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
  SDL_setenv("JA2N_PRESENT", "sdl", 1);
  SDL_setenv("JA2N_RENDER_DRIVER", "software", 1);
  SDL_setenv("JA2N_SCALE", "1", 1);
  SDL_setenv("JA2N_INPUT_CLOCK", "wall", 1);
  SDL_setenv("JA2N_EXIT_AFTER_MS", "0", 1);
  SDL_setenv("JA2N_SCREENSHOT", "", 1);
  SDL_setenv("JA2N_VPAD", "0", 1);
  SDL_setenv("JA2N_INPUT", "10:key:F1;100:wait:screen,GAME;100:key:F2;120:key:F3", 1);
  HWND hwnd = CreateWindowExA(0, nullptr, "wait:screen test", 0, 0, 0, 640, 480,
                             nullptr, nullptr, nullptr, nullptr);
  if (!hwnd) std::fprintf(stderr, "%s\n", SDL_GetError());
  check(hwnd != nullptr, "create SDL dummy window");
  SDL_AddEventWatch(watch_keys, nullptr);
  return hwnd;
}

void expect_keys_at(Uint32 elapsed, UINT message = 0, WPARAM key = 0) {
  ticks = kWindowStart + elapsed;
  MSG msg{};
  auto next_key = [&] { return PeekMessageA(&msg, nullptr, WM_KEYDOWN, WM_KEYUP, PM_REMOVE); };
  if (message != 0) {
    check(next_key() && msg.message == message && msg.wParam == key, "expected scripted key message");
  }
  check(!next_key(), "unexpected scripted key message");
}

void reach_wait() {
  expect_keys_at(10, WM_KEYDOWN, VK_F1);
  expect_keys_at(70, WM_KEYUP, VK_F1);
  expect_keys_at(kWaitAt);
}

void timeout_case() {
  check(std::atexit([] {
    check(ticks == kWindowStart + kTimeoutAt, "timeout must occur at 20,000 ms of observed mismatch");
  }) == 0, "register timeout clock check");
  start_window();
  reach_wait();
  expect_keys_at(120);
  expect_keys_at(kTimeoutAt - 1);
  expect_keys_at(kTimeoutAt);
  check(false, "a persistent screen mismatch must terminate the process");
}
} // namespace

extern "C" Uint32 SDLCALL __wrap_SDL_GetTicks() { return ticks; }

int main() {
  // Each scenario starts with a fresh script. Fork before SDL starts any threads.
  const pid_t child = fork();
  check(child >= 0, "fork timeout test");
  if (child == 0) timeout_case();
  int status = 0;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  check(waited == child, "wait for timeout test");
  if (!WIFEXITED(status) || WEXITSTATUS(status) != 70) {
    std::fprintf(stderr, "FAIL: expected timeout exit 70, got wait status %#x\n", unsigned(status));
    return EXIT_FAILURE;
  }

  const HWND hwnd = start_window();
  reach_wait();
  expect_keys_at(120);
  guiCurrentScreen = MAP_SCREEN;
  expect_keys_at(600);
  guiCurrentScreen = GAME_SCREEN;
  expect_keys_at(2100, WM_KEYDOWN, VK_F2);
  expect_keys_at(2119);
  expect_keys_at(2120, WM_KEYDOWN, VK_F3);
  expect_keys_at(2160, WM_KEYUP, VK_F2);
  expect_keys_at(2180, WM_KEYUP, VK_F3);

  SDL_DelEventWatch(watch_keys, nullptr);
  DestroyWindow(hwnd);
  SDL_Quit();
  return EXIT_SUCCESS;
}
