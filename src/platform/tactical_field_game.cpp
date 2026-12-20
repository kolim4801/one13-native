// JA2 native port: use original tactical door, wire-fence, pickup and climb actions.
#include "tactical_field_game.h"
#include "hud_log_game.h"
#include "tactical_aid_game.h"
#include "tactical_equipment_game.h"
#include "tactical_inventory_game.h"

#include "sgp.h"
#include "Animation Control.h"
#include "GameSettings.h"
#include "Handle Items.h"
#include "Handle UI.h"
#include "Interactive Tiles.h"
#include "Interface.h"
#include "Interface Panels.h"
#include "Isometric Utils.h"
#include "Items.h"
#include "Keys.h"
#include "LOS.h"
#include "NPC.h"
#include "Overhead.h"
#include "PATHAI.H"
#include "Points.h"
#include "Soldier Control.h"
#include "Soldier Find.h"
#include "Soldier Functions.h"
#include "Soldier macros.h"
#include "Structure Wrap.h"
#include "Vehicles.h"
#include "World Items.h"
#include "connect.h"
#include "opplist.h"
#include "structure.h"
#include "strategicmap.h"
#include "worlddef.h"
#include "worldman.h"

#include <algorithm>

extern STRUCTURE *FindCuttableWireFenceAtGridNo(INT32 grid);
extern bool RoofClimbBlockedByBackpack(SOLDIERTYPE *actor);
extern INT16 GetAPsForRoofClimbTurn(SOLDIERTYPE *actor, UINT8 direction, bool down);

