#ifndef JA2_STRATEGY_ACTIONS_GAME_H
#define JA2_STRATEGY_ACTIONS_GAME_H

#include "strategy_actions.h"
#include "hud_terrain.h"
#include "tactical_actions.h"

#include <cstdint>
#include <vector>

struct Ja2StrategyCommand {
    int action = -1;
    int target = -1;
    int sector = -1;
    unsigned minute = 0;
    bool variant = false;
    std::vector<std::uint32_t> group;
    std::vector<std::uint32_t> rest_eligible;
};

struct Ja2StrategySideView {
    Ja2StrategyActionState actions;
    const char16_t *name;
    unsigned arrival;
    int selected, rest_eligible;
    char16_t assignment[160], detail[160];
};

struct Ja2StrategySectorView {
    char16_t sector[160], arrival[48], eta[48];
};

Ja2StrategySideView ja2_strategy_side_view();
Ja2StrategySectorView ja2_strategy_sector_view();
Ja2HudPostLocation ja2_strategy_post_location();
const char16_t *ja2_strategy_side_label(int action, const Ja2StrategyActionState &state,
                                       int selected = 0, int rest_eligible = 0);
Ja2StrategyCommand ja2_strategy_begin_command(int action);
bool ja2_strategy_finish_command(const Ja2StrategyCommand &command);
bool ja2_strategy_touch_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed);
bool ja2_strategy_touch_pointer_captured_device(uintptr_t *device);
void ja2_strategy_touch_cancel_pointer();
bool ja2_strategy_focus_log_sector(int x, int y, int z);

#endif
