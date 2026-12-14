// Modified 2026-12-12 by the JA2 Native Port contributors: preserve large-map NPC insertion grids.
#ifndef JA2_PROFILE_INSERTION_H
#define JA2_PROFILE_INSERTION_H

#include "soldier profile type.h"
#include "strategic.h"
#include "worlddef.h"

// The profile save record has a 16-bit insertion value. For larger grids,
// keep its low word and store the upper six bits in reserved insertion codes.
// Standard grid and direction codes keep their existing representation.
constexpr UINT8 PROFILE_INSERTION_GRID_PREFIX = 0x80;
constexpr INT32 PROFILE_INSERTION_GRID_PAGE_SIZE = 0x10000;
constexpr INT32 PROFILE_INSERTION_GRID_LIMIT = 64 * PROFILE_INSERTION_GRID_PAGE_SIZE;
static_assert(MAX_ALLOWED_WORLD_MAX <= PROFILE_INSERTION_GRID_LIMIT, "NPC profiles must cover the largest map");

inline void SetProfileInsertionGrid(MERCPROFILESTRUCT &profile, INT32 grid)
{
    profile.ubStrategicInsertionCode = INSERTION_CODE_GRIDNO;
    if (grid >= PROFILE_INSERTION_GRID_PAGE_SIZE && grid < PROFILE_INSERTION_GRID_LIMIT)
    {
        profile.ubStrategicInsertionCode = PROFILE_INSERTION_GRID_PREFIX + grid / PROFILE_INSERTION_GRID_PAGE_SIZE;
    }
    profile.usStrategicInsertionData = static_cast<UINT16>(grid);
}

inline void GetProfileInsertion(const MERCPROFILESTRUCT &profile, UINT8 &code, INT32 &data)
{
    code = profile.ubStrategicInsertionCode;
    data = profile.usStrategicInsertionData;
    if (code > PROFILE_INSERTION_GRID_PREFIX && code < PROFILE_INSERTION_GRID_PREFIX + 64)
    {
        data += (code - PROFILE_INSERTION_GRID_PREFIX) * PROFILE_INSERTION_GRID_PAGE_SIZE;
        code = INSERTION_CODE_GRIDNO;
    }
}

#endif
