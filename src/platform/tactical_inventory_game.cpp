// JA2 native port: preserve normal inventory restrictions when equipping tactical gear.
#include "tactical_inventory_game.h"

#include "sgp.h"
#include "Animation Control.h"
#include "GameSettings.h"
#include "Handle UI.h"
#include "Interface.h"
#include "Interface Items.h"
#include "Interface Panels.h"
#include "Isometric Utils.h"
#include "Items.h"
#include "Overhead.h"
#include "Points.h"
#include "Soldier Control.h"
#include "Soldier macros.h"
#include "Weapons.h"
#include "opplist.h"
#include "worldman.h"

#include <array>

int ja2n_coop_item_move_quiet(int from_profile, int to_profile);

bool ja2_tactical_slot_accessible(SOLDIERTYPE *actor, int8_t slot)
{
    if (!actor || slot < 0 || slot >= NUM_INV_SLOTS)
        return false;
    if (!UsingNewInventorySystem())
        return oldInv[slot];
    return !(gTacticalStatus.uiFlags & INCOMBAT) ||
        !IsBackpackSlot(slot) ||
        (actor->flags.ZipperFlag && gAnimControl[actor->usAnimState].ubEndHeight != ANIM_STAND);
}

static bool can_store_hand(SOLDIERTYPE *actor, INT8 slot)
{
    OBJECTTYPE *held = &actor->inv[HANDPOS];
    return ja2_tactical_slot_accessible(actor, slot) &&
        CanItemFitInPosition(actor, held, slot, FALSE) &&
        ItemSlotLimit(held, slot, actor) >= held->ubNumberOfObjects;
}

static INT8 hand_storage(SOLDIERTYPE *actor, int8_t source)
{
    if (!actor->inv[HANDPOS].exists())
        return NO_SLOT;
    if (can_store_hand(actor, source))
        return source;
    const int first = UsingNewInventorySystem() ? GUNSLINGPOCKPOS : BIGPOCK1POS;
    for (int slot = first; slot < NUM_INV_SLOTS; ++slot) {
        if (!actor->inv[slot].exists() && can_store_hand(actor, slot))
            return static_cast<INT8>(slot);
    }
    return NO_SLOT;
}

TacticalHandMove ja2_tactical_hand_move(SOLDIERTYPE *actor, int8_t source)
{
    if (source == HANDPOS)
        return {NO_SLOT, true, 0};

    OBJECTTYPE *item = &actor->inv[source];
    const INT8 storage = hand_storage(actor, source);
    if (!ja2_tactical_slot_accessible(actor, source) ||
        (actor->inv[HANDPOS].exists() && storage == NO_SLOT) ||
        (Item[item->usItem].twohanded && source != SECONDHANDPOS && actor->inv[SECONDHANDPOS].exists()) ||
        !CanItemFitInPosition(actor, item, HANDPOS, FALSE) ||
        ItemSlotLimit(item, HANDPOS, actor) < item->ubNumberOfObjects)
        return {NO_SLOT, false, 0};

    UINT16 cost = GetTacticalInventoryMoveCost(actor, item, source, HANDPOS);
    if (storage != NO_SLOT)
        cost += GetTacticalInventoryMoveCost(actor, &actor->inv[HANDPOS], HANDPOS, storage);
    return {storage, true, cost};
}

void ja2_tactical_change_hand(SOLDIERTYPE *actor, int8_t source, const TacticalHandMove &move, bool restore)
{
    if (source == HANDPOS)
        return;

    const UINT16 old_hand = actor->inv[HANDPOS].usItem;
    const UINT16 old_offhand = actor->inv[SECONDHANDPOS].usItem;
    const bool stash = move.storage != NO_SLOT && move.storage != source;
    if (restore && stash)
        SwapObjs(actor, source, move.storage, FALSE);
    SwapObjs(actor, HANDPOS, source, FALSE);
    if (!restore && stash)
        SwapObjs(actor, source, move.storage, FALSE);

    HandleTacticalEffectsOfEquipmentChange(actor, HANDPOS, old_hand, actor->inv[HANDPOS].usItem);
    if (source == SECONDHANDPOS)
        HandleTacticalEffectsOfEquipmentChange(actor, SECONDHANDPOS, old_offhand, actor->inv[SECONDHANDPOS].usItem);
}

void ja2_tactical_finish_hand_move(SOLDIERTYPE *actor, int8_t source, const TacticalHandMove &move)
{
    if (source == HANDPOS)
        return;
    if (move.ap > 0)
        DeductTacticalInventoryMoveCost(actor, move.ap);
    actor->HandleFlashLights();
    ManLooksForOtherTeams(actor);
}

bool TacticalInventorySelection::operator==(const TacticalInventorySelection &other) const
{
    return slot == other.slot && entry == other.entry && item == other.item &&
        count == other.count && status == other.status && ammo == other.ammo && rounds == other.rounds;
}

