#include "side_fields.h"

#include <assert.h>

static void check_fit(void)
{
    const Ja2SideLayout fit = ja2_side_layout(1280, 720, 1280, 720, 640, 480, true, false, true);
    assert(fit.game.x == 160 && fit.game.y == 0 && fit.game.w == 960 && fit.game.h == 720);
    assert(fit.left.x == 0 && fit.left.w == 160 && fit.left.h == 720);
    assert(fit.right.x == 1120 && fit.right.w == 160 && fit.right.h == 720);
    assert(ja2_side_at_window(&fit, 159.999, 300).region == JA2_SIDE_LEFT);
    assert(ja2_side_at_window(&fit, 160, 300).region == JA2_SIDE_GAME);
    assert(ja2_side_at_window(&fit, 1119.999, 300).region == JA2_SIDE_GAME);
    const Ja2SidePoint right = ja2_side_at_window(&fit, 1120, 300);
    assert(right.region == JA2_SIDE_RIGHT && right.x == 0 && right.y == 300 && right.game_x == 639);
    assert(ja2_side_at_window(&fit, 1280, 300).region == JA2_SIDE_OUTSIDE);

    const Ja2SideLayout odd = ja2_side_layout(1367, 769, 2734, 1538, 1024, 768, true, false, true);
    assert(odd.game.w == 2051 && odd.game.h == 1538 && odd.left.w + odd.game.w + odd.right.w == 2734);
    assert(odd.left.w + 1 == odd.right.w);
    assert(ja2_side_at_normalized(&odd, 0.5, 0.5).region == JA2_SIDE_GAME);
    assert(ja2_side_at_window(&odd, 170.499, 200).region == JA2_SIDE_LEFT);
    assert(ja2_side_at_window(&odd, 170.5, 200).region == JA2_SIDE_GAME);
    int wx, wy;
    assert(ja2_side_to_window(&odd, 512.5, 384.5, &wx, &wy));
    const Ja2SidePoint back = ja2_side_at_window(&odd, wx, wy);
    assert(back.region == JA2_SIDE_GAME && (int)back.x == 512 && (int)back.y == 384);
    const Ja2SideRect mapped = ja2_side_output_rect(&odd, (Ja2SideRect){0, 0, 1024, 768});
    assert(mapped.x == odd.game.x && mapped.y == odd.game.y && mapped.w == odd.game.w && mapped.h == odd.game.h);
}

static void check_monitor_curve(void)
{
    Ja2SideLayout fit = ja2_side_layout(1280, 720, 1280, 720, 640, 480, true, false, true);
    fit.monitor_curve = JA2_MONITOR_CURVE;
    assert(ja2_side_at_window(&fit, 0, 0).region == JA2_SIDE_OUTSIDE);
    assert(ja2_side_at_window(&fit, 1279, 719).region == JA2_SIDE_OUTSIDE);
    const Ja2SidePoint gutter = ja2_side_at_window(&fit, 72, 81);
    assert(gutter.region == JA2_SIDE_LEFT && gutter.x < 72 && gutter.y < 81);
    assert(ja2_side_at_window(&fit, 1210, 86).region == JA2_SIDE_RIGHT);
    assert(ja2_side_at_normalized(&fit, 0.5, 0.5).game_x == 320);

    int x, y;
    assert(ja2_side_to_window(&fit, 20.5, 456.5, &x, &y));
    const Ja2SidePoint game = ja2_side_at_window(&fit, x, y);
    assert(game.region == JA2_SIDE_GAME && game.game_x >= 20 && game.game_x < 21);
    assert(game.game_y >= 456 && game.game_y < 457);

    Ja2SideLayout wide = ja2_side_layout(1280, 720, 2560, 1440, 1280, 720, true, false, false);
    wide.monitor_curve = JA2_MONITOR_CURVE;
    assert(ja2_side_at_normalized(&wide, 0.01, 0.01).region == JA2_SIDE_OUTSIDE);
    assert(ja2_side_at_normalized(&wide, 0.5, 0.5).region == JA2_SIDE_GAME);
}

