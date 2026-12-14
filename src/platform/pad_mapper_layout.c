#include "pad_mapper_layout.h"

static unsigned luminance565(unsigned color)
{
    return (432 * (color >> 11) + 732 * ((color >> 5) & 63) + 152 * (color & 31)) >> 8;
}

static uint16_t muted_color(unsigned color, unsigned light, unsigned limit, unsigned falloff)
{
    if (light <= limit)
        return (uint16_t)color;
    const unsigned muted = limit + (light - limit) / falloff;
    const unsigned r = (color >> 11) * muted / light;
    const unsigned g = ((color >> 5) & 63) * muted / light;
    const unsigned b = (color & 31) * muted / light;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

static void shade_region(uint16_t *pixels, size_t stride, Ja2nPadMapperRect bounds, const uint16_t *shades)
{
    for (int y = bounds.y; y < bounds.y + bounds.h; ++y) {
        uint16_t *row = pixels + y * stride + bounds.x;
        for (int x = 0; x < bounds.w; ++x)
            row[x] = shades[row[x]];
    }
}

void ja2n_pad_mapper_shade_text_background(uint16_t *pixels, size_t stride)
{
    static uint16_t text_shades[UINT16_MAX + 1], frame_shades[UINT16_MAX + 1];
    static bool ready;
    if (!ready) {
        for (unsigned color = 0; color <= UINT16_MAX; ++color) {
            const unsigned light = luminance565(color);
            text_shades[color] = muted_color(color, light, 45, 8);
            frame_shades[color] = muted_color(color, light, 74, 6);
        }
        ready = true;
    }

    /* A full-screen illustration may be substantially brighter than any
     * native pane. Tone down its trim too when most content samples are bright. */
    unsigned bright = 0;
    for (int y = 112; y < 368; y += 16) {
        for (int x = 272; x < 592; x += 16)
            bright += luminance565(pixels[y * stride + x]) > 104;
    }
    if (bright > 160)
        shade_region(pixels, stride, (Ja2nPadMapperRect){0, 0, 640, 480}, frame_shades);
    shade_region(pixels, stride, (Ja2nPadMapperRect){24, 8, 356, 34}, text_shades);
    shade_region(pixels, stride, (Ja2nPadMapperRect){34, 73, 180, 328}, text_shades);
    shade_region(pixels, stride, (Ja2nPadMapperRect){261, 73, 341, 339}, text_shades);
}

Ja2nPadMapperRect ja2n_pad_mapper_button_rect(Ja2nPadMapperAction action)
{
    if (action == JA2N_MAPPER_CLOSE)
        return (Ja2nPadMapperRect){512, 8, 96, 28};
    if (action == JA2N_MAPPER_TEAM)
        return (Ja2nPadMapperRect){388, 8, 112, 28};
    if (action == JA2N_MAPPER_UNASSIGN)
        return (Ja2nPadMapperRect){380, 442, 108, 25};
    if (action == JA2N_MAPPER_ASSIGN)
        return (Ja2nPadMapperRect){496, 442, 108, 25};
    if (action < JA2N_MAPPER_LAYER || action >= JA2N_MAPPER_BUTTONS)
        return (Ja2nPadMapperRect){0};
    const int index = action - JA2N_MAPPER_LAYER;
    return (Ja2nPadMapperRect){32 + (index % 5) * 116, 412 + (index / 5) * 30, 108, 25};
}

Ja2nPadMapperRect ja2n_pad_mapper_binding_rect(int row)
{
    return (Ja2nPadMapperRect){263, 120 + row * 17, 336, 17};
}

Ja2nPadMapperRect ja2n_pad_mapper_player_rect(int row)
{
    return (Ja2nPadMapperRect){39, 254 + row * 20, 169, 20};
}

static bool contains(Ja2nPadMapperRect box, int x, int y)
{
    return x >= box.x && x < box.x + box.w && y >= box.y && y < box.y + box.h;
}

Ja2nPadMapperHit ja2n_pad_mapper_hit(int x, int y, int visible_rows, bool coop, bool team_available, bool team_open)
{
    if (team_available && contains(ja2n_pad_mapper_button_rect(JA2N_MAPPER_TEAM), x, y))
        return (Ja2nPadMapperHit){JA2N_MAPPER_TEAM, 0};
    if (team_open) {
        if (contains(ja2n_pad_mapper_button_rect(JA2N_MAPPER_ASSIGN), x, y))
            return (Ja2nPadMapperHit){JA2N_MAPPER_ASSIGN, 0};
        if (contains(ja2n_pad_mapper_button_rect(JA2N_MAPPER_UNASSIGN), x, y))
            return (Ja2nPadMapperHit){JA2N_MAPPER_UNASSIGN, 0};
    }
    for (Ja2nPadMapperAction action = JA2N_MAPPER_CLOSE; action < JA2N_MAPPER_BUTTONS; ++action) {
        if (team_open && action != JA2N_MAPPER_CLOSE && action != JA2N_MAPPER_PREV_PAGE &&
            action != JA2N_MAPPER_NEXT_PAGE)
            continue;
        if (contains(ja2n_pad_mapper_button_rect(action), x, y))
            return (Ja2nPadMapperHit){action, 0};
    }
    for (int row = 0; row < visible_rows && row < JA2N_PAD_MAPPER_ROWS; ++row) {
        if (contains(ja2n_pad_mapper_binding_rect(row), x, y))
            return (Ja2nPadMapperHit){JA2N_MAPPER_BINDING, row};
    }
    for (int row = 0; coop && row < JA2N_PAD_MAPPER_PLAYERS; ++row) {
        if (contains(ja2n_pad_mapper_player_rect(row), x, y))
            return (Ja2nPadMapperHit){JA2N_MAPPER_PLAYER, row};
    }
    return (Ja2nPadMapperHit){JA2N_MAPPER_NONE, 0};
}

int ja2n_pad_mapper_next_player(int current, int direction, unsigned connected)
{
    const int count = JA2N_PAD_MAPPER_PLAYERS;
    const int start = current >= 1 && current <= count ? current - 1 : (direction < 0 ? 0 : count - 1);
    for (int step = 1; step <= count; ++step) {
        const int row = (start + (direction < 0 ? -step : step) + count) % count;
        if (connected & (1u << row))
            return row + 1;
    }
    return 0;
}
