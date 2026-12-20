// JA2 native port: use the campaign inventory and original equipment effects.
#include "tactical_equipment_game.h"
#include "tactical_inventory_game.h"

#include "sgp.h"
#include "Animation Control.h"
#include "faces.h"
#include "Food.h"
#include "GameSettings.h"
#include "Handle UI.h"
#include "Interface.h"
#include "Items.h"
#include "Overhead.h"
#include "Points.h"
#include "Soldier Control.h"
#include "Soldier macros.h"
#include "Weapons.h"
#include "mapscreen.h"
#include "opplist.h"

extern INT32 InvItemType(UINT16 item);
extern TacticalEquipment ActionStripGoggles(SOLDIERTYPE *actor, bool apply);

namespace {
struct Choice {
    TacticalEquipment view{JA2_GEAR_MISSING, NOTHING, NOTHING, -1, 0};
    INT8 source = NO_SLOT;
    TacticalHandMove move{};
};

Choice canteen(SOLDIERTYPE *actor)
{
    Choice previous;
    for (INT8 slot = HANDPOS; slot < NUM_INV_SLOTS; ++slot) {
        auto &object = actor->inv[slot];
        if (!object.exists() || !Item[object.usItem].canteen)
            continue;
        const int remaining = TotalPoints(&object);
        const unsigned food_type = Item[object.usItem].foodtype;
        int ap = APBPConstants[AP_DRINK];
        bool needed = true;
        bool usable = false;
        for (unsigned i = 0; i < object.ubNumberOfObjects && !usable; ++i)
            usable = object[i]->data.objectStatus > 1;
        if (gGameOptions.fFoodSystem) {
            usable = object[0]->data.objectStatus > 1 &&
                food_type > 0 && food_type < FOOD_TYPE_MAX;
            if (usable) {
                const auto &food = Food[food_type];
                const int threshold = FoodMoraleMods[FOOD_MERC_REFUSAL].bThreshold;
                needed = (food.bFoodPoints > 0 && actor->bFoodLevel <= threshold) ||
                    (food.bDrinkPoints > 0 && actor->bDrinkLevel <= threshold);
                ap = APBPConstants[food.bDrinkPoints > food.bFoodPoints ? AP_DRINK : AP_EAT];
            }
        }
        Choice choice{{ja2_tactical_gear_status({true, usable, ja2_tactical_slot_accessible(actor, slot), needed,
            EnoughPoints(actor, ap, 0, FALSE) != 0}), object.usItem, NOTHING, remaining, ap}, slot};
        if (choice.view.status == JA2_GEAR_READY)
            return choice;
        if (previous.view.status == JA2_GEAR_MISSING)
            previous = choice;
    }
    return previous;
}

Choice camouflage(SOLDIERTYPE *actor)
{
    Choice previous;
    const int current[] = {actor->bCamo, actor->urbanCamo, actor->desertCamo, actor->snowCamo};
    const int no_camo[4]{};
    const int capacity = gGameExternalOptions.bCamoKitArea;
    const bool can_replace = gGameExternalOptions.fCamoRemoving;
    const int ap = APBPConstants[AP_CAMOFLAGE];
    const bool enough_ap = EnoughPoints(actor, ap, 0, FALSE);
    for (INT8 slot = HANDPOS; slot < NUM_INV_SLOTS; ++slot) {
        auto &object = actor->inv[slot];
        const auto &item = Item[object.usItem];
        if (!object.exists() || !item.camouflagekit || HasItemFlag(object.usItem, CAMO_REMOVAL) ||
            !ja2_tactical_slot_accessible(actor, slot))
            continue;
        const int remaining = TotalPoints(&object);
        const int strength[] = {item.camobonus, item.urbanCamobonus, item.desertCamobonus, item.snowCamobonus};
        const bool needed = ja2_tactical_camo_will_add(strength, current, capacity, remaining, can_replace);
        if (!needed && !ja2_tactical_camo_will_add(strength, no_camo, capacity, remaining, can_replace))
            continue;
        // Inventory swaps can reuse an entry. Detect changes to the condition of any kit in the stack.
        uint64_t condition = object.ubNumberOfObjects;
        for (unsigned i = 0; i < object.ubNumberOfObjects; ++i)
            condition = condition * 65537 + uint16_t(object[i]->data.objectStatus);
        Choice choice{{ja2_tactical_gear_status({true, true, true, needed, enough_ap}),
            object.usItem, NOTHING, remaining, ap, slot, object[0], condition}, slot};
        if (choice.view.status == JA2_GEAR_READY)
            return choice;
        if (previous.view.status == JA2_GEAR_MISSING ||
            (previous.view.status == JA2_GEAR_DONE && choice.view.status == JA2_GEAR_NO_AP))
            previous = choice;
    }
    return previous;
}

Choice binoculars(SOLDIERTYPE *actor)
{
    Choice previous;
    for (INT8 slot = HANDPOS; slot < NUM_INV_SLOTS; ++slot) {
        auto &object = actor->inv[slot];
        if (!object.exists() || InvItemType(object.usItem) != INV_ITEM_TYPE_BINOCULARS)
            continue;
        const bool equipped = slot == HANDPOS;
        const bool usable = object[0]->data.objectStatus >= USABLE && object.ubNumberOfObjects == 1;
        const auto move = ja2_tactical_hand_move(actor, slot);
        Choice choice{{ja2_tactical_gear_status({true, usable, move.possible, true,
            move.ap == 0 || actor->bActionPoints >= move.ap}), object.usItem,
            equipped ? object.usItem : NOTHING, -1, move.ap, slot, object[0]}, slot, move};
        if (choice.view.status == JA2_GEAR_READY)
            return choice;
        if (previous.view.status == JA2_GEAR_MISSING)
            previous = choice;
    }
    return previous;
}

Choice optics(SOLDIERTYPE *actor)
{
    return {ActionStripGoggles(actor, false)};
}

Choice choose(SOLDIERTYPE *actor, Ja2TacticalAction action)
{
    if (!actor || AM_AN_EPC(actor))
        return {};
    switch (action) {
    case JA2_TACTICAL_DRINK:
        return canteen(actor);
    case JA2_TACTICAL_OPTICS:
        return optics(actor);
    case JA2_TACTICAL_BINOCULARS:
        return binoculars(actor);
    case JA2_TACTICAL_CAMO:
        return camouflage(actor);
    default:
        return {};
    }
}

} // namespace