static void check_mode(void)
{
    Ja2SideLayout layout = ja2_side_layout(1280, 720, 1280, 720, 640, 480, true, true, true);
    assert(layout.game.x == 320 && layout.game.y == 120);
    assert(layout.left.y == 120 && layout.left.h == 480);
    assert(ja2_side_at_window(&layout, 50, 119).region == JA2_SIDE_OUTSIDE);
    assert(ja2_side_at_window(&layout, 50, 120).region == JA2_SIDE_LEFT);

    layout = ja2_side_layout(1300, 960, 1300, 960, 640, 480, true, false, true);
    assert(layout.game.x == 10 && !layout.left.w && !layout.right.w);
    assert(ja2_side_at_window(&layout, 4, 200).region == JA2_SIDE_OUTSIDE);

    layout = ja2_side_layout(1280, 720, 1280, 720, 640, 480, false, false, true);
    assert(layout.game.x == 0 && layout.game.w == 1280 && !layout.left.w && !layout.right.w);
    layout = ja2_side_layout(1920, 1080, 1920, 1080, 1280, 720, true, false, true);
    assert(layout.game.w == 1920 && !layout.left.w && !layout.right.w);
    layout = ja2_side_layout(1920, 1080, 1920, 1080, 640, 480, true, false, false);
    assert(layout.game.w == 1440 && !layout.left.w && !layout.right.w);
    layout = ja2_side_layout(0, 0, 0, 0, 640, 480, true, false, true);
    assert(!layout.game.w && ja2_side_at_normalized(&layout, 0.25, 0.25).region == JA2_SIDE_OUTSIDE);
}

static void check_press_routing(void)
{
    Ja2SidePresses held = {0};
    assert(!ja2_side_mouse_deliver(&held, 1, true, true, JA2_SIDE_LEFT));
    assert(!ja2_side_mouse_deliver(&held, 1, false, false, JA2_SIDE_GAME));
    assert(ja2_side_mouse_deliver(&held, 1, true, true, JA2_SIDE_GAME));
    assert(!ja2_side_mouse_deliver(&held, 3, true, true, JA2_SIDE_RIGHT));
    assert(ja2_side_mouse_deliver(&held, 1, false, true, JA2_SIDE_RIGHT));
    assert(!ja2_side_mouse_deliver(&held, 3, false, true, JA2_SIDE_GAME));
    assert(!ja2_side_mouse_deliver(&held, 1, false, true, JA2_SIDE_LEFT));
    assert(ja2_side_mouse_deliver(&held, 3, true, false, JA2_SIDE_LEFT));
    assert(ja2_side_mouse_deliver(&held, 3, false, true, JA2_SIDE_LEFT));
}

static void check_strategy_canvas(void)
{
    Ja2SideLayout layout = ja2_side_layout(1920, 1080, 1920, 1080, 1440, 1080, true, false, true);
    ja2_side_fit_strategy(&layout, false, true);
    const Ja2SideRect source = layout.source;
    assert(source.x == 208 && source.y == 156 && source.w == 1024 && source.h == 768);
    const Ja2SideRect fitted = ja2_side_output_rect(&layout, source);
    assert(fitted.x == 240 && fitted.y == 0 && fitted.w == 1440 && fitted.h == 1080);

    Ja2SidePoint hit = ja2_side_at_window(&layout, 240, 0);
    assert(hit.region == JA2_SIDE_GAME && hit.x == 208 && hit.y == 156);
    hit = ja2_side_at_window(&layout, 1680, 1079);
    assert(hit.region == JA2_SIDE_RIGHT && hit.game_x == 1231 && hit.game_y >= 922);
    assert(ja2_side_at_normalized(&layout, 0.5, 0.5).game_x == 720);

    for (int curved = 0; curved < 2; ++curved) {
        layout.monitor_curve = curved ? JA2_MONITOR_CURVE : 0;
        int wx, wy;
        assert(!ja2_side_to_window(&layout, 207.5, 156.5, &wx, &wy));
        assert(ja2_side_to_window(&layout, 730.5, 712.5, &wx, &wy));
        hit = ja2_side_at_window(&layout, wx, wy);
        assert(hit.region == JA2_SIDE_GAME && (int)hit.x == 730 && (int)hit.y == 712);
    }

    assert(ja2_side_strategy_canvas(1024, 768).x == 0);
    assert(ja2_side_strategy_canvas(1920, 1080).w == 1024);
    assert(ja2_side_strategy_canvas(1280, 960).y == 96);
}

