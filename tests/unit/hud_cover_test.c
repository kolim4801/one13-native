#include "hud_cover.h"

#include <assert.h>

int main(void)
{
    const int widths[] = {80, 95, 96, 103, 104, 122, 200};
    const int heights[] = {34, 39};
    for (unsigned w = 0; w < sizeof(widths) / sizeof(*widths); ++w) {
        for (unsigned h = 0; h < sizeof(heights) / sizeof(*heights); ++h) {
            const int width = widths[w], height = heights[h];
            for (int glyph_width = 5; glyph_width <= 12; ++glyph_width) {
                for (int font_height = 7; font_height <= 16; ++font_height) {
                    const Ja2HudCoverLayout layout = ja2_hud_cover_layout(width, height,
                        glyph_width, glyph_width + 1, font_height);
                    const int north = JA2_HUD_COVER_NORTH, south = JA2_HUD_COVER_SOUTH;
                    const int west = JA2_HUD_COVER_WEST, east = JA2_HUD_COVER_EAST;
                    assert(layout.half_width > 0);
                    assert(layout.label_x[west] >= 4);
                    assert(layout.label_x[east] + layout.value_offset + glyph_width + 1 <= width - 4);
                    assert(layout.label_x[west] == layout.label_x[south]);
                    assert(layout.label_x[east] == layout.label_x[north]);
                    assert(layout.label_y[west] == layout.label_y[north]);
                    assert(layout.label_y[east] == layout.label_y[south]);
                    assert(layout.label_y[north] + font_height <= layout.label_y[south]);
                    assert(layout.label_y[north] + layout.label_y[south] + font_height == height);
                    assert(layout.label_x[west] + layout.value_offset + glyph_width + 1 <
                        layout.center_x - layout.half_width);
                    assert(layout.label_x[east] > layout.center_x + layout.half_width);
                    assert(layout.center_y - layout.half_width / 2 >= 0);
                    assert(layout.center_y + layout.half_width / 2 < height);
                }
            }
        }
    }
    assert(!ja2_hud_cover_layout(30, 34, 10, 10, 8).half_width);
    assert(!ja2_hud_cover_layout(100, 34, 8, 8, 18).half_width);
    Ja2HudCover cover;
    ja2_hud_cover_reset(&cover);
    for (int direction = 0; direction < JA2_HUD_COVER_DIRECTIONS; ++direction)
        assert(cover.level[direction] == JA2_HUD_COVER_UNKNOWN);
    assert(ja2_hud_cover_bearings(2, -7) == (1u << JA2_HUD_COVER_NORTH));
    assert(ja2_hud_cover_bearings(7, 2) == (1u << JA2_HUD_COVER_EAST));
    assert(ja2_hud_cover_bearings(-2, 7) == (1u << JA2_HUD_COVER_SOUTH));
    assert(ja2_hud_cover_bearings(-7, -2) == (1u << JA2_HUD_COVER_WEST));
    assert(ja2_hud_cover_bearings(-2, -2) == ((1u << JA2_HUD_COVER_NORTH) | (1u << JA2_HUD_COVER_WEST)));
    assert(ja2_hud_cover_bearings(0, 0) == 0);

    ja2_hud_cover_observe(&cover, 0, 0, 0);
    ja2_hud_cover_observe(&cover, 0, -4, 3);
    ja2_hud_cover_observe(&cover, 0, -2, 1);
    ja2_hud_cover_observe(&cover, 0, -1, 2);
    ja2_hud_cover_observe(&cover, 2, 1, 0);
    ja2_hud_cover_observe(&cover, 0, 3, 5);
    assert(cover.level[JA2_HUD_COVER_NORTH] == 1);
    assert(cover.level[JA2_HUD_COVER_EAST] == 0);
    assert(cover.level[JA2_HUD_COVER_SOUTH] == JA2_HUD_COVER_UNKNOWN);
    assert(cover.level[JA2_HUD_COVER_WEST] == JA2_HUD_COVER_UNKNOWN);

    /* 1. ja2_hud_ballistic_cover_tier boundary and out-of-range tests */
    assert(ja2_hud_ballistic_cover_tier(-1) == JA2_HUD_BALLISTIC_UNKNOWN);
    assert(ja2_hud_ballistic_cover_tier(0) == JA2_HUD_BALLISTIC_HEAVY);
    assert(ja2_hud_ballistic_cover_tier(19) == JA2_HUD_BALLISTIC_HEAVY);
    assert(ja2_hud_ballistic_cover_tier(20) == JA2_HUD_BALLISTIC_MEDIUM);
    assert(ja2_hud_ballistic_cover_tier(54) == JA2_HUD_BALLISTIC_MEDIUM);
    assert(ja2_hud_ballistic_cover_tier(55) == JA2_HUD_BALLISTIC_LIGHT);
    assert(ja2_hud_ballistic_cover_tier(89) == JA2_HUD_BALLISTIC_LIGHT);
    assert(ja2_hud_ballistic_cover_tier(90) == JA2_HUD_BALLISTIC_OPEN);
    assert(ja2_hud_ballistic_cover_tier(100) == JA2_HUD_BALLISTIC_OPEN);
    assert(ja2_hud_ballistic_cover_tier(120) == JA2_HUD_BALLISTIC_OPEN);

    /* 2. ja2_hud_cover_reset initializes ballistic cover array */
    ja2_hud_cover_reset(&cover);
    for (int direction = 0; direction < JA2_HUD_COVER_DIRECTIONS; ++direction)
        assert(cover.ballistic[direction] == JA2_HUD_BALLISTIC_UNKNOWN);

    /* 3. ja2_hud_cover_observe_ballistic directional mapping, invalid passage, and retention rule */
    ja2_hud_cover_reset(&cover);
    ja2_hud_cover_observe_ballistic(&cover, 0, -4, -1); /* invalid passage < 0 leaves unchanged */
    assert(cover.ballistic[JA2_HUD_COVER_NORTH] == JA2_HUD_BALLISTIC_UNKNOWN);

    ja2_hud_cover_observe_ballistic(&cover, 0, -4, 10); /* HEAVY cover (tier 3) on NORTH */
    assert(cover.ballistic[JA2_HUD_COVER_NORTH] == JA2_HUD_BALLISTIC_HEAVY);

    ja2_hud_cover_observe_ballistic(&cover, 0, -4, 100); /* OPEN cover (tier 0) on NORTH - updates to better cover */
    assert(cover.ballistic[JA2_HUD_COVER_NORTH] == JA2_HUD_BALLISTIC_OPEN);

    ja2_hud_cover_observe_ballistic(&cover, 0, -4, 40); /* MEDIUM cover (tier 2) on NORTH - retains better (OPEN) */
    assert(cover.ballistic[JA2_HUD_COVER_NORTH] == JA2_HUD_BALLISTIC_OPEN);

    ja2_hud_cover_observe_ballistic(&cover, 7, 2, 60); /* LIGHT cover (tier 1) on EAST */
    ja2_hud_cover_observe_ballistic(&cover, -2, 7, 30); /* MEDIUM cover (tier 2) on SOUTH */
    ja2_hud_cover_observe_ballistic(&cover, -7, -2, 10); /* HEAVY cover (tier 3) on WEST */
    assert(cover.ballistic[JA2_HUD_COVER_EAST] == JA2_HUD_BALLISTIC_LIGHT);
    assert(cover.ballistic[JA2_HUD_COVER_SOUTH] == JA2_HUD_BALLISTIC_MEDIUM);
    assert(cover.ballistic[JA2_HUD_COVER_WEST] == JA2_HUD_BALLISTIC_HEAVY);

    /* Diagonal multi-direction behavior (-2, -2 maps to NORTH and WEST) */
    ja2_hud_cover_reset(&cover);
    ja2_hud_cover_observe_ballistic(&cover, -2, -2, 40);
    assert(cover.ballistic[JA2_HUD_COVER_NORTH] == JA2_HUD_BALLISTIC_MEDIUM);
    assert(cover.ballistic[JA2_HUD_COVER_WEST] == JA2_HUD_BALLISTIC_MEDIUM);
    assert(cover.ballistic[JA2_HUD_COVER_EAST] == JA2_HUD_BALLISTIC_UNKNOWN);
    assert(cover.ballistic[JA2_HUD_COVER_SOUTH] == JA2_HUD_BALLISTIC_UNKNOWN);

    return 0;
}
