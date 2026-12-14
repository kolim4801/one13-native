#include "strategy_actions.h"

#include <string.h>

#define ACTION_BIT(action) JA2_STRATEGY_ACTION_BIT(action)

enum { ROUTE_ACTIONS = ACTION_BIT(JA2_STRATEGY_CONFIRM_ROUTE) | ACTION_BIT(JA2_STRATEGY_CANCEL_ROUTE) };

enum RequestState { REQUEST_EMPTY, REQUEST_SUBMITTED, REQUEST_READY };
static enum RequestState request_state;
static struct Ja2StrategySectorRequest pending_request;

bool ja2_strategy_sector_request_submit(struct Ja2StrategySectorRequest request)
{
    if (request_state != REQUEST_EMPTY ||
        request.action < JA2_STRATEGY_SECTOR_FOCUS || request.action > JA2_STRATEGY_SECTOR_REPAIR ||
        request.x < 1 || request.x > 16 || request.y < 1 || request.y > 16 ||
        request.z < 0 || request.z > 3)
        return false;

    if ((request.action == JA2_STRATEGY_SECTOR_HELICOPTER || request.action == JA2_STRATEGY_SECTOR_REPAIR) &&
        request.z != 0)
        return false;
    if (request.action == JA2_STRATEGY_SECTOR_REPAIR && request.soldier_id < 0)
        return false;

    pending_request = request;
    request_state = REQUEST_SUBMITTED;
    return true;
}

void ja2_strategy_sector_request_screen_changed(bool laptop_to_strategy)
{
    request_state = laptop_to_strategy && request_state == REQUEST_SUBMITTED ? REQUEST_READY : REQUEST_EMPTY;
}

bool ja2_strategy_sector_request_take(struct Ja2StrategySectorRequest *request)
{
    if (request_state != REQUEST_READY)
        return false;
    *request = pending_request;
    request_state = REQUEST_EMPTY;
    return true;
}

struct Ja2StrategyActionState ja2_strategy_action_state(struct Ja2StrategyActionInputs inputs)
{
    struct Ja2StrategyActionState state = {0};
    if (inputs.blocked)
        return state;

    state.visible = ACTION_BIT(JA2_STRATEGY_INVENTORY);
    state.close_inventory = inputs.sector_inventory_open;
    if (state.close_inventory) {
        if (inputs.sector_inventory_can_close)
            state.enabled = state.visible;
        return state;
    }

    if (inputs.plotting_route) {
        state.visible = ROUTE_ACTIONS;
        state.enabled = ACTION_BIT(JA2_STRATEGY_CANCEL_ROUTE);
        state.route_destination = inputs.route_destination;
        if (state.route_destination > 0)
            state.enabled |= ACTION_BIT(JA2_STRATEGY_CONFIRM_ROUTE);
        return state;
    }

    state.visible = ((1u << JA2_STRATEGY_ACTION_COUNT) - 1) & ~ROUTE_ACTIONS;
    if (!inputs.repair_tool_carried)
        state.visible &= ~ACTION_BIT(JA2_STRATEGY_REPAIR);
    state.wake = inputs.active_asleep;
    state.time_compressing = inputs.time_compressing;
    const unsigned independent = ACTION_BIT(JA2_STRATEGY_ROUTE) | ACTION_BIT(JA2_STRATEGY_PAUSE) |
        ACTION_BIT(JA2_STRATEGY_SLOWER) | ACTION_BIT(JA2_STRATEGY_FASTER) | ACTION_BIT(JA2_STRATEGY_ARRIVAL);
    state.enabled = inputs.available_shortcuts & independent;
    state.visible &= ~(ACTION_BIT(JA2_STRATEGY_ARRIVAL) & ~state.enabled);
    if (inputs.active_can_assign) {
        state.enabled |= inputs.available_shortcuts & ~(independent | ROUTE_ACTIONS);
        state.enabled |= ACTION_BIT(JA2_STRATEGY_ASSIGNMENTS);
        if (inputs.repair_tool_carried && inputs.active_can_repair)
            state.enabled |= ACTION_BIT(JA2_STRATEGY_REPAIR);
    }
    if (inputs.active_can_rest)
        state.enabled |= ACTION_BIT(JA2_STRATEGY_REST);
    if (inputs.sector_inventory_available)
        state.enabled |= ACTION_BIT(JA2_STRATEGY_INVENTORY);
    return state;
}

