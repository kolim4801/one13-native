// JA2 native port: first aid through the normal soldier service animation.
#include "tactical_aid_game.h"
#include "tactical_inventory_game.h"

#include "sgp.h"
#include "Animation Control.h"
#include "GameSettings.h"
#include "input.h"
#include "Handle UI.h"
#include "Interface.h"
#include "Interface Control.h"
#include "Interface Items.h"
#include "Interface Panels.h"
#include "Isometric Utils.h"
#include "Items.h"
#include "english.h"
#include "Map Information.h"
#include "Overhead.h"
#include "Overhead Types.h"
#include "Points.h"
#include "Soldier Control.h"
#include "Soldier Functions.h"
#include "Soldier macros.h"
#include "strategicmap.h"
#include "worldman.h"
#include "worlddef.h"
#include "gamescreen.h"

#include <algorithm>
#include <array>
#include <tuple>

extern UINT32 guiCurrentScreen;
extern BOOLEAN gfInItemPickupMenu;
extern BOOLEAN gfInOpenDoorMenu;

namespace {
struct Choice {
    TacticalAid view{JA2_AID_NO_PATIENT, 0};
    INT8 source = NO_SLOT;
    TacticalHandMove move{};
    UINT8 direction = 0;
};

bool valid_patient(const SOLDIERTYPE *actor, const SOLDIERTYPE *patient)
{
    return actor && patient && patient->bActive && patient->bInSector &&
        patient->bTeam == actor->bTeam && patient->stats.bLife > 0 &&
        !(patient->flags.uiStatusFlags &
          (SOLDIER_DEAD | SOLDIER_OFF_MAP | SOLDIER_VEHICLE | SOLDIER_DRIVER | SOLDIER_PASSENGER | SOLDIER_ROBOT)) &&
        !TileIsOutOfBounds(patient->sGridNo);
}

bool busy(const SOLDIERTYPE *soldier)
{
    return soldier->ubServicePartner != NOBODY || soldier->ubServiceCount != 0 ||
        soldier->aiData.ubPendingAction != NO_PENDING_ACTION ||
        (gAnimControl[soldier->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE));
}

bool is_aid_kit(OBJECTTYPE &object)
{
    if (!object.exists())
        return false;
    const auto &item = Item[object.usItem];
    return item.usItemClass == IC_MEDKIT && (item.firstaidkit || item.medicalkit);
}

Ja2AidFacts aid_facts(SOLDIERTYPE *actor, SOLDIERTYPE *patient, bool actor_ready)
{
    const bool valid = valid_patient(actor, patient);
    const bool both_prone = valid &&
        gAnimControl[actor->usAnimState].ubEndHeight == ANIM_PRONE &&
        gAnimControl[patient->usAnimState].ubEndHeight == ANIM_PRONE;
    return {
        actor_ready && actor && !AM_AN_EPC(actor) && !busy(actor) &&
            (both_prone || IsValidStance(actor, ANIM_CROUCH)) && !gTacticalStatus.fAutoBandageMode,
        valid, valid && patient->bBleeding > 0, valid && busy(patient),
        actor && actor->stats.bMedical > 0, false
    };
}

int aid_start_ap(SOLDIERTYPE *actor, SOLDIERTYPE *patient, int height)
{
    const int base = APBPConstants[AP_START_FIRST_AID];
    if (height == ANIM_STAND)
        return base + GetAPsCrouch(actor, TRUE);
    if (height == ANIM_PRONE && gAnimControl[patient->usAnimState].ubEndHeight != ANIM_PRONE)
        return base + GetAPsProne(actor, TRUE * 2);
    return base;
}

Choice choose_kit(SOLDIERTYPE *actor, Ja2AidFacts facts, Choice choice, int aid_ap, int movement_ap)
{
    facts.immediate = true;
    std::array<Ja2AidKit, NUM_INV_SLOTS> kits{};
    std::array<TacticalHandMove, NUM_INV_SLOTS> moves{};
    for (INT8 slot = 0; slot < NUM_INV_SLOTS; ++slot) {
        OBJECTTYPE *object = &actor->inv[slot];
        if (!is_aid_kit(*object) || TotalPoints(object) <= 0)
            continue;
        const bool held = slot == HANDPOS;
        const auto move = ja2_tactical_hand_move(actor, slot);
        moves[slot] = move;
        const bool enough = (move.ap == 0 || actor->bActionPoints >= move.ap) &&
            EnoughPoints(actor, movement_ap + aid_ap + move.ap, APBPConstants[BP_START_FIRST_AID], FALSE);
        kits[slot] = {bool(Item[object->usItem].firstaidkit), held, true, move.possible, enough, move.ap};
    }
    const auto plan = ja2_tactical_aid_plan(facts, kits.data(), kits.size());
    choice.view = {plan.status, aid_ap};
    if (plan.status == JA2_AID_READY) {
        choice.source = static_cast<INT8>(plan.kit);
        choice.move = moves[plan.kit];
        choice.view.ap += choice.move.ap;
    }
    return choice;
}

Choice choose(SOLDIERTYPE *actor, SOLDIERTYPE *patient, bool actor_ready)
{
    Choice choice;
    auto facts = aid_facts(actor, patient, actor_ready);
    choice.view.status = ja2_tactical_aid_plan(facts, nullptr, 0).status;
    if (choice.view.status != JA2_AID_TOO_FAR)
        return choice;

    INT32 patient_grid = NOWHERE;
    if (actor->pathing.bLevel == patient->pathing.bLevel &&
        PythSpacesAway(actor->sGridNo, patient->sGridNo) <= 1 &&
        WhoIsThere2(patient->sGridNo, patient->pathing.bLevel) == patient->ubID) {
        const INT32 action_grid = FindAdjacentGridEx(actor, patient->sGridNo, &choice.direction, &patient_grid, TRUE, FALSE);
        facts.immediate = action_grid == actor->sGridNo && patient_grid == patient->sGridNo;
    }
    if (!facts.immediate)
        return choice;

    return choose_kit(actor, facts, choice,
        aid_start_ap(actor, patient, gAnimControl[actor->usAnimState].ubEndHeight), 0);
}

bool in_battle_turn()
{
    return (gTacticalStatus.uiFlags & (TURNBASED | INCOMBAT)) == (TURNBASED | INCOMBAT);
}

bool same_sector(const TacticalAidRoute &route)
{
    return gfWorldLoaded && gWorldSectorX == route.x && gWorldSectorY == route.y && gbWorldSectorZ == route.z;
}

bool same_kit(SOLDIERTYPE *actor, const TacticalAidRoute &route)
{
    if (route.kit_slot == NO_SLOT)
        return false;
    auto &kit = actor->inv[route.kit_slot];
    return is_aid_kit(kit) && kit.usItem == route.kit_item &&
        reinterpret_cast<uintptr_t>(kit[0]) == route.kit_object && TotalPoints(&kit) == route.kit_points;
}

struct PendingAid {
    TacticalAidRoute route{};
    bool arrived = false;
};
PendingAid pending;

bool available_for_approach(const SOLDIERTYPE *actor)
{
    return actor && actor->bActive && actor->bInSector && actor->bTeam == gbPlayerNum &&
        actor->stats.bLife >= OKLIFE && !actor->bCollapsed && !actor->bBreathCollapsed &&
        !actor->flags.fMercAsleep && !(actor->flags.uiStatusFlags &
            (SOLDIER_DEAD | SOLDIER_OFF_MAP | SOLDIER_VEHICLE | SOLDIER_DRIVER | SOLDIER_PASSENGER | SOLDIER_ROBOT)) &&
        OK_INTERRUPT_MERC(actor);
}
} // namespace