TacticalEquipment ja2_tactical_equipment(SOLDIERTYPE *actor, Ja2TacticalAction action)
{
    return choose(actor, action).view;
}

bool ja2_tactical_use_equipment(SOLDIERTYPE *actor, Ja2TacticalAction action)
{
    const Choice choice = choose(actor, action);
    if (!actor || choice.view.status != JA2_GEAR_READY)
        return false;

    BOOLEAN good_ap = FALSE;
    switch (action) {
    case JA2_TACTICAL_DRINK: {
        OBJECTTYPE *item = &actor->inv[choice.source];
        if (gGameOptions.fFoodSystem) {
            if (!ApplyFood(actor, item, FALSE, FALSE))
                return false;
        } else if (!ApplyCanteen(actor, item, &good_ap, TRUE) || !good_ap) {
            return false;
        }
        break;
    }
    case JA2_TACTICAL_OPTICS: {
        if (ActionStripGoggles(actor, true).status != JA2_GEAR_READY)
            return false;
        ManLooksForOtherTeams(actor);
        break;
    }
    case JA2_TACTICAL_BINOCULARS:
        ja2_tactical_change_hand(actor, choice.source, choice.move);
        ja2_tactical_finish_hand_move(actor, choice.source, choice.move);
        if (!(gTacticalStatus.uiFlags & INCOMBAT) || gTacticalStatus.ubCurrentTeam == gbPlayerNum)
            guiPendingOverrideEvent = LC_CHANGE_TO_LOOK;
        break;
    case JA2_TACTICAL_CAMO:
        if (!ApplyCammo(actor, &actor->inv[choice.source], &good_ap, TRUE) || !good_ap)
            return false;
        if (gGameExternalOptions.fShowCamouflageFaces) {
            SetCamoFace(actor);
            DeleteSoldierFace(actor);
            actor->iFaceIndex = InitSoldierFace(actor);
        }
        break;
    default:
        return false;
    }
    fCharacterInfoPanelDirty = TRUE;
    gfUIForceReExamineCursorData = TRUE;
    DirtyMercPanelInterface(actor, DIRTYLEVEL2);
    return true;
}