TacticalInventorySelection ja2_tactical_inventory_selection(SOLDIERTYPE *actor, int slot)
{
    if (slot < 0 || slot >= NUM_INV_SLOTS || !TacticalInventorySlotActive(actor, slot))
        return {};
    auto &object = actor->inv[slot];
    if (!object.exists())
        return {};

    const auto *first = object[0];
    const bool gun = Item[object.usItem].usItemClass == IC_GUN;
    return {reinterpret_cast<uintptr_t>(first), object.usItem,
        static_cast<uint16_t>(gun ? first->data.gun.usGunAmmoItem : 0),
        static_cast<uint16_t>(gun ? first->data.gun.ubGunShotsLeft : 0),
        first->data.objectStatus, static_cast<int8_t>(slot), object.ubNumberOfObjects};
}

int8_t ja2_tactical_inventory_slot_at(SOLDIERTYPE *actor, int x, int y)
{
    for (int slot = 0; slot < NUM_INV_SLOTS; ++slot) {
        INT16 left, top, width, height;
        GetSlotInvXY(slot, &left, &top);
        GetSlotInvHeightWidth(slot, &width, &height);
        if (x >= left && x < left + width && y >= top && y < top + height &&
            ja2_tactical_inventory_selection(actor, slot).entry)
            return slot;
    }
    return NO_SLOT;
}

TacticalInventoryOptions ja2_tactical_inventory_options(SOLDIERTYPE *actor, const TacticalInventorySelection &item)
{
    if (!item.entry || !(item == ja2_tactical_inventory_selection(actor, item.slot)) ||
        !ja2_tactical_slot_accessible(actor, item.slot))
        return {};
    auto &object = actor->inv[item.slot];
    return {true, object.ubNumberOfObjects > 1 && ItemSlotLimit(&object, item.slot, actor) > 0,
        TacticalInventoryCanUnload(actor, item.slot), true, TacticalInventoryCanDrop(actor)};
}

bool TacticalInventoryGive::operator==(const TacticalInventoryGive &other) const
{
    return recipient && recipient == other.recipient && instance == other.instance &&
        origin == other.origin && target == other.target && level == other.level &&
        destination == other.destination && ready && other.ready;
}

OBJECTTYPE *ja2_tactical_give_object(SOLDIERTYPE *actor, const TacticalInventorySelection &item)
{
    if (!actor)
        return nullptr;
    if (gpItemPointer)
        return gpItemPointerSoldier == actor && gpItemPointer->exists() ? gpItemPointer : nullptr;
    return item.entry && item == ja2_tactical_inventory_selection(actor, item.slot) &&
        ja2_tactical_slot_accessible(actor, item.slot) &&
        (!UsingNewInventorySystem() || !IsSlotAnLBESlot(item.slot)) ? &actor->inv[item.slot] : nullptr;
}

bool TacticalInventoryCanReceiveItem(SOLDIERTYPE *recipient, OBJECTTYPE *object, int8_t slot, unsigned count)
{
    if (!object || !object->exists() || !count || !ja2_tactical_slot_accessible(recipient, slot))
        return false;
    auto &current = recipient->inv[slot];
    if ((current.exists() && (current.usItem != object->usItem || slot == HANDPOS || slot == SECONDHANDPOS ||
             IsSlotAnLBESlot(slot))) ||
        (slot == HANDPOS && Item[object->usItem].twohanded && recipient->inv[SECONDHANDPOS].exists()) ||
        !CanItemFitInPosition(recipient, object, slot, FALSE) ||
        ItemSlotLimit(object, slot, recipient) < current.ubNumberOfObjects + count)
        return false;
    if (!current.exists())
        return true;
    // The native stack operation can reject two keys of different IDs or a trapped stack.
    // Test the same operation on copies so the quote cannot change either inventory.
    OBJECTTYPE existing(current), incoming(*object);
    const auto initial = incoming.ubNumberOfObjects;
    existing.AddObjectsToStack(incoming, count, recipient, slot);
    return unsigned(initial - incoming.ubNumberOfObjects) >= count;
}

static int8_t receiving_slot(SOLDIERTYPE *recipient, OBJECTTYPE *object, unsigned count)
{
    for (int8_t slot = BIGPOCKSTART; slot < NUM_INV_SLOTS; ++slot)
        if (TacticalInventoryCanReceiveItem(recipient, object, slot, count))
            return slot;
    for (int8_t slot = HANDPOS; slot <= SECONDHANDPOS; ++slot)
        if (TacticalInventoryCanReceiveItem(recipient, object, slot, count))
            return slot;
    return NO_SLOT;
}

