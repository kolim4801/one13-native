#ifdef JA2_PLUS_AI
#include <cstddef>

#include "Types.h"
#include "Overhead.h"
#include "ja2_plus_ai.h"
#include "ja2_plus_ai_helpers.h"
#include "Isometric Utils.h"
#include "LOS.h"

static_assert(NOWHERE == -1);
static_assert(NOBODY == 254);
static_assert(AIM_SHOT_RANDOM == 0);

namespace
{
	constexpr std::size_t kSoldierStateSlots = 256;
	static_assert(TOTAL_SOLDIERS <= kSoldierStateSlots);
	Ja2PlusAISoldierState soldierState[kSoldierStateSlots];
	bool pendingHitReaction[kSoldierStateSlots] = {};
}

Ja2PlusAISoldierState& ja2n_plus_ai_state(std::uint8_t soldierID)
{
	return soldierState[soldierID];
}

void ja2n_plus_ai_reset_soldier(std::uint16_t soldierID)
{
	if (soldierID < kSoldierStateSlots)
	{
		soldierState[soldierID] = {};
		pendingHitReaction[soldierID] = false;
	}
	if (soldierID < TOTAL_SOLDIERS && MercPtrs[soldierID] != nullptr)
	{
		if (gTacticalStatus.uiFlags & LOADING_SAVED_GAME)
			MercPtrs[soldierID]->usSoldierFlagMask2 &= ~(SOLDIER_SKIP_COVER_CHECK | SOLDIER_STOP_SEEK_INC);
		else
			MercPtrs[soldierID]->usSoldierFlagMask2 &= ~(SOLDIER_PLUS_AI_TRANSIENT_FLAGS | SOLDIER_PLUS_AI_PERSISTENT_FLAGS);
	}
}

void ja2n_plus_ai_mark_hit_pending(std::uint8_t soldierID)
{
	pendingHitReaction[soldierID] = true;
}

void ja2n_plus_ai_clear_hit_pending(std::uint8_t soldierID)
{
	pendingHitReaction[soldierID] = false;
}

bool ja2n_plus_ai_has_hit_pending(std::uint8_t soldierID)
{
	return pendingHitReaction[soldierID];
}

void ja2n_plus_ai_reset_all()
{
	for (std::uint16_t soldierID = 0; soldierID < kSoldierStateSlots; ++soldierID)
		ja2n_plus_ai_reset_soldier(soldierID);
	ja2n_plus_ai_reset_combat_turn();
	StopCachingLOS();
}
#endif
