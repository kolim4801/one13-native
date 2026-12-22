// sdl_win.cpp - SDL2 backing for the Win32 window, message, timer, hook and key-state API the game uses
// (D-019 rendering, D-024 loop, D-025 input). Own code. Built when JA2_SDL is defined (CMake option, D-026);
// otherwise win_api_posix.cpp provides headless stubs.
//
// Model: one window. GetMessage/PeekMessage pump SDL events on the main thread into a Win32-style
// message queue, call the WH_MOUSE hook for mouse events (as Win32 does inside GetMessage), synthesise
// WM_TIMER for SetTimer timers when the queue is empty, and present the DirectDraw primary surface.
// Pacing follows the original (D-031 rev. 2): WM_TIMER at the SetTimer period (USER_TIMER_MINIMUM 10 ms, as
// Win32 with timeBeginPeriod(1)), game time from the 10 ms timeSetEvent clock (Timer Control.cpp, unchanged).
// A frame is presented only when the primary/cursor surface changed (ja2_ddraw_frame_gen), at most once per
// kPresentMinMs (safety ceiling ~60 Hz); the cursor is drawn live on mouse motion. Between timers the main
// thread sleeps in SDL_WaitEventTimeout (woken early by input).
// Render path (B-D20 / P-7): one RGB565 streaming texture uploaded only on the dirty rect the game redrew
// (ja2_ddraw_present_primary), scaled by the renderer. Prefers an accelerated backend (GPU scale) with vsync,
// falls back to software. Default is the direct GLES2 presenter (gles_present.cpp: RGB565 texture, no CPU
// conversion; JA2N_PRESENT=sdl skips it). Env: JA2N_RENDER_DRIVER forces an SDL backend (opengles2/opengl/software),
// JA2N_SCALE_QUALITY sets the scale filter (default "1" linear, matching the default [Native] filter=linear preset; "0"/nearest, "2"/best). Test hooks (env): JA2N_SCREENSHOT=<file.bmp, may contain %d> with JA2N_SCREENSHOT_MS=<ms[,ms...]>
// after window creation, JA2N_EXIT_AFTER_MS=<ms> posts WM_QUIT, JA2N_SCALE=<n> window scale (default 2; both
// JA2N_SCALE/JA2N_SCALE_QUALITY are seeded from [Native] scale=/filter= of Ja2.ini at window creation, env winning),
// JA2N_INPUT=<ms>:<action>[;...] scripted input pushed as real SDL events (so the normal translation runs);
// Times are on a script clock that pauses while the game is busy (see g_script_stall); JA2N_EXIT_AFTER_MS stays wall time.
// actions: click:x,y[,holdms] (left, default hold 80 ms), rclick:x,y[,holdms], move:x,y (640x480 logical coords), key:<SDL key name, e.g. Return>.
#ifdef JA2_SDL
#include "ja2n_profile.h"
#include "pad.h"
#include "pad_mapper.h"
#include "pad_overlay.h"
#include "touch.h"
#include "gles_present.h"
#include "xbr_gl.h"
#include "coop.h"
#include "ja2_sdl_audio.h"
#include "ja2n_lang.h"  // ja2n_native_ini: [Native] scale=/filter= (H-2)
#include "scale_ini.h"
#include "screenids.h"
#include "strategy_actions_game.h"
#include "tactical_actions_game.h"
#include "side_fields.h"
#include <atomic>
#if defined(__aarch64__)
#include <arm_neon.h>
#elif defined(__SSE2__)
#include <emmintrin.h>
#endif
#if defined(__APPLE__)
extern bool ja2_tactical_actions_pointer(Ja2TacticalPointer, int, int, Ja2TacticalPointerDevice, bool) __attribute__((weak_import));
extern void ja2_tactical_actions_cancel_pointer() __attribute__((weak_import));
extern bool ja2_strategy_touch_pointer(Ja2TacticalPointer, int, int, Ja2TacticalPointerDevice, bool) __attribute__((weak_import));
extern "C" bool ja2_side_fields_frame(const Ja2SideLayout *, Ja2SideFrame *) __attribute__((weak_import));
extern "C" bool ja2_side_fields_pointer(Ja2SidePointerEvent, Ja2SidePoint, Ja2TacticalPointerDevice, bool) __attribute__((weak_import));
#elif defined(__ELF__)
extern bool ja2_tactical_actions_pointer(Ja2TacticalPointer, int, int, Ja2TacticalPointerDevice, bool) __attribute__((weak));
extern void ja2_tactical_actions_cancel_pointer() __attribute__((weak));
extern bool ja2_strategy_touch_pointer(Ja2TacticalPointer, int, int, Ja2TacticalPointerDevice, bool) __attribute__((weak));
extern "C" bool ja2_side_fields_frame(const Ja2SideLayout *, Ja2SideFrame *) __attribute__((weak));
extern "C" bool ja2_side_fields_pointer(Ja2SidePointerEvent, Ja2SidePoint, Ja2TacticalPointerDevice, bool) __attribute__((weak));
#endif
// T-1 wait:screen reads the game's current screen (weak: test binaries without gameloop.cpp)
#ifdef __ELF__
extern unsigned int guiCurrentScreen __attribute__((weak));
// E-5-Lang-2a4c: runs a one-shot Lua chunk in a fresh NPC-script state (LuaInitNPCs.cpp, extern "C")
extern "C" int JA2N_LuaRunChunk( const char *chunk ) __attribute__((weak));
#define JA2N_WEAK_REF(sym) (&(sym) != nullptr)
#else
extern unsigned int guiCurrentScreen;
extern "C" int JA2N_LuaRunChunk( const char *chunk );
#define JA2N_WEAK_REF(sym) (true)
#endif
#include <SDL.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <unistd.h>
#endif
#include <algorithm>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include "win_types.h"
#include "win_api.h"
#include "ja2_ddraw.h"
#ifndef MAKELPARAM
#define MAKELPARAM(l, h) ((LPARAM)(DWORD)(((WORD)(l)) | ((DWORD)(WORD)(h) << 16)))
#endif

// CO-10-Rest: owned-merc mark rects (coop_game.cpp; weak, so this file still links without the game glue).
#ifdef __ELF__
int ja2n_coop_marks(ja2n::coop::Mark *out, int max) __attribute__((weak));
#define JA2N_HAVE_COOP_MARKS (ja2n_coop_marks != nullptr)
#else
int ja2n_coop_marks(ja2n::coop::Mark *out, int max);
#define JA2N_HAVE_COOP_MARKS (true)
#endif
CRITICAL_SECTION *ja2n_game_loop_cs();  // sgp.cpp accessor for its static gcsGameLoop