namespace {
struct Choice {
    TacticalField view;
    STRUCTURE *structure = nullptr;
    UINT8 direction = 0;
    INT8 source = NO_SLOT;
    TacticalHandMove move{};
    INT32 first_item = -1;
};

uint32_t loaded_sector()
{
    return (uint32_t(gWorldSectorX) << 16) | (uint32_t(gWorldSectorY) << 8) | uint32_t(gbWorldSectorZ);
}

bool known(SOLDIERTYPE *actor, INT32 grid, const STRUCTURE *structure)
{
    if (!actor || !structure || TileIsOutOfBounds(grid) || !GridNoOnScreen(grid))
        return false;
    const unsigned level = actor->pathing.bLevel;
    if (level != gsInterfaceLevel || (structure->sCubeOffset > 0) != (level > 0))
        return false;
    if (structure->fFlags & STRUCTURE_ANYDOOR)
        return IsDoorVisibleAtGridNo(grid);
    if (level)
        return gpWorldLevelData[grid].uiFlags & MAPELEMENT_REVEALED_ROOF;
    if ((structure->fFlags & STRUCTURE_HIDDEN) && !(gpWorldLevelData[grid].uiFlags & MAPELEMENT_REVEALED))
        return false;
    return !IsRoofVisible(grid) && ((gpWorldLevelData[grid].uiFlags & MAPELEMENT_REVEALED) ||
        SoldierTo3DLocationLineOfSightTest(actor, grid, level, 0, TRUE, CALC_FROM_ALL_DIRS) > 0);
}

bool may_interact(const SOLDIERTYPE *actor)
{
    return actor->aiData.ubPendingAction == NO_PENDING_ACTION && actor->ubServicePartner == NOBODY &&
        actor->ubServiceCount == 0 && !gTacticalStatus.fAutoBandageMode &&
        !(gAnimControl[actor->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE | ANIM_FIRE));
}

bool enough_inventory_ap(const SOLDIERTYPE *actor, const TacticalHandMove &move)
{
    return move.ap == 0 || actor->bActionPoints >= move.ap;
}

bool cutter_present(SOLDIERTYPE *actor)
{
    for (size_t slot = 0; slot < actor->inv.size(); ++slot) {
        auto &item = actor->inv[slot];
        if (item.exists() && Item[item.usItem].wirecutters)
            return true;
    }
    return false;
}

void find_cutter(Choice &choice, SOLDIERTYPE *actor, Ja2FieldFacts &facts, INT16 action_ap)
{
    UINT16 best_ap = 0;
    for (INT8 slot = HANDPOS; slot < NUM_INV_SLOTS; ++slot) {
        auto &object = actor->inv[slot];
        if (!object.exists() || !Item[object.usItem].wirecutters || object[0]->data.objectStatus < USABLE)
            continue;
        const auto move = ja2_tactical_hand_move(actor, slot);
        if (!move.possible)
            continue;
        facts.has_tool = true;
        if (!enough_inventory_ap(actor, move) ||
            !EnoughPoints(actor, action_ap + move.ap, APBPConstants[BP_USEWIRECUTTERS], FALSE))
            continue;

        if (choice.source == NO_SLOT || move.ap < best_ap) {
            best_ap = move.ap;
            choice.source = slot;
            choice.move = move;
        }
    }
    facts.enough_ap = choice.source != NO_SLOT;
    choice.view.ap = action_ap + best_ap;
}

Choice inspect(SOLDIERTYPE *actor, bool can_act, INT32 grid, STRUCTURE *structure)
{
    Choice choice;
    if (!known(actor, grid, structure))
        return choice;

    const bool door = (structure->fFlags & STRUCTURE_ANYDOOR) != 0;
    const bool openable = door || ((structure->fFlags & STRUCTURE_OPENABLE) && !(structure->fFlags & STRUCTURE_SWITCH));
    if (!openable && FindCuttableWireFenceAtGridNo(grid) != structure)
        return choice;
    const STRUCTURE *base = FindBaseStructure(structure);
    if (!base)
        return choice;
    const DOOR *lock = openable ? FindDoorInfoAtGridNo(base->sGridNo) : nullptr;
    const DOOR_STATUS *door_status = door ? GetDoorStatus(base->sGridNo) : nullptr;
    Ja2FieldAction action = JA2_FIELD_CUT_FENCE;
    if (openable) {
        const bool open = structure->fFlags & STRUCTURE_OPEN;
        if (door)
            action = open ? JA2_FIELD_CLOSE_DOOR :
                lock && lock->bPerceivedLocked == DOOR_PERCEIVED_LOCKED ? JA2_FIELD_LOCKED_DOOR : JA2_FIELD_OPEN_DOOR;
        else
            action = open ? JA2_FIELD_CLOSE_CONTAINER : JA2_FIELD_OPEN_CONTAINER;
    }
    choice.structure = structure;
    choice.view.identity = {grid, loaded_sector(), actor->ubID, structure->usStructureID,
        static_cast<unsigned>(actor->pathing.bLevel), action, actor->sGridNo, 0, actor->uiUniqueSoldierIdValue};

    const bool is_busy = door_status && (door_status->ubFlags & DOOR_BUSY);
    bool permitted = can_act && may_interact(actor) && !is_busy;
    if (openable && UsingNewInventorySystem() && (gTacticalStatus.uiFlags & INCOMBAT) && actor->flags.ZipperFlag)
        permitted = false;
    if (!openable && (AM_AN_EPC(actor) || !IsValidStance(actor, ANIM_CROUCH) ||
        WhoIsThere2(grid, actor->pathing.bLevel) != NOBODY ||
        FindWorldItemForTripwireInGridNo(grid, actor->pathing.bLevel, TRUE) != -1))
        permitted = false;

    const INT32 action_grid = permitted && PythSpacesAway(actor->sGridNo, grid) <= 2 ?
        FindAdjacentGridEx(actor, grid, &choice.direction, nullptr, !openable, openable) : NOWHERE;
    const bool adjacent = action_grid == actor->sGridNo;
    const bool plausible_approach = PythSpacesAway(actor->sGridNo, grid) > 2;
    Ja2FieldFacts facts{action, true, permitted, adjacent || plausible_approach || !TileIsOutOfBounds(action_grid),
        adjacent, true, true, openable || cutter_present(actor)};
    if (openable) {
        // For a closed object with a lock record, the native handler either opens
        // the unlocked object without a charge or waits for the lock menu action.
        const bool native_lock = lock && !(structure->fFlags & STRUCTURE_OPEN);
        choice.view.ap = native_lock ? 0 : GetAPsToOpenDoor(actor);
        facts.enough_ap = native_lock || EnoughPoints(actor, choice.view.ap, APBPConstants[BP_OPEN_DOOR], FALSE);
    } else if (facts.adjacent && facts.tool_present) {
        facts.has_tool = false;
        find_cutter(choice, actor, facts, GetAPsToCutFence(actor));
    }
    choice.view.status = ja2_field_status(facts);
    return choice;
}

bool pickup_action(Ja2FieldAction action)
{
    return action == JA2_FIELD_PICK_UP || action == JA2_FIELD_PICK_FROM_PILE;
}

bool climb_action(Ja2FieldAction action)
{
    return action == JA2_FIELD_CLIMB_UP || action == JA2_FIELD_CLIMB_DOWN;
}

bool vault_action(Ja2FieldAction action)
{
    return action >= JA2_FIELD_VAULT_FENCE && action <= JA2_FIELD_BREAK_WINDOW;
}

bool player_field(SOLDIERTYPE *actor, INT32 grid)
{
    return actor && actor->pathing.bLevel == gsInterfaceLevel && !TileIsOutOfBounds(grid) && GridNoOnScreen(grid);
}

bool can_start_talk(SOLDIERTYPE *actor, bool can_act)
{
    return actor && !AM_AN_EPC(actor) && can_act && may_interact(actor) &&
        EnoughPoints(actor, APBPConstants[AP_TALK], 0, FALSE) &&
        (gCurrentUIMode == IDLE_MODE || gCurrentUIMode == MOVE_MODE);
}

bool can_talk_to(SOLDIERTYPE *actor, SOLDIERTYPE *target)
{
    // Ambient civilians use the standard talk cursor.
    return target && target->ubProfile != NO_PROFILE && target->bTeam != gbPlayerNum && target->bInSector &&
        target->bVisible != -1 && !(target->flags.uiStatusFlags & (SOLDIER_PASSENGER | SOLDIER_DRIVER)) &&
        target->pathing.bLevel == actor->pathing.bLevel && !TileIsOutOfBounds(target->sGridNo) &&
        GetRangeFromGridNoDiff(actor->sGridNo, target->sGridNo) <= NPC_TALK_RADIUS &&
        IsValidTalkableNPC(target->ubID, FALSE, FALSE, TRUE) && TacticalTalkHasLineOfSight(actor, target);
}

TacticalField talk_view(SOLDIERTYPE *actor, SOLDIERTYPE *target)
{
    const uint64_t participants = (uint64_t(actor->uiUniqueSoldierIdValue) << 32) | target->uiUniqueSoldierIdValue;
    const Ja2FieldIdentity identity{target->sGridNo, loaded_sector(), actor->ubID, target->ubID,
        static_cast<unsigned>(actor->pathing.bLevel), JA2_FIELD_TALK, actor->sGridNo, 0, participants};
    return {identity, JA2_FIELD_READY, APBPConstants[AP_TALK]};
}

TacticalField nearest_talk(SOLDIERTYPE *actor, bool can_act)
{
    if (!can_start_talk(actor, can_act))
        return {};

    INT16 actor_x, actor_y;
    ConvertGridNoToXY(actor->sGridNo, &actor_x, &actor_y);
    SOLDIERTYPE *nearest = nullptr;
    // Rank eligible speakers by actual distance, including ties within the native whole-tile range.
    int closest = (NPC_TALK_RADIUS + 1) * (NPC_TALK_RADIUS + 1);
    for (UINT32 slot = 0; slot < guiNumMercSlots; ++slot) {
        auto *target = MercSlots[slot];
        if (!target || target == actor || TileIsOutOfBounds(target->sGridNo))
            continue;
        INT16 x, y;
        ConvertGridNoToXY(target->sGridNo, &x, &y);
        const int dx = x - actor_x, dy = y - actor_y;
        const int distance = dx * dx + dy * dy;
        if (distance > closest || (distance == closest && (!nearest || target->ubID >= nearest->ubID)) ||
            !can_talk_to(actor, target))
            continue;
        nearest = target;
        closest = distance;
    }
    return nearest ? talk_view(actor, nearest) : TacticalField{};
}

Choice pickup(SOLDIERTYPE *actor, bool can_act, INT32 grid, INT8 item_height)
{
    Choice choice;
    if (!player_field(actor, grid) || (gTacticalStatus.uiFlags & SHOW_ALL_ITEMS) ||
        (!actor->pathing.bLevel && IsRoofVisible(grid)))
        return choice;

    ITEM_POOL *pool = nullptr;
    if (!GetItemPool(grid, &pool, actor->pathing.bLevel) || !ITEMPOOL_VISIBLE(pool))
        return choice;

    unsigned count = 0;
    uint64_t contents = 0;
    for (auto *entry = pool; entry; entry = entry->pNext) {
        const auto index = entry->iItemIndex;
        if (index < 0 || static_cast<unsigned>(index) >= guiNumWorldItems ||
            !ItemPoolOKForDisplay(entry, item_height))
            continue;
        auto &item = gWorldItems[index];
        if (!item.fExists || !item.object.exists())
            continue;
        if (!count)
            choice.first_item = index;
        ++count;
        contents = ja2_field_add_item(contents, index, item.object.usItem, item.object.ubNumberOfObjects);
    }

    const auto action = ja2_field_pickup_action(count);
    if (action == JA2_FIELD_NONE)
        return choice;

    const bool may_pick_up = can_act && may_interact(actor) && !AM_AN_EPC(actor) &&
        !(gpWorldLevelData[grid].uiFlags & MAPELEMENT_PLAYER_MINE_PRESENT);
    const INT32 access_grid = AdjustGridNoForItemPlacement(actor, grid);
    const bool adjacent = access_grid == actor->sGridNo;
    choice.view.ap = GetAPsToPickupItem(actor, grid);
    const bool can_reach = !TileIsOutOfBounds(access_grid) && (adjacent || choice.view.ap > 0) &&
        (adjacent || !(UsingNewInventorySystem() && (gTacticalStatus.uiFlags & INCOMBAT) && actor->flags.ZipperFlag));
    const bool enough = EnoughPoints(actor, choice.view.ap, 0, FALSE);
    choice.view.identity = {grid, loaded_sector(), actor->ubID, 0, static_cast<unsigned>(actor->pathing.bLevel),
        action, actor->sGridNo, item_height, contents};
    choice.view.status = ja2_field_status({action, true, may_pick_up, can_reach, adjacent, true, enough, false});
    return choice;
}

Choice climb(SOLDIERTYPE *actor, bool can_act, INT32 mouse_grid)
{
    Choice choice;
    if (gsCurInterfacePanel == SM_PANEL || !player_field(actor, mouse_grid))
        return choice;

    const bool down = actor->pathing.bLevel > 0;
    INT8 direction = 0;
    const bool found = down ? FindLowerLevel(actor, actor->sGridNo, actor->ubDirection, &direction) :
        FindHeigherLevel(actor, actor->sGridNo, actor->ubDirection, &direction);
    const auto action = ja2_field_climb_action(actor->pathing.bLevel, found);
    if (action == JA2_FIELD_NONE)
        return choice;

    const INT32 destination = NewGridNo(actor->sGridNo, DirectionInc(direction));
    if (TileIsOutOfBounds(destination) || !GridNoOnScreen(destination) ||
        (mouse_grid != actor->sGridNo && mouse_grid != destination))
        return choice;

    const UINT8 occupant = WhoIsThere2(destination, down ? 0 : 1);
    const bool can_reach = occupant == NOBODY || occupant == actor->ubID;
    const bool backpack_blocked = !down && !is_client && RoofClimbBlockedByBackpack(actor);
    const bool may_climb = can_act && may_interact(actor) &&
        IsAnimationValidForBodyType(actor, down ? JUMPDOWNWALL : CLIMBUPROOF) &&
        (down || !is_client);
    const int native_gate = GetAPsToClimbRoof(actor, down);
    // The descent starts JUMPDOWNWALL, which charges jump-wall AP in the native animation.
    const int climb_ap = down ? GetAPsToJumpWall(actor, TRUE) : native_gate;
    choice.view.ap = climb_ap + GetAPsForRoofClimbTurn(actor, direction, down);
    const bool enough = EnoughPoints(actor, std::max(native_gate, choice.view.ap), 0, FALSE);
    choice.view.identity = {destination, loaded_sector(), actor->ubID, 0, static_cast<unsigned>(actor->pathing.bLevel),
        action, actor->sGridNo, 0, 0};
    choice.view.status = may_climb && can_reach && backpack_blocked ? JA2_FIELD_BACKPACK :
        ja2_field_status({action, true, may_climb, can_reach, true, true, enough, false});
    return choice;
}

Choice vault(SOLDIERTYPE *actor, bool can_act, INT32 mouse_grid, Ja2FieldAction action)
{
    Choice choice;
    const bool wall = action == JA2_FIELD_CLIMB_WALL;
    if (!actor || actor->pathing.bLevel)
        return choice;
    const bool automatic_wall = wall && mouse_grid == NOWHERE;
    if (!player_field(actor, automatic_wall ? actor->sGridNo : mouse_grid))
        return choice;
    const bool fence = action == JA2_FIELD_VAULT_FENCE;
    if ((!automatic_wall && SpacesAway(actor->sGridNo, mouse_grid) > 2) ||
        (gsCurInterfacePanel == SM_PANEL && (fence || wall)) ||
        (wall && !gGameExternalOptions.fCanClimbOnWalls) ||
        (!fence && !wall && !gGameExternalOptions.fCanJumpThroughWindows))
        return choice;

    const INT32 origin = actor->sGridNo;
    const INT8 facing = actor->ubDirection;
    const INT8 path_direction = actor->pathing.usPathIndex < actor->pathing.usPathDataSize
        ? actor->pathing.usPathingData[actor->pathing.usPathIndex] : facing;
    INT8 direction = 0;
    const auto find = fence ? FindFenceJumpDirection : wall ? FindWallJumpDirection : FindWindowJumpDirection;
    if (!find(actor, origin, wall ? facing : path_direction, &direction))
        return choice;

    const int step = DirectionInc(direction);
    const INT32 next = NewGridNo(origin, step);
    const INT32 landing = fence ? NewGridNo(next, step) : next;
    const INT32 edge = fence || wall || direction == NORTH || direction == WEST ? next : origin;
    if (automatic_wall)
        mouse_grid = edge;
    if (TileIsOutOfBounds(landing) || (mouse_grid != edge && mouse_grid != landing))
        return choice;
    const auto *structure = FindStructure(edge, fence || wall ? STRUCTURE_ANYFENCE : STRUCTURE_WALLNWINDOW);
    if (!known(actor, edge, structure)) return choice;
    if (!fence && !wall)
        action = IsJumpableWindowPresentAtGridNo(edge, direction, FALSE) ? JA2_FIELD_VAULT_WINDOW : JA2_FIELD_BREAK_WINDOW;

    const bool backpack = UsingNewInventorySystem() && FindBackpackOnSoldier(actor) != ITEM_NOT_FOUND;
    choice.view.ap = fence ? GetAPsToJumpFence(actor, backpack) :
        wall ? GetAPsToJumpWall(actor, FALSE) : GetAPsToJumpThroughWindows(actor, backpack);
    const int bp = fence ? GetBPsToJumpFence(actor, backpack) :
        wall ? GetBPsToJumpWall(actor, FALSE) : GetBPsToJumpThroughWindows(actor, backpack);
    const int gate_ap = wall ? std::max<int>(choice.view.ap, GetAPsToClimbRoof(actor, FALSE)) : choice.view.ap;
    const auto animation = fence ? HOPFENCE : wall ? JUMPUPWALL : JUMPWINDOWS;
    const bool can_move = can_act && may_interact(actor) &&
        !(gAnimControl[actor->usAnimState].uiFlags & ANIM_NONINTERRUPT) &&
        IsAnimationValidForBodyType(actor, animation);
    const UINT8 upper_occupant = wall ? WhoIsThere2(next, 1) : NOBODY;
    const bool reachable = upper_occupant == NOBODY || upper_occupant == actor->ubID;
    choice.view.identity = {mouse_grid, loaded_sector(), actor->ubID, structure->usStructureID, 0,
        action, origin, direction, static_cast<uint64_t>(landing)};
    const bool backpack_blocked = wall && can_move && reachable && RoofClimbBlockedByBackpack(actor);
    const bool enough = !backpack_blocked && EnoughPoints(actor, gate_ap, bp, FALSE) != 0;
    choice.view.status = ja2_field_vault_status(
        {action, true, can_move, reachable, true, true, enough, false}, backpack_blocked);
    return choice;
}

TacticalField board_vehicle(SOLDIERTYPE *actor, bool can_act, SOLDIERTYPE *vehicle)
{
    if (!can_act || !vehicle || !(vehicle->flags.uiStatusFlags & SOLDIER_VEHICLE) ||
        !player_field(actor, vehicle->sGridNo) || GetRangeFromGridNoDiff(actor->sGridNo, vehicle->sGridNo) > 3)
        return {};
    const auto ap = TacticalVehicleEntryAP(actor, vehicle);
    if (ap < 0 || !EnoughPoints(actor, ap, 0, FALSE))
        return {};
    const uint64_t participants = (uint64_t(actor->uiUniqueSoldierIdValue) << 32) | vehicle->uiUniqueSoldierIdValue;
    return {{vehicle->sGridNo, loaded_sector(), actor->ubID, vehicle->ubID, static_cast<unsigned>(actor->pathing.bLevel),
        JA2_FIELD_ENTER_VEHICLE, actor->sGridNo, 0, participants}, JA2_FIELD_READY, ap};
}

TacticalField leave_vehicle(SOLDIERTYPE *actor, bool can_act)
{
    const auto ap = can_act ? TacticalVehicleExitAP(actor) : -1;
    if (ap < 0)
        return {};
    const auto *vehicle = GetVehicleSoldierPointerFromPassenger(actor);
    const uint64_t participants = (uint64_t(actor->uiUniqueSoldierIdValue) << 32) | vehicle->uiUniqueSoldierIdValue;
    return {{vehicle->sGridNo, loaded_sector(), actor->ubID, vehicle->ubID, static_cast<unsigned>(actor->pathing.bLevel),
        JA2_FIELD_EXIT_VEHICLE, actor->sGridNo, 0, participants}, JA2_FIELD_READY, ap};
}

TacticalField first_aid(SOLDIERTYPE *actor, SOLDIERTYPE *patient)
{
    if (!ja2_tactical_aid_bleeding(actor, patient) ||
        ja2_hud_log_has_ready_aid(patient->ubID, patient->uiUniqueSoldierIdValue))
        return {};
    const auto aid = ja2_tactical_aid(actor, patient, true);
    if (aid.status != JA2_AID_READY)
        return {};
    const auto action = actor == patient ? JA2_FIELD_FIRST_AID : JA2_FIELD_AID_ALLY;
    const uint64_t participants = (uint64_t(actor->uiUniqueSoldierIdValue) << 32) | patient->uiUniqueSoldierIdValue;
    return {{patient->sGridNo, loaded_sector(), actor->ubID, patient->ubID, static_cast<unsigned>(actor->pathing.bLevel),
        action, actor->sGridNo, 0, participants}, JA2_FIELD_READY, aid.ap};
}

TacticalField nearby_first_aid(SOLDIERTYPE *actor)
{
    if (!ja2_tactical_aid_has_kit(actor))
        return {};
    const auto self = first_aid(actor, actor);
    if (self.status == JA2_FIELD_READY)
        return self;
    TacticalField best;
    int bleeding = 0;
    for (unsigned direction = 0; direction < 8; ++direction) {
        const auto grid = NewGridNo(actor->sGridNo, DirectionInc(direction));
        if (grid == actor->sGridNo || TileIsOutOfBounds(grid))
            continue;
        const auto id = WhoIsThere2(grid, actor->pathing.bLevel);
        if (id == NOBODY || id >= TOTAL_SOLDIERS || id == actor->ubID)
            continue;
        auto *patient = MercPtrs[id];
        if (!patient || patient->bBleeding <= 0 || patient->bBleeding < bleeding ||
            (patient->bBleeding == bleeding && id >= best.identity.structure))
            continue;
        const auto aid = first_aid(actor, patient);
        if (aid.status == JA2_FIELD_READY) {
            bleeding = patient->bBleeding;
            best = aid;
        }
    }
    return best;
}

Choice resolve(SOLDIERTYPE *actor, bool can_act, const Ja2FieldIdentity &identity)
{
    if (!actor || actor->ubID != identity.actor || loaded_sector() != identity.sector ||
        TileIsOutOfBounds(identity.grid))
        return {};
    if (pickup_action(identity.action))
        return pickup(actor, can_act, identity.grid, identity.item_height);
    if (climb_action(identity.action))
        return climb(actor, can_act, identity.grid);
    if (vault_action(identity.action))
        return vault(actor, can_act, identity.grid, identity.action);
    if (identity.action == JA2_FIELD_TALK) {
        auto *target = identity.structure < TOTAL_SOLDIERS ? MercPtrs[identity.structure] : nullptr;
        return can_start_talk(actor, can_act) && can_talk_to(actor, target)
            ? Choice{talk_view(actor, target)} : Choice{};
    }
    if (identity.action == JA2_FIELD_ENTER_VEHICLE && identity.structure < TOTAL_SOLDIERS)
        return Choice{board_vehicle(actor, can_act, MercPtrs[identity.structure])};
    if (identity.action == JA2_FIELD_EXIT_VEHICLE)
        return Choice{leave_vehicle(actor, can_act)};
    if (identity.action == JA2_FIELD_FIRST_AID || identity.action == JA2_FIELD_AID_ALLY ||
        identity.action == JA2_FIELD_DRINK) {
        const auto view = ja2_tactical_field_context(actor, can_act, {});
        return ja2_field_same(&view.identity, &identity) ? Choice{view} : Choice{};
    }
    return inspect(actor, can_act, identity.grid, FindStructureByID(identity.grid, identity.structure));
}

bool cut_fence(SOLDIERTYPE *actor, const Choice &choice)
{
    ja2_tactical_change_hand(actor, choice.source, choice.move);
    const auto &target = choice.view.identity;
    if (HandleItem(actor, target.grid, target.level, actor->inv[HANDPOS].usItem, TRUE) != ITEM_HANDLE_OK) {
        ja2_tactical_change_hand(actor, choice.source, choice.move, true);
        return false;
    }
    ja2_tactical_finish_hand_move(actor, choice.source, choice.move);
    DirtyMercPanelInterface(actor, DIRTYLEVEL2);
    return true;
}

TacticalField traversal(SOLDIERTYPE *actor, bool can_act, int32_t grid)
{
    for (auto action : {JA2_FIELD_VAULT_WINDOW, JA2_FIELD_VAULT_FENCE, JA2_FIELD_CLIMB_WALL}) {
        const auto crossing = vault(actor, can_act, grid, action).view;
        if (crossing.status != JA2_FIELD_HIDDEN) return crossing;
    }
    const auto crossing_climb = climb(actor, can_act, grid).view;
    if (crossing_climb.status != JA2_FIELD_HIDDEN) return crossing_climb;
    return {};
}

Choice field_object(SOLDIERTYPE *actor, bool can_act, INT32 grid)
{
    if (!player_field(actor, grid) || PythSpacesAway(actor->sGridNo, grid) > 2)
        return {};
    const UINT32 flags = STRUCTURE_OPENABLE | STRUCTURE_ANYDOOR | STRUCTURE_WIREFENCE;
    for (auto *structure = FindStructure(grid, flags); structure; structure = FindNextStructure(structure, flags)) {
        const auto choice = inspect(actor, can_act, grid, structure);
        if (choice.view.status == JA2_FIELD_READY)
            return choice;
    }
    const unsigned occupant = WhoIsThere2(grid, actor->pathing.bLevel);
    if (occupant != NOBODY && occupant < TOTAL_SOLDIERS) {
        const auto vehicle = board_vehicle(actor, can_act, MercPtrs[occupant]);
        if (vehicle.status == JA2_FIELD_READY)
            return Choice{vehicle};
    }
    if (AdjustGridNoForItemPlacement(actor, grid) != actor->sGridNo)
        return {};
    INT8 item_height = 0;
    if (auto *surface = FindStructure(grid, STRUCTURE_HASITEMONTOP))
        item_height = GetZLevelOfItemPoolGivenStructure(grid, actor->pathing.bLevel, surface);
    auto items = pickup(actor, can_act, grid, item_height);
    if (items.view.status == JA2_FIELD_HIDDEN && item_height)
        items = pickup(actor, can_act, grid, 0);
    return items.view.status == JA2_FIELD_READY ? items : Choice{};
}
} // namespace

