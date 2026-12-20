// Unit test for the touch gesture state machine (src/platform/touch.cpp, BACKLOG I-4 / PLAN G6). Own code.
// Synthetic SDL_FINGERDOWN/MOTION/UP events (event timestamps = virtual clock) drive the machine, and
// the mouse events the gestures produce come back through the REAL SDL event queue (SDL_PushEvent ->
// SDL_PollEvent; the JA2N_VPAD pattern: synthetic input through SDL, not mocks). The [Native] input=
// gate itself follows the proven I-3 pattern (see pump() in sdl_win.cpp) and needs a Ja2.ini profile
// dir, so it is not re-tested here - without one the default has touch enabled, which ja2n_touch_init logs.
// Build: see tests/unit/run.sh (touch_gesture_test).
#include "touch.h"
#include "pad.h"
#include <SDL.h>
#include <cstdio>
#include <vector>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

struct Ev { Uint32 type; int button, x, y; };
static std::vector<Ev> drain() { // the mouse events the gesture layer pushed
  std::vector<Ev> out; SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_MOUSEMOTION) out.push_back({SDL_MOUSEMOTION, 0, e.motion.x, e.motion.y});
    else if (e.type == SDL_MOUSEBUTTONDOWN) out.push_back({SDL_MOUSEBUTTONDOWN, e.button.button, e.button.x, e.button.y});
    else if (e.type == SDL_MOUSEBUTTONUP) out.push_back({SDL_MOUSEBUTTONUP, e.button.button, e.button.x, e.button.y});
  }
  return out;
}
// Virtual clock base: event timestamps are never 0, so ja2n_touch_event's timestamp-0 fallback to
// SDL_GetTicks() never kicks in and the tests stay independent of the real execution time (review fix).
static const Uint32 base = 1000;
static SDL_Event finger(Uint32 type, SDL_FingerID id, float nx, float ny, Uint32 ts, SDL_TouchID tid = 1) {
  SDL_Event e{}; e.type = type; e.tfinger.timestamp = base + ts; e.tfinger.windowID = 1; e.tfinger.touchId = tid;
  e.tfinger.fingerId = id; e.tfinger.x = nx; e.tfinger.y = ny; return e;
}
static bool feed(const SDL_Event &e) { return ja2n_touch_event(e); } // events accumulate; drain at the checkpoints
// identity window (640x480 window = 640x480 logical): logical -> normalized
static float nx(int x) { return x / 640.f; }
static float ny(int y) { return y / 480.f; }

