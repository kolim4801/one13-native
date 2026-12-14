#ifndef JA2_TACTICAL_EQUIPMENT_GAME_H
#define JA2_TACTICAL_EQUIPMENT_GAME_H

#include "tactical_actions.h"

class SOLDIERTYPE;

struct TacticalEquipment {
    Ja2TacticalGearStatus status;
    unsigned item;
    unsigned equipped;
    int amount;
    int ap;
    int source = -1;
    const void *source_entry = nullptr;
    uint64_t source_condition = 0;
};

TacticalEquipment ja2_tactical_equipment(SOLDIERTYPE *actor, Ja2TacticalAction action);
bool ja2_tactical_use_equipment(SOLDIERTYPE *actor, Ja2TacticalAction action);

#endif