TacticalField ja2_tactical_field_hover(SOLDIERTYPE *actor, bool can_act)
{
    INT32 grid = NOWHERE;
    if (!GetMouseMapPos(&grid) || TileIsOutOfBounds(grid))
        return {};
    return traversal(actor, can_act, grid);
}

TacticalField ja2_tactical_field_traversal(SOLDIERTYPE *actor, bool can_act, int32_t grid)
{
    return traversal(actor, can_act, grid);
}

TacticalField ja2_tactical_field_nearest_talk(SOLDIERTYPE *actor, bool can_act)
{
    return nearest_talk(actor, can_act);
}

TacticalField ja2_tactical_field_talk_at(SOLDIERTYPE *actor, bool can_act, int32_t grid, int x, int y)
{
    if (!can_start_talk(actor, can_act) || actor->pathing.bLevel != gsInterfaceLevel)
        return {};
    UINT16 id = NOBODY;
    UINT32 flags = 0;
    if (!FindSoldierAtPoint(grid, &id, &flags, FINDSOLDIERSAMELEVEL(gsInterfaceLevel), x, y) || id >= TOTAL_SOLDIERS)
        return {};
    auto *target = MercPtrs[id];
    return can_talk_to(actor, target) ? talk_view(actor, target) : TacticalField{};
}