namespace {
std::recursive_mutex g_m;                     // queue, timers, key state, cursor position
std::deque<MSG> g_queue;
WNDPROC g_wndproc = nullptr;
HWND g_hwnd = (HWND)(ULONG_PTR)0x1;
HOOKPROC g_mouse_hook = nullptr;
SDL_Window *g_win = nullptr;
SDL_Renderer *g_ren = nullptr;
SDL_Texture *g_tex = nullptr;
// Direct GLES2 presenter (gles_present.cpp, P-1/P-7): RGB565 texture, no CPU conversion. When true there is no
// SDL_Renderer (g_ren == nullptr) and real mouse events are mapped window -> logical here (SDL does it for g_ren).
bool g_gl = false, g_stretch = false, g_linear = true, g_integer_scale = false, g_crt = false;
static bool g_side_fields_pref = false;
bool g_side_fields = false, g_side_visible = false;
bool g_fit_strategy_canvas = false;
bool uses_side_layout() { return g_side_fields || g_fit_strategy_canvas; }
bool g_strategy_view = false;
std::atomic<unsigned> g_presented_strategy_actions{0};
bool g_modular_display = false;
bool g_side_host_cursor = false;
bool g_side_cancel_pending = false;
bool g_tactical_cancel_pending = false;
bool g_tactical_left_down[3] = {false, false, false};
Ja2SidePresses g_side_mouse{};
Ja2SideFrame g_side_frame{};
bool g_side_frame_ok = false;
Ja2SideLayout g_side_frame_layout{};
SDL_Texture *g_side_textures[2]{};
bool g_side_sdl_uploaded = false;
uint64_t g_side_sdl_generation[2]{};
std::string g_side_sdl_readback;
enum VisualMode { VisualLinear, VisualSharp, VisualInteger, VisualCrt, VisualXbr, VisualCount };
int g_visual = VisualLinear;
int g_tex_w = 0, g_tex_h = 0, g_init_w = 640, g_init_h = 480;
// Streaming texture format (B-D20 / P-7): RGB565 to upload the game's back buffer directly (no CPU
// conversion) when the renderer supports it natively; otherwise a 32-bit format with a per-upload
// RGB565 -> ARGB conversion of the dirty rows only. Chosen once at renderer creation.
Uint32 g_tex_fmt = SDL_PIXELFORMAT_RGB565; bool g_tex_convert = false;
std::vector<SDL_Rect> g_crt_rects;
int g_touch_ring_key = -1;
int touch_ring_key() { int x = 0, y = 0; float p = 0; return ja2n_touch_ring(&x, &y, &p) ? 1 + (int)(p * 12) : 0; }
std::thread::id g_main;
POINT g_cursor = {0, 0};
bool g_vk[256];
Uint32 g_t0 = 0, g_last_present = 0;
// Safety ceiling for presented frames (D-031 rev. 2): not a game-logic cap; GameLoop and game time run at the
// original rates. A changed frame skipped by the ceiling is presented on the next wake-up.
constexpr Uint32 kPresentMinMs = 16;
unsigned g_presented_gen = ~0u; bool g_present_pending = false;
Uint32 g_stat_t = 0, g_stat_loops = 0, g_stat_frames = 0; bool g_stat = false; // JA2N_PACING=1: 5 s rate log
struct WinTimer { HWND hwnd; UINT_PTR id; UINT ms; TIMERPROC proc; Uint32 next; };
std::vector<WinTimer> g_timers;
std::vector<Uint32> g_shot_ms; size_t g_shot_next = 0; std::string g_shot_path; Uint32 g_exit_ms = 0;
struct ScriptEv { Uint32 t; SDL_Event e; };
std::vector<ScriptEv> g_script; size_t g_script_next = 0;
// Script clock = wall clock minus g_script_stall: when the game was busy (load, video) and an event comes due more
// than kScriptLateMs late, the rest of the script and the screenshots are shifted by that lateness, so relative
// timing survives stalls and a burst of overdue clicks cannot collapse into one frame (P-1 flow reliability).
constexpr Uint32 kScriptLateMs = 30; Uint32 g_script_stall = 0;
// T-1 JA2N_INPUT_CLOCK=loop: the script clock advances with wall time but by at most kLoopStepMaxMs per GameLoop,
// so on slow devices (VIM1S proxy: 200 ms frames) the script slows down with the game instead of outrunning its UI.
constexpr Uint32 kLoopStepMaxMs = 25; bool g_loop_clock = false; Uint32 g_sclock = 0, g_sclock_wall = 0;
// wait:screen,<NAME|id> holds the script until guiCurrentScreen (file scope, above) matches
constexpr int kEvExit = 3, kEvWaitScreen = 4, kEvLua = 5; Uint32 g_wait_since = 0, g_wait_miss = 0; // wall ms when a wait step started blocking (0 = none) and of the last poll that observed the mismatch

bool on_main() { return std::this_thread::get_id() == g_main; }
POINT cursor_pos() {
  std::lock_guard<std::recursive_mutex> g(g_m);
  return g_cursor;
}
void update_cursor(int x, int y) {
  std::lock_guard<std::recursive_mutex> g(g_m);
  g_cursor = {x, y};
}
void post(HWND h, UINT m, WPARAM w, LPARAM l) {
  std::lock_guard<std::recursive_mutex> g(g_m);
  MSG msg{}; msg.hwnd = h; msg.message = m; msg.wParam = w; msg.lParam = l; msg.time = SDL_GetTicks(); msg.pt = g_cursor;
  g_queue.push_back(msg);
}

// ---- keyboard: SDL keycode -> Win32 virtual key, SDL scancode -> PC set-1 scancode (+ extended flag)
UINT vk_from(const SDL_Keysym &k) {
  SDL_Keycode c = k.sym; bool num = (SDL_GetModState() & KMOD_NUM) != 0;
  if (c >= SDLK_a && c <= SDLK_z) return 'A' + (c - SDLK_a);
  if (c >= SDLK_0 && c <= SDLK_9) return '0' + (c - SDLK_0);
  if (c >= SDLK_F1 && c <= SDLK_F12) return VK_F1 + (c - SDLK_F1);
  switch (c) {
  case SDLK_BACKSPACE: return VK_BACK; case SDLK_TAB: return VK_TAB; case SDLK_RETURN: case SDLK_KP_ENTER: return VK_RETURN;
  case SDLK_ESCAPE: return VK_ESCAPE; case SDLK_SPACE: return VK_SPACE; case SDLK_PAUSE: return VK_PAUSE;
  case SDLK_LSHIFT: case SDLK_RSHIFT: return VK_SHIFT; case SDLK_LCTRL: case SDLK_RCTRL: return VK_CONTROL;
  case SDLK_LALT: case SDLK_RALT: return VK_MENU; case SDLK_CAPSLOCK: return VK_CAPITAL;
  case SDLK_PAGEUP: return VK_PRIOR; case SDLK_PAGEDOWN: return VK_NEXT; case SDLK_END: return VK_END; case SDLK_HOME: return VK_HOME;
  case SDLK_LEFT: return VK_LEFT; case SDLK_UP: return VK_UP; case SDLK_RIGHT: return VK_RIGHT; case SDLK_DOWN: return VK_DOWN;
  case SDLK_PRINTSCREEN: return VK_SNAPSHOT; case SDLK_INSERT: return VK_INSERT; case SDLK_DELETE: return VK_DELETE;
  case SDLK_LGUI: return VK_LWIN; case SDLK_RGUI: return VK_RWIN; case SDLK_APPLICATION: return VK_APPS;
  case SDLK_NUMLOCKCLEAR: return VK_NUMLOCK; case SDLK_SCROLLLOCK: return VK_SCROLL;
  case SDLK_KP_MULTIPLY: return VK_MULTIPLY; case SDLK_KP_PLUS: return VK_ADD; case SDLK_KP_MINUS: return VK_SUBTRACT;
  case SDLK_KP_DIVIDE: return VK_DIVIDE;
  case SDLK_KP_PERIOD: return num ? VK_DECIMAL : VK_DELETE;
  case SDLK_KP_0: return num ? VK_NUMPAD0 : VK_INSERT; case SDLK_KP_1: return num ? VK_NUMPAD1 : VK_END;
  case SDLK_KP_2: return num ? VK_NUMPAD2 : VK_DOWN;   case SDLK_KP_3: return num ? VK_NUMPAD3 : VK_NEXT;
  case SDLK_KP_4: return num ? VK_NUMPAD4 : VK_LEFT;   case SDLK_KP_5: return num ? VK_NUMPAD5 : VK_CLEAR;
  case SDLK_KP_6: return num ? VK_NUMPAD6 : VK_RIGHT;  case SDLK_KP_7: return num ? VK_NUMPAD7 : VK_HOME;
  case SDLK_KP_8: return num ? VK_NUMPAD8 : VK_UP;     case SDLK_KP_9: return num ? VK_NUMPAD9 : VK_PRIOR;
  case SDLK_SEMICOLON: return VK_OEM_1; case SDLK_EQUALS: return VK_OEM_PLUS; case SDLK_COMMA: return VK_OEM_COMMA;
  case SDLK_MINUS: return VK_OEM_MINUS; case SDLK_PERIOD: return VK_OEM_PERIOD; case SDLK_SLASH: return VK_OEM_2;
  case SDLK_BACKQUOTE: return VK_OEM_3; case SDLK_LEFTBRACKET: return VK_OEM_4; case SDLK_BACKSLASH: return VK_OEM_5;
  case SDLK_RIGHTBRACKET: return VK_OEM_6; case SDLK_QUOTE: return VK_OEM_7;
  default: break;
  }
  if (c > 0 && c < 0x80 && c >= 'a' && c <= 'z') return c - 32;
  return 0;
}
// returns set-1 code | 0x100 for extended keys
UINT scan_from(SDL_Scancode s) {
  static const struct { SDL_Scancode s; UINT c; } t[] = {
    {SDL_SCANCODE_ESCAPE,0x01},{SDL_SCANCODE_1,0x02},{SDL_SCANCODE_2,0x03},{SDL_SCANCODE_3,0x04},{SDL_SCANCODE_4,0x05},
    {SDL_SCANCODE_5,0x06},{SDL_SCANCODE_6,0x07},{SDL_SCANCODE_7,0x08},{SDL_SCANCODE_8,0x09},{SDL_SCANCODE_9,0x0A},
    {SDL_SCANCODE_0,0x0B},{SDL_SCANCODE_MINUS,0x0C},{SDL_SCANCODE_EQUALS,0x0D},{SDL_SCANCODE_BACKSPACE,0x0E},
    {SDL_SCANCODE_TAB,0x0F},{SDL_SCANCODE_Q,0x10},{SDL_SCANCODE_W,0x11},{SDL_SCANCODE_E,0x12},{SDL_SCANCODE_R,0x13},
    {SDL_SCANCODE_T,0x14},{SDL_SCANCODE_Y,0x15},{SDL_SCANCODE_U,0x16},{SDL_SCANCODE_I,0x17},{SDL_SCANCODE_O,0x18},
    {SDL_SCANCODE_P,0x19},{SDL_SCANCODE_LEFTBRACKET,0x1A},{SDL_SCANCODE_RIGHTBRACKET,0x1B},{SDL_SCANCODE_RETURN,0x1C},
    {SDL_SCANCODE_LCTRL,0x1D},{SDL_SCANCODE_A,0x1E},{SDL_SCANCODE_S,0x1F},{SDL_SCANCODE_D,0x20},{SDL_SCANCODE_F,0x21},
    {SDL_SCANCODE_G,0x22},{SDL_SCANCODE_H,0x23},{SDL_SCANCODE_J,0x24},{SDL_SCANCODE_K,0x25},{SDL_SCANCODE_L,0x26},
    {SDL_SCANCODE_SEMICOLON,0x27},{SDL_SCANCODE_APOSTROPHE,0x28},{SDL_SCANCODE_GRAVE,0x29},{SDL_SCANCODE_LSHIFT,0x2A},
    {SDL_SCANCODE_BACKSLASH,0x2B},{SDL_SCANCODE_Z,0x2C},{SDL_SCANCODE_X,0x2D},{SDL_SCANCODE_C,0x2E},{SDL_SCANCODE_V,0x2F},
    {SDL_SCANCODE_B,0x30},{SDL_SCANCODE_N,0x31},{SDL_SCANCODE_M,0x32},{SDL_SCANCODE_COMMA,0x33},{SDL_SCANCODE_PERIOD,0x34},
    {SDL_SCANCODE_SLASH,0x35},{SDL_SCANCODE_RSHIFT,0x36},{SDL_SCANCODE_KP_MULTIPLY,0x37},{SDL_SCANCODE_LALT,0x38},
    {SDL_SCANCODE_SPACE,0x39},{SDL_SCANCODE_CAPSLOCK,0x3A},{SDL_SCANCODE_F1,0x3B},{SDL_SCANCODE_F2,0x3C},{SDL_SCANCODE_F3,0x3D},
    {SDL_SCANCODE_F4,0x3E},{SDL_SCANCODE_F5,0x3F},{SDL_SCANCODE_F6,0x40},{SDL_SCANCODE_F7,0x41},{SDL_SCANCODE_F8,0x42},
    {SDL_SCANCODE_F9,0x43},{SDL_SCANCODE_F10,0x44},{SDL_SCANCODE_NUMLOCKCLEAR,0x45},{SDL_SCANCODE_SCROLLLOCK,0x46},
    {SDL_SCANCODE_KP_7,0x47},{SDL_SCANCODE_KP_8,0x48},{SDL_SCANCODE_KP_9,0x49},{SDL_SCANCODE_KP_MINUS,0x4A},
    {SDL_SCANCODE_KP_4,0x4B},{SDL_SCANCODE_KP_5,0x4C},{SDL_SCANCODE_KP_6,0x4D},{SDL_SCANCODE_KP_PLUS,0x4E},
    {SDL_SCANCODE_KP_1,0x4F},{SDL_SCANCODE_KP_2,0x50},{SDL_SCANCODE_KP_3,0x51},{SDL_SCANCODE_KP_0,0x52},
    {SDL_SCANCODE_KP_PERIOD,0x53},{SDL_SCANCODE_NONUSBACKSLASH,0x56},{SDL_SCANCODE_F11,0x57},{SDL_SCANCODE_F12,0x58},
    {SDL_SCANCODE_KP_ENTER,0x11C},{SDL_SCANCODE_RCTRL,0x11D},{SDL_SCANCODE_KP_DIVIDE,0x135},{SDL_SCANCODE_PRINTSCREEN,0x137},
    {SDL_SCANCODE_RALT,0x138},{SDL_SCANCODE_HOME,0x147},{SDL_SCANCODE_UP,0x148},{SDL_SCANCODE_PAGEUP,0x149},
    {SDL_SCANCODE_LEFT,0x14B},{SDL_SCANCODE_RIGHT,0x14D},{SDL_SCANCODE_END,0x14F},{SDL_SCANCODE_DOWN,0x150},
    {SDL_SCANCODE_PAGEDOWN,0x151},{SDL_SCANCODE_INSERT,0x152},{SDL_SCANCODE_DELETE,0x153},{SDL_SCANCODE_LGUI,0x15B},
    {SDL_SCANCODE_RGUI,0x15C},{SDL_SCANCODE_APPLICATION,0x15D},
  };
  for (auto &e : t) if (e.s == s) return e.c;
  return 0;
}
struct Modifier {
  UINT vk, left_vk, right_vk;
  SDL_Scancode left_scan, right_scan;
};
constexpr Modifier kModifiers[] = {
  {VK_SHIFT, VK_LSHIFT, VK_RSHIFT, SDL_SCANCODE_LSHIFT, SDL_SCANCODE_RSHIFT},
  {VK_CONTROL, VK_LCONTROL, VK_RCONTROL, SDL_SCANCODE_LCTRL, SDL_SCANCODE_RCTRL},
  {VK_MENU, VK_LMENU, VK_RMENU, SDL_SCANCODE_LALT, SDL_SCANCODE_RALT},
};

// Called with g_m held. The queued key state includes virtual and scripted input
// and reflects this event's position in the queue.
void post_key(UINT vk, UINT sc, bool down, bool repeat) {
  const bool alt = g_vk[VK_MENU];
  DWORD lp = 1 | (sc << 16);
  if (alt) lp |= 1u << 29;
  if (repeat || !down) lp |= 1u << 30;
  if (!down) lp |= 1u << 31;
  g_vk[vk] = down;
  const bool sys = alt || vk == VK_MENU || vk == VK_F10;
  const UINT msg = down ? (sys ? WM_SYSKEYDOWN : WM_KEYDOWN) : (sys ? WM_SYSKEYUP : WM_KEYUP);
  post(g_hwnd, msg, vk, (LPARAM)(LONG)lp);
}

void keyboard_event(const SDL_KeyboardEvent &key) {
  const UINT vk = vk_from(key.keysym);
  if (!vk) return;
  bool down = key.type == SDL_KEYDOWN;
  std::lock_guard<std::recursive_mutex> g(g_m);
  // SGP consumes the generic VK for each modifier. Keep it down until both
  // sides have been released, including SDL releases around a focus change.
  for (const auto &mod : kModifiers) {
    if (vk != mod.vk) continue;
    const bool right = key.keysym.sym == SDL_SCANCODE_TO_KEYCODE(mod.right_scan);
    g_vk[right ? mod.right_vk : mod.left_vk] = down;
    down = g_vk[mod.left_vk] || g_vk[mod.right_vk];
    if (g_vk[vk] == down) return;
    break;
  }
  post_key(vk, scan_from(key.keysym.scancode), down, key.repeat != 0);
}

void release_modifiers() {
  std::lock_guard<std::recursive_mutex> g(g_m);
  for (const auto &mod : kModifiers) {
    if (g_vk[mod.vk]) {
      const SDL_Scancode scan = g_vk[mod.left_vk] ? mod.left_scan : mod.right_scan;
      post_key(mod.vk, scan_from(scan), false, false);
    }
    g_vk[mod.left_vk] = g_vk[mod.right_vk] = false;
  }
}

void mouse_hook(UINT msg, DWORD data) {
  const POINT cursor = cursor_pos();
  if (g_mouse_hook) {
    MOUSEHOOKSTRUCTEX h{}; h.pt = cursor; h.hwnd = g_hwnd; h.mouseData = data;
    g_mouse_hook(0 /*HC_ACTION*/, msg, (LPARAM)&h);
  }
  post(g_hwnd, msg, 0, MAKELPARAM(cursor.x, cursor.y));
}

void release_mouse_buttons() {
  static constexpr struct { UINT vk, msg; DWORD data; } kButtons[] = {
    {VK_LBUTTON, WM_LBUTTONUP, 0},
    {VK_RBUTTON, WM_RBUTTONUP, 0},
    {VK_MBUTTON, WM_MBUTTONUP, 0},
    {VK_XBUTTON1, WM_XBUTTONUP, XBUTTON1 << 16},
    {VK_XBUTTON2, WM_XBUTTONUP, XBUTTON2 << 16},
  };
  for (const auto &b : kButtons) {
    bool held = false;
    {
      std::lock_guard<std::recursive_mutex> g(g_m);
      held = g_vk[b.vk];
      g_vk[b.vk] = false;
    }
    if (held) mouse_hook(b.msg, b.data);
  }
}

int SDLCALL drop_queued_touch_mouse(void *, SDL_Event *e) {
  if (e->type == SDL_MOUSEMOTION && e->motion.which == SDL_TOUCH_MOUSEID) return 0;
  if ((e->type == SDL_MOUSEBUTTONDOWN || e->type == SDL_MOUSEBUTTONUP) && e->button.which == SDL_TOUCH_MOUSEID) return 0;
  return 1;
}

// Upload only the dirty rect (B-D20). dw/dh == 0 means the picture did not change (cursor-only); the
// texture is left as is and the caller just re-renders the overlay. On (re)create the whole frame is
// uploaded. With g_tex_convert the dirty rows are converted RGB565 -> ARGB directly into the locked texture. Returns
// true on success; false if the texture could not be (re)created or SDL_UpdateTexture failed, so the
// presenter keeps the dirty rect and retries (B-D20/P-7 #2). Runs under the ja2_ddraw presenter lock.
// RGB565 -> opaque ARGB8888 via three small tables (P-1): no per-pixel divides in the converted texture
// path or the cursor overlay. Same rounding as the former c * 255 / 31 (63) expressions.
struct Lut565 { uint32_t r[32], g[64], b[32];
  Lut565() { for (int i = 0; i < 32; ++i) { r[i] = 0xFF000000u | (uint32_t)(i * 255 / 31) << 16; b[i] = (uint32_t)(i * 255 / 31); }
             for (int i = 0; i < 64; ++i) g[i] = (uint32_t)(i * 255 / 63) << 8; } };
const Lut565 g_lut565;
inline uint32_t argb565(uint16_t c) { return g_lut565.r[c >> 11] | g_lut565.g[(c >> 5) & 63] | g_lut565.b[c & 31]; }
bool upload(const uint16_t *px, int w, int h, int dx, int dy, int dw, int dh, void *) {
  if (g_gl) return gp_upload(px, w, h, dx, dy, dw, dh);
  if (!g_tex || w != g_tex_w || h != g_tex_h) {
    if (g_tex) SDL_DestroyTexture(g_tex);
    g_tex = SDL_CreateTexture(g_ren, g_tex_fmt, SDL_TEXTUREACCESS_STREAMING, w, h);
    if (!g_tex && g_tex_fmt != SDL_PIXELFORMAT_ARGB8888) { // RGB565 texture unavailable: fall back to converted ARGB8888 (P-7 #3)
      fprintf(stderr, "[ja2n] texture %s create failed (%s); falling back to ARGB8888 (converted)\n", SDL_GetPixelFormatName(g_tex_fmt), SDL_GetError());
      g_tex_fmt = SDL_PIXELFORMAT_ARGB8888; g_tex_convert = true;
      g_tex = SDL_CreateTexture(g_ren, g_tex_fmt, SDL_TEXTUREACCESS_STREAMING, w, h);
    }
    if (!g_tex) { fprintf(stderr, "[ja2n] SDL_CreateTexture %dx%d failed: %s\n", w, h, SDL_GetError()); g_tex_w = g_tex_h = 0; return false; }
    g_tex_w = w; g_tex_h = h; if (!g_stretch && !uses_side_layout()) SDL_RenderSetLogicalSize(g_ren, w, h);
    fprintf(stderr, "[ja2n] texture %s%s %dx%d\n", SDL_GetPixelFormatName(g_tex_fmt), g_tex_convert ? " (converted)" : " (direct)", w, h);
    dx = dy = 0; dw = w; dh = h; // full upload on (re)create
  }
  if (dw <= 0 || dh <= 0) return true; // nothing to upload (cursor-only)
  SDL_Rect r{dx, dy, dw, dh}; int rc;
  if (!g_tex_convert) {
    rc = SDL_UpdateTexture(g_tex, &r, px + (size_t)dy * w + dx, w * 2); // source pitch = full row stride
  } else {
    void *locked = nullptr; int pitch = 0;
    rc = SDL_LockTexture(g_tex, &r, &locked, &pitch);
    if (rc == 0) {
      for (int y = 0; y < dh; ++y) {
        const uint16_t *src = px + (size_t)(dy + y) * w + dx;
        uint32_t *dst = (uint32_t *)((uint8_t *)locked + (size_t)y * pitch);
        int x = 0;
#if defined(__aarch64__)
        for (; x + 8 <= dw; x += 8) {
          uint16x8_t c = vld1q_u16(src + x);
          uint16x8_t r5 = vshrq_n_u16(c, 11), g6 = vandq_u16(vshrq_n_u16(c, 5), vdupq_n_u16(63)), b5 = vandq_u16(c, vdupq_n_u16(31));
          uint16x8_t r8 = vshrq_n_u16(vmulq_n_u16(r5, 1053), 7), b8 = vshrq_n_u16(vmulq_n_u16(b5, 1053), 7);
          uint16x8_t g8 = vaddq_u16(vshlq_n_u16(g6, 2), vshrq_n_u16(vmulq_n_u16(g6, 49), 10));
          uint32x4_t lo = vorrq_u32(vorrq_u32(vshlq_n_u32(vmovl_u16(vget_low_u16(r8)), 16), vshlq_n_u32(vmovl_u16(vget_low_u16(g8)), 8)), vorrq_u32(vmovl_u16(vget_low_u16(b8)), vdupq_n_u32(0xff000000u)));
          uint32x4_t hi = vorrq_u32(vorrq_u32(vshlq_n_u32(vmovl_u16(vget_high_u16(r8)), 16), vshlq_n_u32(vmovl_u16(vget_high_u16(g8)), 8)), vorrq_u32(vmovl_u16(vget_high_u16(b8)), vdupq_n_u32(0xff000000u)));
          vst1q_u32(dst + x, lo); vst1q_u32(dst + x + 4, hi);
        }
#elif defined(__SSE2__)
        for (; x + 8 <= dw; x += 8) {
          __m128i c = _mm_loadu_si128((const __m128i *)(src + x)), mask5 = _mm_set1_epi16(31), mask6 = _mm_set1_epi16(63);
          __m128i r5 = _mm_srli_epi16(c, 11), g6 = _mm_and_si128(_mm_srli_epi16(c, 5), mask6), b5 = _mm_and_si128(c, mask5);
          __m128i r8 = _mm_srli_epi16(_mm_mullo_epi16(r5, _mm_set1_epi16(1053)), 7), b8 = _mm_srli_epi16(_mm_mullo_epi16(b5, _mm_set1_epi16(1053)), 7);
          __m128i g8 = _mm_add_epi16(_mm_slli_epi16(g6, 2), _mm_srli_epi16(_mm_mullo_epi16(g6, _mm_set1_epi16(49)), 10));
          __m128i bg = _mm_or_si128(b8, _mm_slli_epi16(g8, 8)), ra = _mm_or_si128(r8, _mm_set1_epi16((short)0xff00));
          _mm_storeu_si128((__m128i *)(dst + x), _mm_unpacklo_epi16(bg, ra));
          _mm_storeu_si128((__m128i *)(dst + x + 4), _mm_unpackhi_epi16(bg, ra));
        }
#endif
        for (; x < dw; ++x) dst[x] = argb565(src[x]);
      }
      SDL_UnlockTexture(g_tex);
    }
  }
  if (rc != 0) { // upload failed: drop the texture so the retry does a clean full re-upload, keep the dirty rect (P-7 #2)
    static bool warned = false; if (!warned) { fprintf(stderr, "[ja2n] texture upload failed: %s\n", SDL_GetError()); warned = true; }
    SDL_DestroyTexture(g_tex); g_tex = nullptr; g_tex_w = g_tex_h = 0; return false;
  }
  return true;
}
// Cursor overlay (D-031): ARGB texture of the game's cursor surface, colour key -> transparent
SDL_Texture *g_cur_tex = nullptr; int g_cur_tex_w = 0, g_cur_tex_h = 0, g_cur_w = 0, g_cur_h = 0, g_cur_hx = 0, g_cur_hy = 0;
SDL_Texture *g_ovl_tex = nullptr;
int g_ovl_tex_w = 0, g_ovl_tex_h = 0, g_ovl_w = 0, g_ovl_h = 0, g_ovl_x = 0, g_ovl_y = 0;
unsigned g_ovl_last_gen = 0;
bool g_ovl_last_vis = false;
int g_ovl_last_lx = 0, g_ovl_last_ly = 0, g_ovl_last_lw = 0, g_ovl_last_lh = 0;

void reset_pad_overlay() {
  if (g_ovl_tex) SDL_DestroyTexture(g_ovl_tex);
  g_ovl_tex = nullptr;
  g_ovl_tex_w = g_ovl_tex_h = 0;
  g_ovl_last_vis = false;
  g_ovl_last_gen = 0;
  g_ovl_last_lx = g_ovl_last_ly = 0;
  g_ovl_last_lw = g_ovl_last_lh = 0;
}

void sync_pad_overlay(const Ja2SideRect &bounds) {
  const bool visible = ja2n_pad_overlay_visible();
  const unsigned generation = ja2n_pad_overlay_generation();
  if (visible == g_ovl_last_vis && generation == g_ovl_last_gen &&
      bounds.x == g_ovl_last_lx && bounds.y == g_ovl_last_ly && bounds.w == g_ovl_last_lw && bounds.h == g_ovl_last_lh) return;

  const uint32_t *pixels = ja2n_pad_overlay_pixels(bounds.w, bounds.h, &g_ovl_w, &g_ovl_h, &g_ovl_x, &g_ovl_y);
  if (pixels) {
    g_ovl_x += bounds.x;
    g_ovl_y += bounds.y;
  }
  if (g_gl) {
    const bool ok = gp_overlay(pixels, g_ovl_w, g_ovl_h, g_ovl_x, g_ovl_y, pixels != nullptr);
    if (!ok) {
      g_ovl_last_vis = false;
      return;
    }
  } else if (pixels) {
    if (!g_ovl_tex || g_ovl_tex_w != g_ovl_w || g_ovl_tex_h != g_ovl_h) {
      if (g_ovl_tex) SDL_DestroyTexture(g_ovl_tex);
      g_ovl_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g_ovl_w, g_ovl_h);
      g_ovl_tex_w = g_ovl_w;
      g_ovl_tex_h = g_ovl_h;
      if (g_ovl_tex) SDL_SetTextureBlendMode(g_ovl_tex, SDL_BLENDMODE_BLEND);
    }
    if (!g_ovl_tex || SDL_UpdateTexture(g_ovl_tex, nullptr, pixels, g_ovl_w * sizeof(*pixels)) != 0) {
      g_ovl_last_vis = false;
      return;
    }
  }
  g_ovl_last_vis = (pixels != nullptr);
  g_ovl_last_gen = generation;
  g_ovl_last_lx = bounds.x;
  g_ovl_last_ly = bounds.y;
  g_ovl_last_lw = bounds.w;
  g_ovl_last_lh = bounds.h;
}
bool g_cur_visible = false; Uint32 g_last_cursor_present = 0; std::vector<uint32_t> g_cur_argb;
// Last uploaded cursor (P-1): the cursor is re-read on every presented frame but rarely changes; an
// identical image (same size, key, pixels) skips the conversion and the texture upload.
std::vector<uint16_t> g_cur_prev; int g_cur_prev_w = 0, g_cur_prev_h = 0; uint16_t g_cur_prev_key = 0;
void upload_cursor(const uint16_t *px, int pitch, int w, int h, int hx, int hy, uint16_t key, void *) {
  if (g_gl) { if (w > g_cur_tex_w || h > g_cur_tex_h) { g_cur_tex_w = std::max(w, 64); g_cur_tex_h = std::max(h, 64); g_cur_prev.clear(); } }
  else if (!g_cur_tex || w > g_cur_tex_w || h > g_cur_tex_h) {
    if (g_cur_tex) SDL_DestroyTexture(g_cur_tex);
    g_cur_tex_w = std::max(w, 64); g_cur_tex_h = std::max(h, 64);
    g_cur_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g_cur_tex_w, g_cur_tex_h);
    if (g_cur_tex) SDL_SetTextureBlendMode(g_cur_tex, SDL_BLENDMODE_BLEND);
    g_cur_prev.clear(); // new texture: contents undefined, upload again
  }
  if (!g_gl && !g_cur_tex) return;
  bool same = !g_cur_prev.empty() && w == g_cur_prev_w && h == g_cur_prev_h && key == g_cur_prev_key;
  for (int y = 0; same && y < h; ++y) same = !memcmp(&px[y * pitch], &g_cur_prev[(size_t)y * w], (size_t)w * 2);
  if (same) { g_cur_hx = hx; g_cur_hy = hy; g_cur_visible = true; return; }
  g_cur_prev.resize((size_t)w * h); g_cur_prev_w = w; g_cur_prev_h = h; g_cur_prev_key = key;
  for (int y = 0; y < h; ++y) memcpy(&g_cur_prev[(size_t)y * w], &px[y * pitch], (size_t)w * 2);
  g_cur_argb.resize((size_t)w * h); // reused buffer: no per-frame allocation once sized
  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x) {
      uint16_t c = px[y * pitch + x];
      g_cur_argb[y * w + x] = c == key ? 0 : argb565(c);
    }
  if (g_gl) gp_cursor(g_cur_argb.data(), w, h);
  else { SDL_Rect r{0, 0, w, h}; SDL_UpdateTexture(g_cur_tex, &r, g_cur_argb.data(), w * 4); }
  g_cur_w = w; g_cur_h = h; g_cur_hx = hx; g_cur_hy = hy; g_cur_visible = true;
}
// CO-10 co-op lockout feedback: a badge in the holder's colour, ringed in the locked-out player's colour, blinks
// in the top-right corner for kBadgeMs (drawn over the frame like the cursor, the game surface is untouched),
// plus a soft blip on an SDL audio device of our own (game sound is still the Phase A stub). Co-op only.
constexpr Uint32 kBadgeMs = 500, kBadgeBlinkMs = 125;
Uint32 g_badge_until = 0; uint16_t g_badge_fill = 0, g_badge_ring = 0; int g_badge_phase = -1; bool g_badge_logged = false;
// CO-10-Rest: the hand-over toast is a steady bar top-centre in the new holder's colour.
constexpr Uint32 kToastMs = ja2n::coop::kToastMs;
Uint32 g_toast_until = 0; uint16_t g_toast_color = 0; int g_toast_player = 0; bool g_toast_logged = false;
bool toast_visible(Uint32 now) { return g_toast_until && (Sint32)(g_toast_until - now) > 0; }
SDL_AudioDeviceID g_blip_dev = 0; bool g_blip_failed = false; Uint32 g_blip_last = 0;
bool g_win_focused = true, g_win_minimized = false;
Uint32 g_audio_init_tick = 0;
Uint32 g_audio_reopen_at = 0;
bool g_audio_reopen_pending = false;
int g_audio_reopen_retries = 0;
bool g_audio_probe_armed = false;
Uint32 g_audio_probe_at = 0;
int badge_phase(Uint32 now) { // -1 = off, 0 = blink off, 1 = blink on
  if (!g_badge_until || (Sint32)(g_badge_until - now) <= 0) return -1;
  return (int)(((g_badge_until - now) / kBadgeBlinkMs) % 2 == 0);
}
void set_565(uint16_t c) { SDL_SetRenderDrawColor(g_ren, (c >> 11) * 255 / 31, ((c >> 5) & 63) * 255 / 63, (c & 31) * 255 / 31, 255); }
// I-4 (PLAN G6): the long-press ring - a hollow white square around the finger that grows with the
// progress (5..14 px radius). Returns the number of fill rects (0 = no ring right now).
int touch_ring_rects(SDL_Rect r[4]) {
  int x = 0, y = 0; float p = 0;
  if (!ja2n_touch_ring(&x, &y, &p)) return 0;
  int rad = (int)(5 + 9 * p), t = 2;
  r[0] = {x - rad, y - rad, 2 * rad, t}; r[1] = {x - rad, y + rad - t, 2 * rad, t};
  r[2] = {x - rad, y - rad, t, 2 * rad}; r[3] = {x + rad - t, y - rad, t, 2 * rad};
  return 4;
}
bool have_frame() { return g_gl ? gp_has_frame() : (g_ren && g_tex); }
void logical_size(int *lw, int *lh) {
  int w = 0, h = 0;
  if (g_gl) gp_logical_size(&w, &h);
  else if (g_ren) { w = g_tex_w; h = g_tex_h; }
  *lw = w > 0 ? w : g_init_w;
  *lh = h > 0 ? h : g_init_h;
}
bool monitor_curved() { return g_gl && gp_monitor_curve_active(); }
bool explicit_pointer_view() { return uses_side_layout() || monitor_curved(); }
bool touch_integer_scale() {
  return !g_stretch && (g_gl ? g_integer_scale : (g_ren && SDL_RenderGetIntegerScale(g_ren) != 0));
}
void touch_drawable_size(int *w, int *h) {
  if (!g_win) return;
  *w = *h = 0;
  if (g_gl) SDL_GL_GetDrawableSize(g_win, w, h);
  else if (g_ren) SDL_GetRendererOutputSize(g_ren, w, h);
  if (*w <= 0 || *h <= 0) SDL_GetWindowSize(g_win, w, h);
}
bool cropped_strategy_view() { return g_strategy_view && !g_stretch && !ja2n_pad_mapper_active(); }

