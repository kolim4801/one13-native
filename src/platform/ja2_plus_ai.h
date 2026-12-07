#pragma once

#ifdef JA2_PLUS_AI
#include <cstdint>
#include <map>
#include <tuple>

// Serialized in usSoldierFlagMask2. Bits 19..26 replace the eight Plus AI flags
// that collided with 1.13 bits 0..7 in usSoldierFlagMask/usSoldierFlagMask2.
// SOLDIER_MILITIA_ORDER had no setter in v1.2.0, so no valid serialized bit
// exists for that flag in v1.2.0 saves to migrate on load.
constexpr std::uint32_t SOLDIER_MILITIA_ORDER = 1u << 22;
constexpr std::uint32_t SOLDIER_DISABLE_FLANKING = 1u << 12;
constexpr std::uint32_t SOLDIER_AI_FLASHLIGHT = 1u << 19;
constexpr std::uint32_t SOLDIER_HALF_AP = 1u << 16;

enum Ja2PlusAIFlag : std::uint32_t
{
	SOLDIER_USED_CANTEEN             = 1u << 20,
	SOLDIER_SKIP_COVER_CHECK         = 1u << 21,
	SOLDIER_SUCCESSFUL_ATTACK        = 1u << 23,
	SOLDIER_STOP_SEEK_INC            = 1u << 24,
	SOLDIER_FIRED_THIS_TURN          = 1u << 25,
	SOLDIER_TAKEN_HIT                = 1u << 26,
	SOLDIER_TAKEN_LARGE_HIT          = 1u << 8,
	SOLDIER_ALLOW_RED_SHOOTING_CODE  = 1u << 9,
	SOLDIER_ATTACKED_THIS_TURN       = 1u << 10,
	SOLDIER_COVERT_ACTION            = 1u << 11,
	SOLDIER_AI_TURN_COVERT           = 1u << 13,
	SOLDIER_AI_TURN_THREAT           = 1u << 14,
	SOLDIER_AI_TURN_UNSEEN           = 1u << 15,
	SOLDIER_SPENT_AP                 = 1u << 17,
	SOLDIER_SEARCH_ITEMS             = 1u << 18,
};

constexpr std::uint32_t SOLDIER_PLUS_AI_TRANSIENT_FLAGS =
	SOLDIER_USED_CANTEEN | SOLDIER_SKIP_COVER_CHECK | SOLDIER_SUCCESSFUL_ATTACK |
	SOLDIER_STOP_SEEK_INC | SOLDIER_FIRED_THIS_TURN | SOLDIER_TAKEN_HIT |
	SOLDIER_TAKEN_LARGE_HIT | SOLDIER_ALLOW_RED_SHOOTING_CODE | SOLDIER_ATTACKED_THIS_TURN |
	SOLDIER_COVERT_ACTION | SOLDIER_AI_TURN_COVERT | SOLDIER_AI_TURN_THREAT |
	SOLDIER_AI_TURN_UNSEEN | SOLDIER_SPENT_AP | SOLDIER_SEARCH_ITEMS;

constexpr std::uint32_t SOLDIER_PLUS_AI_PERSISTENT_FLAGS =
	SOLDIER_MILITIA_ORDER | SOLDIER_DISABLE_FLANKING | SOLDIER_AI_FLASHLIGHT | SOLDIER_HALF_AP;

enum Ja2PlusAICounter
{
	SOLDIER_COUNTER_STOP_SEEK,
	SOLDIER_COUNTER_RADIO_CALL,
	SOLDIER_COUNTER_COVER,
	SOLDIER_COUNTER_FOCUS,
	SOLDIER_COUNTER_LISTEN_TURNS,
	SOLDIER_COUNTER_SUSPICION,
	SOLDIER_COUNTER_INSPIRED,
	JA2_PLUS_AI_COUNTER_COUNT
};

// Indexed by tactical slot. These fields are transient and never serialized.
struct Ja2PlusAISoldierState
{
	std::uint16_t counters[JA2_PLUS_AI_COUNTER_COUNT] = {};
	std::int8_t bWoundShock = 0;
	std::int8_t bTacticalOrder = 0;
	std::int32_t sTacticalSpot = -1;
	std::int16_t sTacticalData = 0;
	std::int8_t bTacticalLevel = 0;
	std::uint8_t ubTacticalFlags = 0;
	std::uint8_t ubTacticalTurns = 0;
	std::int32_t sFocusGridNo = -1;
	std::int8_t bFocusLevel = 0;
	std::int8_t bAimMeleeLocation = 0;
	std::uint8_t ubDragPersonID = 254;
	std::uint8_t ubClosestReachableOpponentID = 254;
	std::uint8_t ubClosestReachableFriendID = 254;
	using VisionCacheKey = std::tuple<std::uint8_t, std::uint16_t, std::int8_t, std::int8_t, bool, bool, bool, std::uint8_t, std::uint8_t>;
	std::map<VisionCacheKey, std::int16_t> mapVisionRangeCache;
	std::map<VisionCacheKey, std::uint8_t> mapTunnelVisionCache;
	std::map<VisionCacheKey, std::uint8_t> mapThermalOpticsCache;
};

Ja2PlusAISoldierState& ja2n_plus_ai_state(std::uint8_t soldierID);
void ja2n_plus_ai_reset_soldier(std::uint16_t soldierID);
void ja2n_plus_ai_reset_all();
#endif