static void check_integer_strategy_canvas(void)
{
    Ja2SideLayout layout = ja2_side_layout(1920, 1080, 1920, 1080, 1440, 1080, true, true, true);
    ja2_side_fit_strategy(&layout, true, true);
    assert(layout.game.x == 448 && layout.game.y == 156 && layout.game.w == 1024 && layout.game.h == 768);
    assert(layout.left.x + layout.left.w == layout.game.x);
    assert(layout.right.x == layout.game.x + layout.game.w);
    assert(layout.left.y == layout.game.y && layout.right.h == layout.game.h);
    assert(ja2_side_at_window(&layout, 447.5, 270).region == JA2_SIDE_LEFT);
    assert(ja2_side_at_window(&layout, 1472, 270).region == JA2_SIDE_RIGHT);
    assert(ja2_side_at_window(&layout, 960, 155.5).region == JA2_SIDE_OUTSIDE);
    Ja2SidePoint hit = ja2_side_at_window(&layout, 448.5, 156.5);
    assert(hit.region == JA2_SIDE_GAME && hit.x == 208.5 && hit.y == 156.5);
    const Ja2SideRect pixel = ja2_side_output_rect(&layout, (Ja2SideRect){208, 156, 1, 1});
    assert(pixel.x == 448 && pixel.y == 156 && pixel.w == 1 && pixel.h == 1);
    int x, y;
    assert(ja2_side_to_window(&layout, 208.5, 156.5, &x, &y) && x == 448 && y == 156);

    layout = ja2_side_layout(1280, 800, 2560, 1600, 1280, 960, true, true, true);
    ja2_side_fit_strategy(&layout, true, true);
    assert(layout.game.x == 256 && layout.game.y == 32 && layout.game.w == 2048 && layout.game.h == 1536);
    assert(layout.left.w == 256 && layout.right.x == 2304 && layout.right.w == 256);
    hit = ja2_side_at_window(&layout, 129, 17);
    assert(hit.region == JA2_SIDE_GAME && hit.x == 129 && hit.y == 97);

    layout = ja2_side_layout(1120, 768, 1120, 768, 1440, 1080, true, true, true);
    ja2_side_fit_strategy(&layout, true, true);
    assert(layout.game.x == 48 && layout.game.w == 1024);
    assert(!layout.left.w && !layout.right.w);
}

static void check_classic_strategy_without_fields(void)
{
    Ja2SideLayout layout = ja2_side_layout(1280, 960, 1280, 960, 1280, 960, true, false, false);
    ja2_side_fit_strategy(&layout, false, false);
    assert(layout.source.x == 128 && layout.source.y == 96 && layout.source.w == 1024);
    assert(layout.game.x == 0 && layout.game.y == 0 && layout.game.w == 1280 && layout.game.h == 960);
    assert(!layout.left.w && !layout.right.w);
    const Ja2SidePoint hit = ja2_side_at_window(&layout, 0, 0);
    assert(hit.region == JA2_SIDE_GAME && hit.x == 128 && hit.y == 96);

    layout = ja2_side_layout(1920, 1080, 1920, 1080, 1440, 1080, true, true, false);
    ja2_side_fit_strategy(&layout, true, false);
    assert(layout.game.x == 448 && layout.game.y == 156 && layout.game.w == 1024);
    assert(!layout.left.w && !layout.right.w);
    assert(ja2_side_at_window(&layout, 447, 180).region == JA2_SIDE_OUTSIDE);
}

static void check_widescreen_strategy(void)
{
    Ja2SideLayout layout = ja2_side_layout(1280, 720, 1280, 720, 1280, 720, true, false, false);
    assert(layout.game.w == 1280 && layout.left.w == 0);
    ja2_side_fit_strategy(&layout, false, false);
    const Ja2SideRect source = layout.source;
    assert(source.x == 240 && source.y == 60 && source.w == 800 && source.h == 600);
    assert(layout.game.x == 160 && layout.game.y == 0 && layout.game.w == 960 && layout.game.h == 720);
    assert(layout.left.w == 160 && layout.right.x == 1120 && layout.right.w == 160);
    assert(ja2_side_at_window(&layout, 159.5, 0).region == JA2_SIDE_LEFT);
    assert(ja2_side_at_normalized(&layout, 1120.5 / 1280, 0.5).region == JA2_SIDE_RIGHT);
    const Ja2SidePoint hit = ja2_side_at_window(&layout, 160, 0);
    assert(hit.region == JA2_SIDE_GAME && hit.x == 240 && hit.y == 60);
    int x, y;
    assert(ja2_side_to_window(&layout, 640.5, 360.5, &x, &y) && x == 640 && y == 360);

    layout = ja2_side_layout(1600, 900, 1600, 900, 1600, 900, true, false, false);
    ja2_side_fit_strategy(&layout, false, false);
    assert(layout.source.x == 288 && layout.source.y == 66 && layout.source.w == 1024);
    assert(layout.game.x == 200 && layout.game.w == 1200 && layout.game.h == 900);
    layout = ja2_side_layout(1920, 1080, 1920, 1080, 1920, 1080, true, true, false);
    ja2_side_fit_strategy(&layout, true, false);
    assert(layout.source.x == 448 && layout.source.y == 156);
    assert(layout.game.x == 448 && layout.game.y == 156 && layout.game.w == 1024);
    assert(layout.left.w == 448 && layout.right.x == 1472);

    layout = ja2_side_layout(1050, 768, 1050, 768, 1920, 1080, true, false, false);
    ja2_side_fit_strategy(&layout, false, false);
    assert(layout.game.x == 13 && !layout.left.w && !layout.right.w);
}

int main(void)
{
    check_fit();
    check_monitor_curve();
    check_mode();
    check_press_routing();
    check_strategy_canvas();
    check_integer_strategy_canvas();
    check_classic_strategy_without_fields();
    check_widescreen_strategy();
    return 0;
}