Ja2SideLayout side_layout() {
  int ww = 0, wh = 0, ow = 0, oh = 0, lw = 0, lh = 0;
  SDL_GetWindowSize(g_win, &ww, &wh);
  if (g_gl) SDL_GL_GetDrawableSize(g_win, &ow, &oh);
  else if (g_ren) SDL_GetRendererOutputSize(g_ren, &ow, &oh);
  logical_size(&lw, &lh);
  auto result = ja2_side_layout(ww, wh, ow, oh, lw, lh, !g_stretch, g_integer_scale, g_side_fields);
  if (result.game.w && cropped_strategy_view()) ja2_side_fit_strategy(&result, g_integer_scale, g_side_fields);
  if (monitor_curved()) result.monitor_curve = JA2_MONITOR_CURVE;
  return result;
}
SDL_Rect sdl_rect(const Ja2SideRect &r) { return {r.x, r.y, r.w, r.h}; }
void drain_tactical_cancel_locked() {
  if (g_tactical_cancel_pending) {
    if (ja2_tactical_actions_cancel_pointer) ja2_tactical_actions_cancel_pointer();
    g_tactical_cancel_pending = false;
  }
}
bool tactical_actions_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool visible) {
  if (!ja2_tactical_actions_pointer) return false;
  CRITICAL_SECTION *cs = ja2n_game_loop_cs();
  if (!TryEnterCriticalSection(cs)) {
    if (phase == JA2_TACTICAL_UP) { g_tactical_cancel_pending = true; g_present_pending = true; }
    return false;
  }
  const bool drained = g_tactical_cancel_pending;
  drain_tactical_cancel_locked();
  const bool consumed = ja2_tactical_actions_pointer(phase, x, y, device, visible);
  LeaveCriticalSection(cs);
  if (drained) g_present_pending = true;
  return consumed;
}
void tactical_actions_cancel_pointer() {
  if (!ja2_tactical_actions_cancel_pointer) return;
  CRITICAL_SECTION *cs = ja2n_game_loop_cs();
  if (!TryEnterCriticalSection(cs)) {
    g_tactical_cancel_pending = true;
    g_present_pending = true;
    return;
  }
  g_tactical_cancel_pending = false;
  ja2_tactical_actions_cancel_pointer();
  LeaveCriticalSection(cs);
  g_present_pending = true;
}
const Ja2SideFrame *side_frame(const Ja2SideLayout &layout) {
  if (!ja2_side_fields_frame) return nullptr;
  const bool shown = layout.left.w && !ja2n_pad_mapper_active();
  if (!shown && !g_side_frame_ok && !g_side_cancel_pending) return nullptr;
  CRITICAL_SECTION *cs = ja2n_game_loop_cs();
  if (TryEnterCriticalSection(cs)) {
    drain_tactical_cancel_locked();
    if (g_side_cancel_pending && ja2_side_fields_pointer) {
      ja2_side_fields_pointer(JA2_SIDE_CANCEL, {}, JA2_TACTICAL_POINTER_NONE, false);
      g_side_cancel_pending = false;
    }
    const Ja2SideLayout desired = shown ? layout : Ja2SideLayout{};
    g_side_frame_ok = ja2_side_fields_frame(&desired, &g_side_frame);
    g_side_frame_layout = desired;
    LeaveCriticalSection(cs);
  } else {
    g_present_pending = true;
  }
  return shown && g_side_frame_ok && layout.left.w == g_side_frame_layout.left.w
      && layout.right.w == g_side_frame_layout.right.w && layout.left.h == g_side_frame_layout.left.h
      ? &g_side_frame : nullptr;
}
bool side_pointer(Ja2SidePointerEvent phase, Ja2SidePoint point, Ja2TacticalPointerDevice device, bool visible) {
  if (!ja2_side_fields_pointer) return false;
  CRITICAL_SECTION *cs = ja2n_game_loop_cs();
  if (!TryEnterCriticalSection(cs)) {
    if (phase == JA2_SIDE_UP || phase == JA2_SIDE_CANCEL) { g_side_cancel_pending = true; g_present_pending = true; }
    return false;
  }
  bool drained_cancel = g_tactical_cancel_pending;
  drain_tactical_cancel_locked();
  if (g_side_cancel_pending) {
    ja2_side_fields_pointer(JA2_SIDE_CANCEL, {}, JA2_TACTICAL_POINTER_NONE, false);
    g_side_cancel_pending = false;
    drained_cancel = true;
  }
  const bool consumed = ja2_side_fields_pointer(phase, point, device, visible);
  LeaveCriticalSection(cs);
  if (consumed || drained_cancel || phase == JA2_SIDE_CANCEL) g_present_pending = true;
  return consumed;
}
bool strategy_touch(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed) {
  if (!ja2_strategy_touch_pointer) return false;
  static bool cancel_pending = false;
  CRITICAL_SECTION *cs = ja2n_game_loop_cs();
  if (!TryEnterCriticalSection(cs)) {
    if (phase == JA2_TACTICAL_UP) cancel_pending = true;
    return false;
  }
  if (cancel_pending) {
    ja2_strategy_touch_pointer(JA2_TACTICAL_UP, 0, 0, device, false);
    cancel_pending = false;
  }
  const bool consumed = ja2_strategy_touch_pointer(phase, x, y, device, allowed);
  LeaveCriticalSection(cs);
  return consumed;
}

