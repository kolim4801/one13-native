#ifndef JA2_HUD_COVER_H
#define JA2_HUD_COVER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    JA2_HUD_COVER_NORTH, JA2_HUD_COVER_EAST, JA2_HUD_COVER_SOUTH, JA2_HUD_COVER_WEST,
    JA2_HUD_COVER_DIRECTIONS, JA2_HUD_COVER_UNKNOWN = -1, JA2_HUD_COVER_MAX = 3
};

enum {
    JA2_HUD_BALLISTIC_UNKNOWN = -1,
    JA2_HUD_BALLISTIC_OPEN = 0,   /* 90..100% passage: open fire */
    JA2_HUD_BALLISTIC_LIGHT = 1,  /* 55..89% passage: light cover */
    JA2_HUD_BALLISTIC_MEDIUM = 2, /* 20..54% passage: medium cover */
    JA2_HUD_BALLISTIC_HEAVY = 3,  /*  0..19% passage: heavy cover */
    JA2_HUD_BALLISTIC_MAX = 3
};

typedef struct {
    int8_t level[JA2_HUD_COVER_DIRECTIONS];
    int8_t ballistic[JA2_HUD_COVER_DIRECTIONS];
} Ja2HudCover;

typedef struct {
    int center_x, center_y, half_width, value_offset;
    int label_x[JA2_HUD_COVER_DIRECTIONS];
    int label_y[JA2_HUD_COVER_DIRECTIONS];
} Ja2HudCoverLayout;

/* Positions are relative to the compass rectangle. A zero half-width means it cannot fit. */
Ja2HudCoverLayout ja2_hud_cover_layout(int width, int height, int bearing_width, int value_width, int font_height);

void ja2_hud_cover_reset(Ja2HudCover *cover);
unsigned ja2_hud_cover_bearings(int dx, int dy);
void ja2_hud_cover_observe(Ja2HudCover *cover, int dx, int dy, int level);
int ja2_hud_ballistic_cover_tier(int passage_percent);
void ja2_hud_cover_observe_ballistic(Ja2HudCover *cover, int dx, int dy, int passage_percent);

#ifdef __cplusplus
}
#endif

#endif
