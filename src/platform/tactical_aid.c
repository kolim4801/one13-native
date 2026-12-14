#include "tactical_aid.h"

static Ja2AidStatus readiness(Ja2AidFacts facts)
{
    if (!facts.actor_ready || facts.patient_receiving_aid)
        return JA2_AID_BUSY;
    if (!facts.patient_valid)
        return JA2_AID_NO_PATIENT;
    if (!facts.bleeding)
        return JA2_AID_NO_BLEEDING;
    if (!facts.medical_skill)
        return JA2_AID_NO_SKILL;
    if (!facts.immediate)
        return JA2_AID_TOO_FAR;
    return JA2_AID_READY;
}

static int preference(Ja2AidKit kit)
{
    return kit.in_hand ? 2 : kit.first_aid ? 1 : 0;
}

Ja2AidPlan ja2_tactical_aid_plan(Ja2AidFacts facts, const Ja2AidKit *kits, size_t count)
{
    const Ja2AidStatus status = readiness(facts);
    if (status != JA2_AID_READY)
        return (Ja2AidPlan){status, count};

    Ja2AidPlan plan = {JA2_AID_NO_KIT, count};
    for (size_t i = 0; i < count; ++i) {
        const Ja2AidKit kit = kits[i];
        if (!kit.usable)
            continue;
        if (!kit.can_equip) {
            if (plan.status == JA2_AID_NO_KIT)
                plan.status = JA2_AID_CANNOT_EQUIP;
            continue;
        }
        if (!kit.enough_ap) {
            if (plan.status != JA2_AID_READY)
                plan.status = JA2_AID_NO_AP;
            continue;
        }
        if (plan.status != JA2_AID_READY ||
            preference(kit) > preference(kits[plan.kit]) ||
            (preference(kit) == preference(kits[plan.kit]) && kit.equip_ap < kits[plan.kit].equip_ap))
            plan = (Ja2AidPlan){JA2_AID_READY, i};
    }
    return plan;
}