bool side_hit_ready(const Ja2SideLayout &layout) {
  const auto &last = g_side_frame_layout.right;
  return g_side_visible && last.x == layout.right.x && last.y == layout.right.y
      && last.w == layout.right.w && last.h == layout.right.h;
}
void show_side_cursor(bool show) {
  if (show == g_side_host_cursor) return;
  g_side_host_cursor = show;
  SDL_ShowCursor(show ? SDL_ENABLE : SDL_DISABLE);
  g_present_pending = true;
}
void destroy_side_textures() {
  for (auto &texture : g_side_textures) {
    if (texture) SDL_DestroyTexture(texture);
    texture = nullptr;
  }
  g_side_sdl_uploaded = false;
}
bool render_sdl_fields(const Ja2SideLayout &layout, const Ja2SideFrame *frame) {
  if (!frame) return false;
  const Ja2SideRect rect[2] = {layout.left, layout.right};
  for (unsigned i = 0; i < 2; ++i) {
    int width = 0, height = 0;
    if (g_side_textures[i]) SDL_QueryTexture(g_side_textures[i], nullptr, nullptr, &width, &height);
    bool full = !g_side_sdl_uploaded || rect[i].w != width || rect[i].h != height;
    if (rect[i].w != width || rect[i].h != height) {
      if (g_side_textures[i]) SDL_DestroyTexture(g_side_textures[i]);
      g_side_textures[i] = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STATIC, rect[i].w, rect[i].h);
    }
    if (full || g_side_sdl_generation[i] != frame->side_generation[i]) {
      bool whole = full || frame->side_generation[i] - g_side_sdl_generation[i] != 1;
      int y = whole ? 0 : frame->dirty_y[i], h = whole ? rect[i].h : frame->dirty_h[i];
      if (y < 0 || h <= 0 || y > rect[i].h || h > rect[i].h - y) { y = 0; h = rect[i].h; }
      SDL_Rect band{0, y, rect[i].w, h};
      if (!g_side_textures[i] || SDL_UpdateTexture(g_side_textures[i], &band, frame->pixels[i] + (size_t)y * rect[i].w, rect[i].w * 2) != 0) {
        destroy_side_textures(); return false;
      }
      g_side_sdl_generation[i] = frame->side_generation[i];
    }
  }
  g_side_sdl_uploaded = true;
  for (unsigned i = 0; i < 2; ++i) {
    const SDL_Rect box = sdl_rect(rect[i]);
    SDL_RenderCopy(g_ren, g_side_textures[i], nullptr, &box);
  }
  return true;
}
void apply_visual(bool filter_changed) {
  if (g_gl) gp_set_visual(g_linear, g_stretch, g_integer_scale, g_crt, g_visual == VisualXbr);
  else if (g_ren) {
    int lw, lh; logical_size(&lw, &lh);
    if (filter_changed) {
      SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, g_linear ? "1" : "0");
      if (g_tex) SDL_DestroyTexture(g_tex);
      g_tex = nullptr; // upload() recreates it and uploads the entire primary, even with no dirty rect
      if (g_cur_tex) SDL_DestroyTexture(g_cur_tex);
      g_cur_tex = nullptr; g_cur_tex_w = g_cur_tex_h = 0; g_cur_prev.clear();
    }
    const bool native_layout = g_stretch || uses_side_layout();
    SDL_RenderSetLogicalSize(g_ren, native_layout ? 0 : lw, native_layout ? 0 : lh);
    SDL_RenderSetIntegerScale(g_ren, !native_layout && g_integer_scale ? SDL_TRUE : SDL_FALSE);
  }
  g_presented_gen = ~0u; g_present_pending = true;
}
// CO-10-Rest: flat rect+colour arrays for both present paths - the owned mercs' marks plus, while it runs,
// the hand-over toast on top. Same layer as the badge: over the finished frame, game surface untouched.
constexpr int kCoopMarks = 128;  // 25 mercs x 2 pips + 10 portraits x 2 trims + toast bevel (plenty of room)
int coop_mark_rects(SDL_Rect *r, uint16_t *c, int max, const Ja2SideRect &bounds) {
  if (g_toast_until && !toast_visible(SDL_GetTicks())) { g_toast_until = 0; }  // the current render clears it
  ja2n::coop::Mark mk[kCoopMarks];
  int n = 0;
  { // the collector walks live game state (Menptr, render world), which a JA2N_HISPEED timer-thread game
    // loop mutates under gcsGameLoop: try-enter it (never block the present path on a running tick);
    // reading under the lock is race-free, skipping the marks for one frame is harmless
    CRITICAL_SECTION *cs = ja2n_game_loop_cs();
    if (TryEnterCriticalSection(cs)) {
      n = JA2N_HAVE_COOP_MARKS ? ja2n_coop_marks(mk, kCoopMarks) : 0;
      LeaveCriticalSection(cs);
    }
  }
  int m = 0;
  for (int i = 0; i < n && m < max; ++i, ++m) {
    // clip to the logical screen: neither renderer path may paint into the letterbox margins (the scissor
    // clear ignores the viewport), and SDL_RenderFillRect with logical size does not clip either
    SDL_Rect q{mk[i].x, mk[i].y, mk[i].w, mk[i].h};
    if (q.x < bounds.x) { q.w -= (bounds.x - q.x); q.x = bounds.x; }
    if (q.y < bounds.y) { q.h -= (bounds.y - q.y); q.y = bounds.y; }
    if (q.x + q.w > bounds.x + bounds.w) q.w = bounds.x + bounds.w - q.x;
    if (q.y + q.h > bounds.y + bounds.h) q.h = bounds.y + bounds.h - q.y;
    if (q.w <= 0 || q.h <= 0) { --m; continue; }  // fully outside: dropped, no gap in the arrays
    r[m] = q; c[m] = mk[i].color;
  }
  if (m + 1 < max && toast_visible(SDL_GetTicks())) {
    if (!g_toast_logged) { g_toast_logged = true; fprintf(stderr, "[ja2n] coop: toast P%d %04x shown\n", g_toast_player, g_toast_color); }
    ja2n::coop::ToastRect t = ja2n::coop::toast_rect(bounds.w);
    t.x += bounds.x;
    t.y += bounds.y;
    int bx = std::max(bounds.x, t.x - 1), by = std::max(bounds.y, t.y - 1);
    int bw = std::min(bounds.x + bounds.w - bx, t.w + 2);
    int bh = std::min(bounds.y + bounds.h - by, t.h + 2);
    r[m] = SDL_Rect{bx, by, bw, bh}; c[m] = ja2n::coop::kShadow565; ++m;
    r[m] = SDL_Rect{t.x, t.y, std::min(bounds.x + bounds.w - t.x, t.w), t.h}; c[m] = g_toast_color; ++m;
  }
  return m;
}
void publish_side_visibility(bool visible, const Ja2SideFrame *frame) {
  g_side_visible = visible;
  g_presented_strategy_actions.store(visible && frame ? frame->strategy_actions : 0, std::memory_order_relaxed);
  if (!visible) show_side_cursor(false);
}
void render() {
  g_touch_ring_key = touch_ring_key();
  if ((uses_side_layout() && JA2N_WEAK_REF(guiCurrentScreen)) || g_tactical_cancel_pending) {
    CRITICAL_SECTION *cs = ja2n_game_loop_cs();
    if (TryEnterCriticalSection(cs)) {
      drain_tactical_cancel_locked();
      if (uses_side_layout() && JA2N_WEAK_REF(guiCurrentScreen)) {
        int lw, lh; logical_size(&lw, &lh);
        // The message box paints over the last game frame, so keep that frame's view.
        if (guiCurrentScreen != MSG_BOX_SCREEN)
          g_strategy_view = guiCurrentScreen == MAP_SCREEN && ja2_side_fits_strategy_canvas(lw, lh);
      }
      LeaveCriticalSection(cs);
    } else {
      g_present_pending = true;
    }
  }
  const Ja2SideLayout placement = uses_side_layout() ? side_layout() : Ja2SideLayout{};
  const POINT cursor = cursor_pos();
  const Ja2SideRect source = placement.source;
  const bool cropped = source.x || source.y;
  const Ja2SideFrame *fields = side_frame(placement);
  if (g_gl) {
    int lw = 640, lh = 480; logical_size(&lw, &lh);
    const Ja2SideRect view_bounds = (cropped && source.w > 0 && source.h > 0) ? source : Ja2SideRect{0, 0, lw, lh};
    const int right = cropped ? source.x + source.w : lw, top = cropped ? source.y : 0;
    SDL_Rect ring{right - 16, top + 6, 10, 10}, fill{right - 14, top + 8, 6, 6};
    bool badge = (g_badge_phase = badge_phase(SDL_GetTicks())) == 1;
    if (badge && !g_badge_logged) { g_badge_logged = true; fprintf(stderr, "[ja2n] coop: badge %04x ring %04x shown\n", g_badge_fill, g_badge_ring); }
    SDL_Rect tr[4]; int trn = touch_ring_rects(tr); // I-4 long-press ring
    SDL_Rect mr[kCoopMarks]; uint16_t mc[kCoopMarks]; // CO-10-Rest owner marks + toast
    int mrn = coop_mark_rects(mr, mc, kCoopMarks, view_bounds);
    sync_pad_overlay(view_bounds);
    publish_side_visibility(gp_side_fields(placement, fields), fields);
    gp_render(placement, g_cur_visible && !g_side_host_cursor, cursor.x - g_cur_hx, cursor.y - g_cur_hy,
              badge, ring, g_badge_ring, fill, g_badge_fill, trn, tr, 0xFFFF, mrn, mr, mc);
    return;
  }
  // P-1: the game texture is opaque; when it fills the whole output (window aspect = game aspect, or stretched)
  // the clear is a wasted full-window fill on CPU renderers, so skip it.
  int ow = 0, oh = 0;
  bool have_out = SDL_GetRendererOutputSize(g_ren, &ow, &oh) == 0 && ow > 0 && oh > 0;
  const bool explicit_view = uses_side_layout() && placement.game.w;
  bool cover = g_tex && g_tex_w > 0 && (g_stretch || (explicit_view
    ? placement.game.w == ow && placement.game.h == oh
    : !SDL_RenderGetIntegerScale(g_ren) && have_out && (long)ow * g_tex_h == (long)oh * g_tex_w));
  if (!cover) SDL_RenderClear(g_ren);
  publish_side_visibility(render_sdl_fields(placement, fields), fields);
  const SDL_Rect view = sdl_rect(placement.game);
  // Use the same full-texture transform as GLES. SDL's software scaled blit
  // can sample the wrong extent when both a source rect and clip rect are set.
  const SDL_Rect destination = cropped
      ? sdl_rect(ja2_side_output_rect(&placement, {0, 0, placement.game_w, placement.game_h}))
      : view;
  if (explicit_view) SDL_RenderSetClipRect(g_ren, &view);
  if (g_tex) SDL_RenderCopy(g_ren, g_tex, nullptr, explicit_view ? &destination : nullptr);
  int lw = 640, lh = 480; logical_size(&lw, &lh);
  const Ja2SideRect view_bounds = (cropped && source.w > 0 && source.h > 0) ? source : Ja2SideRect{0, 0, lw, lh};
  sync_pad_overlay(view_bounds);
  auto out_rect = [&](const SDL_Rect &r) -> SDL_Rect {
    if (explicit_view) return sdl_rect(ja2_side_output_rect(&placement, {r.x, r.y, r.w, r.h}));
    if (!g_stretch || !have_out) return r;
    int x0 = (int)((long long)r.x * ow / lw), y0 = (int)((long long)r.y * oh / lh);
    int x1 = (int)((long long)(r.x + r.w) * ow / lw), y1 = (int)((long long)(r.y + r.h) * oh / lh);
    return SDL_Rect{x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
  };
  if (g_crt && g_tex) {
    SDL_SetRenderDrawBlendMode(g_ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 36);
    static int clw = -1, clh = -1, cow = -1, coh = -1;
    static bool stretch = false, explicit_cached = false;
    static Ja2SideLayout cached{};
    if (clw != lw || clh != lh || cow != ow || coh != oh || stretch != g_stretch || explicit_cached != explicit_view || memcmp(&cached, &placement, sizeof placement) != 0) {
      clw = lw; clh = lh; cow = ow; coh = oh; stretch = g_stretch; explicit_cached = explicit_view; cached = placement;
      g_crt_rects.clear();
      for (int y = 1; y < lh; y += 2) g_crt_rects.push_back(out_rect({0, y, lw, 1}));
    }
    if (!g_crt_rects.empty()) SDL_RenderFillRects(g_ren, g_crt_rects.data(), (int)g_crt_rects.size());
    SDL_SetRenderDrawBlendMode(g_ren, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
  }
  if ((g_badge_phase = badge_phase(SDL_GetTicks())) == 1) {
    const int right = cropped ? source.x + source.w : lw, top = cropped ? source.y : 0;
    SDL_Rect frame = out_rect({right - 17, top + 5, 12, 12}), ring = out_rect({right - 16, top + 6, 10, 10}),
             fill = out_rect({right - 14, top + 8, 6, 6});
    set_565(ja2n::coop::kShadow565); SDL_RenderFillRect(g_ren, &frame);
    set_565(g_badge_ring); SDL_RenderFillRect(g_ren, &ring); set_565(g_badge_fill); SDL_RenderFillRect(g_ren, &fill);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
    if (!g_badge_logged) { g_badge_logged = true; fprintf(stderr, "[ja2n] coop: badge %04x ring %04x shown\n", g_badge_fill, g_badge_ring); }
  }
  { // CO-10-Rest owner marks + toast, below the cursor like in the GL path
    SDL_Rect mr[kCoopMarks]; uint16_t mc[kCoopMarks];
    int mrn = coop_mark_rects(mr, mc, kCoopMarks, view_bounds);
    for (int i = 0; i < mrn; ++i) { set_565(mc[i]); SDL_Rect dr = out_rect(mr[i]); SDL_RenderFillRect(g_ren, &dr); }
    if (mrn) SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
  }
  if (g_ovl_last_vis && g_ovl_tex && g_ovl_w > 0 && g_ovl_h > 0) {
    SDL_Rect dst = out_rect({g_ovl_x, g_ovl_y, g_ovl_w, g_ovl_h});
    SDL_RenderCopy(g_ren, g_ovl_tex, nullptr, &dst);
  }
  if (g_cur_visible && g_cur_tex && !g_side_host_cursor) {
    SDL_Rect src{0, 0, g_cur_w, g_cur_h};
    SDL_Rect dst = out_rect({cursor.x - g_cur_hx, cursor.y - g_cur_hy, g_cur_w, g_cur_h});
    SDL_RenderCopy(g_ren, g_cur_tex, &src, &dst);
  }
  { SDL_Rect tr[4]; int trn = touch_ring_rects(tr); // I-4 long-press ring
    if (trn) { set_565(0xFFFF); for (int i = 0; i < trn; ++i) { SDL_Rect dr = out_rect(tr[i]); SDL_RenderFillRect(g_ren, &dr); } SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255); } }
  if (explicit_view) SDL_RenderSetClipRect(g_ren, nullptr);
  if (!g_side_sdl_readback.empty() && have_out) {
    SDL_Surface *output = SDL_CreateRGBSurfaceWithFormat(0, ow, oh, 32, SDL_PIXELFORMAT_ARGB8888);
    if (output && SDL_RenderReadPixels(g_ren, nullptr, output->format->format, output->pixels, output->pitch) == 0)
      SDL_SaveBMP(output, g_side_sdl_readback.c_str());
    if (output) SDL_FreeSurface(output);
    g_side_sdl_readback.clear();
  }
  SDL_RenderPresent(g_ren);
}
void close_blip_device() {
  if (g_blip_dev) {
    SDL_CloseAudioDevice(g_blip_dev);
    g_blip_dev = 0;
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
  }
  g_blip_failed = false;
}

void update_focus_mute() {
  ja2n_pad_set_focused(!g_win_minimized && g_win_focused);
  const bool muted = g_win_minimized || !g_win_focused;
  ja2n_audio_set_focus_muted(muted);
  if (muted && ja2n_audio_mute_unfocused_config() && g_blip_dev)
    SDL_ClearQueuedAudio(g_blip_dev);
}

void blip() {
  if (ja2n_audio_mute_unfocused_config() && ja2n_audio_is_focus_muted()) return;
  Uint32 now = SDL_GetTicks();
  if (g_blip_last && now - g_blip_last < 250) return; // no machine-gun blips on button mashing
  g_blip_last = now;
  if (ja2n_audio_play_blip()) return;
  if (g_blip_failed) return;
  if (!g_blip_dev) {
    const bool had_audio = SDL_WasInit(SDL_INIT_AUDIO) != 0;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
      g_blip_failed = true; fprintf(stderr, "[ja2n] coop: no blip (%s)\n", SDL_GetError()); return; }
    if (!had_audio) {
      SDL_FlushEvent(SDL_AUDIODEVICEADDED);
      g_audio_init_tick = SDL_GetTicks();
    }
    SDL_AudioSpec want{}, have{}; want.freq = 22050; want.format = AUDIO_S16SYS; want.channels = 1; want.samples = 512;
    g_blip_dev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (!g_blip_dev) { g_blip_failed = true; fprintf(stderr, "[ja2n] coop: no blip (%s)\n", SDL_GetError());
      SDL_QuitSubSystem(SDL_INIT_AUDIO); return; } // balanced with our InitSubSystem (refcounted by SDL)
    SDL_PauseAudioDevice(g_blip_dev, 0);
  }
  static Sint16 wave[22050 * 70 / 1000]; static bool made = false; // 70 ms, 660 Hz square-ish, low volume, fade out
  if (!made) { const int n = (int)(sizeof(wave) / sizeof(wave[0]));
    for (int i = 0; i < n; ++i) { int env = 1800 * (n - i) / n; wave[i] = (Sint16)(((i * 660 * 2 / 22050) & 1) ? env : -env); }
    made = true; }
  if (SDL_GetQueuedAudioSize(g_blip_dev) == 0) SDL_QueueAudio(g_blip_dev, wave, sizeof(wave));
}
// Mouse moved between frames: re-show the last frame with the cursor at the new position (no game loop run)
bool present_cursor() {
  Uint32 now = SDL_GetTicks();
  if (!have_frame() || !g_cur_visible || now - g_last_cursor_present < 8) return false;
  g_last_cursor_present = now; render();
  return true;
}
struct Shot { const char *path; POINT cursor; };
struct ShotCur { std::vector<uint16_t> *buf; int w, h; POINT cursor; };
void shot_cursor(const uint16_t *px, int pitch, int w, int h, int hx, int hy, uint16_t key, void *u) {
  ShotCur *sc = (ShotCur *)u;
  for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
    int X = sc->cursor.x - hx + x, Y = sc->cursor.y - hy + y; uint16_t c = px[y * pitch + x];
    if (c != key && X >= 0 && Y >= 0 && X < sc->w && Y < sc->h) (*sc->buf)[(size_t)Y * sc->w + X] = c;
  }
}
void save_shot(const uint16_t *px0, int w, int h, void *user) {
  const auto &shot = *static_cast<const Shot *>(user);
  std::vector<uint16_t> buf(px0, px0 + (size_t)w * h); ShotCur sc{&buf, w, h, shot.cursor};
  ja2_ddraw_read_cursor(shot_cursor, &sc); // evidence shows the cursor too
  const uint16_t *px = buf.data();
  SDL_Surface *s = SDL_CreateRGBSurfaceWithFormatFrom((void *)px, w, h, 16, w * 2, SDL_PIXELFORMAT_RGB565);
  if (!s) return;
  SDL_Surface *c = SDL_ConvertSurfaceFormat(s, SDL_PIXELFORMAT_RGB24, 0); // 24-bit BMP opens everywhere
  if (SDL_SaveBMP(c ? c : s, shot.path) == 0) fprintf(stderr, "[ja2n] screenshot %s (%dx%d)\n", shot.path, w, h);
  else fprintf(stderr, "[ja2n] screenshot %s failed: %s\n", shot.path, SDL_GetError());
  if (c) SDL_FreeSurface(c); SDL_FreeSurface(s);
}

// RGB24 PNG with filter 0 and ZLIB stored blocks: no external PNG/zlib link dependency.
bool png_rgb24(FILE *f, const SDL_Surface *s) {
  if (!s || s->w <= 0 || s->h <= 0 || s->format->format != SDL_PIXELFORMAT_RGB24) return false;
  const size_t row = (size_t)s->w * 3 + 1;
  if (row > 0x7fffffffu / (size_t)s->h) return false;
  std::vector<uint8_t> raw(row * s->h), z{0x78, 0x01};
  for (int y = 0; y < s->h; ++y)
    memcpy(raw.data() + (size_t)y * row + 1, (const uint8_t *)s->pixels + (size_t)y * s->pitch, row - 1);
  uint32_t a = 1, b = 0;
  for (uint8_t v : raw) { a = (a + v) % 65521u; b = (b + a) % 65521u; }
  z.reserve(raw.size() + (raw.size() / 65535 + 1) * 5 + 6);
  for (size_t pos = 0; pos < raw.size();) {
    unsigned n = (unsigned)std::min<size_t>(65535, raw.size() - pos);
    z.push_back(pos + n == raw.size() ? 1 : 0);
    z.push_back(n & 255); z.push_back(n >> 8);
    z.push_back((~n) & 255); z.push_back(((~n) >> 8) & 255);
    z.insert(z.end(), raw.begin() + pos, raw.begin() + pos + n); pos += n;
  }
  uint32_t adler = (b << 16) | a;
  for (int shift = 24; shift >= 0; shift -= 8) z.push_back((adler >> shift) & 255);
  auto be32 = [&](uint32_t n) {
    uint8_t v[] = {uint8_t(n >> 24), uint8_t(n >> 16), uint8_t(n >> 8), uint8_t(n)};
    return fwrite(v, 1, 4, f) == 4;
  };
  auto crc_bytes = [](uint32_t crc, const uint8_t *p, size_t n) {
    for (size_t i = 0; i < n; ++i) {
      crc ^= p[i];
      for (int bit = 0; bit < 8; ++bit) crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
    }
    return crc;
  };
  auto chunk = [&](const char *type, const uint8_t *data, size_t n) {
    uint32_t crc = crc_bytes(0xffffffffu, (const uint8_t *)type, 4);
    crc = crc_bytes(crc, data, n) ^ 0xffffffffu;
    return be32((uint32_t)n) && fwrite(type, 1, 4, f) == 4 &&
      (!n || fwrite(data, 1, n, f) == n) && be32(crc);
  };
  uint8_t ihdr[13] = {};
  for (int i = 0; i < 4; ++i) {
    ihdr[i] = ((uint32_t)s->w >> (24 - i * 8)) & 255;
    ihdr[i + 4] = ((uint32_t)s->h >> (24 - i * 8)) & 255;
  }
  ihdr[8] = 8; ihdr[9] = 2; // 8-bit truecolour, no interlace
  const uint8_t sig[] = {137, 80, 78, 71, 13, 10, 26, 10};
  return fwrite(sig, 1, sizeof sig, f) == sizeof sig && chunk("IHDR", ihdr, sizeof ihdr) &&
    chunk("IDAT", z.data(), z.size()) && chunk("IEND", nullptr, 0);
}

FILE *shot_file(const char *stamp, const char *ext, std::string &path) {
  for (int i = 0; i <= 99; ++i) {
    char name[96];
    if (i) snprintf(name, sizeof name, "Screenshots/ja2-%s-%02d.%s", stamp, i, ext);
    else snprintf(name, sizeof name, "Screenshots/ja2-%s.%s", stamp, ext);
#ifdef _WIN32
    int fd = _open(name, _O_WRONLY | _O_CREAT | _O_EXCL | _O_BINARY, _S_IREAD | _S_IWRITE);
    if (fd < 0) { if (errno == EEXIST) continue; return nullptr; }
    FILE *f = _fdopen(fd, "wb");
    if (!f) _close(fd);
#else
    int fd = open(name, O_WRONLY | O_CREAT | O_EXCL, 0666);
    if (fd < 0) { if (errno == EEXIST) continue; return nullptr; }
    FILE *f = fdopen(fd, "wb");
    if (!f) close(fd);
#endif
    if (!f) { remove(name); return nullptr; }
    path = name; return f;
  }
  return nullptr;
}
void save_hot_shot(const uint16_t *px, int w, int h, void *) {
  char stamp[32]; time_t now = time(nullptr); const struct tm *local = localtime(&now);
  if (!local || !strftime(stamp, sizeof stamp, "%Y%m%d-%H%M%S", local)) return;
  std::vector<uint16_t> buf(px, px + (size_t)w * h);
  ShotCur sc{&buf, w, h, cursor_pos()}; ja2_ddraw_read_cursor(shot_cursor, &sc);
  SDL_Surface *s = SDL_CreateRGBSurfaceWithFormatFrom(buf.data(), w, h, 16, w * 2, SDL_PIXELFORMAT_RGB565);
  if (!s) return;
  SDL_Surface *rgb = SDL_ConvertSurfaceFormat(s, SDL_PIXELFORMAT_RGB24, 0);
  std::string path; FILE *f = shot_file(stamp, "png", path);
  bool ok = false;
  if (f) { ok = png_rgb24(f, rgb); if (fclose(f) != 0) ok = false; if (!ok) remove(path.c_str()); }
  if (!ok) {
    f = shot_file(stamp, "bmp", path);
    if (f) {
      fclose(f); ok = SDL_SaveBMP(rgb ? rgb : s, path.c_str()) == 0;
      if (!ok) remove(path.c_str());
    }
  }
  if (rgb) SDL_FreeSurface(rgb);
  SDL_FreeSurface(s);
  if (ok) { fprintf(stderr, "[ja2n] screenshot saved: %s\n", path.c_str()); ja2n_pad_overlay_toast("SCREENSHOT SAVED"); }
  else fprintf(stderr, "[ja2n] screenshot failed: %s\n", path.c_str());
}
void screenshot() {
#ifdef _WIN32
  int rc = _mkdir("Screenshots");
#else
  int rc = mkdir("Screenshots", 0777);
#endif
  if (rc != 0 && errno != EEXIST) { fprintf(stderr, "[ja2n] screenshot directory: %s\n", strerror(errno)); return; }
  ja2_ddraw_read_primary(save_hot_shot, nullptr);
}