TacticalField ja2_tactical_field_context_at(SOLDIERTYPE *actor, bool can_act, int32_t grid)
{
    return field_object(actor, can_act, grid).view;
}

TacticalField ja2_tactical_field_context(SOLDIERTYPE *actor, bool can_act, const Ja2FieldIdentity &preferred)
{
    if (actor && (actor->flags.uiStatusFlags & (SOLDIER_PASSENGER | SOLDIER_DRIVER)))
        return leave_vehicle(actor, can_act);
    if (preferred.action == JA2_FIELD_TALK) {
        const auto chosen = resolve(actor, can_act, preferred).view;
        if (chosen.status == JA2_FIELD_READY && ja2_field_same(&chosen.identity, &preferred))
            return chosen;
    }
    const auto conversation = nearest_talk(actor, can_act);
    if (conversation.status == JA2_FIELD_READY)
        return conversation;
    if (!actor || !can_act || !may_interact(actor) ||
        (gCurrentUIMode != IDLE_MODE && gCurrentUIMode != MOVE_MODE))
        return {};
    if (preferred.action != JA2_FIELD_NONE && preferred.action != JA2_FIELD_TALK && preferred.action != JA2_FIELD_FIRST_AID &&
        preferred.action != JA2_FIELD_AID_ALLY && preferred.action != JA2_FIELD_DRINK) {
        const auto chosen = resolve(actor, can_act, preferred).view;
        if (chosen.status == JA2_FIELD_READY && ja2_field_same(&chosen.identity, &preferred))
            return chosen;
    }

    const auto facing = actor->ubDirection;
    const auto origin = actor->sGridNo;
    const auto aid = nearby_first_aid(actor);
    if (aid.status == JA2_FIELD_READY)
        return aid;
    if (actor->bBreath < 50) {
        const auto drink = ja2_tactical_equipment(actor, JA2_TACTICAL_DRINK);
        if (drink.status == JA2_GEAR_READY)
            return {{origin, loaded_sector(), actor->ubID, drink.item, static_cast<unsigned>(actor->pathing.bLevel),
                JA2_FIELD_DRINK, origin, 0, actor->uiUniqueSoldierIdValue}, JA2_FIELD_READY, drink.ap};
    }
    const auto ahead = field_object(actor, can_act, NewGridNo(origin, DirectionInc(facing)));
    if (ahead.view.status == JA2_FIELD_READY)
        return ahead.view;
    const auto roof = climb(actor, can_act, origin).view;
    if (roof.status == JA2_FIELD_READY)
        return roof;
    const auto wall = vault(actor, can_act, NOWHERE, JA2_FIELD_CLIMB_WALL).view;
    if (wall.status == JA2_FIELD_READY)
        return wall;
    const auto here = field_object(actor, can_act, origin).view;
    if (here.status == JA2_FIELD_READY)
        return here;
    for (unsigned offset : {1u, 7u, 2u, 6u, 3u, 5u, 4u}) {
        const auto object = field_object(actor, can_act, NewGridNo(origin, DirectionInc((facing + offset) % 8))).view;
        if (object.status == JA2_FIELD_READY)
            return object;
    }
    return {};
}