bool ja2_strategy_action_layout(int screen_width, int gutter_width, int y,
                                int label_width, int font_height,
                                struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT])
{
    const int outer_gap = 8;
    const int row_gap = 6;
    if (gutter_width < 112)
        return false;

    int width = label_width + 16;
    if (width < 108)
        width = 108;
    if (width > gutter_width - outer_gap * 2)
        width = gutter_width - outer_gap * 2;

    int height = 28;
    if (font_height * 2 + 8 > height)
        height = font_height * 2 + 8;

    const int left = gutter_width - outer_gap - width;
    buttons[JA2_STRATEGY_REPAIR] = (struct Ja2StrategyActionRect){left, y, width, height};
    buttons[JA2_STRATEGY_REST] = (struct Ja2StrategyActionRect){left, y + height + row_gap, width, height};
    buttons[JA2_STRATEGY_CONFIRM_ROUTE] = buttons[JA2_STRATEGY_REPAIR];
    buttons[JA2_STRATEGY_CANCEL_ROUTE] = buttons[JA2_STRATEGY_REST];
    buttons[JA2_STRATEGY_ASSIGNMENTS] = (struct Ja2StrategyActionRect){left, y + (height + row_gap) * 2, width, height};
    buttons[JA2_STRATEGY_INVENTORY] = (struct Ja2StrategyActionRect){screen_width - gutter_width + outer_gap, y, width, height};
    const enum Ja2StrategyAction left_actions[] = {
        JA2_STRATEGY_DOCTOR, JA2_STRATEGY_PATIENT, JA2_STRATEGY_TRAIN, JA2_STRATEGY_MILITIA,
        JA2_STRATEGY_VEHICLE, JA2_STRATEGY_SQUAD, JA2_STRATEGY_ROUTE
    };
    const enum Ja2StrategyAction right_actions[] = {
        JA2_STRATEGY_PAUSE, JA2_STRATEGY_SLOWER, JA2_STRATEGY_FASTER, JA2_STRATEGY_ARRIVAL
    };
    if (gutter_width >= 136) {
        for (unsigned i = 0; i < sizeof(left_actions) / sizeof(*left_actions); ++i)
            buttons[left_actions[i]] = (struct Ja2StrategyActionRect){left, y + (height + row_gap) * (3 + i), width, height};
        for (unsigned i = 0; i < sizeof(right_actions) / sizeof(*right_actions); ++i)
            buttons[right_actions[i]] = (struct Ja2StrategyActionRect){screen_width - gutter_width + outer_gap,
                y + (height + row_gap) * (1 + i), width, height};
    }
    return true;
}

enum { DRAWER_COLUMNS = 3, DRAWER_GAP = 4 };

bool ja2_strategy_compact_layout(struct Ja2StrategyActionRect rail, struct Ja2StrategyActionRect map,
                                 int font_height, int launcher_label_width, struct Ja2StrategyActionRect *launcher,
                                 struct Ja2StrategyActionRect *drawer,
                                 struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT])
{
    enum { columns = DRAWER_COLUMNS, gap = DRAWER_GAP, rows = (JA2_STRATEGY_ACTION_COUNT + columns - 1) / columns };
    const int row_height = font_height > 10 ? font_height * 2 + 8 : 28;
    const int drawer_height = rows * row_height + (rows + 1) * gap;
    const int column_width = (map.width - (columns + 1) * gap) / columns;
    if (rail.width < 22 || rail.height < font_height + 8 || map.height < drawer_height || column_width < 90)
        return false;

    const int launcher_width = launcher_label_width + 16;
    *launcher = (struct Ja2StrategyActionRect){rail.x, rail.y,
        rail.width > launcher_width ? launcher_width : rail.width, rail.height};
    const int width = column_width > 130 ? 130 : column_width;
    const int drawer_width = columns * width + (columns + 1) * gap;
    *drawer = (struct Ja2StrategyActionRect){map.x, map.y + map.height - drawer_height, drawer_width, drawer_height};
    ja2_strategy_pack_drawer(*drawer, row_height, (1u << JA2_STRATEGY_ACTION_COUNT) - 1u, buttons);
    return true;
}