Uint32 script_raw(Uint32 now) { return (g_loop_clock ? g_sclock : now - g_t0) - g_script_stall; }
Uint32 g_wait_t = 0; // script time frozen while a wait step blocks (screenshots and later steps stay put)
Uint32 script_now(Uint32 now) { return g_wait_since ? g_wait_t : script_raw(now); }
void sclock_tick(Uint32 now) { g_sclock += std::min(now - g_sclock_wall, kLoopStepMaxMs); g_sclock_wall = now; }
// Ids follow ScreenTypes (ScreenIds.h): GAME=5, MAP=9, LAPTOP=10, MAINMENU=15. Prefer names in scripts.
static const struct ScreenName { const char *n; int id; } k_screens[] = {{"GAME", GAME_SCREEN}, {"MAP", MAP_SCREEN}, {"LAPTOP", LAPTOP_SCREEN},
    {"MAINMENU", MAINMENU_SCREEN}, {"SAVE_LOAD", SAVE_LOAD_SCREEN}, {"OPTIONS", OPTIONS_SCREEN}, {"GAME_INIT_OPTIONS", GAME_INIT_OPTIONS_SCREEN},
    {"MSG_BOX", MSG_BOX_SCREEN}, {"AUTORESOLVE", AUTORESOLVE_SCREEN}, {"SHOPKEEPER", SHOPKEEPER_SCREEN}, {"INTRO", INTRO_SCREEN}, {"INIT", INIT_SCREEN}};
const char *screen_name(int id) { for (auto &e : k_screens) if (e.id == id) return e.n; return "?"; }
int screen_id(const std::string &n) {
  for (auto &e : k_screens) if (n == e.n) return e.id;
  char *end = nullptr; long v = strtol(n.c_str(), &end, 10); return (!n.empty() && *end == 0) ? (int)v : -1;
}
// JA2N_INPUT parser; a click becomes motion, button down 20 ms later, button up after the hold time
void parse_script(const char *spec) {
  std::string all = spec;
  for (size_t i = 0; i < all.size();) {
    size_t j = all.find(';', i); if (j == std::string::npos) j = all.size();
    std::string it = all.substr(i, j - i); i = j + 1;
    size_t c1 = it.find(':'); if (c1 == std::string::npos) continue;
    Uint32 t = (Uint32)strtoul(it.c_str(), nullptr, 10);
    size_t c2 = it.find(':', c1 + 1); std::string act = it.substr(c1 + 1, c2 == std::string::npos ? std::string::npos : c2 - c1 - 1);
    std::string arg = c2 == std::string::npos ? "" : it.substr(c2 + 1);
    SDL_Event e{};
    if (act == "click" || act == "rclick" || act == "move" || act == "window-click") {
      int x = 0, y = 0, hold = 80; if (sscanf(arg.c_str(), "%d,%d,%d", &x, &y, &hold) < 2) { fprintf(stderr, "[ja2n] JA2N_INPUT: bad '%s'\n", it.c_str()); continue; }
      const Uint32 window = act == "window-click" ? SDL_GetWindowID(g_win) : 0;
      e.type = SDL_MOUSEMOTION; e.motion.windowID = window; e.motion.x = x; e.motion.y = y; g_script.push_back({t, e});
      if (act == "move") continue;
      SDL_Event b{}; b.type = SDL_MOUSEBUTTONDOWN; b.button.windowID = window;
      b.button.button = act == "rclick" ? SDL_BUTTON_RIGHT : SDL_BUTTON_LEFT;
      b.button.state = SDL_PRESSED; b.button.x = x; b.button.y = y; b.button.clicks = 1; g_script.push_back({t + 20, b});
      b.type = SDL_MOUSEBUTTONUP; b.button.state = SDL_RELEASED; g_script.push_back({t + 20 + (Uint32)hold, b});
    } else if (act == "touch-tap") {
      float x = 0, y = 0;
      if (sscanf(arg.c_str(), "%f,%f", &x, &y) != 2 || !(x >= 0 && x < 1 && y >= 0 && y < 1))
        continue;
      e.type = SDL_FINGERDOWN; e.tfinger.windowID = SDL_GetWindowID(g_win);
      e.tfinger.x = x; e.tfinger.y = y; e.tfinger.touchId = -7; e.tfinger.fingerId = 1;
      g_script.push_back({t, e});
      e.type = SDL_FINGERUP;
      g_script.push_back({t + 80, e});
    } else if (act == "key" || act == "kdown" || act == "kup") {	// kdown/kup: hold a modifier (e.g. "Left Alt") around other keys
      SDL_Keycode k = SDL_GetKeyFromName(arg.c_str()); if (k == SDLK_UNKNOWN) { fprintf(stderr, "[ja2n] JA2N_INPUT: unknown key '%s'\n", arg.c_str()); continue; }
      e.type = SDL_KEYDOWN; e.key.state = SDL_PRESSED; e.key.keysym.sym = k; e.key.keysym.scancode = SDL_GetScancodeFromKey(k);
      if (act != "kup") g_script.push_back({t, e});
      e.type = SDL_KEYUP; e.key.state = SDL_RELEASED; if (act != "kdown") g_script.push_back({act == "kup" ? t : t + 60, e});
    } else if (act == "text") {	// t:text:<utf8> — real SDL_TEXTINPUT typing (H-14): per codepoint KEYDOWN + TEXTINPUT + KEYUP, like an OS composing a char (sgp.cpp folds the WM_CHAR codepoint into the KEY_DOWN atom)
      if (arg.empty()) continue;
      Uint32 ct = t;
      for (size_t b = 0; b < arg.size();) {
        unsigned char c0 = (unsigned char)arg[b]; size_t n = c0 >= 0xF0 ? 3 : c0 >= 0xE0 ? 2 : c0 >= 0xC0 ? 1 : 0;
        unsigned cp = c0; bool ok = false;
        if (n == 0) { // ASCII: only chars with a VK mapping type themselves (SDL keycodes carry no shift state — letters arrive lower-case); use key: for other keys
          if ((c0 >= 'a' && c0 <= 'z') || (c0 >= '0' && c0 <= '9') || c0 == ' ') ok = true;
          else if (c0 >= 'A' && c0 <= 'Z') { cp = c0 + 32; ok = true; }
        } else {
          static const unsigned kMinCp[5] = {0, 0, 0x80, 0x800, 0x10000};
          cp = c0 & (0x3F >> n); ok = true;
          for (size_t i = 1; i <= n && ok; ++i) { unsigned char cc = (b + i < arg.size()) ? (unsigned char)arg[b + i] : 0; if ((cc & 0xC0) != 0x80) ok = false; else cp = (cp << 6) | (cc & 0x3F); }
          // reject overlong, surrogates and > U+10FFFF; a surrogate pair's second WM_CHAR could not fold (input.cpp folds once per press), so no 4-byte chars
          if (ok && (cp < kMinCp[n + 1] || (cp >= 0xD800 && cp <= 0xDFFF) || cp >= 0x10000)) ok = false;
        }
        if (!ok) { fprintf(stderr, "[ja2n] JA2N_INPUT: bad text '%s' at byte %zu\n", it.c_str(), b); break; }
        SDL_Keycode k = n ? SDLK_a : (SDL_Keycode)cp;	// carrier key: ASCII types itself, non-ASCII is replaced by the fold (a visible 'a' marks a failed fold)
        SDL_Event kd{}; kd.type = SDL_KEYDOWN; kd.key.state = SDL_PRESSED; kd.key.keysym.sym = k; kd.key.keysym.scancode = SDL_GetScancodeFromKey(k);
        g_script.push_back({ct, kd});
        SDL_Event ti{}; ti.type = SDL_TEXTINPUT; memcpy(ti.text.text, arg.c_str() + b, n + 1);	// one codepoint per event; same script time as the KEYDOWN, so the fold cannot race the game's atom consumption
        g_script.push_back({ct, ti});
        SDL_Event ku{}; ku.type = SDL_KEYUP; ku.key.state = SDL_RELEASED; ku.key.keysym.sym = k; ku.key.keysym.scancode = SDL_GetScancodeFromKey(k);
        g_script.push_back({ct + 60, ku});
        b += n + 1; ct += 120;
      }
    } else if (act == "pad" || act == "axis") {	// JA2N_VPAD=<n>: pad:<button>[,holdms[,pad#]]  axis:<name>,<-32768..32767>[,pad#]
      char name[32] = {0}; int v = act == "pad" ? 80 : 0, pn = 1; sscanf(arg.c_str(), "%31[^,],%d,%d", name, &v, &pn);
      if (pn < 1 || pn > 6) { fprintf(stderr, "[ja2n] JA2N_INPUT: bad pad number in '%s'\n", it.c_str()); continue; }
      int idx = act == "pad" ? ja2n_vpad_button(name) : ja2n_vpad_axis(name);
      if (idx < 0) { fprintf(stderr, "[ja2n] JA2N_INPUT: unknown pad input '%s'\n", name); continue; }
      e.type = SDL_USEREVENT; e.user.code = act == "axis" ? 2 : 1; e.user.data1 = (void *)(intptr_t)idx;
      e.user.data2 = (void *)(intptr_t)(act == "axis" ? v : 1); e.user.windowID = (Uint32)pn; g_script.push_back({t, e});
      if (act == "pad") { e.user.data2 = (void *)(intptr_t)0; g_script.push_back({t + (Uint32)v, e}); }
    } else if (act == "exit") {	// t:exit ends the run on the script clock (JA2N_EXIT_AFTER_MS stays wall time)
      e.type = SDL_USEREVENT; e.user.code = kEvExit; g_script.push_back({t, e});
    } else if (act == "wait") {	// t:wait:screen,<GAME|MAP|LAPTOP|MAINMENU|...|id>
      int id = arg.compare(0, 7, "screen,") == 0 ? screen_id(arg.substr(7)) : -1;
      if (id < 0) { fprintf(stderr, "[ja2n] JA2N_INPUT: bad wait '%s'\n", it.c_str()); continue; }
      e.type = SDL_USEREVENT; e.user.code = kEvWaitScreen; e.user.data1 = (void *)(intptr_t)id; g_script.push_back({t, e});
    } else if (act == "lua") {	// E-5-Lang-2a4c: t:lua:<chunk> runs a Lua chunk (e.g. StartNPCDialogue('ROBBY')) at script time; no ';' in the chunk (event separator)
      if (arg.empty()) { fprintf(stderr, "[ja2n] JA2N_INPUT: bad lua '%s'\n", it.c_str()); continue; }
      e.type = SDL_USEREVENT; e.user.code = kEvLua; e.user.data1 = strdup(arg.c_str()); g_script.push_back({t, e});
    } else fprintf(stderr, "[ja2n] JA2N_INPUT: unknown action '%s'\n", act.c_str());
  }
  std::stable_sort(g_script.begin(), g_script.end(), [](const ScriptEv &a, const ScriptEv &b) { return a.t < b.t; });
  fprintf(stderr, "[ja2n] JA2N_INPUT: %zu events\n", g_script.size());
}
void run_script(Uint32 t) {
  while (g_script_next < g_script.size() && t >= g_script[g_script_next].t) {
    const SDL_Event &w = g_script[g_script_next].e;
    if (w.type == SDL_USEREVENT && w.user.code == kEvWaitScreen) {
      int id = (int)(intptr_t)w.user.data1;
      if (!JA2N_WEAK_REF(guiCurrentScreen)) { fprintf(stderr, "[ja2n] JA2N_INPUT t=%u WAIT-TIMEOUT: wait:screen unsupported (no guiCurrentScreen in this binary) - failing run, exit 70\n", t); exit(70); }
      int cur = (int)guiCurrentScreen;
      if (cur != id) {
        g_wait_miss = SDL_GetTicks();	// last poll that OBSERVED the mismatch; the true transition lies after this (poll time != transition time)
        if (!g_wait_since) { g_wait_t = t; g_wait_since = g_wait_miss; fprintf(stderr, "[ja2n] JA2N_INPUT t=%u waiting for screen %d %s (now %d %s)\n", t, id, screen_name(id), cur, screen_name(cur)); }
        else if (g_wait_miss - g_wait_since >= 20000) {	// E-5-Lang-2a5c: an unmatched wait:screen must fail the run (2a5c3 stalled forever and still reported exit=0); >= matches the success-path boundary
          fprintf(stderr, "[ja2n] JA2N_INPUT t=%u WAIT-TIMEOUT: screen %d %s not reached in %u ms (now %d %s) - failing run, exit 70\n", t, id, screen_name(id), g_wait_miss - g_wait_since, cur, screen_name(cur));
          exit(70);
        }
        return; }
      if (g_wait_since) { // the waited script time becomes stall, so the clock resumes at g_wait_t without a jump
        if (g_wait_miss - g_wait_since >= 20000) {	// fail only when a MISMATCH was polled at/past the deadline - a single late poll after an in-deadline mismatch must not fail a wait that likely transitioned in time
          fprintf(stderr, "[ja2n] JA2N_INPUT t=%u WAIT-TIMEOUT: screen %d %s still missing at the %u ms deadline poll - failing run, exit 70\n", t, id, screen_name(id), g_wait_miss - g_wait_since);
          exit(70);
        }
        if (SDL_GetTicks() - g_wait_since >= 20000)	// defined semantics under poll granularity: the deadline is judged on OBSERVED mismatches; a transition inside an unobservable gap (busy pump) is accepted, never silently
          fprintf(stderr, "[ja2n] JA2N_INPUT t=%u wait:screen %d %s accepted on a late poll (%u ms since wait start, last mismatch poll %u ms) - transition time unobservable\n", t, id, screen_name(id), SDL_GetTicks() - g_wait_since, g_wait_miss - g_wait_since);
        Uint32 now = SDL_GetTicks(), paused = script_raw(now) - g_wait_t; g_wait_since = 0; g_script_stall += paused; t = g_wait_t;
        fprintf(stderr, "[ja2n] JA2N_INPUT screen %d reached, script paused %u ms (total stall %u)\n", id, paused, g_script_stall); }
    }
    Uint32 late = t - g_script[g_script_next].t;
    if (late > kScriptLateMs) { g_script_stall += late; t -= late; fprintf(stderr, "[ja2n] JA2N_INPUT: game busy, script delayed %u ms (total %u)\n", late, g_script_stall); }
    Uint32 planned = g_script[g_script_next].t;
    SDL_Event e = g_script[g_script_next++].e;
    if (e.type == SDL_USEREVENT && e.user.code == kEvWaitScreen) continue;
    if (e.type == SDL_USEREVENT && e.user.code == kEvExit) { fprintf(stderr, "[ja2n] JA2N_INPUT t=%u exit\n", t); PostQuitMessage(0); return; }
    if (e.type == SDL_USEREVENT && e.user.code == kEvLua) {	// E-5-Lang-2a4c: one-shot Lua chunk on the game thread (same thread as every other script run)
      const char *chunk = (const char *)e.user.data1;
      fprintf(stderr, "[ja2n] JA2N_INPUT t=%u lua \"%s\"\n", t, chunk);
      if (JA2N_WEAK_REF(JA2N_LuaRunChunk)) { if (!JA2N_LuaRunChunk(chunk)) fprintf(stderr, "[ja2n] JA2N_INPUT t=%u lua chunk failed\n", t); }
      else fprintf(stderr, "[ja2n] JA2N_INPUT t=%u lua skipped (no JA2N_LuaRunChunk in this binary)\n", t);
      free(e.user.data1); continue;
    }
    if (e.type == SDL_USEREVENT) { // virtual pad (test hook)
      fprintf(stderr, "[ja2n] JA2N_INPUT t=%u %s%u %d=%d\n", t, e.user.code == 2 ? "axis" : "pad", e.user.windowID, (int)(intptr_t)e.user.data1, (int)(intptr_t)e.user.data2);
      ja2n_vpad_set(e.user.code == 2, (int)(intptr_t)e.user.data1, (int)(intptr_t)e.user.data2, (int)e.user.windowID); continue; }
    if (e.type == SDL_MOUSEBUTTONDOWN) fprintf(stderr, "[ja2n] JA2N_INPUT t=%u click %d,%d\n", t, e.button.x, e.button.y);
    if (e.type == SDL_FINGERDOWN || e.type == SDL_FINGERUP) e.tfinger.timestamp = SDL_GetTicks();
    if (e.type == SDL_KEYDOWN) fprintf(stderr, "[ja2n] JA2N_INPUT t=%u key %s\n", t, SDL_GetKeyName(e.key.keysym.sym));
    if (e.type == SDL_TEXTINPUT) fprintf(stderr, "[ja2n] JA2N_INPUT t=%u text \"%s\"\n", t, e.text.text);
    SDL_PushEvent(&e);
    if (e.type == SDL_KEYDOWN && g_script_next < g_script.size() && g_script[g_script_next].t == planned && g_script[g_script_next].e.type == SDL_TEXTINPUT) {
      SDL_Event ti = g_script[g_script_next++].e;	// text: pair — deliver in the SAME pump as its KEYDOWN carrier, so the game cannot consume the KEY_DOWN atom before the WM_CHAR fold (H-14)
      fprintf(stderr, "[ja2n] JA2N_INPUT t=%u text \"%s\"\n", t, ti.text.text);
      SDL_PushEvent(&ti);
    }
    if (e.type != SDL_MOUSEMOTION) return; // one button/key transition per pump: the game polls state once per loop
  }
}