TacticalInventoryGive ja2_tactical_give_quote(SOLDIERTYPE *actor, const TacticalInventorySelection &item)
{
    auto *object = ja2_tactical_give_object(actor, item);
    if (!object || AM_AN_EPC(actor) || actor->MercInDeepWater() || TileIsOutOfBounds(actor->sGridNo))
        return {};
    const unsigned count = gpItemPointer ? object->ubNumberOfObjects : 1;
    const auto &team = gTacticalStatus.Team[gbPlayerNum];
    TacticalInventoryGive unavailable{};
    for (unsigned id = team.bFirstID; id <= team.bLastID; ++id) {
        auto *recipient = MercPtrs[id];
        if (!recipient || recipient == actor || AM_AN_EPC(recipient) || !recipient->bActive || !recipient->bInSector ||
            recipient->stats.bLife < OKLIFE || recipient->bCollapsed || recipient->flags.fMercAsleep ||
            (recipient->flags.uiStatusFlags & (SOLDIER_DEAD | SOLDIER_OFF_MAP | SOLDIER_VEHICLE |
                 SOLDIER_ROBOT | SOLDIER_DRIVER | SOLDIER_PASSENGER | SOLDIER_ENGAGEDINACTION)) ||
            recipient->pathing.bLevel != actor->pathing.bLevel || TileIsOutOfBounds(recipient->sGridNo) ||
            PythSpacesAway(actor->sGridNo, recipient->sGridNo) > 1 || recipient->sGridNo == actor->sGridNo ||
            (gAnimControl[recipient->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE)) ||
            !TacticalTalkHasLineOfSight(actor, recipient) ||
            !ja2n_coop_item_move_quiet(actor->ubProfile, recipient->ubProfile))
            continue;

        UINT8 direction;
        INT32 adjusted = NOWHERE;
        if (WhoIsThere2(recipient->sGridNo, recipient->pathing.bLevel) != recipient->ubID ||
            FindAdjacentGridEx(actor, recipient->sGridNo, &direction, &adjusted, TRUE, FALSE) != actor->sGridNo ||
            adjusted != recipient->sGridNo)
            continue;
        const int8_t slot = receiving_slot(recipient, object, count);
        if (slot == NO_SLOT)
            continue;
        const TacticalInventoryGive candidate{recipient, recipient->uiUniqueSoldierIdValue, actor->sGridNo,
            recipient->sGridNo, actor->pathing.bLevel, slot, TacticalInventoryCanPassItem(actor, recipient)};
        if (candidate.ready)
            return candidate;
        if (!unavailable.recipient)
            unavailable = candidate;
    }
    return unavailable;
}

bool ja2_tactical_give_item(SOLDIERTYPE *actor, const TacticalInventorySelection &item, const TacticalInventoryGive &give)
{
    if (!(give == ja2_tactical_give_quote(actor, item)))
        return false;
    const bool held = gpItemPointer != nullptr;
    if (!held && !TacticalInventoryTake(actor, item.slot))
        return false;
    if (TacticalInventoryPassHeldItem(actor, give.recipient, give.destination))
        return true;
    if (!held)
        CancelItemPointer();
    return false;
}

TacticalInventoryAttach ja2_tactical_attach_quote(SOLDIERTYPE *actor, TacticalInventorySelection preferred)
{
    if (!actor || !gpItemPointer || gpItemPointerSoldier != actor || !gpItemPointer->exists())
        return {};
    std::array<int, NUM_INV_SLOTS + 3> order{};
    int count = 0;
    const auto push_slot = [&](int slot) {
        if (slot < 0 || slot >= NUM_INV_SLOTS)
            return;
        for (int i = 0; i < count; ++i)
            if (order[i] == slot)
                return;
        order[count++] = slot;
    };
    if (preferred.entry)
        push_slot(preferred.slot);
    push_slot(HANDPOS);
    push_slot(SECONDHANDPOS);
    for (int slot = 0; slot < NUM_INV_SLOTS; ++slot)
        push_slot(slot);

    const bool inseparable = Item[gpItemPointer->usItem].inseparable == 1;
    TacticalInventoryAttach unavailable{};
    for (int i = 0; i < count; ++i) {
        const int slot = order[i];
        if (!ja2_tactical_slot_accessible(actor, static_cast<int8_t>(slot)))
            continue;
        OBJECTTYPE *host = &actor->inv[slot];
        if (!host->exists() || !ValidAttachment(gpItemPointer->usItem, host))
            continue;
        int ap = AttachmentAPCost(gpItemPointer->usItem, host, actor);
        ap = (ap * (100 + actor->GetBackgroundValue(BG_INVENTORY))) / 100;
        const bool ready = inseparable || EnoughPoints(actor, static_cast<INT16>(ap), 0, FALSE) != 0;
        const TacticalInventoryAttach candidate{true, ready, inseparable, slot, ap, host->usItem};
        if (preferred.entry && slot == preferred.slot)
            return candidate;
        if (ready)
            return candidate;
        if (!unavailable.valid)
            unavailable = candidate;
    }
    return unavailable;
}

bool ja2_tactical_attach_held(SOLDIERTYPE *actor, TacticalInventorySelection preferred)
{
    const auto quote = ja2_tactical_attach_quote(actor, preferred);
    if (!quote.valid || !quote.ready)
        return false;
    if (quote.inseparable) {
        TacticalInventoryShowDetails(actor, static_cast<int8_t>(quote.slot));
        return true;
    }
    if (!actor->inv[quote.slot].AttachObject(actor, gpItemPointer, TRUE, 0))
        return false;
    DeductPoints(actor, static_cast<INT16>(quote.ap), 0);
    if (!gpItemPointer || !gpItemPointer->exists())
        EndItemPointer();
    DirtyMercPanelInterface(actor, DIRTYLEVEL2);
    return true;
}