bool ja2_tactical_aid_bleeding(const SOLDIERTYPE *actor, const SOLDIERTYPE *patient)
{
    return valid_patient(actor, patient) && patient->bBleeding > 0;
}

bool ja2_tactical_aid_has_kit(SOLDIERTYPE *actor)
{
    if (!actor)
        return false;
    for (unsigned slot = 0; slot < actor->inv.size(); ++slot) {
        if (is_aid_kit(actor->inv[slot]))
            return true;
    }
    return false;
}

TacticalAid ja2_tactical_aid(SOLDIERTYPE *actor, SOLDIERTYPE *patient, bool actor_ready)
{
    return choose(actor, patient, actor_ready).view;
}

bool ja2_tactical_start_aid(SOLDIERTYPE *actor, SOLDIERTYPE *patient)
{
    const Choice choice = choose(actor, patient, true);
    if (choice.view.status != JA2_AID_READY)
        return false;

    // The normal hand-change hook cancels services, so equip the kit first.
    ja2_tactical_change_hand(actor, choice.source, choice.move);

    // Same adjacent treatment service as HandleItem. Surgery has its own confirmation.
    const auto surgery_target = gTacticalStatus.ubLastRequesterSurgeryTargetID;
    gTacticalStatus.ubLastRequesterSurgeryTargetID = NOBODY;
    SetUIBusy(actor->ubID);
    actor->EVENT_SoldierBeginFirstAid(patient->sGridNo, choice.direction);
    gTacticalStatus.ubLastRequesterSurgeryTargetID = surgery_target;
    if (actor->ubServicePartner != patient->ubID) {
        ja2_tactical_change_hand(actor, choice.source, choice.move, true);
        UnSetUIBusy(actor->ubID);
        return false;
    }

    ja2_tactical_finish_hand_move(actor, choice.source, choice.move);
    guiPendingOverrideEvent = A_CHANGE_TO_MOVE;
    fCharacterInfoPanelDirty = TRUE;
    gfUIForceReExamineCursorData = TRUE;
    DirtyMercPanelInterface(actor, DIRTYLEVEL2);
    return true;
}