bool present(bool force) {
  bool rendered = false;
  Uint32 now = SDL_GetTicks();
  unsigned gen = ja2_ddraw_frame_gen();
  if ((g_ren || g_gl) && (force || g_present_pending || gen != g_presented_gen)) {
    // g_present_pending also retries a failed upload of an unchanged frame (e.g. after a device reset)
    if (!force && now - g_last_present < kPresentMinMs) g_present_pending = true;
    else {
      g_last_present = now; // throttle retries too
      uint64_t p0 = ja2n_prof_on() ? ja2n_prof_now_us() : 0;
      int r = ja2_ddraw_present_primary(upload, nullptr); // 0 no primary, 1 uploaded, 2 upload failed
      if (r == 2) {
        g_present_pending = true; // upload failed: keep the dirty rect + generation, retry on the next wake (P-7 #2)
      } else {
        g_presented_gen = gen; g_present_pending = false; ++g_stat_frames;
        if (r == 1 && (g_gl || g_tex)) {
          g_cur_visible = false; ja2_ddraw_read_cursor(upload_cursor, nullptr);
          render(); rendered = true; g_last_cursor_present = now;
        }
        if (g_side_cancel_pending || g_tactical_cancel_pending) g_present_pending = true;
      }
      if (p0) ja2n_prof_present(ja2n_prof_now_us() - p0);
    }
  }
  ja2n_prof_tick();
  if (g_stat && now - g_stat_t >= 5000) {
    fprintf(stderr, "[ja2n] pacing: %.1f GameLoop/s, %.1f presented frames/s\n", g_stat_loops * 1000.0 / (now - g_stat_t), g_stat_frames * 1000.0 / (now - g_stat_t));
    { fprintf(stderr, "[ja2n] dirty causes lock %u fill %u bltfast %u blt %u back>prim %u other>prim %u cursor %u flip %u\n", g_dd_cause[0], g_dd_cause[1], g_dd_cause[2], g_dd_cause[3], g_dd_cause[4], g_dd_cause[5], g_dd_cause[6], g_dd_cause[7]); for (unsigned &c : g_dd_cause) c = 0; }
    g_stat_t = now; g_stat_loops = g_stat_frames = 0;
  }
  Uint32 t = script_now(now); // screenshots follow the script clock
  while (g_shot_next < g_shot_ms.size() && t >= g_shot_ms[g_shot_next]) {
    const std::string number = std::to_string(g_shot_next + 1);
    std::string path;
    for (size_t i = 0; i < g_shot_path.size(); ++i) {
      if (g_shot_path[i] == '%' && i + 1 < g_shot_path.size()) {
        size_t end = i + 1;
        if (g_shot_path[end] == '%') {
          path += '%';
          i = end;
          continue;
        }
        const bool zero_pad = g_shot_path[end] == '0';
        if (zero_pad) ++end;
        size_t width = 0;
        while (end < g_shot_path.size() && g_shot_path[end] >= '0' && g_shot_path[end] <= '9') {
          width = width * 10 + (g_shot_path[end++] - '0');
          if (width > 16) break;
        }
        if (end < g_shot_path.size() && g_shot_path[end] == 'd' && width <= 16 &&
            (!zero_pad || width > 0)) {
          if (width > number.size()) path.append(width - number.size(), zero_pad ? '0' : ' ');
          path += number;
          i = end;
          continue;
        }
      }
      path += g_shot_path[i];
    }
    Shot shot{path.c_str(), cursor_pos()};
    ja2_ddraw_read_primary(save_shot, &shot); ++g_shot_next;
    if (g_gl) { std::string gp = path; size_t d = gp.rfind(".bmp"); gp.insert(d == std::string::npos ? gp.size() : d, "-gl");
      gp_read_back(gp.c_str()); g_present_pending = true; } // the GPU frame of the next present, next to the CPU shot
    else if (uses_side_layout()) {
      g_side_sdl_readback = path;
      const size_t ext = g_side_sdl_readback.rfind(".bmp");
      g_side_sdl_readback.insert(ext == std::string::npos ? g_side_sdl_readback.size() : ext, "-out");
      g_present_pending = true;
    }
  }
  if (g_exit_ms && now - g_t0 >= g_exit_ms) { g_exit_ms = 0; fprintf(stderr, "[ja2n] JA2N_EXIT_AFTER_MS reached\n"); PostQuitMessage(0); }
  return rendered;
}

void pump() {
  if (!g_win || !on_main()) return;
  bool force_present = false;
  // D-041: serialize decoder refills with the high-speed game loop.
  CRITICAL_SECTION *cs = ja2n_game_loop_cs();
  if (TryEnterCriticalSection(cs)) {
    ja2n_audio_pump();
    LeaveCriticalSection(cs);
  }
  if (g_script_next < g_script.size()) run_script(script_now(SDL_GetTicks()));
  SDL_Event e; bool moved = false;
  static SDL_TouchID tactical_touch_device = 0;
  static SDL_FingerID tactical_touch_finger = 0;
  static bool tactical_touch_captured = false;
  static SDL_TouchID side_touch_device = 0;
  static SDL_FingerID side_touch_finger = 0;
  static bool side_touch_captured = false;
  constexpr Ja2TacticalPointerDevice touch_pointer = JA2_TACTICAL_TOUCH_POINTER, mouse_pointer = JA2_TACTICAL_MOUSE_POINTER, pad_pointer = JA2_TACTICAL_PAD_POINTER, side_touch_pointer = JA2_TACTICAL_SIDE_TOUCH_POINTER, touch_synth_pointer = JA2_TACTICAL_TOUCH_SYNTH_POINTER;
  // [Native] input= (D-033, I-3): real device events of disabled classes are dropped; synthetic ones (pad, script:
  // windowID 0) always pass. Mouse events from touch carry SDL_TOUCH_MOUSEID and count as touch.
  static const bool in_kbd = ja2n_input_enabled("keyboard"), in_mouse = ja2n_input_enabled("mouse"), in_touch = ja2n_input_enabled("touch");
  static bool mapper_keys[SDL_NUM_SCANCODES] = {};
  { // I-4/G6: fresh letterbox sizes BEFORE the poll - finger events map through the CURRENT window
    int lw = 640, lh = 480, ww = 640, wh = 480;
    logical_size(&lw, &lh);
    const bool isc = touch_integer_scale();
    touch_drawable_size(&ww, &wh);
    ja2n_touch_sizes(ww, wh, lw, lh, isc, g_stretch || explicit_pointer_view());
  }
  while (SDL_PollEvent(&e)) {
    const bool mapped_view = explicit_pointer_view();
    const bool sized_view = g_side_visible || monitor_curved() || cropped_strategy_view();
    Ja2SideRegion side_region = JA2_SIDE_GAME;
    Ja2SidePoint side_point{};
    bool side_ready = false;
    if (mapped_view && e.type == SDL_MOUSEMOTION && e.motion.windowID) {
      const auto layout = side_layout();
      const auto point = ja2_side_at_window(&layout, e.motion.x, e.motion.y);
      side_region = point.region;
      side_point = point;
      side_ready = side_hit_ready(layout);
      e.motion.x = static_cast<int>(point.game_x);
      e.motion.y = static_cast<int>(point.game_y);
    } else if (mapped_view && (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) && e.button.windowID) {
      const auto layout = side_layout();
      const auto point = ja2_side_at_window(&layout, e.button.x, e.button.y);
      side_region = point.region;
      side_point = point;
      side_ready = side_hit_ready(layout);
      e.button.x = static_cast<int>(point.game_x);
      e.button.y = static_cast<int>(point.game_y);
    } else if (g_gl) { // real window events are in window units; synthetic ones (windowID 0: script, pad) are logical already
      if (e.type == SDL_MOUSEMOTION && e.motion.windowID) gp_window_to_logical(e.motion.x, e.motion.y, &e.motion.x, &e.motion.y);
      else if ((e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) && e.button.windowID) gp_window_to_logical(e.button.x, e.button.y, &e.button.x, &e.button.y);
    } else if (g_stretch && g_win) {
      int lw = 640, lh = 480, ww = 0, wh = 0; logical_size(&lw, &lh); SDL_GetWindowSize(g_win, &ww, &wh);
      if (ww > 0 && wh > 0) {
        if (e.type == SDL_MOUSEMOTION && e.motion.windowID) {
          e.motion.x = std::max(0, std::min(lw - 1, (int)((double)e.motion.x * lw / ww)));
          e.motion.y = std::max(0, std::min(lh - 1, (int)((double)e.motion.y * lh / wh)));
        } else if ((e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) && e.button.windowID) {
          e.button.x = std::max(0, std::min(lw - 1, (int)((double)e.button.x * lw / ww)));
          e.button.y = std::max(0, std::min(lh - 1, (int)((double)e.button.y * lh / wh)));
        }
      }
    }
    if (!in_kbd && (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) && e.key.windowID) continue;
    if (!in_kbd && e.type == SDL_TEXTINPUT && e.text.windowID) continue;
    if ((e.type == SDL_MOUSEMOTION || e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP || e.type == SDL_MOUSEWHEEL) && e.motion.windowID) {
      bool touch = (e.type == SDL_MOUSEWHEEL ? e.wheel.which : e.type == SDL_MOUSEMOTION ? e.motion.which : e.button.which) == SDL_TOUCH_MOUSEID;
      if (touch ? !in_touch : !in_mouse) continue;
    }
    if (!in_touch && (e.type == SDL_FINGERDOWN || e.type == SDL_FINGERMOTION || e.type == SDL_FINGERUP) && e.tfinger.windowID) continue;
    const bool mapper = ja2n_pad_mapper_active();
    switch (e.type) {
    case SDL_QUIT: post(g_hwnd, WM_CLOSE, 0, 0); break;
    case SDL_KEYDOWN: case SDL_KEYUP: {
      const auto scan = e.key.keysym.scancode;
      bool *captured = scan > SDL_SCANCODE_UNKNOWN && scan < SDL_NUM_SCANCODES ? &mapper_keys[scan] : nullptr;
      if (e.type == SDL_KEYDOWN && mapper) {
        if (captured && !e.key.repeat) *captured = true;
        ja2n_pad_mapper_key(e.key);
        break;
      }
      if (captured && *captured) {
        // The release and any repeats of the key that closed the mapper still belong to it.
        if (e.type == SDL_KEYUP) { *captured = false; break; }
        if (e.key.repeat) break;
        *captured = false;
      }
      if (e.type == SDL_KEYDOWN && !e.key.repeat && !mapper && g_win) {
        bool alt = ((SDL_GetModState() | e.key.keysym.mod) & KMOD_ALT) != 0 || g_vk[VK_MENU];
        bool shift = ((SDL_GetModState() | e.key.keysym.mod) & KMOD_SHIFT) != 0 || g_vk[VK_SHIFT];
        bool ctrl = ((SDL_GetModState() | e.key.keysym.mod) & KMOD_CTRL) != 0 || g_vk[VK_CONTROL];
        if (e.key.keysym.sym == SDLK_F11 && shift) {
          if (g_modular_display)
            g_visual = (g_visual == VisualXbr) ? VisualLinear : g_linear ? VisualSharp : VisualXbr;
          else
            g_visual = (g_visual + 1) % VisualCount;
          if (g_visual == VisualXbr && (!g_gl || !gp_prepare_xbr())) g_visual = VisualLinear;
          g_linear = g_visual == VisualLinear || g_visual == VisualCrt;
          g_integer_scale = g_visual == VisualInteger;
          if (!g_modular_display) g_crt = g_visual == VisualCrt;
          apply_visual(true);
          static const char *modes[] = {"Linear", "Sharp Pixel", "Integer Sharp", "CRT Scanlines", "xBR Lv2 No Blend"};
          fprintf(stderr, "[ja2n] visual: %s\n", modes[g_visual]);
          ja2n_pad_overlay_toast(modes[g_visual]); force_present = true; break;
        }
        if (e.key.keysym.sym == SDLK_F11 && ctrl) {
          if (!g_stretch && g_side_fields) side_pointer(JA2_SIDE_CANCEL, {}, JA2_TACTICAL_POINTER_NONE, false);
          g_stretch = !g_stretch;
          g_side_fields = g_side_fields_pref && !g_stretch;
          if (!g_side_fields) publish_side_visibility(false, nullptr);
          apply_visual(false);
          fprintf(stderr, "[ja2n] display: %s\n", g_stretch ? "Stretch Fill" : "Aspect Fit");
          ja2n_pad_overlay_toast(g_stretch ? "DISPLAY: STRETCH FILL" : "DISPLAY: ASPECT FIT");
          force_present = true; break;
        }
        if (e.key.keysym.sym == SDLK_F12) { screenshot(); force_present = true; break; }
        if ((e.key.keysym.sym == SDLK_F11 && !shift && !ctrl) || (alt && (e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_KP_ENTER))) {
          Uint32 fs = (SDL_GetWindowFlags(g_win) & SDL_WINDOW_FULLSCREEN_DESKTOP) ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP;
          SDL_SetWindowFullscreen(g_win, fs); force_present = true; break;
        }
      }
      keyboard_event(e.key); break; }
    case SDL_TEXTINPUT: {
      if (mapper) break;
      // UTF-8 -> UTF-16 code units as WM_CHAR (the game only uses WM_CHAR for the Lua console)
      const unsigned char *p = (const unsigned char *)e.text.text;
      while (*p) {
        unsigned cp = *p++; int n = cp >= 0xF0 ? 3 : cp >= 0xE0 ? 2 : cp >= 0xC0 ? 1 : 0;
        if (n) cp &= 0x3F >> n; for (; n && *p; --n) cp = (cp << 6) | (*p++ & 0x3F);
        if (cp >= 0x10000) { cp -= 0x10000; post(g_hwnd, WM_CHAR, 0xD800 + (cp >> 10), 1); post(g_hwnd, WM_CHAR, 0xDC00 + (cp & 0x3FF), 1); }
        else post(g_hwnd, WM_CHAR, cp, 1);
      }
      break; }
    case SDL_MOUSEMOTION:
      if (mapped_view) {
        show_side_cursor(g_side_visible && (side_region == JA2_SIDE_LEFT || side_region == JA2_SIDE_RIGHT));
        if (e.motion.windowID && (g_side_visible || g_side_mouse.separate)
            && side_pointer(JA2_SIDE_MOVE, side_point, mouse_pointer, side_ready && !mapper)) break;
      }
      if (sized_view && side_region != JA2_SIDE_GAME && !g_side_mouse.game) break;
      if (cropped_strategy_view() && !e.motion.windowID) {
        int lw, lh; logical_size(&lw, &lh);
        const auto bounds = ja2_side_strategy_canvas(lw, lh);
        e.motion.x = std::min(std::max(e.motion.x, bounds.x), bounds.x + bounds.w - 1);
        e.motion.y = std::min(std::max(e.motion.y, bounds.y), bounds.y + bounds.h - 1);
      }
      update_cursor(e.motion.x, e.motion.y);
      if (ja2_tactical_actions_pointer) {
        if (e.motion.which == SDL_TOUCH_MOUSEID) {
          tactical_actions_pointer(JA2_TACTICAL_MOVE, e.motion.x, e.motion.y, touch_synth_pointer, !mapper && (!sized_view || side_region == JA2_SIDE_GAME));
        } else {
          tactical_actions_pointer(JA2_TACTICAL_MOVE, e.motion.x, e.motion.y, mouse_pointer, !mapper && (!sized_view || side_region == JA2_SIDE_GAME));
          tactical_actions_pointer(JA2_TACTICAL_MOVE, e.motion.x, e.motion.y, pad_pointer, !mapper);
        }
      }
      if (!mapper) mouse_hook(WM_MOUSEMOVE, 0);
      moved = true; break;
    case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: {
      bool down = e.type == SDL_MOUSEBUTTONDOWN;
      const int dev_idx = (e.button.which == SDL_TOUCH_MOUSEID - 1) ? 1 : (e.button.which == SDL_TOUCH_MOUSEID) ? 2 : 0;
      if ((mapped_view || g_side_mouse.separate || g_side_mouse.game) && e.button.windowID) {
        const bool consumed = e.button.button == SDL_BUTTON_LEFT &&
          side_pointer(down ? JA2_SIDE_DOWN : JA2_SIDE_UP, side_point, mouse_pointer, side_ready && !mapper);
        const bool deliver = ja2_side_mouse_deliver(&g_side_mouse, e.button.button, down, sized_view, side_region);
        if (consumed || !deliver) { if (e.button.button == SDL_BUTTON_LEFT) g_tactical_left_down[dev_idx] = false; break; }
      }
      if (e.button.which == SDL_TOUCH_MOUSEID - 1) { // Synthetic controller click from pad.cpp.
        const POINT cursor = cursor_pos();
        e.button.x = cursor.x;
        e.button.y = cursor.y;
      } else {
        update_cursor(e.button.x, e.button.y);
      }
      if (e.button.button == SDL_BUTTON_LEFT && ja2_tactical_actions_pointer) {
        const Ja2TacticalPointerDevice dev = dev_idx == 1 ? pad_pointer : dev_idx == 2 ? touch_synth_pointer : mouse_pointer;
        const bool was_down = !down && g_tactical_left_down[dev_idx];
        g_tactical_left_down[dev_idx] = false;
        const bool consumed = tactical_actions_pointer(
            down ? JA2_TACTICAL_DOWN : JA2_TACTICAL_UP, e.button.x, e.button.y, dev,
            !mapper && (!sized_view || side_region == JA2_SIDE_GAME));
        if (down && consumed) g_tactical_left_down[dev_idx] = true;
        if (consumed || was_down) {
          moved = true; break;
        }
      }
      UINT m = 0, vk = 0; DWORD data = 0;
      switch (e.button.button) {
      case SDL_BUTTON_LEFT: m = down ? WM_LBUTTONDOWN : WM_LBUTTONUP; vk = VK_LBUTTON; break;
      case SDL_BUTTON_RIGHT: m = down ? WM_RBUTTONDOWN : WM_RBUTTONUP; vk = VK_RBUTTON; break;
      case SDL_BUTTON_MIDDLE: m = down ? WM_MBUTTONDOWN : WM_MBUTTONUP; vk = VK_MBUTTON; break;
      case SDL_BUTTON_X1: m = down ? WM_XBUTTONDOWN : WM_XBUTTONUP; vk = VK_XBUTTON1; data = XBUTTON1 << 16; break;
      case SDL_BUTTON_X2: m = down ? WM_XBUTTONDOWN : WM_XBUTTONUP; vk = VK_XBUTTON2; data = XBUTTON2 << 16; break;
      }
      if (!m) break;
      bool handle_in_mapper = false;
      {
        std::lock_guard<std::recursive_mutex> g(g_m);
        if (mapper && (down || !g_vk[vk])) handle_in_mapper = true;
        else g_vk[vk] = down;
      }
      if (handle_in_mapper) {
        if (vk == VK_LBUTTON) ja2n_pad_mapper_click(e.button.x, e.button.y, down);
        break;
      }
      mouse_hook(m, data); break; }
    case SDL_MOUSEWHEEL: {
      if (mapper) break;
      if (sized_view && e.wheel.windowID) {
        int x = 0, y = 0;
        SDL_GetMouseState(&x, &y);
        const auto layout = side_layout();
        if (ja2_side_at_window(&layout, x, y).region != JA2_SIDE_GAME) break;
      }
      int y = e.wheel.y; if (e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) y = -y;
      for (; y > 0; --y) mouse_hook(WM_MOUSEWHEEL, (DWORD)(WHEEL_DELTA << 16));
      for (; y < 0; ++y) mouse_hook(WM_MOUSEWHEEL, static_cast<DWORD>(-WHEEL_DELTA) << 16);
      break; }
    case SDL_WINDOWEVENT:
      if (e.window.windowID != SDL_GetWindowID(g_win)) break;
      if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
        tactical_actions_cancel_pointer();
        if (tactical_touch_captured) strategy_touch(JA2_TACTICAL_UP, 0, 0, touch_pointer, false);
        tactical_touch_captured = false;
        if (uses_side_layout()) side_pointer(JA2_SIDE_CANCEL, {}, JA2_TACTICAL_POINTER_NONE, false);
        show_side_cursor(false);
        side_touch_captured = false;
        g_side_mouse = {};
        std::fill_n(g_tactical_left_down, 3, false);
        g_win_focused = false;
        update_focus_mute();
        std::fill_n(mapper_keys, SDL_NUM_SCANCODES, false);
        ja2n_touch_reset(false);
        SDL_FilterEvents(drop_queued_touch_mouse, nullptr);
        release_mouse_buttons();
        release_modifiers();
        post(g_hwnd, WM_KILLFOCUS, 0, 0);
        post(g_hwnd, WM_ACTIVATEAPP, 0, 0);
      } else if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
        g_win_focused = true;
        update_focus_mute();
        post(g_hwnd, WM_SETFOCUS, 0, 0);
        post(g_hwnd, WM_ACTIVATEAPP, 1, 0);
        force_present = true;
      } else if (e.window.event == SDL_WINDOWEVENT_MINIMIZED) {
        g_win_minimized = true;
        update_focus_mute();
      } else if (e.window.event == SDL_WINDOWEVENT_RESTORED) {
        g_win_minimized = false;
        update_focus_mute();
      } else if (e.window.event == SDL_WINDOWEVENT_EXPOSED || e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e.window.event == SDL_WINDOWEVENT_RESIZED) {
        force_present = true;
      }
      break;
    case SDL_AUDIODEVICEADDED:
    case SDL_AUDIODEVICEREMOVED: {
      if (e.adevice.iscapture != 0) break;
      if (!ja2n_audio_ready_for_hotplug()) break;
      const Uint32 now = SDL_GetTicks();
      if (e.type == SDL_AUDIODEVICEADDED &&
          (ja2n_audio_in_init_grace(now) || now - g_audio_init_tick <= 1000u)) break;
      g_audio_reopen_at = now + 250u;
      g_audio_reopen_pending = true;
      g_audio_reopen_retries = 0;
      break; }
    case SDL_RENDER_TARGETS_RESET:
    case SDL_RENDER_DEVICE_RESET: // GPU context lost (P-7 #4): textures are invalid - drop them, force a full re-upload + redraw
      if (g_tex) { SDL_DestroyTexture(g_tex); g_tex = nullptr; g_tex_w = g_tex_h = 0; }
      if (g_cur_tex) { SDL_DestroyTexture(g_cur_tex); g_cur_tex = nullptr; g_cur_tex_w = g_cur_tex_h = 0; }
      reset_pad_overlay();
      destroy_side_textures();
      force_present = true;
      break;
    case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP: {
      if (mapped_view) {
        const auto layout = side_layout();
        const auto point = ja2_side_at_normalized(&layout, e.tfinger.x, e.tfinger.y);
        side_region = point.region;
        const bool down = e.type == SDL_FINGERDOWN, up = e.type == SDL_FINGERUP;
        const bool same = side_touch_captured && e.tfinger.touchId == side_touch_device && e.tfinger.fingerId == side_touch_finger;
        if (same || (down && !side_touch_captured && (side_region == JA2_SIDE_LEFT || side_region == JA2_SIDE_RIGHT))) {
          const auto phase = down ? JA2_SIDE_DOWN : up ? JA2_SIDE_UP : JA2_SIDE_MOVE;
          const bool consumed = side_pointer(phase, point, side_touch_pointer, side_hit_ready(layout) && !mapper);
          if (same || consumed) {
            side_touch_captured = !up;
            side_touch_device = e.tfinger.touchId;
            side_touch_finger = e.tfinger.fingerId;
            break;
          }
        }
        if (!layout.game.w) break;
        if (sized_view && side_region != JA2_SIDE_GAME && e.type == SDL_FINGERDOWN) break;
        // The touch gesture engine still consumes normalized input, now normalized within the 4:3 view.
        e.tfinger.x = static_cast<float>(point.game_x / layout.game_w);
        e.tfinger.y = static_cast<float>(point.game_y / layout.game_h);
      }
      const bool tac_same = tactical_touch_captured && e.tfinger.touchId == tactical_touch_device && e.tfinger.fingerId == tactical_touch_finger;
      if (tac_same || (!tactical_touch_captured && e.type == SDL_FINGERDOWN)) {
        int lw = 640, lh = 480, ww = 0, wh = 0;
        logical_size(&lw, &lh);
        touch_drawable_size(&ww, &wh);
        const bool integer = touch_integer_scale();
        float x = 0, y = 0;
        const bool mapped = ja2n_touch_map_point(e.tfinger.x, e.tfinger.y, ww, wh, lw, lh, integer, &x, &y, g_stretch || mapped_view);
        const auto phase = e.type == SDL_FINGERDOWN ? JA2_TACTICAL_DOWN :
                           e.type == SDL_FINGERUP ? JA2_TACTICAL_UP : JA2_TACTICAL_MOVE;
        const bool allowed = mapped && !mapper && (!sized_view || side_region == JA2_SIDE_GAME);
        const bool handled = strategy_touch(phase, static_cast<int>(x), static_cast<int>(y), touch_pointer, allowed) ||
            (ja2_tactical_actions_pointer && tactical_actions_pointer(phase, static_cast<int>(x), static_cast<int>(y), touch_pointer, allowed));
        if (handled || tac_same) {
          tactical_touch_captured = phase != JA2_TACTICAL_UP;
          tactical_touch_device = e.tfinger.touchId;
          tactical_touch_finger = e.tfinger.fingerId;
          break;
        }
      }
      if (tactical_touch_captured && e.type == SDL_FINGERDOWN) break;
      ja2n_touch_event(e); break;
    }
    default: ja2n_pad_event(e); break;
    }
  }
  { int lw = 640, lh = 480, ww = 640, wh = 480;
    logical_size(&lw, &lh);
    const bool isc = touch_integer_scale();
    touch_drawable_size(&ww, &wh);
    const POINT cursor = cursor_pos();
    ja2n_pad_update(cursor.x, cursor.y, lw, lh);
    // I-4/G6: AFTER the poll loop - a FINGERUP queued before the deadline must beat the long-press timer;
    // cur_x/cur_y anchor the pan's relative pointer at the game cursor (pad-update pattern)
    ja2n_touch_update(ww, wh, lw, lh, isc, cursor.x, cursor.y, SDL_GetTicks(), g_stretch || explicit_pointer_view()); }
  const unsigned toast_gen = ja2n_pad_overlay_generation();
  ja2n_pad_overlay_controller().tick_toast(SDL_GetTicks());
  if (ja2n_pad_overlay_generation() != toast_gen) g_present_pending = true;
  const bool overlay_visible = ja2n_pad_overlay_visible();
  const bool redraw = (g_badge_until && badge_phase(SDL_GetTicks()) != g_badge_phase) ||
      (g_toast_until && !toast_visible(SDL_GetTicks())) || touch_ring_key() != g_touch_ring_key ||
      overlay_visible != g_ovl_last_vis || (overlay_visible && ja2n_pad_overlay_generation() != g_ovl_last_gen);
  bool rendered = present(force_present);
  if (!rendered && redraw && have_frame()) { render(); rendered = true; }
  if (!rendered && moved) rendered = present_cursor();
  if (g_badge_until && badge_phase(SDL_GetTicks()) < 0) g_badge_until = 0;
  const Uint32 audio_now = SDL_GetTicks();
  const bool needs_audio_probe = ja2n_audio_needs_device_probe();
  if (g_audio_reopen_pending && (Sint32)(audio_now - g_audio_reopen_at) >= 0) {
    g_audio_reopen_pending = false;
    close_blip_device();
    if (ja2n_audio_reopen_device()) {
      g_audio_reopen_retries = 0;
      g_audio_probe_armed = false;
    } else if (g_audio_reopen_retries < 3) {
      g_audio_reopen_at = SDL_GetTicks() + (500u << g_audio_reopen_retries);
      ++g_audio_reopen_retries;
      g_audio_reopen_pending = true;
    } else if (needs_audio_probe) {
      g_audio_probe_at = SDL_GetTicks() + 3000u;
      g_audio_probe_armed = true;
    }
  } else if (!g_audio_reopen_pending && needs_audio_probe) {
    if (!g_audio_probe_armed) {
      g_audio_probe_at = audio_now + 3000u;
      g_audio_probe_armed = true;
    } else if ((Sint32)(audio_now - g_audio_probe_at) >= 0) {
      close_blip_device();
      if (ja2n_audio_reopen_device()) {
        g_audio_reopen_retries = 0;
        g_audio_probe_armed = false;
      } else {
        g_audio_probe_at = SDL_GetTicks() + 3000u;
      }
    }
  } else if (!needs_audio_probe) {
    g_audio_probe_armed = false;
  }
}