int main() {
  SDL_Init(SDL_INIT_EVENTS); // headless: the event queue only, no video driver needed
  ja2n_touch_init();         // no Ja2.ini -> default input= has touch on (g_on = true)
  ja2n_touch_update(640, 480, 640, 480, false, 0, 0, base);
  std::vector<Ev> v;

  // --- pure letterbox map (G6: correct inside the letterbox at any resolution) ---
  float lx = -1, ly = -1;
  CHECK(ja2n_touch_map_point(0.5f, 0.5f, 1280, 1024, 640, 480, false, &lx, &ly) && (int)lx == 320 && (int)ly == 240); // 2x scale, 32 px bars
  CHECK(ja2n_touch_map_point(0.f, 0.f, 1280, 1024, 640, 480, false, &lx, &ly) && (int)lx == 0 && (int)ly == 0);
  CHECK(ja2n_touch_map_point(0.5f, 0.f, 1280, 1024, 640, 480, false, &lx, &ly) && (int)lx == 320 && (int)ly == 0);    // top bar -> edge
  CHECK(ja2n_touch_map_point(0.5f, 1.f, 1280, 1024, 640, 480, false, &lx, &ly) && (int)ly == 479);                    // bottom bar -> edge
  CHECK(ja2n_touch_map_point(0.5f, 0.5f, 1300, 1000, 640, 480, true, &lx, &ly) && (int)lx == 320 && (int)ly == 240);  // integer scale snaps to 2x
  // A 1000x750 window at 2x DPI has a 2000x1500 drawable and a centered 3x viewport.
  CHECK(ja2n_touch_map_point(0.125f, 0.125f, 2000, 1500, 640, 480, true, &lx, &ly) &&
        lx == 70.f && ly == 52.5f);
  CHECK(!ja2n_touch_map_point(0.5f, 0.5f, 0, 1024, 640, 480, false, &lx, &ly));                                       // degenerate sizes

  // --- tap = left click ---
  ja2n_touch_reset();
  CHECK(feed(finger(SDL_FINGERDOWN, 7, nx(320), ny(240), 100)));
  CHECK(feed(finger(SDL_FINGERUP, 7, nx(320), ny(240), 260)));
  v = drain();
  CHECK(v.size() == 3);
  CHECK(v.size() > 0 && v[0].type == SDL_MOUSEMOTION && v[0].x == 320 && v[0].y == 240);
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_LEFT && v[1].x == 320);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEBUTTONUP && v[2].button == SDL_BUTTON_LEFT);
  // a lift FAR from the press without motion events is a drag, not a tap at the distant target (review fix)
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(100), ny(100), 0));
  feed(finger(SDL_FINGERUP, 7, nx(300), ny(100), 100)); // 200 px away, quick lift
  v = drain();
  CHECK(v.size() == 4); // down on the touched object, release where the finger left
  CHECK(v.size() > 0 && v[0].type == SDL_MOUSEMOTION && v[0].x == 100 && v[0].y == 100);
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_LEFT && v[1].x == 100);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEMOTION && v[2].x == 300 && v[2].y == 100);
  CHECK(v.size() > 3 && v[3].type == SDL_MOUSEBUTTONUP && v[3].button == SDL_BUTTON_LEFT);

  // --- long-press (>= 450 ms) = right click, ring feedback grows, no second click on lift.
  // Pump contract (review fix): finger events are polled BEFORE ja2n_touch_update runs its timer, so
  // an up that happened before the deadline always wins - a short tap can never become a right click ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(100), ny(60), 0));
  feed(finger(SDL_FINGERUP, 7, nx(100), ny(60), 100)); // lifted long before 450 ms
  ja2n_touch_update(640, 480, 640, 480, false, 0, 0, base + 460); // timer runs after the up: no long-press
  v = drain();
  CHECK(v.size() == 3);
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_LEFT);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEBUTTONUP && v[2].button == SDL_BUTTON_LEFT);
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(100), ny(60), 0));
  ja2n_touch_update(640, 480, 640, 480, false, 0, 0, base + 449);
  CHECK(drain().empty()); // not yet 450 ms
  int rx = -1, ry = -1; float p = -1;
  CHECK(ja2n_touch_ring(&rx, &ry, &p) && rx == 100 && ry == 60 && p > 0.9f && p <= 1.f);
  ja2n_touch_update(640, 480, 640, 480, false, 0, 0, base + 450);
  v = drain();
  CHECK(v.size() == 3);
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_RIGHT);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEBUTTONUP && v[2].button == SDL_BUTTON_RIGHT);
  CHECK(feed(finger(SDL_FINGERUP, 7, nx(100), ny(60), 700)) && drain().empty());

  // --- delayed motion after the 450 ms mark (review fix): the long-press wins over a drag engage
  // even when the first beyond-slop motion arrives late (no update() ran in between) ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(200), ny(200), 0));
  feed(finger(SDL_FINGERMOTION, 7, nx(240), ny(200), 500));   // 40 px beyond slop, but >= 450 ms held
  v = drain();
  CHECK(v.size() == 3);                                       // long-press right click, no left drag
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_RIGHT && v[1].x == 240);
  feed(finger(SDL_FINGERUP, 7, nx(240), ny(200), 600));
  CHECK(drain().empty());

  // --- same-pump long hold (review fix): down+up of a >= 450 ms hold processed in ONE poll (the pump
  // stalled) is a long-press right click by the up's own timestamp, not a left tap ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(50), ny(40), 0));
  feed(finger(SDL_FINGERUP, 7, nx(50), ny(40), 500));
  v = drain();
  CHECK(v.size() == 3);
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_RIGHT);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEBUTTONUP && v[2].button == SDL_BUTTON_RIGHT);

  // --- 1-finger drag = left drag (slop, then button-down + motion follow, up on lift) ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(320), ny(240), 0));
  feed(finger(SDL_FINGERMOTION, 7, nx(326), ny(240), 50)); // 6 px: inside the slop, still a tap candidate
  CHECK(drain().empty());
  feed(finger(SDL_FINGERMOTION, 7, nx(335), ny(244), 100)); // 15.5 px: beyond the slop -> drag starts
  v = drain();
  CHECK(v.size() == 3); // review fix: the button goes down on the TOUCHED object, then follows the finger
  CHECK(v.size() > 0 && v[0].type == SDL_MOUSEMOTION && v[0].x == 320 && v[0].y == 240); // press origin
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_LEFT && v[1].x == 320 && v[1].y == 240);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEMOTION && v[2].x == 335 && v[2].y == 244);
  feed(finger(SDL_FINGERMOTION, 7, nx(380), ny(250), 150));
  v = drain();
  CHECK(v.size() == 1 && v[0].type == SDL_MOUSEMOTION && v[0].x == 380 && v[0].y == 250);
  feed(finger(SDL_FINGERUP, 7, nx(380), ny(250), 200));
  v = drain();
  CHECK(v.size() == 2); // review fix: the lift position ends the drag where the finger left
  CHECK(v.size() > 0 && v[0].type == SDL_MOUSEMOTION && v[0].x == 380 && v[0].y == 250);
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONUP && v[1].button == SDL_BUTTON_LEFT);

  // --- 2-finger tap = right click at the centroid ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(300), ny(200), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(340), ny(200), 40));
  feed(finger(SDL_FINGERUP, 1, nx(300), ny(200), 200));
  feed(finger(SDL_FINGERUP, 2, nx(340), ny(200), 240));
  v = drain();
  CHECK(v.size() == 3);
  CHECK(v.size() > 0 && v[0].type == SDL_MOUSEMOTION && v[0].x == 320 && v[0].y == 200); // centroid
  CHECK(v.size() > 1 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_RIGHT);
  CHECK(v.size() > 2 && v[2].type == SDL_MOUSEBUTTONUP && v[2].button == SDL_BUTTON_RIGHT);

  // --- pinch: recognised, a no-op in R1, and it must NOT leak a 2-finger-tap right click ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(280), ny(240), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(360), ny(240), 20));      // finger distance 80
  feed(finger(SDL_FINGERMOTION, 1, nx(240), ny(240), 60));
  feed(finger(SDL_FINGERMOTION, 2, nx(400), ny(240), 60));    // distance 160 (+100%): pinch
  feed(finger(SDL_FINGERUP, 1, nx(240), ny(240), 200));
  feed(finger(SDL_FINGERUP, 2, nx(400), ny(240), 240));
  CHECK(drain().empty());

  // --- one-finger spread (review fix): the END distance decides at the lift, so a pinch where only
  // one finger moved (the both-moved mid-stream flag never set) must not leak a right click either ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(280), ny(240), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(360), ny(240), 20));      // distance 40
  feed(finger(SDL_FINGERMOTION, 1, nx(200), ny(240), 100));   // only finger 1 spreads: distance 160
  feed(finger(SDL_FINGERUP, 1, nx(200), ny(240), 300));
  feed(finger(SDL_FINGERUP, 2, nx(360), ny(240), 340));       // quick lift, centroid moved only 20 px
  CHECK(drain().empty());                                     // pinch by end distance: no right click

  // --- 2-finger drag = pan: relative pointer motion. Real touch streams interleave per-finger motion
  // events, so each fed motion moves the centroid by its half - asserted step by step ---
  ja2n_touch_reset();
  ja2n_touch_update(640, 480, 640, 480, false, 100, 50, base); // game cursor is at (100,50): pan anchors there
  feed(finger(SDL_FINGERDOWN, 1, nx(200), ny(300), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(240), ny(300), 20));      // centroid (220,300), pointer (100,50)
  feed(finger(SDL_FINGERMOTION, 1, nx(260), ny(300), 60));    // one finger alone: not judged yet
  CHECK(drain().empty());
  feed(finger(SDL_FINGERMOTION, 2, nx(300), ny(300), 60));    // both moved: distance steady, centroid +60 -> PAN
  CHECK(drain().empty());                                     // engaging step: no jump event
  feed(finger(SDL_FINGERMOTION, 1, nx(270), ny(300), 100));   // first half of the pair: held back
  CHECK(drain().empty());
  feed(finger(SDL_FINGERMOTION, 2, nx(310), ny(300), 100));   // pair completes: +10 -> pointer (110,50)
  v = drain();
  CHECK(v.size() == 1 && v[0].type == SDL_MOUSEMOTION && v[0].x == 110 && v[0].y == 50);

  // a pinch STARTING after an engaged pan must not move the pointer (review fix): the first
  // half-step is held back, the pair completes, the distance check fires, the delta is dropped
  feed(finger(SDL_FINGERMOTION, 1, nx(250), ny(300), 150));   // spread begins (240/310: distance 70)
  CHECK(drain().empty());                                     // nothing emitted yet
  feed(finger(SDL_FINGERMOTION, 2, nx(330), ny(300), 160));   // distance 80 vs start 40: pinch -> no motion
  CHECK(drain().empty());
  feed(finger(SDL_FINGERUP, 1, nx(250), ny(300), 300));
  feed(finger(SDL_FINGERUP, 2, nx(330), ny(300), 340));
  CHECK(drain().empty());                                     // pointer never moved, no click
  feed(finger(SDL_FINGERUP, 1, nx(270), ny(300), 200));
  feed(finger(SDL_FINGERUP, 2, nx(310), ny(300), 240));
  CHECK(drain().empty());                                     // a pan is no click

  // --- pinch state must not carry across gestures (review fix): a 2-finger gesture that moved only
  // one finger leaves its dirty flag behind - the NEXT 2-finger pan must still pan, not pinch-suppress ---
  ja2n_touch_reset();                                         // (reset clears it; this is about M_TWO entry)
  feed(finger(SDL_FINGERDOWN, 1, nx(200), ny(200), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(240), ny(200), 20));      // distance 40
  feed(finger(SDL_FINGERMOTION, 1, nx(210), ny(200), 100));   // only finger 1 moves a bit
  feed(finger(SDL_FINGERUP, 1, nx(210), ny(200), 600));       // slow lift (> 500 ms): no 2-finger tap,
  feed(finger(SDL_FINGERUP, 2, nx(240), ny(200), 640));       // end distance 30 = at the band edge: no pinch
  CHECK(drain().empty());
  feed(finger(SDL_FINGERDOWN, 3, nx(200), ny(300), 400));     // fresh 2-finger gesture...
  feed(finger(SDL_FINGERDOWN, 4, nx(240), ny(300), 420));
  feed(finger(SDL_FINGERMOTION, 3, nx(260), ny(300), 460));   // ...both moved: distance steady -> pan engages
  feed(finger(SDL_FINGERMOTION, 4, nx(300), ny(300), 470));
  CHECK(drain().empty());                                     // engage step: nothing yet
  feed(finger(SDL_FINGERMOTION, 3, nx(270), ny(300), 480));   // pair half...
  feed(finger(SDL_FINGERMOTION, 4, nx(310), ny(300), 490));   // ...completes: pan delta flows
  v = drain();
  CHECK(v.size() >= 1 && v[0].type == SDL_MOUSEMOTION);       // pan works: no stale pinch suppression
  feed(finger(SDL_FINGERUP, 3, nx(270), ny(300), 600));
  feed(finger(SDL_FINGERUP, 4, nx(300), ny(300), 640));

  // --- one-finger spread must never move the pointer (review fix): pan engages only when BOTH fingers
  // moved - a single finger walking the centroid (an asymmetric pinch) stays pointer-still ---
  ja2n_touch_reset();
  ja2n_touch_update(640, 480, 640, 480, false, 320, 240, base);
  feed(finger(SDL_FINGERDOWN, 1, nx(280), ny(240), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(360), ny(240), 20));      // distance 80, centroid (320,240)
  feed(finger(SDL_FINGERMOTION, 1, nx(200), ny(240), 100));   // centroid walks to (280,240): NO pan engage
  feed(finger(SDL_FINGERMOTION, 1, nx(180), ny(240), 150));   // further spread: still nothing
  feed(finger(SDL_FINGERUP, 1, nx(180), ny(240), 300));
  feed(finger(SDL_FINGERUP, 2, nx(360), ny(240), 340));       // pinch by end distance: no click either
  CHECK(drain().empty());                                     // pointer-still and click-free

  // --- spread-and-return with one finger (review fix): end distance is back at the start, but a
  // finger slid beyond the slop and came back - that is no 2-finger tap, no right click ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(280), ny(240), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(320), ny(240), 20));      // distance 40
  feed(finger(SDL_FINGERMOTION, 1, nx(240), ny(240), 100));   // spread to 80 (single finger: not judged)
  feed(finger(SDL_FINGERMOTION, 1, nx(280), ny(240), 150));   // ...and back to 40
  feed(finger(SDL_FINGERUP, 1, nx(280), ny(240), 200));       // quick lift: slid finger -> no tap
  feed(finger(SDL_FINGERUP, 2, nx(320), ny(240), 240));
  CHECK(drain().empty());

  // --- one-sided micro-pinch out-and-back (review fix): distance 20 -> 26 -> 20 (deviation 30% over
  // the band), excursion 6 px under the slop - the max DEVIATION record must still kill the tap ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(300), ny(240), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(320), ny(240), 20));      // distance 20
  feed(finger(SDL_FINGERMOTION, 1, nx(294), ny(240), 100));   // spread to 26 (+30%), only one finger
  feed(finger(SDL_FINGERMOTION, 1, nx(300), ny(240), 150));   // ...and back to 20; excursion 6 < slop
  feed(finger(SDL_FINGERUP, 1, nx(300), ny(240), 300));
  feed(finger(SDL_FINGERUP, 2, nx(320), ny(240), 340));       // quick lift, distance back at start
  CHECK(drain().empty());                                     // no 2-finger tap right click

  // --- a second finger landing on an active DRAG is ignored; the drag continues undisturbed ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(100), ny(100), 0));
  feed(finger(SDL_FINGERMOTION, 1, nx(150), ny(100), 50));    // drag starts
  drain();
  feed(finger(SDL_FINGERDOWN, 2, nx(300), ny(300), 100));     // ignored (not a pending press)
  feed(finger(SDL_FINGERUP, 2, nx(300), ny(300), 150));
  CHECK(drain().empty());
  feed(finger(SDL_FINGERMOTION, 1, nx(160), ny(100), 200));   // drag continues
  v = drain();
  CHECK(v.size() == 1 && v[0].type == SDL_MOUSEMOTION && v[0].x == 160);
  feed(finger(SDL_FINGERUP, 1, nx(160), ny(100), 250));
  v = drain();
  CHECK(v.size() == 2 && v[0].type == SDL_MOUSEMOTION && v[0].x == 160 &&
        v[1].type == SDL_MOUSEBUTTONUP && v[1].button == SDL_BUTTON_LEFT);

  // --- letterbox really applies to gestures: 1280x1024 window (2x scale, 32 px bars), tap at the bar edge ---
  ja2n_touch_reset();
  ja2n_touch_update(1280, 1024, 640, 480, false, 0, 0, base);    // 2x scale, 32 px bars
  feed(finger(SDL_FINGERDOWN, 7, 0.5f, 32.f / 1024.f, 0));    // window y=32 = logical y=0 (bottom of the top bar)
  feed(finger(SDL_FINGERUP, 7, 0.5f, 32.f / 1024.f, 100));
  v = drain();
  CHECK(v.size() == 3 && v[0].type == SDL_MOUSEMOTION && v[0].x == 320 && v[0].y == 0);
  ja2n_touch_update(640, 480, 640, 480, false, 0, 0, base);      // back to the identity window
  // ja2n_touch_sizes (pump start, review fix) alone re-maps events: a resize takes effect immediately
  ja2n_touch_sizes(1280, 1024, 640, 480, false);
  feed(finger(SDL_FINGERDOWN, 7, 0.25f, 0.25f, 0));           // window (320,256) -> logical (160,112)
  feed(finger(SDL_FINGERUP, 7, 0.25f, 0.25f, 100));
  v = drain();
  CHECK(v.size() == 3 && v[0].type == SDL_MOUSEMOTION && v[0].x == 160 && v[0].y == 112);
  ja2n_touch_sizes(640, 480, 640, 480, false);

  // --- an ignored finger's up must not end M_DEAD (review fix): after a 2-finger gesture's first
  // lift, a stray third-finger up leaves the lock in place - the remaining gesture finger owns it,
  // and the deferred 2-finger tap fires on ITS lift (kTwoTapMaxMs bounds both lifts) ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(300), ny(200), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(340), ny(200), 20));
  feed(finger(SDL_FINGERUP, 1, nx(300), ny(200), 200));       // first lift: decision deferred
  CHECK(drain().empty());
  feed(finger(SDL_FINGERUP, 3, nx(10), ny(10), 210));         // stray up: must NOT end M_DEAD
  feed(finger(SDL_FINGERDOWN, 5, nx(60), ny(60), 215));       // ...so this new finger is still dead
  feed(finger(SDL_FINGERUP, 5, nx(60), ny(60), 220));
  CHECK(drain().empty());
  feed(finger(SDL_FINGERUP, 2, nx(340), ny(200), 240));       // the real remaining finger: tap fires NOW
  v = drain();
  CHECK(v.size() == 3 && v[1].button == SDL_BUTTON_RIGHT && v[0].x == 320 && v[0].y == 200);
  feed(finger(SDL_FINGERDOWN, 5, nx(60), ny(60), 300));       // gestures work again
  feed(finger(SDL_FINGERUP, 5, nx(60), ny(60), 350));
  v = drain();
  CHECK(v.size() == 3 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_LEFT && v[1].x == 60);

  // --- a second lift that comes LATE is no quick 2-finger tap (review fix): no right click ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(300), ny(200), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(340), ny(200), 20));
  feed(finger(SDL_FINGERUP, 1, nx(300), ny(200), 100));
  feed(finger(SDL_FINGERUP, 2, nx(340), ny(200), 700));       // 680 ms after the second finger down
  CHECK(drain().empty());

  // --- the 2-tap window runs from the FIRST contact (review fix): a second finger landing late
  // does not restart it - both lifts must still be within 500 ms of the first touch ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(300), ny(200), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(340), ny(200), 400));     // second finger at 400 ms
  feed(finger(SDL_FINGERUP, 1, nx(300), ny(200), 800));       // 800 ms after the FIRST touch
  feed(finger(SDL_FINGERUP, 2, nx(340), ny(200), 830));
  CHECK(drain().empty());                                     // > 500 ms total: no 2-finger tap

  // --- a late second finger must not swallow a DUE long-press (review fix): delayed pump, the
  // 450 ms mark passed while the first finger still rests - the right click fires regardless ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 1, nx(100), ny(100), 0));
  feed(finger(SDL_FINGERDOWN, 2, nx(140), ny(100), 550));     // 550 ms later: long-press already due
  v = drain();
  CHECK(v.size() == 3 && v[1].type == SDL_MOUSEBUTTONDOWN && v[1].button == SDL_BUTTON_RIGHT);
  feed(finger(SDL_FINGERUP, 1, nx(100), ny(100), 600));       // ups change nothing anymore
  feed(finger(SDL_FINGERUP, 2, nx(140), ny(100), 640));
  CHECK(drain().empty());

  // --- finger ids are only unique PER TOUCH DEVICE (review fix): another device reusing the same
  // id neither joins nor ends nor hijacks a gesture - the (touchId, fingerId) pair decides ---
  ja2n_touch_reset();
  feed(finger(SDL_FINGERDOWN, 7, nx(320), ny(240), 0));       // device 1, finger 7: tap pending
  feed(finger(SDL_FINGERDOWN, 7, nx(10), ny(10), 40, 2));     // device 2 reuses id 7: ignored
  feed(finger(SDL_FINGERUP, 7, nx(10), ny(10), 80, 2));       // its up: still ignored
  CHECK(drain().empty());
  feed(finger(SDL_FINGERUP, 7, nx(320), ny(240), 200));       // device 1 lifts: the normal tap fires
  v = drain();
  CHECK(v.size() == 3 && v[1].button == SDL_BUTTON_LEFT && v[0].x == 320 && v[0].y == 240);

  // --- finger-coord semantics canary: SDL2 does NOT rescale SDL_FINGER* through a renderer's
  // logical size (only mouse events are rescaled). Pushed through the REAL SDL event queue with a
  // dummy-video window + renderer: the finger coord must come back normalized, so map_finger's
  // letterbox math runs exactly once. If a future SDL changes this, this canary FAILS and
  // map_finger's > 1 branch takes over (logical pixels, still exactly one transform). ---
  if (!getenv("SDL_VIDEODRIVER")) setenv("SDL_VIDEODRIVER", "dummy", 1);
  if (SDL_InitSubSystem(SDL_INIT_VIDEO) == 0) {
    SDL_Window *w = SDL_CreateWindow("t", 0, 0, 800, 600, 0);
    SDL_Renderer *r = w ? SDL_CreateRenderer(w, -1, SDL_RENDERER_SOFTWARE) : nullptr;
    if (r) {
      SDL_RenderSetLogicalSize(r, 640, 480);
      SDL_Event f = finger(SDL_FINGERMOTION, 9, 0.5f, 0.5f, 0);
      SDL_PushEvent(&f);
      bool saw = false; SDL_Event g;
      while (SDL_PollEvent(&g)) if (g.type == SDL_FINGERMOTION) {
        saw = true;
        CHECK(g.tfinger.x == 0.5f && g.tfinger.y == 0.5f); // NOT prescaled to logical (mouse WOULD be)
      }
      CHECK(saw);
      SDL_DestroyRenderer(r);
    }
    if (w) SDL_DestroyWindow(w);
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
  } else printf("touch_gesture_test: finger-coord canary skipped (%s)\n", SDL_GetError());

  { // Stretch mapping (1920x1200 -> 640x480 without letterbox bars)
    float lx = -1.f, ly = -1.f;
    CHECK(ja2n_touch_map_point(0.0f, 0.5f, 1920, 1200, 640, 480, false, &lx, &ly, true));
    CHECK(lx == 0.f && ly == 240.f);
    CHECK(ja2n_touch_map_point(0.5f, 0.5f, 1920, 1200, 640, 480, false, &lx, &ly, true));
    CHECK(lx == 320.f && ly == 240.f);
    CHECK(ja2n_touch_map_point(1.0f, 1.0f, 1920, 1200, 640, 480, false, &lx, &ly, true));
    CHECK(lx == 639.f && ly == 479.f);
  }

  printf("touch_gesture_test: %s (%d failures)\n", fails ? "FAIL" : "ok", fails);
  return fails ? 1 : 0;
}
