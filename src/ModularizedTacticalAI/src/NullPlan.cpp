// Modified 2026-12-03 by the JA2 Native Port contributors: select Tactical AI Plus headers when enabled.
/** 
 * @file
 * @author feynman (bears-pit.com)
 */

#include "../include/NullPlan.h"

#ifdef JA2_PLUS_AI
#include "ai.h" // for EndAIGuysTurn
#else
#include "../../TacticalAI/ai.h" // for EndAIGuysTurn
#endif

namespace AI
{
    namespace tactical
    {
        NullPlan::NullPlan(SOLDIERTYPE* npc)
            : Plan(npc)
        {
        }

        /// Simply set the action to be performed to AI_ACTION_NONE
        void NullPlan::execute(PlanInputData& environment)
        {
            get_npc()->aiData.bAction = AI_ACTION_NONE;
        }
    }
}

