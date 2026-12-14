#ifndef JA2_TACTICAL_CONSUMABLE_GAME_H
#define JA2_TACTICAL_CONSUMABLE_GAME_H

#include "tactical_actions.h"
#include "Item Types.h"

#include <array>

class SOLDIERTYPE;

enum class TacticalConsumableEffect {
    None, Stimulant, Regeneration, Antidote, AntidoteVision, Drink, Elixir, RemoveCamo, SpoiledDrink
};

struct TacticalConsumable {
    unsigned item = 0;
    int8_t slot = NO_SLOT;
    TacticalConsumableEffect effect = TacticalConsumableEffect::None;
    Ja2TacticalGearStatus status = JA2_GEAR_MISSING;
    int ap = 0;
    const StackedObjectData *entry = nullptr;
    unsigned quality = 0;
};

struct TacticalConsumables {
    std::array<TacticalConsumable, NUM_INV_SLOTS> items{};
    unsigned count = 0;
};

enum class TacticalConsumableLabel { Menu, Back, Previous, Next };

TacticalConsumables ja2_tactical_consumables(SOLDIERTYPE *actor);
bool ja2_tactical_consumable_ready(SOLDIERTYPE *actor, const TacticalConsumable &choice);
bool ja2_tactical_use_consumable(SOLDIERTYPE *actor, const TacticalConsumable &choice);
const char16_t *ja2_tactical_consumable_label(TacticalConsumableLabel label);
const char16_t *ja2_tactical_consumable_effect(TacticalConsumableEffect effect);

#endif
