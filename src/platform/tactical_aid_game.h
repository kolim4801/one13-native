// JA2 native port: adapt first aid to the original tactical engine.
#ifndef JA2_TACTICAL_AID_GAME_H
#define JA2_TACTICAL_AID_GAME_H

#include "tactical_aid.h"

#include <array>
#include <cstdint>

struct SOLDIERTYPE;

struct TacticalAid {
    Ja2AidStatus status;
    int ap;
};

bool ja2_tactical_aid_bleeding(const SOLDIERTYPE *actor, const SOLDIERTYPE *patient);
bool ja2_tactical_aid_has_kit(SOLDIERTYPE *actor);
TacticalAid ja2_tactical_aid(SOLDIERTYPE *actor, SOLDIERTYPE *patient, bool actor_ready);
bool ja2_tactical_start_aid(SOLDIERTYPE *actor, SOLDIERTYPE *patient);

// A far-aid quote binds a single helper, patient, route and kit to confirmation.
constexpr unsigned JA2_AID_ROUTE_STEPS = 64;
struct TacticalAidRoute {
    Ja2AidStatus status = JA2_AID_TOO_FAR;
    unsigned helper = 0, patient = 0, helper_instance = 0, patient_instance = 0;
    int x = 0, y = 0, z = 0;
    int start = -1, target = -1, destination = -1, level = 0;
    int movement_ap = 0, aid_ap = 0, equip_ap = 0;
    uint16_t movement = 0, kit_item = 0;
    int8_t kit_slot = -1;
    uintptr_t kit_object = 0;
    unsigned kit_points = 0;
    unsigned length = 0;
    bool in_turn = false, stealth = false, reverse = false, direct = false;
    std::array<uint16_t, JA2_AID_ROUTE_STEPS> steps{};

    bool operator==(const TacticalAidRoute &) const;
    int ap() const { return movement_ap + equip_ap + aid_ap; }
};

TacticalAidRoute ja2_tactical_aid_route(SOLDIERTYPE *actor, SOLDIERTYPE *patient, bool actor_ready);
bool ja2_tactical_aid_route_candidate(SOLDIERTYPE *actor, SOLDIERTYPE *patient);
bool ja2_tactical_aid_route_start(SOLDIERTYPE *actor, const TacticalAidRoute &route);
void ja2_tactical_aid_route_cancel();
void ja2_tactical_aid_route_tick();
void ja2_tactical_aid_route_replaced(SOLDIERTYPE *actor);
void ja2_tactical_aid_route_arrived(SOLDIERTYPE *actor);

// Native path bridge. The preview copies its directions out of isolated scratch.
int ja2_preview_aid_path(SOLDIERTYPE *actor, int destination, uint16_t movement,
    uint16_t *steps = nullptr, unsigned capacity = 0, unsigned *length = nullptr);
int ja2_preview_aid_adjacency(SOLDIERTYPE *actor, int patient_grid, int *adjusted, uint16_t movement);
bool ja2_commit_aid_path(SOLDIERTYPE *actor, const TacticalAidRoute &route);
bool ja2_check_aid_path(SOLDIERTYPE *actor);

#endif
