#include "tactical_aid.h"

#include <assert.h>

int main(void)
{
    const Ja2AidFacts ready = {true, true, true, false, true, true};
    Ja2AidFacts facts = ready;
    Ja2AidKit kits[] = {
        {false, false, true, true, true, 5},
        {true, false, true, true, true, 7},
        {true, false, true, true, true, 6},
        {false, true, true, true, true, 0}
    };

    Ja2AidPlan plan = ja2_tactical_aid_plan(ready, kits, 4);
    assert(plan.status == JA2_AID_READY && plan.kit == 3);
    plan = ja2_tactical_aid_plan(ready, kits, 3);
    assert(plan.status == JA2_AID_READY && plan.kit == 2);

    kits[2].enough_ap = false;
    kits[1].can_equip = false;
    plan = ja2_tactical_aid_plan(ready, kits, 3);
    assert(plan.status == JA2_AID_READY && plan.kit == 0);

    kits[0].enough_ap = false;
    assert(ja2_tactical_aid_plan(ready, kits, 3).status == JA2_AID_NO_AP);
    kits[2].can_equip = false;
    kits[0].can_equip = false;
    assert(ja2_tactical_aid_plan(ready, kits, 3).status == JA2_AID_CANNOT_EQUIP);
    kits[0].usable = kits[1].usable = kits[2].usable = false;
    assert(ja2_tactical_aid_plan(ready, kits, 3).status == JA2_AID_NO_KIT);
    assert(ja2_tactical_aid_plan(ready, NULL, 0).status == JA2_AID_NO_KIT);

    facts.actor_ready = false;
    assert(ja2_tactical_aid_plan(facts, kits, 4).status == JA2_AID_BUSY);
    facts = ready;
    facts.patient_valid = false;
    assert(ja2_tactical_aid_plan(facts, kits, 4).status == JA2_AID_NO_PATIENT);
    facts = ready;
    facts.patient_receiving_aid = true;
    assert(ja2_tactical_aid_plan(facts, kits, 4).status == JA2_AID_BUSY);
    facts = ready;
    facts.bleeding = false;
    assert(ja2_tactical_aid_plan(facts, kits, 4).status == JA2_AID_NO_BLEEDING);
    facts = ready;
    facts.medical_skill = false;
    assert(ja2_tactical_aid_plan(facts, kits, 4).status == JA2_AID_NO_SKILL);
    facts = ready;
    facts.immediate = false;
    assert(ja2_tactical_aid_plan(facts, kits, 4).status == JA2_AID_TOO_FAR);
}
