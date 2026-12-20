#ifndef JA2_TACTICAL_FIELD_H
#define JA2_TACTICAL_FIELD_H

#include "tactical_actions.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    JA2_FIELD_NONE, JA2_FIELD_OPEN_DOOR, JA2_FIELD_CLOSE_DOOR, JA2_FIELD_LOCKED_DOOR, JA2_FIELD_CUT_FENCE,
    JA2_FIELD_PICK_UP, JA2_FIELD_PICK_FROM_PILE, JA2_FIELD_CLIMB_UP, JA2_FIELD_CLIMB_DOWN,
    JA2_FIELD_VAULT_FENCE, JA2_FIELD_CLIMB_WALL, JA2_FIELD_VAULT_WINDOW, JA2_FIELD_BREAK_WINDOW,
    JA2_FIELD_TALK, JA2_FIELD_OPEN_CONTAINER, JA2_FIELD_CLOSE_CONTAINER,
    JA2_FIELD_ENTER_VEHICLE, JA2_FIELD_EXIT_VEHICLE, JA2_FIELD_FIRST_AID, JA2_FIELD_DRINK, JA2_FIELD_AID_ALLY
} Ja2FieldAction;

typedef enum {
    JA2_FIELD_HIDDEN, JA2_FIELD_READY, JA2_FIELD_BLOCKED, JA2_FIELD_APPROACH,
    JA2_FIELD_MISSING_TOOL, JA2_FIELD_NO_AP, JA2_FIELD_BACKPACK
} Ja2FieldStatus;

typedef struct {
    Ja2FieldAction action;
    bool known, can_act, can_reach, adjacent, has_tool, enough_ap, tool_present;
} Ja2FieldFacts;

typedef struct {
    int32_t grid;
    uint32_t sector;
    unsigned actor, structure, level;
    Ja2FieldAction action;
    int32_t origin;
    int8_t item_height;
    uint64_t contents;
} Ja2FieldIdentity;

typedef struct {
    Ja2TacticalRect chip;
    int x, y;
} Ja2FieldPosition;

typedef enum {
    JA2_ROUTE_UNKNOWN, JA2_ROUTE_READY, JA2_ROUTE_OTHER_LEVEL, JA2_ROUTE_BLOCKED, JA2_ROUTE_NO_AP
} Ja2RouteStatus;

typedef struct {
    Ja2RouteStatus status;
    int ap, remaining;
} Ja2RouteQuote;

typedef struct {
    int total, measured, reachable, minimum_ap, maximum_ap;
} Ja2RouteGroup;

void ja2_field_add_route(Ja2RouteGroup *group, Ja2RouteQuote quote);

typedef enum {
    JA2_STEP_FIXED, JA2_STEP_HOSTILE, JA2_STEP_WALK, JA2_STEP_SNEAK
} Ja2StepNoiseKind;

typedef struct {
    Ja2StepNoiseKind kind;
    int volume, quiet_below, posture;
} Ja2StepNoise;

typedef struct {
    int minimum, maximum;
} Ja2StepNoiseRange;

int ja2_step_sneak_volume(Ja2StepNoise step, int roll);
Ja2StepNoiseRange ja2_step_noise_range(Ja2StepNoise step);

typedef enum {
    JA2_ROUTE_LIST_NONE, JA2_ROUTE_LIST_TOGGLE, JA2_ROUTE_LIST_CLOSE,
    JA2_ROUTE_LIST_PREVIOUS, JA2_ROUTE_LIST_NEXT, JA2_ROUTE_LIST_BODY
} Ja2RouteListHit;

typedef struct {
    Ja2TacticalRect panel, rows, close, previous, next;
    int page, pages, first, count, row_height;
} Ja2RouteListLayout;

Ja2RouteListLayout ja2_field_route_list(Ja2TacticalRect viewport, int members, int page);
Ja2RouteListHit ja2_field_route_list_hit(const Ja2RouteListLayout *list, Ja2TacticalRect toggle, int x, int y);

Ja2FieldAction ja2_field_pickup_action(unsigned visible_items);
Ja2FieldAction ja2_field_climb_action(unsigned level, bool legitimate);
uint64_t ja2_field_add_item(uint64_t contents, uint32_t world_index, unsigned item, unsigned quantity);
Ja2FieldStatus ja2_field_status(Ja2FieldFacts facts);
Ja2FieldStatus ja2_field_vault_status(Ja2FieldFacts facts, bool backpack_blocks_roof_climb);
bool ja2_field_same(const Ja2FieldIdentity *first, const Ja2FieldIdentity *second);
Ja2FieldPosition ja2_field_position(Ja2TacticalRect viewport, int x, int y);
bool ja2_field_chip_at(Ja2FieldPosition position, int x, int y);
bool ja2_field_keep(Ja2FieldPosition position, int x, int y);

#ifdef __cplusplus
}
#endif

#endif
