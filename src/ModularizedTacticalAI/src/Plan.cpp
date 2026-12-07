// Modified 2026-12-03 by the JA2 Native Port contributors: select Tactical AI Plus headers when enabled.
// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#include "../include/Plan.h"

#ifdef JA2_PLUS_AI
#include "ai.h"
#include "AIInternals.h"       // ACTING_ON_SCHEDULE
#include "NPC.h"               // NPCReachedDestination
#else
#include "../../TacticalAI/ai.h"
#include "../../TacticalAI/AIInternals.h"       // ACTING_ON_SCHEDULE
#include "../../TacticalAI/NPC.h"               // NPCReachedDestination
#endif
#include "../../Tactical/Animation Control.h"   // defines ANIM_...
#include "../../Tactical/Soldier macros.h"      // CREATURE_OR_BLOODCAT
#include "../../Tactical/opplist.h"             // EndMuzzleFlash
#include "../../Tactical/Dialogue Control.h"    // DialogueQueueIsEmpty
#include "../../TileEngine/Isometric Utils.h"   // defines NOWHERE
#include "../../Utils/Debug Control.h"          // LiveMessage
#include "../../Utils/Font Control.h"           // ScreenMsg about deadlock
#include "../../Utils/message.h"                // ditto
#include "../../TileEngine/Render Fun.h"        // defines InARoom
#include "../../Strategic/Quests.h"             // IN_BROTHEL


void HandleAITacticalTraversal(SOLDIERTYPE* pSoldier);  // defined in TacticalAI/AIMain.cpp

namespace AI
{
    namespace tactical
    {
        PlanInputData::PlanInputData(bool turn_based, const TacticalStatusType& tactical_status)
            : turn_based_(turn_based),
              tactical_status_(tactical_status)
        {
        }

        Plan::Plan(SOLDIERTYPE* npc)
            : npc_(npc)
        {
        }

    }
}