struct Ja2StrategyActionRect ja2_strategy_pack_drawer(struct Ja2StrategyActionRect bounds,
    int button_height, unsigned actions, struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT])
{
    const int gap = DRAWER_GAP, columns = DRAWER_COLUMNS;
    const int width = (bounds.width - (columns + 1) * gap) / columns;
    int count = 0;
    for (int action = 0; action < JA2_STRATEGY_ACTION_COUNT; ++action)
        if (actions & ACTION_BIT(action))
            ++count;
    const int rows = (count + columns - 1) / columns;
    const int used_columns = count < columns ? count : columns;
    const int height = rows * (button_height + gap) + gap;
    struct Ja2StrategyActionRect drawer = {bounds.x, bounds.y + bounds.height - height,
        used_columns * (width + gap) + gap, height};
    memset(buttons, 0, sizeof(*buttons) * JA2_STRATEGY_ACTION_COUNT);
    if (!count)
        return (struct Ja2StrategyActionRect){0};

    const enum Ja2StrategyAction order[] = {
        JA2_STRATEGY_REPAIR, JA2_STRATEGY_REST, JA2_STRATEGY_ASSIGNMENTS,
        JA2_STRATEGY_DOCTOR, JA2_STRATEGY_PATIENT, JA2_STRATEGY_INVENTORY,
        JA2_STRATEGY_TRAIN, JA2_STRATEGY_MILITIA, JA2_STRATEGY_VEHICLE,
        JA2_STRATEGY_SQUAD, JA2_STRATEGY_ROUTE, JA2_STRATEGY_ARRIVAL,
        JA2_STRATEGY_PAUSE, JA2_STRATEGY_SLOWER, JA2_STRATEGY_FASTER,
        JA2_STRATEGY_CONFIRM_ROUTE, JA2_STRATEGY_CANCEL_ROUTE
    };
    int slot = 0;
    for (unsigned i = 0; i < sizeof(order) / sizeof(*order); ++i) {
        const enum Ja2StrategyAction action = order[i];
        if (!(actions & ACTION_BIT(action)))
            continue;
        buttons[action] = (struct Ja2StrategyActionRect){
            drawer.x + gap + slot % columns * (width + gap),
            drawer.y + gap + slot / columns * (button_height + gap), width, button_height
        };
        ++slot;
    }
    return drawer;
}

unsigned ja2_strategy_side_layout(int width, int height, int font_height, int status_lines,
    struct Ja2StrategyActionState state, struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT])
{
    memset(buttons, 0, sizeof(*buttons) * JA2_STRATEGY_ACTION_COUNT);
    const int gap = 4;
    const int row = 2 * font_height + 8;
    const int base_top = font_height + 8 + JA2_STRATEGY_SIDE_HEADER_INSET;
    if (width < 78 || height < base_top + 3 * (row + gap))
        return 0;
    const int extra = status_lines * (font_height + 4);
    const int top = height >= base_top + extra + 3 * (row + gap) ? base_top + extra : base_top;

    const int columns = width >= 176 ? 2 : 1;
    const int column_width = (width - (columns + 1) * gap) / columns;
    const int slots = (height - top) / (row + gap) * columns;
    const unsigned primary = ACTION_BIT(JA2_STRATEGY_ROUTE) | ACTION_BIT(JA2_STRATEGY_ASSIGNMENTS) |
        ACTION_BIT(JA2_STRATEGY_INVENTORY) | ACTION_BIT(JA2_STRATEGY_REPAIR) | ACTION_BIT(JA2_STRATEGY_REST) |
        ROUTE_ACTIONS;
    const unsigned visible = width < 132 ? state.visible & (primary | state.enabled) : state.visible;
    const enum Ja2StrategyAction order[] = {
        JA2_STRATEGY_CONFIRM_ROUTE, JA2_STRATEGY_CANCEL_ROUTE,
        JA2_STRATEGY_ROUTE, JA2_STRATEGY_ASSIGNMENTS, JA2_STRATEGY_INVENTORY, JA2_STRATEGY_REPAIR,
        JA2_STRATEGY_REST, JA2_STRATEGY_SQUAD, JA2_STRATEGY_ARRIVAL, JA2_STRATEGY_DOCTOR,
        JA2_STRATEGY_PATIENT, JA2_STRATEGY_TRAIN, JA2_STRATEGY_MILITIA, JA2_STRATEGY_VEHICLE,
        JA2_STRATEGY_PAUSE, JA2_STRATEGY_SLOWER, JA2_STRATEGY_FASTER
    };
    int item = 0;
    unsigned placed = 0;
    for (unsigned i = 0; i < sizeof(order) / sizeof(*order) && item < slots; ++i) {
        const enum Ja2StrategyAction action = order[i];
        if (!(visible & ACTION_BIT(action)))
            continue;
        buttons[action] = (struct Ja2StrategyActionRect){
            gap + item % columns * (column_width + gap), top + item / columns * (row + gap), column_width, row
        };
        placed |= ACTION_BIT(action);
        ++item;
    }
    return placed;
}
