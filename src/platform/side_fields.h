#ifndef JA2_SIDE_FIELDS_H
#define JA2_SIDE_FIELDS_H

#include <stdbool.h>
#include <stdint.h>

#include "tactical_actions.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { int x, y, w, h; } Ja2SideRect;
typedef struct {
    int window_w, window_h, drawable_w, drawable_h, game_w, game_h;
    Ja2SideRect game, source, left, right;  /* Source is in framebuffer coordinates. */
    double monitor_curve;
} Ja2SideLayout;
#define JA2_MONITOR_CURVE 0.031
typedef enum { JA2_SIDE_OUTSIDE, JA2_SIDE_GAME, JA2_SIDE_LEFT, JA2_SIDE_RIGHT } Ja2SideRegion;
typedef struct {
    Ja2SideRegion region;
    double x, y;             /* Game pixels, or pixels local to the hit side field. */
    double game_x, game_y;   /* Clamped logical coordinates for a game-origin drag. */
} Ja2SidePoint;

Ja2SideLayout ja2_side_layout(int win_w, int win_h, int out_w, int out_h, int game_w, int game_h,
                              bool aspect_fit, bool integer_scale, bool fields);
/* Center the original strategic art on its native 4:3 canvas. */
Ja2SideRect ja2_side_strategy_canvas(int game_w, int game_h);
/* Fit the strategy canvas and its adjacent side fields using the visible pixel grid. */
void ja2_side_fit_strategy(Ja2SideLayout *layout, bool integer_scale, bool fields);
Ja2SidePoint ja2_side_at_window(const Ja2SideLayout *layout, double x, double y);
Ja2SidePoint ja2_side_at_normalized(const Ja2SideLayout *layout, double x, double y);
bool ja2_side_to_window(const Ja2SideLayout *layout, double game_x, double game_y, int *x, int *y);
Ja2SideRect ja2_side_output_rect(const Ja2SideLayout *layout, Ja2SideRect logical);

/* Preserve an inside press's release and swallow both ends of a press begun outside. */
typedef struct { uint32_t separate, game; } Ja2SidePresses;
bool ja2_side_mouse_deliver(Ja2SidePresses *held, unsigned button, bool down,
                            bool restrict_to_game, Ja2SideRegion region);

typedef struct {
    const uint16_t *pixels[2]; /* Left, right. Contiguous native RGB565 rows. */
    unsigned generation;
    unsigned strategy_actions;
    uint64_t side_generation[2];
    int dirty_y[2], dirty_h[2];
} Ja2SideFrame;

/* Game-loop bridge. Call with the game lock held. The frame remains valid until the next call. */
bool ja2_side_fields_frame(const Ja2SideLayout *layout, Ja2SideFrame *frame);
/* Actions rendered in the last presented strategic sidebar, or zero when it is hidden. */
unsigned ja2_side_presented_strategy_actions(void);
/* Use the compact in-map actions in place of actions in the discarded game margins. */
bool ja2_side_fits_strategy_canvas(int game_w, int game_h);
typedef enum { JA2_SIDE_DOWN, JA2_SIDE_MOVE, JA2_SIDE_UP, JA2_SIDE_CANCEL } Ja2SidePointerEvent;
/* Receives drawable-local coordinates from the last presented side field. */
bool ja2_side_fields_pointer(Ja2SidePointerEvent phase, Ja2SidePoint point, Ja2TacticalPointerDevice device, bool visible);

#ifdef __cplusplus
}
#endif

#endif