bool TacticalAidRoute::operator==(const TacticalAidRoute &other) const
{
    return std::tie(status, helper, helper_instance, patient, patient_instance, x, y, z, start, target,
                    destination, level, movement_ap, aid_ap, equip_ap, movement, kit_slot, kit_item, kit_object,
                    kit_points, length, in_turn, stealth, reverse, direct, steps) ==
        std::tie(other.status, other.helper, other.helper_instance, other.patient, other.patient_instance,
                 other.x, other.y, other.z, other.start, other.target, other.destination, other.level,
                 other.movement_ap, other.aid_ap, other.equip_ap, other.movement, other.kit_slot, other.kit_item,
                 other.kit_object, other.kit_points, other.length, other.in_turn, other.stealth,
                 other.reverse, other.direct, other.steps);
}

bool ja2_tactical_aid_route_candidate(SOLDIERTYPE *actor, SOLDIERTYPE *patient)
{
    return available_for_approach(actor) && patient && actor != patient &&
        patient->bVisible != -1 && actor->pathing.bLevel == patient->pathing.bLevel &&
        gsInterfaceLevel == actor->pathing.bLevel && GridNoOnVisibleWorldTile(patient->sGridNo) &&
        !(in_battle_turn() && UsingNewInventorySystem() && actor->flags.ZipperFlag);
}

TacticalAidRoute ja2_tactical_aid_route(SOLDIERTYPE *actor, SOLDIERTYPE *patient, bool actor_ready)
{
    TacticalAidRoute route;
    const auto facts = aid_facts(actor, patient, actor_ready);
    route.status = ja2_tactical_aid_plan(facts, nullptr, 0).status;
    if (route.status != JA2_AID_TOO_FAR || !ja2_tactical_aid_route_candidate(actor, patient) ||
        WhoIsThere2(patient->sGridNo, patient->pathing.bLevel) != patient->ubID)
        return route;

    route.helper = actor->ubID;
    route.helper_instance = actor->uiUniqueSoldierIdValue;
    route.patient = patient->ubID;
    route.patient_instance = patient->uiUniqueSoldierIdValue;
    route.x = gWorldSectorX;
    route.y = gWorldSectorY;
    route.z = gbWorldSectorZ;
    route.start = actor->sGridNo;
    route.target = patient->sGridNo;
    route.level = actor->pathing.bLevel;
    route.in_turn = in_battle_turn();
    route.stealth = actor->bStealthMode;
    route.reverse = gUIUseReverse || actor->bReverse;
    route.direct = _KeyDown(SHIFT);
    route.movement = route.in_turn ? actor->usUIMovementMode :
        actor->GetMoveStateBasedOnStance(gAnimControl[actor->usAnimState].ubEndHeight);

    INT32 adjusted = NOWHERE;
    const auto destination = ja2_preview_aid_adjacency(actor, route.target, &adjusted, route.movement);
    if (adjusted != route.target || TileIsOutOfBounds(destination) || destination == route.start ||
        destination == route.target || (route.level == 0 && Water(destination)) || !GridNoOnVisibleWorldTile(destination))
        return route;

    const unsigned limit = std::min<unsigned>(route.steps.size(), MAX_PATH_LIST_SIZE);
    const int movement_ap = ja2_preview_aid_path(actor, destination, route.movement,
        route.steps.data(), limit, &route.length);
    if (movement_ap < 0 || !route.length)
        return route;

    route.destination = destination;
    route.movement_ap = movement_ap;
    route.aid_ap = aid_start_ap(actor, patient, gAnimControl[route.movement].ubEndHeight);
    const auto choice = choose_kit(actor, facts, {}, route.aid_ap, movement_ap);
    route.status = choice.view.status;
    route.equip_ap = choice.move.ap;
    if (route.status == JA2_AID_READY) {
        route.kit_slot = choice.source;
        auto &kit = actor->inv[route.kit_slot];
        route.kit_item = kit.usItem;
        route.kit_object = reinterpret_cast<uintptr_t>(kit[0]);
        route.kit_points = TotalPoints(&kit);
    }
    return route;
}

