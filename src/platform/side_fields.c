#include "side_fields.h"

static int minimum(int a, int b) { return a < b ? a : b; }

Ja2SideLayout ja2_side_layout(int win_w, int win_h, int out_w, int out_h, int game_w, int game_h,
                              bool aspect_fit, bool integer_scale, bool fields)
{
    Ja2SideLayout result = {0};
    if (win_w <= 0 || win_h <= 0 || out_w <= 0 || out_h <= 0 || game_w <= 0 || game_h <= 0)
        return result;
    result.window_w = win_w;
    result.window_h = win_h;
    result.drawable_w = out_w;
    result.drawable_h = out_h;
    result.game_w = game_w;
    result.game_h = game_h;
    result.source = (Ja2SideRect){0, 0, game_w, game_h};
    int width = out_w, height = out_h;
    if (aspect_fit) {
        const int multiplier = integer_scale ? minimum(out_w / game_w, out_h / game_h) : 0;
        if (multiplier) {
            width = game_w * multiplier;
            height = game_h * multiplier;
        } else if ((int64_t)out_w * game_h > (int64_t)out_h * game_w) {
            width = (int)(((int64_t)out_h * game_w + game_h / 2) / game_h);
        } else {
            height = (int)(((int64_t)out_w * game_h + game_w / 2) / game_w);
        }
    }
    if (!width)
        width = 1;
    if (!height)
        height = 1;
    result.game = (Ja2SideRect){ (out_w - width) / 2, (out_h - height) / 2, width, height };

    const int minimum_field = height / 12 > 48 ? height / 12 : 48;
    if (fields && aspect_fit && (int64_t)game_w * 3 == (int64_t)game_h * 4
        && result.game.x >= minimum_field) {
        const int right = result.game.x + result.game.w;
        result.left = (Ja2SideRect){0, result.game.y, result.game.x, height};
        result.right = (Ja2SideRect){right, result.game.y, out_w - right, height};
    }
    return result;
}

Ja2SideRect ja2_side_strategy_canvas(int game_w, int game_h)
{
    if ((int64_t)game_w * 3 != (int64_t)game_h * 4 && (int64_t)game_w * 9 != (int64_t)game_h * 16)
        return (Ja2SideRect){0, 0, game_w, game_h};
    /* Match the original strategic art sizes selected by the engine's resolution tiers. */
    const int width = game_w >= 1024 && game_h >= 768 ? 1024 :
        game_w >= 800 && game_h >= 600 ? 800 : 640;
    const int height = width * 3 / 4;
    if (game_w >= width && game_h >= height)
        return (Ja2SideRect){(game_w - width) / 2, (game_h - height) / 2, width, height};
    return (Ja2SideRect){0, 0, game_w, game_h};
}

void ja2_side_fit_strategy(Ja2SideLayout *layout, bool integer_scale, bool fields)
{
    const Ja2SideRect source = ja2_side_strategy_canvas(layout->game_w, layout->game_h);
    if (source.w == layout->game_w && source.h == layout->game_h)
        return;
    layout->source = source;
    const bool classic = (int64_t)layout->game_w * 3 == (int64_t)layout->game_h * 4;
    if (!integer_scale && classic)
        return;
    const Ja2SideLayout fit = ja2_side_layout(layout->window_w, layout->window_h, layout->drawable_w,
        layout->drawable_h, source.w, source.h, true, integer_scale, fields || !classic);
    layout->game = fit.game;
    layout->left = fit.left;
    layout->right = fit.right;
}

static bool contains(Ja2SideRect box, double x, double y)
{
    return box.w > 0 && box.h > 0 && x >= box.x && x < (double)box.x + box.w
        && y >= box.y && y < (double)box.y + box.h;
}

static double clamped(double coordinate, int extent)
{
    if (!(coordinate >= 0))
        return 0;
    return coordinate < extent - 1 ? coordinate : extent - 1;
}

static void curve_to_source(const Ja2SideLayout *layout, double *x, double *y)
{
    const double px = 2 * *x / layout->drawable_w - 1;
    const double py = 2 * *y / layout->drawable_h - 1;
    *x = (1 + px * (1 + layout->monitor_curve * py * py)) * layout->drawable_w / 2;
    *y = (1 + py * (1 + layout->monitor_curve * px * px)) * layout->drawable_h / 2;
}

static void source_to_curve(const Ja2SideLayout *layout, double *x, double *y)
{
    const double sx = 2 * *x / layout->drawable_w - 1;
    const double sy = 2 * *y / layout->drawable_h - 1;
    double px = sx, py = sy;
    for (int step = 0; step < 6; ++step) {
        px = sx / (1 + layout->monitor_curve * py * py);
        py = sy / (1 + layout->monitor_curve * px * px);
    }
    *x = (1 + px) * layout->drawable_w / 2;
    *y = (1 + py) * layout->drawable_h / 2;
}

