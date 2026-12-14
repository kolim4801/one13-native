#ifndef JA2_STRATEGY_ACTIONS_H
#define JA2_STRATEGY_ACTIONS_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

enum Ja2StrategyAction {
    JA2_STRATEGY_REPAIR,
    JA2_STRATEGY_REST,
    JA2_STRATEGY_ASSIGNMENTS,
    JA2_STRATEGY_INVENTORY,
    JA2_STRATEGY_DOCTOR,
    JA2_STRATEGY_PATIENT,
    JA2_STRATEGY_TRAIN,
    JA2_STRATEGY_MILITIA,
    JA2_STRATEGY_VEHICLE,
    JA2_STRATEGY_SQUAD,
    JA2_STRATEGY_ROUTE,
    JA2_STRATEGY_PAUSE,
    JA2_STRATEGY_SLOWER,
    JA2_STRATEGY_FASTER,
    JA2_STRATEGY_ARRIVAL,
    JA2_STRATEGY_CONFIRM_ROUTE,
    JA2_STRATEGY_CANCEL_ROUTE,
    JA2_STRATEGY_ACTION_COUNT
};

#define JA2_STRATEGY_ACTION_BIT(action) (1u << (action))

enum Ja2StrategySectorAction {
    JA2_STRATEGY_SECTOR_FOCUS,
    JA2_STRATEGY_SECTOR_INVENTORY,
    JA2_STRATEGY_SECTOR_HELICOPTER,
    JA2_STRATEGY_SECTOR_REPAIR
};

enum { JA2_STRATEGY_NO_SOLDIER = -1 };

struct Ja2StrategySectorRequest {
    enum Ja2StrategySectorAction action;
    int x, y, z;
    int soldier_id;
};

/* Call from a laptop action that also starts the normal exit to the strategic map.
 * The request is one-shot. The map rechecks eligibility after the screen transition.
 * For REPAIR, soldier_id must identify the selected merc. Pass NO_SOLDIER otherwise.
 */
bool ja2_strategy_request_sector_action(enum Ja2StrategySectorAction action, int x, int y, int z, int soldier_id);

/* Engine bridge for the queue lifecycle. */
bool ja2_strategy_sector_request_submit(struct Ja2StrategySectorRequest request);
void ja2_strategy_sector_request_screen_changed(bool laptop_to_strategy);
bool ja2_strategy_sector_request_take(struct Ja2StrategySectorRequest *request);

struct Ja2StrategyActionInputs {
    bool blocked;
    bool sector_inventory_open;
    bool sector_inventory_available;
    bool sector_inventory_can_close;
    bool active_can_assign;
    bool repair_tool_carried;
    bool active_can_repair;
    bool active_can_rest;
    bool active_asleep;
    bool time_compressing;
    unsigned available_shortcuts;
    bool plotting_route;
    int route_destination;
};

struct Ja2StrategyActionState {
    unsigned visible;
    unsigned enabled;
    bool wake;
    bool close_inventory;
    bool time_compressing;
    int route_destination;
};

struct Ja2StrategyActionRect { int x, y, width, height; };
enum { JA2_STRATEGY_SIDE_HEADER_INSET = 8 };

struct Ja2StrategyActionState ja2_strategy_action_state(struct Ja2StrategyActionInputs inputs);
bool ja2_strategy_action_layout(int screen_width, int gutter_width, int y,
                                int label_width, int font_height,
                                struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT]);
bool ja2_strategy_compact_layout(struct Ja2StrategyActionRect rail, struct Ja2StrategyActionRect map,
                                 int font_height, int launcher_label_width, struct Ja2StrategyActionRect *launcher,
                                 struct Ja2StrategyActionRect *drawer,
                                 struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT]);
struct Ja2StrategyActionRect ja2_strategy_pack_drawer(struct Ja2StrategyActionRect bounds,
    int button_height, unsigned actions, struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT]);
/* Return the actions for which a row fits, including disabled rows that are drawn. */
unsigned ja2_strategy_side_layout(int width, int height, int font_height, int status_lines,
    struct Ja2StrategyActionState state, struct Ja2StrategyActionRect buttons[JA2_STRATEGY_ACTION_COUNT]);

#ifdef __cplusplus
}
#endif

#endif