bool ja2_tactical_aid_route_start(SOLDIERTYPE *actor, const TacticalAidRoute &route)
{
    if (!route.length || route.status != JA2_AID_READY || pending.route.helper_instance ||
        !ja2_commit_aid_path(actor, route))
        return false;
    pending.route = route;
    SetUIBusy(actor->ubID);
    return true;
}

void ja2_tactical_aid_route_cancel()
{
    pending = {};
}

void ja2_tactical_aid_route_replaced(SOLDIERTYPE *actor)
{
    if (pending.route.helper_instance == actor->uiUniqueSoldierIdValue)
        ja2_tactical_aid_route_cancel();
}

void ja2_tactical_aid_route_arrived(SOLDIERTYPE *actor)
{
    const auto &route = pending.route;
    if (route.helper_instance == actor->uiUniqueSoldierIdValue &&
        route.destination == actor->sGridNo)
        pending.arrived = true;
}

void ja2_tactical_aid_route_tick()
{
    const auto &route = pending.route;
    if (!route.helper_instance)
        return;

    auto *actor = MercPtrs[route.helper];
    auto *patient = MercPtrs[route.patient];
    if (guiCurrentScreen != GAME_SCREEN || !same_sector(route) ||
        (gTacticalStatus.uiFlags & (ENGAGED_IN_CONV | LOADING_SAVED_GAME)) ||
        (guiTacticalInterfaceFlags & INTERFACE_SHOPKEEP_INTERFACE) ||
        route.in_turn != in_battle_turn() || (route.in_turn && gTacticalStatus.ubCurrentTeam != gbPlayerNum) ||
        gusSelectedSoldier != route.helper || !available_for_approach(actor) ||
        actor->uiUniqueSoldierIdValue != route.helper_instance || actor->pathing.bLevel != route.level ||
        actor->pathing.sFinalDestination != route.destination || actor->bStealthMode != route.stealth ||
        actor->aiData.ubPendingAction != NO_PENDING_ACTION || !valid_patient(actor, patient) ||
        patient->uiUniqueSoldierIdValue != route.patient_instance || patient->sGridNo != route.target ||
        patient->pathing.bLevel != route.level || patient->bVisible == -1 || patient->bBleeding <= 0 ||
        busy(patient) || !same_kit(actor, route) ||
        (actor->flags.fNoAPToFinishMove && (!pending.arrived || actor->ubReasonCantFinishMove == REASON_STOPPED_SIGHT))) {
        ja2_tactical_aid_route_cancel();
        return;
    }
    if (!pending.arrived)
        return;
    if (gpItemPointer != nullptr || InItemDescriptionBox() || InItemStackPopup() || InKeyRingPopup() ||
        gfInItemPickupMenu || gfInOpenDoorMenu || gfDisableTacticalPanelButtons ||
        gTacticalStatus.ubAttackBusyCount != 0)
        return;

    const bool movement_animation = gAnimControl[actor->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE);
    if (movement_animation && !actor->flags.fNoAPToFinishMove)
        return;
    if (movement_animation) {
        // The native no-stance-adjust option can leave the end-of-walk frame active.
        actor->SoldierGotoStationaryStance();
    }
    const int reserved_ap = route.aid_ap + route.equip_ap;
    const int reserved_kit_slot = route.kit_slot;
    ja2_tactical_aid_route_cancel();
    const auto choice = choose(actor, patient, true);
    if (choice.view.status == JA2_AID_READY && choice.source == reserved_kit_slot &&
        (!in_battle_turn() || choice.view.ap <= reserved_ap))
        ja2_tactical_start_aid(actor, patient);
}
