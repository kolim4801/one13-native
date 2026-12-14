#include "strategy_actions.h"

#include <assert.h>

#define ACTION_BIT(action) (1u << (action))

static void test_laptop_sector_request(void)
{
    struct Ja2StrategySectorRequest delivered;
    struct Ja2StrategySectorRequest request = {
        JA2_STRATEGY_SECTOR_INVENTORY, 13, 2, 0, JA2_STRATEGY_NO_SOLDIER
    };
    assert(!ja2_strategy_sector_request_take(&delivered));
    assert(ja2_strategy_sector_request_submit(request));
    assert(!ja2_strategy_sector_request_submit(request));
    assert(!ja2_strategy_sector_request_take(&delivered));

    ja2_strategy_sector_request_screen_changed(true);
    assert(ja2_strategy_sector_request_take(&delivered));
    assert(delivered.action == JA2_STRATEGY_SECTOR_INVENTORY);
    assert(delivered.x == 13 && delivered.y == 2 && delivered.z == 0);
    assert(!ja2_strategy_sector_request_take(&delivered));

    assert(ja2_strategy_sector_request_submit(request));
    ja2_strategy_sector_request_screen_changed(false);
    ja2_strategy_sector_request_screen_changed(true);
    assert(!ja2_strategy_sector_request_take(&delivered));

    request.x = 0;
    assert(!ja2_strategy_sector_request_submit(request));
    request.x = 13;
    request.action = JA2_STRATEGY_SECTOR_HELICOPTER;
    request.z = 1;
    assert(!ja2_strategy_sector_request_submit(request));
    request.z = 0;
    request.action = JA2_STRATEGY_SECTOR_REPAIR;
    assert(!ja2_strategy_sector_request_submit(request));
    request.soldier_id = 17;
    assert(ja2_strategy_sector_request_submit(request));
    ja2_strategy_sector_request_screen_changed(true);
    assert(ja2_strategy_sector_request_take(&delivered));
    assert(delivered.soldier_id == 17);
}

