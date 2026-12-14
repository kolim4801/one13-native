// JA2 native port: manual inventory access for tactical actions.
#ifndef JA2_TACTICAL_INVENTORY_GAME_H
#define JA2_TACTICAL_INVENTORY_GAME_H

#include <cstdint>

struct SOLDIERTYPE;
class OBJECTTYPE;

struct TacticalHandMove {
    int8_t storage;
    bool possible;
    uint16_t ap;
};

bool ja2_tactical_slot_accessible(SOLDIERTYPE *actor, int8_t slot);
TacticalHandMove ja2_tactical_hand_move(SOLDIERTYPE *actor, int8_t source);
void ja2_tactical_change_hand(SOLDIERTYPE *actor, int8_t source, const TacticalHandMove &move, bool restore = false);
void ja2_tactical_finish_hand_move(SOLDIERTYPE *actor, int8_t source, const TacticalHandMove &move);

struct TacticalInventorySelection {
    uintptr_t entry = 0;
    uint16_t item = 0, ammo = 0, rounds = 0;
    int16_t status = 0;
    int8_t slot = -1;
    uint8_t count = 0;

    bool operator==(const TacticalInventorySelection &other) const;
};

struct TacticalInventoryOptions {
    bool details = false, split = false, unload = false, move = false, drop = false;
};

TacticalInventorySelection ja2_tactical_inventory_selection(SOLDIERTYPE *actor, int slot);
int8_t ja2_tactical_inventory_slot_at(SOLDIERTYPE *actor, int x, int y);
TacticalInventoryOptions ja2_tactical_inventory_options(SOLDIERTYPE *actor, const TacticalInventorySelection &item);

struct TacticalInventoryAttach {
    bool valid = false;
    bool ready = false;
    bool inseparable = false;
    int slot = -1;
    int ap = 0;
    uint16_t host_item = 0;
};

TacticalInventoryAttach ja2_tactical_attach_quote(SOLDIERTYPE *actor, TacticalInventorySelection preferred = {});
bool ja2_tactical_attach_held(SOLDIERTYPE *actor, TacticalInventorySelection preferred = {});

struct TacticalInventoryGive {
    SOLDIERTYPE *recipient = nullptr;
    unsigned instance = 0;
    int origin = -1, target = -1;
    int8_t level = -1, destination = -1;
    bool ready = false;

    bool operator==(const TacticalInventoryGive &other) const;
};

OBJECTTYPE *ja2_tactical_give_object(SOLDIERTYPE *actor, const TacticalInventorySelection &item);
TacticalInventoryGive ja2_tactical_give_quote(SOLDIERTYPE *actor, const TacticalInventorySelection &item);
bool ja2_tactical_give_item(SOLDIERTYPE *actor, const TacticalInventorySelection &item, const TacticalInventoryGive &give);

bool TacticalInventoryCanReceiveItem(SOLDIERTYPE *recipient, OBJECTTYPE *object, int8_t slot, unsigned count);
bool TacticalInventoryCanPassItem(SOLDIERTYPE *from, SOLDIERTYPE *to);
bool TacticalInventoryPassHeldItem(SOLDIERTYPE *from, SOLDIERTYPE *to, int8_t slot);

bool TacticalInventorySlotActive(SOLDIERTYPE *actor, uint8_t slot);
bool TacticalInventoryShowDetails(SOLDIERTYPE *actor, uint8_t slot);
bool TacticalInventoryShowStack(SOLDIERTYPE *actor, uint8_t slot);
bool TacticalInventoryCanUnload(SOLDIERTYPE *actor, uint8_t slot);
bool TacticalInventoryUnload(SOLDIERTYPE *actor, uint8_t slot);
bool TacticalInventoryTake(SOLDIERTYPE *actor, uint8_t slot);
bool TacticalInventoryCanDrop(SOLDIERTYPE *actor);
bool TacticalInventoryDropHeld(SOLDIERTYPE *actor);

#endif
