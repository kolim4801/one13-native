#ifndef JA2_TACTICAL_AID_H
#define JA2_TACTICAL_AID_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    JA2_AID_READY, JA2_AID_BUSY, JA2_AID_NO_PATIENT, JA2_AID_NO_BLEEDING,
    JA2_AID_NO_SKILL, JA2_AID_TOO_FAR, JA2_AID_NO_KIT, JA2_AID_CANNOT_EQUIP,
    JA2_AID_NO_AP
} Ja2AidStatus;

typedef struct {
    bool actor_ready;
    bool patient_valid;
    bool bleeding;
    bool patient_receiving_aid;
    bool medical_skill;
    bool immediate;
} Ja2AidFacts;

typedef struct {
    bool first_aid;
    bool in_hand;
    bool usable;
    bool can_equip;
    bool enough_ap;
    int equip_ap;
} Ja2AidKit;

typedef struct {
    Ja2AidStatus status;
    size_t kit;
} Ja2AidPlan;

Ja2AidPlan ja2_tactical_aid_plan(Ja2AidFacts facts, const Ja2AidKit *kits, size_t count);

#ifdef __cplusplus
}
#endif

#endif