static Ja2SidePoint at_drawable(const Ja2SideLayout *layout, double x, double y)
{
    Ja2SidePoint result = {0};
    if (!layout || !layout->game.w || !layout->game.h)
        return result;
    const Ja2SideRect game = layout->game, source = layout->source;
    if (layout->monitor_curve > 0)
        curve_to_source(layout, &x, &y);
    result.game_x = source.x + clamped((x - game.x) * source.w / game.w, source.w);
    result.game_y = source.y + clamped((y - game.y) * source.h / game.h, source.h);
    if (contains(game, x, y)) {
        result.region = JA2_SIDE_GAME;
        result.x = result.game_x;
        result.y = result.game_y;
    } else if (contains(layout->left, x, y)) {
        result.region = JA2_SIDE_LEFT;
        result.x = x - layout->left.x;
        result.y = y - layout->left.y;
    } else if (contains(layout->right, x, y)) {
        result.region = JA2_SIDE_RIGHT;
        result.x = x - layout->right.x;
        result.y = y - layout->right.y;
    }
    return result;
}

Ja2SidePoint ja2_side_at_window(const Ja2SideLayout *layout, double x, double y)
{
    if (!layout || !layout->window_w || !layout->window_h)
        return (Ja2SidePoint){0};
    return at_drawable(layout, x * layout->drawable_w / layout->window_w,
                       y * layout->drawable_h / layout->window_h);
}

Ja2SidePoint ja2_side_at_normalized(const Ja2SideLayout *layout, double x, double y)
{
    if (!layout)
        return (Ja2SidePoint){0};
    return at_drawable(layout, x * layout->drawable_w, y * layout->drawable_h);
}

bool ja2_side_to_window(const Ja2SideLayout *layout, double game_x, double game_y, int *x, int *y)
{
    if (!layout || !layout->game.w || !layout->game.h || !x || !y
        || !contains(layout->source, game_x, game_y))
        return false;
    const Ja2SideRect source = layout->source;
    game_x -= source.x;
    game_y -= source.y;
    double px = layout->game.x + game_x * layout->game.w / source.w;
    double py = layout->game.y + game_y * layout->game.h / source.h;
    if (layout->monitor_curve > 0) {
        source_to_curve(layout, &px, &py);
        *x = (int)(px * layout->window_w / layout->drawable_w + 0.5);
        *y = (int)(py * layout->window_h / layout->drawable_h + 0.5);
        return true;
    }
    *x = (int)(px * layout->window_w / layout->drawable_w);
    *y = (int)(py * layout->window_h / layout->drawable_h);
    const double scale_x = (double)layout->drawable_w / layout->window_w;
    const double scale_y = (double)layout->drawable_h / layout->window_h;
    const double start_x = layout->game.x + (double)(int)game_x * layout->game.w / source.w;
    const double start_y = layout->game.y + (double)(int)game_y * layout->game.h / source.h;
    const double end_x = start_x + (double)layout->game.w / source.w;
    const double end_y = start_y + (double)layout->game.h / source.h;
    if (*x * scale_x < start_x && (*x + 1) * scale_x < end_x)
        ++*x;
    if (*y * scale_y < start_y && (*y + 1) * scale_y < end_y)
        ++*y;
    return true;
}

Ja2SideRect ja2_side_output_rect(const Ja2SideLayout *layout, Ja2SideRect logical)
{
    if (!layout || !layout->source.w || !layout->source.h || logical.w <= 0 || logical.h <= 0)
        return (Ja2SideRect){0};
    const Ja2SideRect game = layout->game, source = layout->source;
    const int x = logical.x - source.x, y = logical.y - source.y;
    const int x0 = (int)((int64_t)x * game.w / source.w);
    const int y0 = (int)((int64_t)y * game.h / source.h);
    const int x1 = (int)(((int64_t)x + logical.w) * game.w / source.w);
    const int y1 = (int)(((int64_t)y + logical.h) * game.h / source.h);
    return (Ja2SideRect){game.x + x0, game.y + y0, x1 > x0 ? x1 - x0 : 1, y1 > y0 ? y1 - y0 : 1};
}

bool ja2_side_mouse_deliver(Ja2SidePresses *held, unsigned button, bool down,
                            bool restrict_to_game, Ja2SideRegion region)
{
    if (!held || button >= 32)
        return !restrict_to_game || region == JA2_SIDE_GAME;
    const uint32_t mask = UINT32_C(1) << button;
    if (down) {
        if ((held->game | held->separate) & mask)
            return (held->game & mask) != 0;
        if (restrict_to_game && region != JA2_SIDE_GAME) {
            held->separate |= mask;
            return false;
        }
        held->game |= mask;
        return true;
    }

    const bool separate = (held->separate & mask) != 0;
    const bool game = (held->game & mask) != 0;
    held->game &= ~mask;
    held->separate &= ~mask;
    return !separate && (game || !restrict_to_game || region == JA2_SIDE_GAME);
}