bool due_timer(MSG *out) {
  std::lock_guard<std::recursive_mutex> g(g_m);
  Uint32 now = SDL_GetTicks();
  for (auto &t : g_timers)
    if ((Sint32)(now - t.next) >= 0) {
      Uint32 period = t.ms; // SetTimer period as on Win32 (>= USER_TIMER_MINIMUM)
      t.next += period; if ((Sint32)(now - t.next) >= 0) t.next = now + period; // fell behind: no burst
      MSG m{}; m.hwnd = t.hwnd; m.message = WM_TIMER; m.wParam = t.id; m.lParam = (LPARAM)t.proc; m.time = now; m.pt = g_cursor;
      *out = m; return true;
    }
  return false;
}
Uint32 next_timer_wait() {
  std::lock_guard<std::recursive_mutex> g(g_m);
  Uint32 now = SDL_GetTicks(), w = g_present_pending ? kPresentMinMs : 100;
  for (auto &t : g_timers) { Sint32 d = (Sint32)(t.next - now); if (d < 0) d = 0; if ((Uint32)d < w) w = (Uint32)d; }
  if (g_script_next < g_script.size() && !g_wait_since) { Sint32 d = (Sint32)(g_script[g_script_next].t - script_now(now)); w = std::min<Uint32>(w, d < 0 ? 0 : (Uint32)d); }
  return std::max<Uint32>(w, 1);
}
bool in_range(UINT m, UINT a, UINT b) { return (a == 0 && b == 0) || (m >= a && m <= b); }
bool take(MSG *out, UINT a, UINT b, bool remove) {
  std::lock_guard<std::recursive_mutex> g(g_m);
  for (auto it = g_queue.begin(); it != g_queue.end(); ++it)
    if (in_range(it->message, a, b)) { *out = *it; if (remove) g_queue.erase(it); return true; }
  return false;
}
} // namespace

unsigned ja2_side_presented_strategy_actions(void) {
  return g_presented_strategy_actions.load(std::memory_order_relaxed);
}

bool ja2_side_fits_strategy_canvas(int game_w, int game_h) {
  return uses_side_layout() && ja2_side_strategy_canvas(game_w, game_h).w < game_w;
}

extern "C" void ja2n_fatal_dialog(const char *what) {
  if (!what || !*what) return;
  const char *gates[] = {"JA2N_EXIT_AFTER_MS", "JA2N_INPUT", "JA2N_SCREENSHOT", "JA2N_NO_ERROR_DIALOG", "CI"};
  for (const char *key : gates) {
    const char *v = getenv(key); if (v && *v && strcmp(v, "0")) return;
  }
#if !defined(_WIN32) && !defined(__APPLE__)
  const char *display = getenv("DISPLAY"), *wayland = getenv("WAYLAND_DISPLAY");
  if ((!display || !*display) && (!wayland || !*wayland)) return;
#endif
  const char *driver = SDL_GetCurrentVideoDriver();
  const char *hint = SDL_GetHint("SDL_VIDEODRIVER");
  if ((driver && (!strcmp(driver, "dummy") || !strcmp(driver, "offscreen"))) ||
      (!driver && hint && (!strcmp(hint, "dummy") || !strcmp(hint, "offscreen")))) return;
  const bool probe = SDL_WasInit(SDL_INIT_VIDEO) == 0;
  if (probe && SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) return;
  driver = SDL_GetCurrentVideoDriver();
  if (driver && strcmp(driver, "dummy") && strcmp(driver, "offscreen"))
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "JA2 Native Port - Fatal Error",
                             what && *what ? what : "Fatal error", g_win);
  if (probe) SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