TacticalField ja2_tactical_field_inspect(SOLDIERTYPE *actor, bool can_act, const Ja2FieldIdentity &identity)
{
    return resolve(actor, can_act, identity).view;
}

bool ja2_tactical_field_use(SOLDIERTYPE *actor, const Ja2FieldIdentity &identity)
{
    const auto choice = resolve(actor, true, identity);
    if (choice.view.status != JA2_FIELD_READY || !ja2_field_same(&choice.view.identity, &identity))
        return false;
    if (identity.action == JA2_FIELD_TALK) {
        PauseRT(FALSE);
        if (HandleTalkToSoldier(identity.structure, identity.grid))
            guiPendingOverrideEvent = TA_TALKINGMENU;
        return true;
    }
    if (identity.action == JA2_FIELD_FIRST_AID || identity.action == JA2_FIELD_AID_ALLY)
        return ja2_tactical_start_aid(actor, MercPtrs[identity.structure]);
    if (identity.action == JA2_FIELD_DRINK)
        return ja2_tactical_use_equipment(actor, JA2_TACTICAL_DRINK);
    if (identity.action == JA2_FIELD_ENTER_VEHICLE)
        return RequestTacticalVehicleEntry(actor, MercPtrs[identity.structure], 0);
    if (identity.action == JA2_FIELD_EXIT_VEHICLE)
        return ExitVehicle(actor);
    if (pickup_action(identity.action)) {
        SoldierPickupItem(actor, choice.first_item, identity.grid, identity.item_height);
        if (guiPendingOverrideEvent != G_GETTINGITEM)
            guiPendingOverrideEvent = A_CHANGE_TO_MOVE;
        return true;
    }
    if (identity.action == JA2_FIELD_CLIMB_UP) {
        actor->BeginSoldierClimbUpRoof();
        return true;
    }
    if (identity.action == JA2_FIELD_CLIMB_DOWN) {
        actor->BeginSoldierClimbDownRoof();
        return true;
    }
    if (identity.action == JA2_FIELD_VAULT_FENCE) {
        const auto landing = static_cast<INT32>(identity.contents);
        const auto direction = static_cast<unsigned>(identity.item_height);
        const auto steps = FindBestPath(actor, landing, actor->pathing.bLevel,
            actor->usUIMovementMode, NO_COPYROUTE, 0);
        // A faster route around the fence would turn the requested vault into a move.
        return steps == 2 && guiPathingData[0] == direction && guiPathingData[1] == direction &&
            actor->EVENT_InternalGetNewSoldierPath(landing, actor->usUIMovementMode, FALSE, TRUE);
    }
    if (vault_action(identity.action)) {
        if (identity.action == JA2_FIELD_CLIMB_WALL)
            actor->BeginSoldierClimbWall();
        else
            actor->BeginSoldierClimbWindow();
        return true;
    }
    if (identity.action == JA2_FIELD_CUT_FENCE)
        return cut_fence(actor, choice);
    if (!StartInteractiveObject(identity.grid, identity.structure, actor, choice.direction))
        return false;

    SetUIBusy(actor->ubID);
    return InteractWithInteractiveObject(actor, choice.structure, choice.direction);
}