int main(void)
{
    test_laptop_sector_request();
    const unsigned repair = ACTION_BIT(JA2_STRATEGY_REPAIR);
    const unsigned rest = ACTION_BIT(JA2_STRATEGY_REST);
    const unsigned assignments = ACTION_BIT(JA2_STRATEGY_ASSIGNMENTS);
    const unsigned inventory = ACTION_BIT(JA2_STRATEGY_INVENTORY);
    struct Ja2StrategyActionInputs input = {0};
    struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT] = {0};

    assert(!ja2_strategy_action_layout(640, 0, 0, 95, 10, buttons));
    assert(!ja2_strategy_action_layout(1120, 48, 0, 95, 10, buttons));
    assert(ja2_strategy_action_layout(1280, 128, 24, 95, 10, buttons));
    assert(buttons[JA2_STRATEGY_REPAIR].x + buttons[JA2_STRATEGY_REPAIR].width < 128);
    assert(buttons[JA2_STRATEGY_INVENTORY].x > 1280 - 128);
    assert(buttons[JA2_STRATEGY_INVENTORY].x + buttons[JA2_STRATEGY_INVENTORY].width < 1280);
    assert(buttons[JA2_STRATEGY_REST].y > buttons[JA2_STRATEGY_REPAIR].y + buttons[JA2_STRATEGY_REPAIR].height);
    assert(buttons[JA2_STRATEGY_REST].width >= 95);
    assert(ja2_strategy_action_layout(1280, 128, 24, 150, 18, buttons));
    assert(buttons[JA2_STRATEGY_REST].height >= 2 * 18);
    assert(buttons[JA2_STRATEGY_ARRIVAL].width == 0);
    assert(ja2_strategy_action_layout(1280, 240, 24, 95, 10, buttons));
    assert(buttons[JA2_STRATEGY_ARRIVAL].x == buttons[JA2_STRATEGY_INVENTORY].x);
    assert(buttons[JA2_STRATEGY_ARRIVAL].y > buttons[JA2_STRATEGY_FASTER].y);

    struct Ja2StrategyActionState state = ja2_strategy_action_state(input);
    assert((state.visible & (repair | rest | assignments | inventory)) == (rest | assignments | inventory));
    assert(state.enabled == 0);

    input.active_can_assign = true;
    input.active_can_repair = true;
    state = ja2_strategy_action_state(input);
    assert(!(state.visible & repair) && !(state.enabled & repair));
    input.repair_tool_carried = true;
    input.active_can_rest = true;
    input.active_asleep = true;
    input.sector_inventory_available = true;
    const unsigned doctor = ACTION_BIT(JA2_STRATEGY_DOCTOR);
    const unsigned train = ACTION_BIT(JA2_STRATEGY_TRAIN);
    const unsigned route = ACTION_BIT(JA2_STRATEGY_ROUTE);
    const unsigned pause = ACTION_BIT(JA2_STRATEGY_PAUSE);
    input.available_shortcuts = doctor | train | route | pause;
    const unsigned arrival = ACTION_BIT(JA2_STRATEGY_ARRIVAL);
    input.time_compressing = true;
    state = ja2_strategy_action_state(input);
    assert(state.enabled == (repair | rest | assignments | inventory | doctor | train | route | pause));
    assert(state.wake && !state.close_inventory && state.time_compressing);

    input.active_can_assign = false;
    state = ja2_strategy_action_state(input);
    assert(state.enabled == (rest | inventory | route | pause));
    assert(!(state.visible & arrival));
    input.available_shortcuts |= arrival;
    state = ja2_strategy_action_state(input);
    assert((state.visible & arrival) && (state.enabled & arrival));

    const unsigned confirm = ACTION_BIT(JA2_STRATEGY_CONFIRM_ROUTE);
    const unsigned cancel = ACTION_BIT(JA2_STRATEGY_CANCEL_ROUTE);
    assert(!(state.visible & (confirm | cancel)));
    input.plotting_route = true;
    state = ja2_strategy_action_state(input);
    assert(state.visible == (confirm | cancel) && state.enabled == cancel && !state.route_destination);
    assert(ja2_strategy_side_layout(96, 156, 10, 2, state, buttons) == state.visible);
    assert(buttons[JA2_STRATEGY_CONFIRM_ROUTE].y < buttons[JA2_STRATEGY_CANCEL_ROUTE].y);
    input.route_destination = 29;
    state = ja2_strategy_action_state(input);
    assert(state.visible == (confirm | cancel) && state.enabled == state.visible && state.route_destination == 29);

    input.sector_inventory_open = true;
    state = ja2_strategy_action_state(input);
    assert(state.visible == inventory && state.enabled == 0 && state.close_inventory);
    input.sector_inventory_can_close = true;
    assert(ja2_strategy_action_state(input).enabled == inventory);

    input.blocked = true;
    state = ja2_strategy_action_state(input);
    assert(state.visible == 0 && state.enabled == 0);

    struct Ja2StrategyActionRect launcher, drawer;
    const struct Ja2StrategyActionRect rail = {265, 325, 29, 32};
    const struct Ja2StrategyActionRect map = {291, 30, 340, 285};
    assert(ja2_strategy_compact_layout(rail, map, 10, 48, &launcher, &drawer, buttons));
    assert(launcher.x >= rail.x && launcher.x + launcher.width <= rail.x + rail.width);
    assert(launcher.y == rail.y && launcher.height <= rail.height);
    assert(drawer.x >= map.x && drawer.x + drawer.width <= map.x + map.width);
    assert(drawer.y >= map.y && drawer.y + drawer.height <= map.y + map.height);
    for (unsigned i = 0; i < JA2_STRATEGY_ACTION_COUNT; ++i) {
        const struct Ja2StrategyActionRect row = buttons[i];
        assert(row.width >= 90 && row.height >= 28);
        assert(row.x >= drawer.x && row.x + row.width <= drawer.x + drawer.width);
        assert(row.y >= drawer.y && row.y + row.height <= drawer.y + drawer.height);
        for (unsigned j = 0; j < i; ++j)
            assert(row.x >= buttons[j].x + buttons[j].width || row.x + row.width <= buttons[j].x ||
                   row.y >= buttons[j].y + buttons[j].height || row.y + row.height <= buttons[j].y);
    }
    assert(!ja2_strategy_compact_layout((struct Ja2StrategyActionRect){265, 325, 12, 32}, map, 10, 48,
        &launcher, &drawer, buttons));
    assert(ja2_strategy_compact_layout((struct Ja2StrategyActionRect){265, 325, 120, 32}, map, 10, 48,
        &launcher, &drawer, buttons));
    assert(launcher.width == 64);
    const struct Ja2StrategyActionRect route_drawer = ja2_strategy_pack_drawer(drawer, 28, confirm | cancel, buttons);
    assert(route_drawer.height == 36 && route_drawer.y + route_drawer.height == drawer.y + drawer.height);
    assert(buttons[JA2_STRATEGY_CONFIRM_ROUTE].x < buttons[JA2_STRATEGY_CANCEL_ROUTE].x);
    assert(!buttons[JA2_STRATEGY_ROUTE].width);

    const struct Ja2StrategyActionState side = {.visible = route | assignments | inventory};
    assert(!ja2_strategy_side_layout(61, 260, 10, 0, side, buttons));
    assert(ja2_strategy_side_layout(96, 156, 10, 2, side, buttons) == side.visible);
    assert(buttons[JA2_STRATEGY_ROUTE].y == 54);
    assert(buttons[JA2_STRATEGY_ROUTE].y < buttons[JA2_STRATEGY_ASSIGNMENTS].y);
    assert(buttons[JA2_STRATEGY_INVENTORY].y > buttons[JA2_STRATEGY_ASSIGNMENTS].y);
    assert(buttons[JA2_STRATEGY_REPAIR].width == 0);
    assert(buttons[JA2_STRATEGY_INVENTORY].x + buttons[JA2_STRATEGY_INVENTORY].width < 96);
    assert(ja2_strategy_side_layout(96, 124, 10, 2, side, buttons) == side.visible);
    assert(buttons[JA2_STRATEGY_ROUTE].y == 26);
    const struct Ja2StrategyActionState compact = {.visible = side.visible | doctor | pause, .enabled = pause};
    unsigned placed = ja2_strategy_side_layout(96, 220, 10, 2, compact, buttons);
    assert(placed == (side.visible | pause));
    assert(buttons[JA2_STRATEGY_DOCTOR].width == 0 && buttons[JA2_STRATEGY_PAUSE].width != 0);

    // Narrow, short sidebars cannot cover an action whose row did not fit.
    placed = ja2_strategy_side_layout(96, 124, 10, 2, compact, buttons);
    assert(placed == side.visible && buttons[JA2_STRATEGY_PAUSE].width == 0);
    const unsigned fallback = compact.visible & ~placed;
    struct Ja2StrategyActionRect visible_drawer = ja2_strategy_pack_drawer(drawer, 28, fallback, buttons);
    assert(visible_drawer.x == drawer.x && visible_drawer.y + visible_drawer.height == drawer.y + drawer.height);
    assert(visible_drawer.width < drawer.width && visible_drawer.height < drawer.height);
    assert(buttons[JA2_STRATEGY_ROUTE].width == 0 && buttons[JA2_STRATEGY_ASSIGNMENTS].width == 0);
    assert(buttons[JA2_STRATEGY_DOCTOR].y == buttons[JA2_STRATEGY_PAUSE].y);
    assert(buttons[JA2_STRATEGY_PAUSE].x == buttons[JA2_STRATEGY_DOCTOR].x + buttons[JA2_STRATEGY_DOCTOR].width + 4);
    visible_drawer = ja2_strategy_pack_drawer(drawer, 28, 0, buttons);
    assert(visible_drawer.width == 0 && visible_drawer.height == 0 && buttons[JA2_STRATEGY_DOCTOR].width == 0);
}