ATOM RegisterClassA(const WNDCLASSA *c) { g_wndproc = c ? c->lpfnWndProc : nullptr; return 1; }
HWND CreateWindowExA(DWORD, LPCSTR, LPCSTR title, DWORD, int, int, int w, int h, HWND, HMENU, HINSTANCE, LPVOID) {
  if (g_win) return g_hwnd;
  g_main = std::this_thread::get_id();
#ifdef SDL_MAIN_HANDLED
  SDL_SetMainReady();
#endif
  // Wayland SDL2 2.32+ emulates SDL_WarpMouseInWindow via pointer-constraints lock + relative mode,
  // which permanently freezes absolute pointer motion across all screens once triggered.
  SDL_SetHint("SDL_VIDEO_WAYLAND_EMULATE_MOUSE_WARP", "0");
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) { fprintf(stderr, "[ja2n] SDL_Init: %s\n", SDL_GetError()); return nullptr; }
  bool mute_unfocused = false;
  ja2n_parse_bool(getenv("JA2N_MUTE_UNFOCUSED"), &mute_unfocused);
  ja2n_audio_set_mute_unfocused_config(mute_unfocused);
  g_audio_init_tick = SDL_GetTicks();
  g_audio_reopen_at = 0;
  g_audio_reopen_pending = false;
  g_audio_reopen_retries = 0;
  g_audio_probe_armed = false;
  g_audio_probe_at = 0;
  // [Native] scale=/filter= of Ja2.ini (H-2 follow-up): the installer preset writes both keys; seed
  // the env hooks from them here, env winning (an exported JA2N_SCALE/JA2N_SCALE_QUALITY survives).
  // After SDL_Init (fit= asks the desktop mode; a failed query degrades fit to scale 1), before the
  // getenv() reads below. Same ja2_ci_path resolution the input= gate uses at this exact point.
  if (w < 320 || w > 4096) w = 640; if (h < 240 || h > 4096) h = 480;
  g_init_w = w; g_init_h = h;
  const bool had_scale_env = getenv("JA2N_SCALE") != nullptr;
  SDL_DisplayMode dm{};
  if (SDL_GetDesktopDisplayMode(0, &dm) != 0) { dm.w = 0; dm.h = 0; }
  ja2n_seed_scale_env(ja2n_native_ini("filter").c_str(), ja2n_native_ini("scale").c_str(), w, h, dm.w, dm.h);
  // Scale quality (B-D20/P-7 #6): linear ("1") by default - matches the installer preset
  // ([Native] filter=linear, seeded above); override with JA2N_SCALE_QUALITY
  // ("0"/"nearest", "1"/"linear", "2"/"best").
  const char *scale_q = getenv("JA2N_SCALE_QUALITY"); if (!scale_q || !*scale_q) scale_q = "1";
  g_linear = strcmp(scale_q, "0") && strcmp(scale_q, "nearest");
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, scale_q);
  ja2n_touch_init(); // I-4/G6: touch<->mouse hints off before the window exists; the gate logs here
  ja2n_pad_init();
  int scale = getenv("JA2N_SCALE") ? atoi(getenv("JA2N_SCALE")) : 2; if (scale < 1) scale = 1;
  bool test_win = had_scale_env || getenv("JA2N_SCREENSHOT") || getenv("JA2N_EXIT_AFTER_MS");
  bool fullscreen = ja2n_want_fullscreen(getenv("JA2N_FULLSCREEN"), ja2n_native_ini("fullscreen").c_str(), test_win);
  g_stretch = ja2n_want_stretch(getenv("JA2N_STRETCH"), ja2n_native_ini("stretch").c_str());
  g_side_fields_pref = w * 3 == h * 4 &&
      ja2n_want_crt(getenv("JA2N_SIDE_FIELDS"), ja2n_native_ini("side_fields").c_str());
  g_side_fields = g_side_fields_pref && !g_stretch;
  g_fit_strategy_canvas = ja2_side_strategy_canvas(w, h).w < w;
  g_strategy_view = false;
  g_side_visible = g_side_frame_ok = false;
  g_presented_strategy_actions.store(0, std::memory_order_relaxed);
  g_side_host_cursor = false;
  g_side_cancel_pending = false;
  g_tactical_cancel_pending = false;
  std::fill_n(g_tactical_left_down, 3, false);
  g_side_mouse = {};
  g_integer_scale = ja2n_want_integer_scale(getenv("JA2N_INTEGER_SCALE"), ja2n_native_ini("integer_scale").c_str());
  const auto scanlines = ja2n_native_ini("crt_scanlines");
  bool modular_crt = false;
  g_modular_display = ja2n_parse_bool(scanlines.c_str(), &modular_crt);
  g_crt = ja2n_want_crt(getenv("JA2N_CRT"), g_modular_display ? scanlines.c_str() :
                       ja2n_native_ini("crt").c_str());
  const bool wants_xbr = ja2n_want_crt(getenv("JA2N_XBR_LV2_NOBLEND"), ja2n_native_ini("xbr_lv2_noblend").c_str());
  const bool wants_curve = ja2n_want_crt(getenv("JA2N_ARCADE_CURVE"), ja2n_native_ini("arcade_curve").c_str());
  g_visual = g_crt && !g_modular_display ? VisualCrt : g_integer_scale ? VisualInteger : g_linear ? VisualLinear : VisualSharp;
  const char *wtitle = title && *title ? title : "Jagged Alliance 2";
  const Uint32 wflags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI | (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
  int window_w = w * scale;
  int window_h = h * scale;
  // Create the fullscreen drawable at its output size before opening the GL context.
  if (fullscreen && dm.w > 0 && dm.h > 0) {
    window_w = dm.w;
    window_h = dm.h;
  } else if (g_side_fields && dm.w > 0) {
    const int wide = static_cast<int>(static_cast<long long>(h) * scale * 16 / 9);
    window_w = std::max(window_w, std::min(wide, dm.w));
  }
  // Present path (P-1/P-7): JA2N_PRESENT=gles (default) tries the direct GLES2 presenter (RGB565 texture, GPU
  // scale, no CPU conversion); "sdl" or a forced JA2N_RENDER_DRIVER (unless JA2N_PRESENT=gles) uses the
  // SDL_Renderer chain below. If no GLES2 context can be made the window is re-created without
  // SDL_WINDOW_OPENGL and the SDL chain (down to software) runs.
  const char *pres = getenv("JA2N_PRESENT"), *drv_env = getenv("JA2N_RENDER_DRIVER");
  bool try_gl = pres && *pres ? !strcmp(pres, "gles") : !(drv_env && *drv_env);
#if defined(__APPLE__) || defined(_WIN32)
  try_gl = try_gl && (wants_xbr || wants_curve); // otherwise keep Metal/Direct3D
#endif
  if (try_gl) {
    auto open_direct = [&](bool xbr_context) {
      ja2n_xbr_context_attributes(xbr_context);
      g_win = SDL_CreateWindow(wtitle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, window_w, window_h, wflags | SDL_WINDOW_OPENGL);
      if (g_win && gp_init(g_win, w, h, g_linear, true, g_stretch, g_integer_scale, g_crt)) return true;
      if (g_win) SDL_DestroyWindow(g_win);
      g_win = nullptr;
      SDL_GL_ResetAttributes();
      return false;
    };
    g_gl = open_direct(wants_xbr);
#if !defined(__APPLE__) && !defined(_WIN32)
    if (!g_gl && wants_xbr) g_gl = open_direct(false);
#endif
    if (wants_xbr && g_gl && gp_prepare_xbr()) {
      g_visual = VisualXbr;
      g_linear = g_integer_scale = false;
      if (!g_modular_display) g_crt = false;
      apply_visual(false);
      fprintf(stderr, "[ja2n] visual: xBR Lv2 No Blend\n");
    }
#if defined(__APPLE__) || defined(_WIN32)
    else if (g_gl && !wants_curve) {
      gp_shutdown();
      SDL_DestroyWindow(g_win);
      g_win = nullptr;
      g_gl = false;
      SDL_GL_ResetAttributes();
    }
#endif
    if (!g_gl) fprintf(stderr, "[ja2n] direct GL unavailable, using the SDL renderer\n");
  }
  if (g_gl) gp_set_monitor_curve(wants_curve);
  else if (wants_curve) fprintf(stderr, "[ja2n] arcade curve unavailable, using a flat display\n");
  if (wants_xbr && g_visual != VisualXbr) fprintf(stderr, "[ja2n] xBR Lv2 No Blend unavailable, using the configured fallback\n");
  if (!g_win) g_win = SDL_CreateWindow(wtitle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, window_w, window_h, wflags);
  if (!g_win) { fprintf(stderr, "[ja2n] SDL_CreateWindow: %s\n", SDL_GetError()); return nullptr; }
  const Uint32 win_flags = SDL_GetWindowFlags(g_win);
  g_win_focused = (win_flags & SDL_WINDOW_INPUT_FOCUS) != 0;
  g_win_minimized = (win_flags & SDL_WINDOW_MINIMIZED) != 0;
  update_focus_mute();
  const char *vdrv = SDL_GetCurrentVideoDriver();
  bool wayland_fs = fullscreen && vdrv && !strcmp(vdrv, "wayland");
  if (ja2n_want_text_input(getenv("JA2N_TEXT_INPUT"), ja2n_native_ini("text_input").c_str(), getenv("SDL_ENABLE_SCREEN_KEYBOARD"), wayland_fs))
    SDL_StartTextInput();  // H-14: without this SDL never emits SDL_TEXTINPUT, leaving the WM_CHAR UTF-16 path below dormant
  else
    SDL_StopTextInput();   // prevent Wayland auto-OSK (e.g. wvkbd-claw --auto) from popping up over fullscreen gameplay
  if (!g_gl) {
    // Renderer (P-7): prefer an accelerated backend (GPU does the scale, no CPU 2x scaler) with vsync
    // for pacing (D-031 rev. 2), then drop the flags on fallback down to the software renderer. Force a
    // backend with JA2N_RENDER_DRIVER (e.g. opengles2 / opengl / software) - SDL_CreateRenderer(-1) then
    // honours the hint; on KMSDRM/X11/Wayland SDL picks opengles2/opengl itself.
    if (const char *drv = getenv("JA2N_RENDER_DRIVER")) if (*drv) SDL_SetHint(SDL_HINT_RENDER_DRIVER, drv);
    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED);
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_PRESENTVSYNC);
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, 0);
    if (!g_ren) { fprintf(stderr, "[ja2n] SDL_CreateRenderer: %s\n", SDL_GetError()); return nullptr; }
    // Texture format: RGB565 direct upload when the renderer lists it natively (no conversion); else a
    // 32-bit format with a per-upload conversion of the dirty rows (upload()).
    SDL_RendererInfo ri{}; SDL_GetRendererInfo(g_ren, &ri);
    g_tex_fmt = SDL_PIXELFORMAT_RGB565; g_tex_convert = true;
    for (Uint32 i = 0; i < ri.num_texture_formats; ++i) if (ri.texture_formats[i] == SDL_PIXELFORMAT_RGB565) { g_tex_convert = false; break; }
    if (g_tex_convert) g_tex_fmt = SDL_PIXELFORMAT_ARGB8888; // RGB565 not native: upload() converts dirty rows to ARGB8888
    fprintf(stderr, "[ja2n] renderer %s (%s), texture %s%s, scale %s\n", ri.name ? ri.name : "?",
            (ri.flags & SDL_RENDERER_ACCELERATED) ? "accelerated" : "software",
            SDL_GetPixelFormatName(g_tex_fmt), g_tex_convert ? " (converted)" : " (direct)", scale_q);
    if (!g_stretch && !uses_side_layout()) {
      SDL_RenderSetLogicalSize(g_ren, w, h);
      SDL_RenderSetIntegerScale(g_ren, g_integer_scale ? SDL_TRUE : SDL_FALSE);
    }
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
  }
  SDL_ShowCursor(SDL_DISABLE); // the game draws its own cursor
  g_t0 = SDL_GetTicks(); g_sclock_wall = g_t0;
  g_loop_clock = getenv("JA2N_INPUT_CLOCK") && !strcmp(getenv("JA2N_INPUT_CLOCK"), "loop");
  if (g_loop_clock) fprintf(stderr, "[ja2n] JA2N_INPUT_CLOCK=loop (script time <= %u ms per GameLoop)\n", kLoopStepMaxMs);
  if (const char *p = getenv("JA2N_SCREENSHOT")) {
    g_shot_path = p; const char *ms = getenv("JA2N_SCREENSHOT_MS"); std::string list = ms ? ms : "10000";
    for (size_t i = 0; i < list.size();) { size_t j = list.find(',', i); if (j == std::string::npos) j = list.size();
      g_shot_ms.push_back((Uint32)strtoul(list.substr(i, j - i).c_str(), nullptr, 10)); i = j + 1; }
  }
  if (const char *in = getenv("JA2N_INPUT")) parse_script(in);
  ja2n_prof_init();
  g_stat = getenv("JA2N_PACING") && atoi(getenv("JA2N_PACING")); g_stat_t = g_t0;
  if (const char *e = getenv("JA2N_EXIT_AFTER_MS")) g_exit_ms = (Uint32)strtoul(e, nullptr, 10);
  fprintf(stderr, "[ja2n] SDL window %dx%d (scale %d%s%s), video driver %s\n", w, h, scale, fullscreen ? ", fullscreen" : "", g_stretch ? ", stretch" : "", SDL_GetCurrentVideoDriver());
  if (g_wndproc) g_wndproc(g_hwnd, WM_CREATE, 0, 0); // sent synchronously by Win32 CreateWindowEx (sgp.cpp starts its timer here)
  return g_hwnd;
}
BOOL DestroyWindow(HWND h) {
  if (!g_win) return TRUE_W;
  destroy_side_textures();
  if (g_wndproc) g_wndproc(h ? h : g_hwnd, WM_DESTROY, 0, 0); // sent synchronously, as on Win32
  close_blip_device();
  g_audio_reopen_pending = false;
  g_audio_reopen_retries = 0;
  g_audio_probe_armed = false;
  g_audio_probe_at = 0;
  if (g_gl) { gp_shutdown(); g_gl = false; }
  if (g_cur_tex) SDL_DestroyTexture(g_cur_tex); g_cur_tex = nullptr;
  reset_pad_overlay();
  if (g_tex) SDL_DestroyTexture(g_tex); if (g_ren) SDL_DestroyRenderer(g_ren); if (g_win) SDL_DestroyWindow(g_win);
  g_tex = nullptr; g_ren = nullptr; g_win = nullptr; return TRUE_W;
}

UINT_PTR SetTimer(HWND h, UINT_PTR id, UINT ms, TIMERPROC fn) {
  std::lock_guard<std::recursive_mutex> g(g_m);
  if (ms < 10) ms = 10; // USER_TIMER_MINIMUM, as on Win32 (sgp.cpp asks for 1 ms -> GameLoop every 10 ms)
  if (!h && !id) id = 0x7FFF0000 + g_timers.size();
  for (auto &t : g_timers) if (t.hwnd == h && t.id == id) { t.ms = ms; t.proc = fn; t.next = SDL_GetTicks() + ms; return id ? id : 1; }
  g_timers.push_back({h, id, ms, fn, SDL_GetTicks() + ms});
  return id ? id : 1;
}
BOOL KillTimer(HWND h, UINT_PTR id) {
  std::lock_guard<std::recursive_mutex> g(g_m);
  for (auto it = g_timers.begin(); it != g_timers.end(); ++it) if (it->hwnd == h && it->id == id) { g_timers.erase(it); return TRUE_W; }
  return 0;
}

BOOL PeekMessageA(LPMSG m, HWND, UINT a, UINT b, UINT remove) {
  pump();
  if (take(m, a, b, (remove & PM_REMOVE) != 0)) return TRUE_W;
  if (in_range(WM_TIMER, a, b) && (remove & PM_REMOVE) && due_timer(m)) return TRUE_W;
  return 0;
}
BOOL GetMessageA(LPMSG m, HWND, UINT a, UINT b) {
  for (;;) {
    pump();
    if (take(m, a, b, true) || (in_range(WM_TIMER, a, b) && due_timer(m))) return m->message != WM_QUIT;
    SDL_WaitEventTimeout(nullptr, (int)next_timer_wait()); // sleep until the next frame or the next input event
  }
}
BOOL TranslateMessage(const MSG *) { return 0; } // WM_CHAR comes from SDL_TEXTINPUT
LRESULT DispatchMessageA(const MSG *m) {
  if (m->message == WM_TIMER && m->lParam) { ((TIMERPROC)m->lParam)(m->hwnd, WM_TIMER, m->wParam, m->time); return 0; }
  uint64_t l0 = (m->message == WM_TIMER && ja2n_prof_on()) ? ja2n_prof_now_us() : 0;
  if (l0) ja2n_prof_loop_begin();
  LRESULT r = g_wndproc ? g_wndproc(m->hwnd ? m->hwnd : g_hwnd, m->message, m->wParam, m->lParam) : 0;
  if (l0) ja2n_prof_loop(ja2n_prof_now_us() - l0);
  if (m->message == WM_TIMER && on_main()) { ++g_stat_loops; if (g_loop_clock) sclock_tick(SDL_GetTicks()); present(false); } // WM_TIMER ran GameLoop: show it if it drew
  return r;
}
BOOL PostMessageA(HWND h, UINT m, WPARAM w, LPARAM l) { post(h ? h : g_hwnd, m, w, l); return TRUE_W; }
LRESULT SendMessageA(HWND h, UINT m, WPARAM w, LPARAM l) { return g_wndproc ? g_wndproc(h ? h : g_hwnd, m, w, l) : 0; }
LRESULT DefWindowProcA(HWND, UINT m, WPARAM, LPARAM) { if (m == WM_CLOSE) PostQuitMessage(0); return 0; }
void PostQuitMessage(int code) { post(g_hwnd, WM_QUIT, (WPARAM)code, 0); }
HHOOK SetWindowsHookExA(int id, HOOKPROC fn, HINSTANCE, DWORD) {
  if (id != WH_MOUSE) return nullptr; g_mouse_hook = fn; return (HHOOK)(ULONG_PTR)WH_MOUSE; }
BOOL UnhookWindowsHookEx(HHOOK h) { if (h == (HHOOK)(ULONG_PTR)WH_MOUSE) g_mouse_hook = nullptr; return TRUE_W; }
LRESULT CallNextHookEx(HHOOK, int, WPARAM, LPARAM) { return 0; }

BOOL GetCursorPos(LPPOINT p) { *p = cursor_pos(); return TRUE_W; }
BOOL SetCursorPos(int x, int y) {
  update_cursor(x, y);
  if (g_win && on_main()) {
    const char *vdrv = SDL_GetCurrentVideoDriver();
    if (vdrv && !strcmp(vdrv, "wayland")) {
      SDL_Event e{};
      e.type = SDL_MOUSEMOTION;
      e.motion.windowID = 0; // synthetic logical coordinates already in 640x480 space
      e.motion.x = x;
      e.motion.y = y;
      SDL_PushEvent(&e);
      return TRUE_W;
    }
    int wx, wy;
    if (explicit_pointer_view()) {
      const auto layout = side_layout();
      if (!ja2_side_to_window(&layout, x + 0.5, y + 0.5, &wx, &wy)) return TRUE_W;
    } else if (g_gl) gp_logical_to_window(x, y, &wx, &wy);
    else if (g_ren && g_stretch) {
      int lw = 640, lh = 480, ww = 0, wh = 0;
      logical_size(&lw, &lh); SDL_GetWindowSize(g_win, &ww, &wh);
      if (ww <= 0 || wh <= 0) return TRUE_W;
      wx = (int)((x + 0.5) * ww / lw);
      wy = (int)((y + 0.5) * wh / lh);
    } else if (g_ren) {
      // Aim at the center of the logical pixel before rounding to window units.
      SDL_RenderLogicalToWindow(g_ren, x + 0.5f, y + 0.5f, &wx, &wy);
    } else return TRUE_W;
    SDL_WarpMouseInWindow(g_win, wx, wy);
  }
  return TRUE_W;
}
SHORT GetAsyncKeyState(int vk) { std::lock_guard<std::recursive_mutex> g(g_m); return (vk >= 0 && vk < 256 && g_vk[vk]) ? (SHORT)0x8000 : 0; }
SHORT GetKeyState(int vk) {
  SHORT r = GetAsyncKeyState(vk);
  SDL_Keymod mod = SDL_GetModState();
  if ((vk == VK_CAPITAL && (mod & KMOD_CAPS)) || (vk == VK_NUMLOCK && (mod & KMOD_NUM))) r |= 1;
  return r;
}
BOOL GetClientRect(HWND, LPRECT r) {
  int lw = 640, lh = 480;
  logical_size(&lw, &lh);
  r->left = r->top = 0; r->right = lw; r->bottom = lh;
  return TRUE_W;
}
BOOL GetWindowRect(HWND w, LPRECT r) { return GetClientRect(w, r); }
BOOL GetClipCursor(LPRECT r) { return GetClientRect(g_hwnd, r); }
int GetSystemMetrics(int i) {
  SDL_DisplayMode dm{};
  if (SDL_WasInit(SDL_INIT_VIDEO) && SDL_GetDesktopDisplayMode(0, &dm) == 0 && dm.w > 0 && dm.h > 0) {
    return i == SM_CXSCREEN ? dm.w : i == SM_CYSCREEN ? dm.h : 0;
  }
  return i == SM_CXSCREEN ? 3840 : i == SM_CYSCREEN ? 2160 : 0;
}
// CO-10: called by pad.cpp's co-op gate when a non-holder's press is dropped (main thread, inside pump)
void ja2n_coop_feedback(int locked_player, int holder) {
  using ja2n::coop::kColor565; using ja2n::coop::kMaxPlayers;
  auto col = [](int p) { return p >= 1 && p <= kMaxPlayers ? kColor565[p - 1] : (uint16_t)0xFFFF; };
  g_badge_fill = col(holder); g_badge_ring = col(locked_player); g_badge_until = SDL_GetTicks() + kBadgeMs; g_badge_phase = -1; g_badge_logged = false;
  blip();
}

// CO-10-Rest: hand-over toast, triggered by pad.cpp when the holder really changed (action or leaving pad).
void ja2n_coop_toast(int holder) {
  using ja2n::coop::kColor565; using ja2n::coop::kMaxPlayers;
  g_toast_player = holder;
  g_toast_color = holder >= 1 && holder <= kMaxPlayers ? kColor565[holder - 1] : (uint16_t)0xFFFF;
  g_toast_until = SDL_GetTicks() + kToastMs; g_toast_logged = false;
  g_present_pending = true;  // show it even when the game frame itself does not change; expiry redraws too
}
#else
// CMake includes this TU in headless builds too; non-ELF targets need a concrete symbol.
extern "C" void ja2n_fatal_dialog(const char *) {}
#endif // JA2_SDL
