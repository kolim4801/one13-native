// Modified 2026-12-12 by the JA2 Native Port contributors: use the loaded palace's stairs for NPC retreat.
#ifndef JA2_PALACE_STAIRS_H
#define JA2_PALACE_STAIRS_H

#include "Exit Grids.h"

inline INT8 HeadForPalaceStaircase( SOLDIERTYPE *soldier )
{
    const auto depth = gbWorldSectorZ + 1;
    const auto *basement = FindUnderGroundSector( gWorldSectorX, gWorldSectorY, depth );
    if ( basement && basement->uiTimeCurrentSectorWasLastLoaded != 0 &&
         basement->ubNumElites + basement->ubNumTroops + basement->ubNumAdmins < 5 )
        return AI_ACTION_NONE;

    INT32 staircase = FindClosestExitGridToSector( soldier->sGridNo, gWorldSectorX, gWorldSectorY, depth );
    bool originalApproach = false;
    if ( WORLD_ROWS == OLD_WORLD_ROWS && WORLD_COLS == OLD_WORLD_COLS )
    {
        // The original palace used the walkable landing next to its exit.
        constexpr INT32 originalLanding = 12067;
        const INT32 originalExit = FindClosestExitGridToSector( originalLanding, gWorldSectorX, gWorldSectorY, depth );
        originalApproach = originalExit == NOWHERE || PythSpacesAway( originalLanding, originalExit ) < 2;
        if ( originalApproach )
            staircase = originalLanding;
    }

    if ( staircase == NOWHERE )
        return AI_ACTION_NONE;
    if ( PythSpacesAway( soldier->sGridNo, staircase ) < 2 )
        return AI_ACTION_TRAVERSE_DOWN;
    if ( LegalNPCDestination( soldier, staircase, ENSURE_PATH, WATEROK, 0 ) )
    {
        soldier->aiData.usActionData = staircase;
        return AI_ACTION_GET_CLOSER;
    }

    if ( originalApproach )
        return AI_ACTION_NONE;

    // Some stair graphics block standing on the exit tile itself.
    for ( UINT8 direction = 0; direction < MAXDIR; ++direction )
    {
        const INT32 landing = NewGridNo( staircase, DirectionInc( direction ) );
        if ( landing != staircase && LegalNPCDestination( soldier, landing, ENSURE_PATH, WATEROK, 0 ) )
        {
            soldier->aiData.usActionData = landing;
            return AI_ACTION_GET_CLOSER;
        }
    }
    return AI_ACTION_NONE;
}

#endif
