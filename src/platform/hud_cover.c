#include "hud_cover.h"

Ja2HudCoverLayout ja2_hud_cover_layout(int width, int height, int bearing_width, int value_width, int font_height)
{
    Ja2HudCoverLayout compass = {0};
    const int inset = 4;
    const int room = (width - 1) / 2 - inset - bearing_width - value_width;
    const int separation = room >= 12 ? 4 : 3;
    const int pair_width = bearing_width + separation + value_width;

    int half_width = (width - 1) / 2 - inset - pair_width - separation;
    if (half_width > 28)
        half_width = 28;
    if (half_width > height - 2 * inset - 1)
        half_width = height - 2 * inset - 1;
    if (half_width < 4 || font_height <= 0 || font_height > height / 2)
        return compass;

    compass.center_x = width / 2;
    compass.center_y = (height - 1) / 2;
    compass.half_width = half_width;
    compass.value_offset = bearing_width + separation;
    const int left = compass.center_x - half_width - separation - pair_width;
    const int right = compass.center_x + half_width + separation + 1;
    const int vertical_space = (height - 2 * font_height) / 2;
    const int label_inset = vertical_space < inset ? vertical_space : inset;
    const int line_center = (height - font_height) / 2;
    const int max_offset = line_center - label_inset;
    int row_offset = half_width / 4;
    if (row_offset < (font_height + 1) / 2)
        row_offset = (font_height + 1) / 2;
    if (row_offset > max_offset)
        row_offset = max_offset;
    const int top = line_center - row_offset;
    const int bottom = height - font_height - top;

    compass.label_x[JA2_HUD_COVER_NORTH] = right;
    compass.label_x[JA2_HUD_COVER_EAST] = right;
    compass.label_x[JA2_HUD_COVER_SOUTH] = left;
    compass.label_x[JA2_HUD_COVER_WEST] = left;
    compass.label_y[JA2_HUD_COVER_NORTH] = top;
    compass.label_y[JA2_HUD_COVER_EAST] = bottom;
    compass.label_y[JA2_HUD_COVER_SOUTH] = bottom;
    compass.label_y[JA2_HUD_COVER_WEST] = top;
    return compass;
}

void ja2_hud_cover_reset(Ja2HudCover *cover)
{
    for (int direction = 0; direction < JA2_HUD_COVER_DIRECTIONS; ++direction) {
        cover->level[direction] = JA2_HUD_COVER_UNKNOWN;
        cover->ballistic[direction] = JA2_HUD_BALLISTIC_UNKNOWN;
    }
}

unsigned ja2_hud_cover_bearings(int dx, int dy)
{
    const int64_t x = dx < 0 ? -(int64_t)dx : dx;
    const int64_t y = dy < 0 ? -(int64_t)dy : dy;
    unsigned bearings = 0;
    if (x != 0 && x >= y)
        bearings |= 1u << (dx > 0 ? JA2_HUD_COVER_EAST : JA2_HUD_COVER_WEST);
    if (y != 0 && y >= x)
        bearings |= 1u << (dy > 0 ? JA2_HUD_COVER_SOUTH : JA2_HUD_COVER_NORTH);
    return bearings;
}

void ja2_hud_cover_observe(Ja2HudCover *cover, int dx, int dy, int level)
{
    if (level < 0 || level > JA2_HUD_COVER_MAX)
        return;
    const unsigned bearings = ja2_hud_cover_bearings(dx, dy);
    for (int direction = 0; direction < JA2_HUD_COVER_DIRECTIONS; ++direction) {
        int8_t *current = &cover->level[direction];
        if ((bearings & (1u << direction)) && (*current == JA2_HUD_COVER_UNKNOWN || level < *current))
            *current = (int8_t)level;
    }
}

int ja2_hud_ballistic_cover_tier(int passage_percent)
{
    if (passage_percent < 0)
        return JA2_HUD_BALLISTIC_UNKNOWN;
    if (passage_percent >= 90)
        return JA2_HUD_BALLISTIC_OPEN;
    if (passage_percent >= 55)
        return JA2_HUD_BALLISTIC_LIGHT;
    if (passage_percent >= 20)
        return JA2_HUD_BALLISTIC_MEDIUM;
    return JA2_HUD_BALLISTIC_HEAVY;
}

void ja2_hud_cover_observe_ballistic(Ja2HudCover *cover, int dx, int dy, int passage_percent)
{
    const int tier = ja2_hud_ballistic_cover_tier(passage_percent);
    if (!cover || tier == JA2_HUD_BALLISTIC_UNKNOWN)
        return;
    const unsigned bearings = ja2_hud_cover_bearings(dx, dy);
    for (int direction = 0; direction < JA2_HUD_COVER_DIRECTIONS; ++direction) {
        int8_t *current = &cover->ballistic[direction];
        if ((bearings & (1u << direction)) && (*current == JA2_HUD_BALLISTIC_UNKNOWN || tier < *current))
            *current = (int8_t)tier;
    }
}
