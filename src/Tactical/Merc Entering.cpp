// Modified 2026-12-27 by the JA2 Native Port contributors: keep story NPCs, RPCs, and EPCs out of the extraction chopper.
// Modified 2026-12-16 by the JA2 Native Port contributors: validate boarded helicopter seats before exporting profiles.
// Modified 2026-12-09 by the JA2 Native Port contributors: scale tactical chopper extraction capacity to active ubSquadSize (6/8/10).
// Modified 2026-12-02 by the JA2 Native Port contributors: animate tactical chopper extraction.
// Modified 2026-12-02 by the JA2 Native Port contributors: search the full map for open-air helicopter drops.
// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#include <stdio.h>

#ifdef PRECOMPILEDHEADERS
	#include "Tactical All.h"
#else
	#include "builddefines.h"
	#include <string.h>
	#include "stdlib.h"
	#include "DEBUG.H"
	//#include "soldier control.h"
	// HEADROCK HAM 3.5: Strange that this wasn't included.
	#include "GameSettings.h"
	#include "Weapons.h"
	#include "Handle Items.h"
	#include "worlddef.h"
	#include "Rotting Corpses.h"
	#include "Tile Cache.h"
	#include "Isometric Utils.h"
	#include "Animation Control.h"
	#include "Utilities.h"
	#include "Game Clock.h"
	#include "Soldier Create.h"
	#include "renderworld.h"
	#include "Tile Animation.h"
	#include "merc entering.h"
	#include "Sound Control.h"
	#include "strategic.h"
	#include "strategicmap.h"
	#include "Handle UI.h"
	#include "Squads.h"
	#include "english.h"
	#include "Cursor Control.h"
	#include "Merc Hiring.h"
	#include "Font Control.h"
	#include "message.h"
	#include "Text.h"
	#include "Strategic Turns.h"
	#include "ai.h"
	#include "Dialogue Control.h"
	#include "Music Control.h"
	#include "Tactical Save.h"
	// HEADROCK HAM 3.5: Need this to see if enemies present at starting sector
	#include "Overhead.h"
#endif

#include "Music Control.h"
#include "Map Information.h"
#include "PATHAI.H"
#include "Render Fun.h"
#include "fov.h"
#include "structure.h"
#include "worldman.h"
#include "sgp.h"
#include "Animation Data.h"
#include "FileMan.h"
#include "Soldier Profile.h"

#ifdef JA2_SDL
bool ja2n_ngplus_on_chopper_extract(const char *campaign_id, const UINT8 *boardedProfiles, size_t boardedCount);
#endif

#ifdef JA2UB
#include "ub_config.h"
#endif

//forward declarations of common classes to eliminate includes
class OBJECTTYPE;
class SOLDIERTYPE;

void InternalLocateGridNo( INT32 sGridNo, BOOLEAN fForce );

// WDS - make number of mercenaries, etc. be configurable
#define		MAX_MERC_IN_HELI		CODE_MAXIMUM_NUMBER_OF_PLAYER_MERCS
#define		MAX_HELI_SCRIPT			30
#define		ME_SCRIPT_DELAY				100
#define		NUM_PER_HELI_RUN		6

enum
{
	HELI_APPROACH,
	HELI_MOVETO,
	HELI_BEGINDROP,
	HELI_DROP,
	HELI_ENDDROP,
	HELI_MOVEAWAY,
	HELI_EXIT,
	NUM_HELI_STATES

} HeliStateEnums;

enum
{
	HELI_REST,
	HELI_MOVE_DOWN,
	HELI_MOVE_UP,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_UP,
	HELI_MOVEY,
	HELI_MOVELARGERY,
	HELI_HANDLE_DROP,
	HELI_SHOW_HELI,

	HELI_GOTO_BEGINDROP,
	HELI_GOTO_DROP,
	HELI_GOTO_EXIT,
	HELI_GOTO_MOVETO,
	HELI_GOTO_MOVEAWAY,
	HELI_DONE,


} HeliCodes;


UINT8			ubHeliScripts[ NUM_HELI_STATES ][ MAX_HELI_SCRIPT ] =
{
	// HELI_APPROACH
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_GOTO_MOVETO,

	// MOVE TO
	HELI_SHOW_HELI,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,

	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,

	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,

	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,

	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,

	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_MOVEY,
	HELI_GOTO_BEGINDROP,

	// HELI_BEGIN_DROP
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,

	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,

	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,

	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,

	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,

	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_MOVE_DOWN,
	HELI_GOTO_DROP,

	// Heli Begin Drop
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,

	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,

	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,

	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,

	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,
	HELI_MOVESMALL_UP,

	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_MOVESMALL_DOWN,
	HELI_GOTO_DROP,

	// HELI END DROP
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,

	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,

	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,

	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,

	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,

	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_MOVE_UP,
	HELI_GOTO_MOVEAWAY,

	// MOVE AWAY
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,

	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,

	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,

	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,

	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,

	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_MOVELARGERY,
	HELI_GOTO_EXIT,

	// HELI EXIT
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,

	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_REST,
	HELI_DONE,
};


BOOLEAN		gfHandleHeli = FALSE;
UINT8			gusHeliSeats[ MAX_MERC_IN_HELI ];
INT8			gbNumHeliSeatsOccupied = 0;

BOOLEAN		gfFirstGuyDown = FALSE;

UINT32		uiSoundSample;
INT32			gsGridNoSweetSpot;
INT16			gsHeliXPos;
INT16			gsHeliYPos;
FLOAT			gdHeliZPos;
INT16			gsHeliScript;
UINT8			gubHeliState;
UINT32		guiHeliLastUpdate;
INT8			gbCurDrop;
INT8			gbExitCount;
INT8			gbHeliRound;

BOOLEAN		fFadingHeliIn = FALSE;
BOOLEAN		fFadingHeliOut = FALSE;

BOOLEAN		gfIngagedInDrop = FALSE;

ANITILE		*gpHeli;
BOOLEAN		gfFirstHeliRun;

static BOOLEAN gfPendingChopperExtract = FALSE;
static INT32 giPendingChopperExtractSquad = -1;
static BOOLEAN gfChopperExtractMode = FALSE;
static BOOLEAN gfExtractHoisting = FALSE;
static UINT16 gusExtractFrames[ MAX_FRAMES_PER_ANIM ];
static UINT16 gusExtractFrameCount = 0;
static INT32 giExtractFrameIdx = 0;
static UINT32 guiExtractLastFrame = 0;
static BOOLEAN gfExtractWalking = FALSE;
static UINT32 guiExtractWalkStart = 0;
static UINT8 gubExtractSavedDrop = 0;
static struct ExtractPosition
{
	FLOAT x, y;
	INT16 height;
	UINT16 anim;
	UINT8 direction;
} gExtractPositions[ MAX_MERC_IN_HELI ];


void HandleFirstHeliDropOfGame( );

void ResetHeliSeats( )
{
	gbNumHeliSeatsOccupied = 0;
}

void AddMercToHeli( UINT8 ubID )
{
	INT32 cnt;

	if ( gbNumHeliSeatsOccupied < MAX_MERC_IN_HELI )
	{
		// Check if it already exists!
		for ( cnt = 0; cnt < gbNumHeliSeatsOccupied; cnt++ )
		{
			if ( gusHeliSeats[ cnt ] == ubID )
			{
				return;
			}
		}

		gusHeliSeats[ gbNumHeliSeatsOccupied ] = ubID;
		gbNumHeliSeatsOccupied++;
	}
}

// Flugente: we might want to set the helicopter dropoff point without starting it at the same time
void SetHelicopterDroppoint( INT32 sGridNo )
{
	gsGridNoSweetSpot = sGridNo;
}

static BOOLEAN IsWalkableDropGridNo( INT32 sGridNo )
{
	if ( sGridNo < 0 || sGridNo >= WORLD_MAX ||
		!GridNoOnVisibleWorldTile( sGridNo ) ||
		TERRAIN_IS_WATER( GetTerrainType( sGridNo ) ) ||
		FindStructure( sGridNo, STRUCTURE_OBSTACLE | STRUCTURE_WALLSTUFF ) )
		return FALSE;

	for ( INT32 direction = 0; direction < MAXDIR; ++direction )
	{
		if ( gubWorldMovementCosts[ sGridNo ][ direction ][ 0 ] < TRAVELCOST_NOT_STANDING )
			return TRUE;
	}
	return FALSE;
}

static BOOLEAN IsOpenAirDropGridNo( INT32 sGridNo )
{
	UINT16 usRoom;
	return IsWalkableDropGridNo( sGridNo ) &&
		!InARoom( sGridNo, &usRoom ) &&
		gpWorldLevelData[ sGridNo ].pRoofHead == NULL;
}

template <typename Predicate>
static INT32 FindNearbyDropGridNo( INT32 sOrigin, Predicate isSuitable )
{
	const INT32 x = sOrigin % WORLD_COLS;
	const INT32 y = sOrigin / WORLD_COLS;

	const INT32 maxRadius = WORLD_COLS > WORLD_ROWS ? WORLD_COLS : WORLD_ROWS;
	for ( INT32 radius = 0; radius < maxRadius; ++radius )
	{
		for ( INT32 dy = -radius; dy <= radius; ++dy )
		{
			if ( y + dy < 0 || y + dy >= WORLD_ROWS )
				continue;

			// Visit only the perimeter of each square around the drop tile.
			const INT32 step = (dy == -radius || dy == radius) ? 1 : 2 * radius;
			for ( INT32 dx = -radius; dx <= radius; dx += step )
			{
				if ( x + dx < 0 || x + dx >= WORLD_COLS )
					continue;

				const INT32 sGridNo = (y + dy) * WORLD_COLS + x + dx;
				if ( isSuitable( sGridNo ) )
					return sGridNo;
			}
		}
	}
	return NOWHERE;
}

static INT32 FindOpenAirDropGridNo( INT32 sPreferred )
{
	const INT32 sCenter = gMapInformation.sCenterGridNo;
	const INT32 sOrigin = sPreferred >= 0 && sPreferred < WORLD_MAX ? sPreferred :
		(sCenter >= 0 && sCenter < WORLD_MAX ? sCenter : (WORLD_ROWS / 2) * WORLD_COLS + WORLD_COLS / 2);
	return FindNearbyDropGridNo( sOrigin, IsOpenAirDropGridNo );
}

static BOOLEAN CanBoardExtractionChopper( const SOLDIERTYPE *p )
{
	return p && p->bActive && p->bInSector && p->stats.bLife >= OKLIFE &&
		!(p->flags.uiStatusFlags & (SOLDIER_VEHICLE | SOLDIER_DRIVER | SOLDIER_PASSENGER)) &&
		p->ubProfile < NUM_PROFILES &&
		(gProfilesAIM[p->ubProfile].ProfilId == p->ubProfile ||
		 gProfilesMERC[p->ubProfile].ProfilId == p->ubProfile ||
		 gProfilesIMP[p->ubProfile].ProfilId == p->ubProfile) &&
		p->ubWhatKindOfMercAmI != MERC_TYPE__NPC && p->ubWhatKindOfMercAmI != MERC_TYPE__EPC;
}

BOOLEAN RequestChopperExtractRun( void )
{
	if ( gfHandleHeli || gfPendingChopperExtract || gbWorldSectorZ != 0 ||
		(gTacticalStatus.uiFlags & INCOMBAT) )
		return FALSE;

	BOOLEAN fHasSoldierInSector = FALSE;
	for ( INT32 id = gTacticalStatus.Team[ gbPlayerNum ].bFirstID; id <= gTacticalStatus.Team[ gbPlayerNum ].bLastID; ++id )
	{
		const SOLDIERTYPE *p = MercPtrs[ id ];
		if ( CanBoardExtractionChopper( p ) )
		{
			giPendingChopperExtractSquad = (iCurrentTacticalSquad >= 0 && iCurrentTacticalSquad < NUMBER_OF_SQUADS) ? iCurrentTacticalSquad : -1;
			gfPendingChopperExtract = TRUE;
			return TRUE;
		}
		if ( p && p->bActive && p->bInSector && p->stats.bLife >= OKLIFE &&
			!(p->flags.uiStatusFlags & (SOLDIER_VEHICLE | SOLDIER_DRIVER | SOLDIER_PASSENGER)) )
			fHasSoldierInSector = TRUE;
	}
	if ( fHasSoldierInSector )
		ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, u"Only A.I.M., M.E.R.C., and I.M.P. mercs can board the extraction chopper." );
	return FALSE;
}

static void FinishChopperExtract( BOOLEAN complete = FALSE, BOOLEAN worldReplaced = FALSE )
{
#ifdef JA2_SDL
	UINT8 boardedProfiles[MAX_MERC_IN_HELI];
	const size_t occupiedSeats = (size_t)(gbNumHeliSeatsOccupied > 0 ? gbNumHeliSeatsOccupied : 0);
	size_t count = (complete && !worldReplaced && gbCurDrop > 0) ? (size_t)gbCurDrop : 0;
	if ( count > MAX_MERC_IN_HELI )
		count = MAX_MERC_IN_HELI;
	if ( count > occupiedSeats )
		count = occupiedSeats;

	size_t boardedCount = 0;
	for ( size_t i = 0; i < count; ++i )
	{
		if ( gusHeliSeats[i] < TOTAL_SOLDIERS && MercPtrs[gusHeliSeats[i]] != NULL )
			boardedProfiles[boardedCount++] = MercPtrs[gusHeliSeats[i]]->ubProfile;
	}
#endif
	if ( gpHeli && !worldReplaced )
		DeleteAniTile( gpHeli );
	gpHeli = NULL;
	if ( uiSoundSample != NO_SAMPLE )
	{
		SoundStop( uiSoundSample );
		uiSoundSample = NO_SAMPLE;
	}
	if ( !worldReplaced )
	{
		for ( INT32 i = 0; i < gbNumHeliSeatsOccupied; ++i )
		{
			SOLDIERTYPE *p = MercPtrs[ gusHeliSeats[ i ] ];
			if ( p->bInSector )
				p->EVENT_StopMerc( p->sGridNo, p->ubDirection );
			p->RemoveSoldierFromGridNo();
			p->bInSector = TRUE;
			const ExtractPosition &pos = gExtractPositions[ i ];
			p->SetSoldierHeight( pos.height );
			p->EVENT_SetSoldierPosition( pos.x, pos.y );
			p->EVENT_SetSoldierDirection( pos.direction );
			p->EVENT_SetSoldierDesiredDirection( pos.direction );
			p->EVENT_InitNewSoldierAnim( pos.anim, 0, TRUE );
		}
	}

	gfChopperExtractMode = FALSE;
	gfPendingChopperExtract = FALSE;
	gfExtractWalking = FALSE;
	gfExtractHoisting = FALSE;
	gfHandleHeli = FALSE;
	fFadingHeliIn = FALSE;
	fFadingHeliOut = FALSE;
	gfIgnoreScrolling = FALSE;
	gbNumHeliSeatsOccupied = 0;
	if ( !worldReplaced )
	{
		UnLockPauseState();
		UnPauseGame();
		guiPendingOverrideEvent = LU_ENDUILOCK;
	}
#ifdef JA2_SDL
	if ( complete )
	{
		if ( ja2n_ngplus_on_chopper_extract( nullptr, boardedProfiles, boardedCount ) )
			gfProgramIsRunning = FALSE;
		else
			ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, u"Extraction aborted: export failed." );
	}
#endif
}

void CancelChopperExtractRequest( BOOLEAN worldReplaced )
{
	gfPendingChopperExtract = FALSE;
	if ( gfChopperExtractMode )
		FinishChopperExtract( FALSE, worldReplaced );
}

static BOOLEAN IsExtractionStagingGridNo( INT32 sGridNo )
{
	return IsOpenAirDropGridNo( sGridNo ) &&
		WhoIsThere2( sGridNo, 0 ) == NOBODY;
}

static void BeginChopperExtractNow( void )
{
	const INT32 requestedSquad = giPendingChopperExtractSquad;
	giPendingChopperExtractSquad = -1;
	gfPendingChopperExtract = FALSE;
	if ( gbWorldSectorZ != 0 || (gTacticalStatus.uiFlags & INCOMBAT) )
		return;
	struct StagedMerc
	{
		SOLDIERTYPE *soldier;
		INT32 gridNo;
	};
	StagedMerc staged[ MAX_MERC_IN_HELI ];
	INT32 maxExtract = gGameOptions.ubSquadSize;
	if ( maxExtract < NUM_PER_HELI_RUN )
		maxExtract = NUM_PER_HELI_RUN;
	if ( maxExtract > MAX_MERC_IN_HELI )
		maxExtract = MAX_MERC_IN_HELI;
	INT32 stagedCount = 0;
	BOOLEAN useRequestedSquad = FALSE;
	if ( requestedSquad >= 0 && requestedSquad < NUMBER_OF_SQUADS )
	{
		for ( INT32 id = gTacticalStatus.Team[ gbPlayerNum ].bFirstID; id <= gTacticalStatus.Team[ gbPlayerNum ].bLastID; ++id )
		{
			SOLDIERTYPE *p = MercPtrs[ id ];
			if ( CanBoardExtractionChopper( p ) && p->bAssignment == requestedSquad )
			{
				useRequestedSquad = TRUE;
				break;
			}
		}
	}
	for ( INT32 id = gTacticalStatus.Team[ gbPlayerNum ].bFirstID;
		id <= gTacticalStatus.Team[ gbPlayerNum ].bLastID && stagedCount < maxExtract; ++id )
	{
		SOLDIERTYPE *p = MercPtrs[ id ];
		if ( !CanBoardExtractionChopper( p ) || (useRequestedSquad && p->bAssignment != requestedSquad) )
			continue;

		INT32 sOrigin = stagedCount == 0 ? p->sGridNo : staged[ 0 ].gridNo;
		if ( sOrigin < 0 || sOrigin >= WORLD_MAX )
			sOrigin = gMapInformation.sCenterGridNo;
		if ( sOrigin < 0 || sOrigin >= WORLD_MAX )
			sOrigin = (WORLD_ROWS / 2) * WORLD_COLS + WORLD_COLS / 2;

		const INT32 sGridNo = FindNearbyDropGridNo( sOrigin, [&]( INT32 gridNo )
		{
			if ( !IsExtractionStagingGridNo( gridNo ) )
				return false;
			for ( INT32 i = 0; i < stagedCount; ++i )
			{
				if ( staged[ i ].gridNo == gridNo )
					return false;
			}
			return true;
		} );
		if ( sGridNo == NOWHERE )
			break;

		staged[ stagedCount++ ] = { p, sGridNo };
	}
	if ( stagedCount == 0 )
	{
		ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, u"Extraction aborted: no clear landing zone." );
		return;
	}
	ResetHeliSeats();
	gsGridNoSweetSpot = staged[ 0 ].gridNo;
	for ( INT32 i = 0; i < stagedCount; ++i )
	{
		SOLDIERTYPE *p = staged[ i ].soldier;
		const INT32 sGridNo = staged[ i ].gridNo;
		gExtractPositions[ i ] = { p->dXPos, p->dYPos, p->sHeightAdjustment, p->usAnimState, p->ubDirection };
		if ( p->pathing.bLevel != 0 )
		{
			p->RemoveSoldierFromGridNo();
			p->SetSoldierHeight( 0 );
		}
		p->EVENT_SetSoldierPosition( CenterX( sGridNo ), CenterY( sGridNo ) );
		p->EVENT_InitNewSoldierAnim( STANDING, 0, TRUE );
		p->EVENT_SetSoldierDirection( NORTH );
		p->EVENT_SetSoldierDesiredDirection( NORTH );
		AddMercToHeli( p->ubID );
	}
	InternalLocateGridNo( gsGridNoSweetSpot, TRUE );

	InterruptTime();
	PauseGame();
	LockPauseState( 20 );

	INT16 sX, sY;
	ConvertGridNoToCenterCellXY( gsGridNoSweetSpot, &sX, &sY );
	gsHeliXPos = sX - ( 2 * CELL_X_SIZE );
	gsHeliYPos = sY - ( 10 * CELL_Y_SIZE );
	gdHeliZPos = 0;
	gsHeliScript = 0;
	gbCurDrop = 0;
	gbExitCount = 0;
	gbHeliRound = 1;
	gubHeliState = HELI_APPROACH;
	guiHeliLastUpdate = GetJA2Clock();
	gpHeli = NULL;

	uiSoundSample = PlayJA2Sample( HELI_1, RATE_11025, 0, 10000, MIDDLEPAN );
	fFadingHeliIn = TRUE;
	fFadingHeliOut = FALSE;
	gfHandleHeli = TRUE;
	gfChopperExtractMode = TRUE;
	gfExtractWalking = FALSE;
	gfExtractHoisting = FALSE;
	guiPendingOverrideEvent = LU_BEGINUILOCK;
	ScreenMsg( FONT_MCOLOR_LTGREEN, MSG_INTERFACE, u"Extraction chopper inbound! Gathering squad at LZ..." );
}

static UINT16 BuildExtractHeliFrames( UINT32 framesPerDir, UINT16 *outFrames, UINT16 maxFrames )
{
	UINT16 count = 0;
	for ( UINT16 i = 0; i < MAX_FRAMES_PER_ANIM && count < maxFrames; ++i )
	{
		const UINT16 code = gusAnimInst[ HELIDROP ][ i ];
		if ( code == 0 || code == 467 || code >= 500 )
			break;
		if ( code < 399 && ( (UINT32)( code - 1 ) < framesPerDir ) )
			outFrames[ count++ ] = (UINT16)( code - 1 );
	}

	if ( framesPerDir > 0 && ( count == 0 || count < framesPerDir / 2 ) )
	{
		for ( count = 0; count < maxFrames && count < framesPerDir; ++count )
			outFrames[ count ] = count;
	}
	return count;
}

static void HoistExtractionMerc( void )
{
	const BOOLEAN starting = !gfExtractWalking && !gfExtractHoisting;
	if ( starting )
		gubExtractSavedDrop = gbCurDrop;

	SOLDIERTYPE *p = MercPtrs[ gusHeliSeats[ gubExtractSavedDrop ] ];
	const UINT32 now = GetJA2Clock();
	if ( starting )
	{
		if ( p->pathing.bLevel != 0 )
		{
			p->RemoveSoldierFromGridNo();
			p->SetSoldierHeight( 0 );
		}
		if ( p->sGridNo != gsGridNoSweetSpot )
		{
			p->EVENT_GetNewSoldierPath( gsGridNoSweetSpot, RUNNING );
			gfExtractWalking = TRUE;
			guiExtractWalkStart = now;
			return;
		}
	}

	if ( gfExtractWalking )
	{
		const UINT32 elapsed = now - guiExtractWalkStart;
		if ( p->sGridNo != gsGridNoSweetSpot &&
			PythSpacesAway( p->sGridNo, gsGridNoSweetSpot ) > 1 &&
			elapsed < 2200 && ( elapsed < 300 || p->usAnimState != STANDING ) )
			return;

		p->EVENT_StopMerc( p->sGridNo, p->ubDirection );
		gfExtractWalking = FALSE;
	}

	if ( !gfExtractHoisting )
	{
		if ( gubExtractSavedDrop == 0 )
			InternalLocateGridNo( gsGridNoSweetSpot, TRUE );

		const UINT8 occ = WhoIsThere2( gsGridNoSweetSpot, 0 );
		if ( occ == NOBODY || occ == p->ubID )
			p->EVENT_SetSoldierPosition( CenterX( gsGridNoSweetSpot ), CenterY( gsGridNoSweetSpot ) );
		p->InternalSetSoldierHeight( 0, FALSE );
		p->EVENT_SetSoldierDirection( EAST );
		p->EVENT_SetSoldierDesiredDirection( EAST );
		if ( DetermineSoldierAnimationSurface( p, HELIDROP ) < NUMANIMATIONSURFACETYPES )
			p->EVENT_InitNewSoldierAnim( HELIDROP, 0, FALSE );

		const UINT16 usSurface = p->usAnimSurface;
		const UINT32 framesPerDir = p->usAnimState != HELIDROP || usSurface >= NUMANIMATIONSURFACETYPES ||
			!gAnimSurfaceDatabase[ usSurface ].hVideoObject
			? 0 : gAnimSurfaceDatabase[ usSurface ].uiNumFramesPerDir;
		gusExtractFrameCount = BuildExtractHeliFrames( framesPerDir, gusExtractFrames, MAX_FRAMES_PER_ANIM );
		fprintf( stderr, "[ja2n] chopper-extract: merc=%s frames=%u framesPerDir=%u\n",
			vfs::String::as_utf8( ja2_to_wstring( p->GetName() ) ).c_str(),
			(unsigned)gusExtractFrameCount, (unsigned)framesPerDir );
		giExtractFrameIdx = (INT32)gusExtractFrameCount - 1;
		guiExtractLastFrame = now;
		gfExtractHoisting = TRUE;
	}
	else
	{
		const UINT32 delay = gAnimControl[ HELIDROP ].sSpeed > 0
			? (UINT32)gAnimControl[ HELIDROP ].sSpeed : 60u;
		p->sAniDelay = 9999;
		RESETTIMECOUNTER( p->timeCounters.UpdateCounter, p->sAniDelay );
		if ( now - guiExtractLastFrame < delay )
			return;

		guiExtractLastFrame = now;
		--giExtractFrameIdx;
	}

	if ( giExtractFrameIdx >= 0 && p->usAnimState == HELIDROP )
	{
		p->ConvertAniCodeToAniFrame( gusExtractFrames[ giExtractFrameIdx ] );
		p->sAniDelay = 9999;
		RESETTIMECOUNTER( p->timeCounters.UpdateCounter, p->sAniDelay );
		return;
	}

	p->RemoveSoldierFromGridNo();
	p->bInSector = FALSE;
	p->InternalSetSoldierHeight( 0, FALSE );
	ScreenMsg( FONT_MCOLOR_LTGREEN, MSG_INTERFACE, u"%s has boarded the extraction chopper.", p->GetName() );
	++gbCurDrop;
	gfExtractHoisting = FALSE;
}

void StartHelicopterRun()
{
	INT16 sX, sY;
	
	if ( gbNumHeliSeatsOccupied <= 0 )
	{
		return;
	}

	const INT32 sDropGridNo = FindOpenAirDropGridNo( gsGridNoSweetSpot );
	if ( sDropGridNo == NOWHERE )
	{
		const UINT16 usFirstMerc = gusHeliSeats[ 0 ];
		const INT32 sFirstGridNo = MercPtrs[ usFirstMerc ]->sGridNo;
		const bool validFirstGrid = sFirstGridNo >= 0 && sFirstGridNo < WORLD_MAX;
		for ( INT32 cnt = 0; cnt < gbNumHeliSeatsOccupied; ++cnt )
		{
			SOLDIERTYPE *pSoldier = MercPtrs[ gusHeliSeats[ cnt ] ];
#ifdef JA2UB
			pSoldier->ubStrategicInsertionCode = INSERTION_CODE_GRIDNO;
			pSoldier->usStrategicInsertionData = validFirstGrid ? sFirstGridNo : gGameUBOptions.LOCATEGRIDNO;
#else
			pSoldier->ubStrategicInsertionCode = validFirstGrid ? INSERTION_CODE_GRIDNO : INSERTION_CODE_CENTER;
			if ( validFirstGrid )
				pSoldier->usStrategicInsertionData = sFirstGridNo;
#endif
			UpdateMercInSector( pSoldier, gGameExternalOptions.ubDefaultArrivalSectorX, gGameExternalOptions.ubDefaultArrivalSectorY, startingZ );
			RevealRoofsAndItems( pSoldier, TRUE, FALSE, 0, TRUE );
			HandleMercArrivesQuotes( pSoldier );
		}
		gbNumHeliSeatsOccupied = 0;
		RebuildCurrentSquad();
		SelectSoldier( usFirstMerc, FALSE, TRUE );
		HandleFirstHeliDropOfGame();
		return;
	}

	InterruptTime();
	PauseGame();
	LockPauseState( 20 );

	gsGridNoSweetSpot = sDropGridNo;
	for ( INT32 cnt = 0; cnt < gbNumHeliSeatsOccupied; ++cnt )
		MercPtrs[ gusHeliSeats[ cnt ] ]->usStrategicInsertionData = gsGridNoSweetSpot;
	ConvertGridNoToCenterCellXY( gsGridNoSweetSpot, &sX, &sY );

	gsHeliXPos					= sX - ( 2 * CELL_X_SIZE );
	gsHeliYPos					= sY - ( 10 * CELL_Y_SIZE );
	//gsHeliXPos					= sX - ( 3 * CELL_X_SIZE );
	//gsHeliYPos					= sY + ( 4 * CELL_Y_SIZE );
	gdHeliZPos					= 0;
	gsHeliScript				= 0;
	gbCurDrop						= 0;
	gbExitCount					= 0;
	gbHeliRound					= 1;

	gubHeliState				= HELI_APPROACH;
	guiHeliLastUpdate			= GetJA2Clock( );

	// Start sound
	uiSoundSample = PlayJA2Sample( HELI_1, RATE_11025, 0, 10000, MIDDLEPAN );
	fFadingHeliIn				= TRUE;

	gfHandleHeli				= TRUE;
	gfFirstGuyDown				= TRUE;

	guiPendingOverrideEvent = LU_BEGINUILOCK;
}


void HandleHeliDrop( )
{
	if ( gfPendingChopperExtract && !gfHandleHeli )
	{
		BeginChopperExtractNow();
		return;
	}

	UINT8 ubScriptCode;
	UINT32	uiClock;
	INT32 iVol;
	INT32 cnt;
	ANITILE_PARAMS	AniParams;
	
	if ( gfHandleHeli )
	{
		if ( gfChopperExtractMode && _KeyDown( ESC ) )
		{
			FinishChopperExtract();
			return;
		}

		if ( gCurrentUIMode != LOCKUI_MODE )
		{
			guiPendingOverrideEvent = LU_BEGINUILOCK;
		}
#ifdef JA113DEMO
		//if ( _KeyDown( ESC ) )
		//{
			// Loop through all mercs not yet placed
			for ( cnt = gbCurDrop; cnt < gbNumHeliSeatsOccupied; cnt++ )
			{
				// Add merc to sector
				MercPtrs[ gusHeliSeats[ cnt ] ]->ubStrategicInsertionCode = INSERTION_CODE_GRIDNO;
#ifdef JA2UB
				MercPtrs[ gusHeliSeats[ cnt ] ]->usStrategicInsertionData =
					gsGridNoSweetSpot >= 0 && gsGridNoSweetSpot < WORLD_MAX ? gsGridNoSweetSpot : gGameUBOptions.LOCATEGRIDNO;
#else
				MercPtrs[ gusHeliSeats[ cnt ] ]->usStrategicInsertionData = gsGridNoSweetSpot;
#endif
				// HEADROCK HAM 3.5: Externalized!
				UpdateMercInSector( MercPtrs[ gusHeliSeats[ cnt ] ], gGameExternalOptions.ubDefaultArrivalSectorX, gGameExternalOptions.ubDefaultArrivalSectorY, startingZ );
				RevealRoofsAndItems( MercPtrs[ gusHeliSeats[ cnt ] ], TRUE, FALSE, 0, TRUE );

				// Check for merc arrives quotes...
				HandleMercArrivesQuotes( MercPtrs[ gusHeliSeats[ cnt ] ] );

				ScreenMsg( FONT_MCOLOR_WHITE, MSG_INTERFACE, TacticalStr[ MERC_HAS_ARRIVED_STR ], MercPtrs[ gusHeliSeats[ cnt ] ]->GetName() );

			}

			// Remove heli
			if ( gpHeli )
				DeleteAniTile( gpHeli );
			gpHeli = NULL;

			RebuildCurrentSquad( );

			// Remove sound
			if( uiSoundSample!=NO_SAMPLE )
			{
				SoundStop( uiSoundSample );
			}

			gfHandleHeli = FALSE;
			gfIgnoreScrolling = FALSE;
			gbNumHeliSeatsOccupied = 0;
			UnLockPauseState();
			UnPauseGame();


			// Select our first guy
			SelectSoldier( gusHeliSeats[ 0 ], FALSE, TRUE );

			//guiCurrentEvent = LU_ENDUILOCK;
			//gCurrentUIMode	= LOCKUI_MODE;
			guiPendingOverrideEvent = LU_ENDUILOCK;
			//UIHandleLUIEndLock( NULL );

			HandleFirstHeliDropOfGame( );
			return;

		//}
#else
		if ( _KeyDown( ESC ) )
		{
			// Loop through all mercs not yet placed
			for ( cnt = gbCurDrop; cnt < gbNumHeliSeatsOccupied; cnt++ )
			{
				// Add merc to sector
				MercPtrs[ gusHeliSeats[ cnt ] ]->ubStrategicInsertionCode = INSERTION_CODE_GRIDNO;
#ifdef JA2UB
				MercPtrs[ gusHeliSeats[ cnt ] ]->usStrategicInsertionData =
					gsGridNoSweetSpot >= 0 && gsGridNoSweetSpot < WORLD_MAX ? gsGridNoSweetSpot : gGameUBOptions.LOCATEGRIDNO;
#else
				MercPtrs[ gusHeliSeats[ cnt ] ]->usStrategicInsertionData = gsGridNoSweetSpot;
#endif
				// HEADROCK HAM 3.5: Externalized!
				UpdateMercInSector( MercPtrs[ gusHeliSeats[ cnt ] ], gGameExternalOptions.ubDefaultArrivalSectorX, gGameExternalOptions.ubDefaultArrivalSectorY, startingZ );
				RevealRoofsAndItems( MercPtrs[ gusHeliSeats[ cnt ] ], TRUE, FALSE, 0, TRUE );

				// Check for merc arrives quotes...
				HandleMercArrivesQuotes( MercPtrs[ gusHeliSeats[ cnt ] ] );

				ScreenMsg( FONT_MCOLOR_WHITE, MSG_INTERFACE, TacticalStr[ MERC_HAS_ARRIVED_STR ], MercPtrs[ gusHeliSeats[ cnt ] ]->GetName() );

			}

			// Remove heli
			if ( gpHeli )
				DeleteAniTile( gpHeli );
			gpHeli = NULL;

			RebuildCurrentSquad( );

			// Remove sound
			if( uiSoundSample!=NO_SAMPLE )
			{
				SoundStop( uiSoundSample );
			}

			gfHandleHeli = FALSE;
			gfIgnoreScrolling = FALSE;
			gbNumHeliSeatsOccupied = 0;
			UnLockPauseState();
			UnPauseGame();


			// Select our first guy
			SelectSoldier( gusHeliSeats[ 0 ], FALSE, TRUE );

			//guiCurrentEvent = LU_ENDUILOCK;
			//gCurrentUIMode	= LOCKUI_MODE;
			guiPendingOverrideEvent = LU_ENDUILOCK;
			//UIHandleLUIEndLock( NULL );

			HandleFirstHeliDropOfGame( );
			return;

		}
#endif
		gfIgnoreScrolling = TRUE;

		if ( gfChopperExtractMode && gubHeliState == HELI_DROP )
		{
			if ( gbCurDrop < gbNumHeliSeatsOccupied )
			{
				HoistExtractionMerc();
				return;
			}
			gsHeliScript = 0;
			gubHeliState = HELI_ENDDROP;
		}

		uiClock = GetJA2Clock( );

		if ( ( uiClock - guiHeliLastUpdate ) >	ME_SCRIPT_DELAY )
		{
			guiHeliLastUpdate = uiClock;

			if ( gfChopperExtractMode && uiSoundSample != NO_SAMPLE && !SoundIsPlaying( uiSoundSample ) )
				uiSoundSample = NO_SAMPLE;

			if(fFadingHeliIn)
			{
				if( uiSoundSample!=NO_SAMPLE )
				{
					iVol=SoundGetVolume( uiSoundSample );
					iVol=__min( HIGHVOLUME, iVol+5);
					SoundSetVolume(uiSoundSample, iVol);
					if(iVol==HIGHVOLUME)
						fFadingHeliIn=FALSE;
				}
				else
				{
					fFadingHeliIn=FALSE;
				}
			}
			else if(fFadingHeliOut)
			{
				if( uiSoundSample!=NO_SAMPLE )
				{
					iVol=SoundGetVolume(uiSoundSample);

					iVol=__max( 0, iVol-5);

					SoundSetVolume(uiSoundSample, iVol);
					if(iVol==0)
					{
						if ( gfChopperExtractMode )
						{
							FinishChopperExtract( TRUE );
							return;
						}

						// Stop sound
						SoundStop( uiSoundSample );
						fFadingHeliOut=FALSE;
						gfHandleHeli = FALSE;
						gfIgnoreScrolling = FALSE;
						gbNumHeliSeatsOccupied = 0;
						guiPendingOverrideEvent = LU_ENDUILOCK;
						UnLockPauseState();
						UnPauseGame();

						RebuildCurrentSquad( );

						HandleFirstHeliDropOfGame( );
					}
				}
				else
				{
					if ( gfChopperExtractMode )
					{
						FinishChopperExtract( TRUE );
						return;
					}

					fFadingHeliOut=FALSE;
					gfHandleHeli = FALSE;
					gfIgnoreScrolling = FALSE;
					gbNumHeliSeatsOccupied = 0;
					guiPendingOverrideEvent = LU_ENDUILOCK;
					UnLockPauseState();
					UnPauseGame();

					RebuildCurrentSquad( );

					HandleFirstHeliDropOfGame( );
				}
			}

			if ( gsHeliScript == MAX_HELI_SCRIPT )
			{
				return;
			}

			ubScriptCode = ubHeliScripts[ gubHeliState ][ gsHeliScript ];

			// Switch on mode...
			if ( gubHeliState == HELI_DROP )
			{
				if ( !gfIngagedInDrop )
				{
					INT8 bEndVal;

					bEndVal = ( gbHeliRound * NUM_PER_HELI_RUN );

					if ( bEndVal > gbNumHeliSeatsOccupied )
					{
						bEndVal = gbNumHeliSeatsOccupied;
					}

					// OK, Check if we have anybody left to send!
					if ( gbCurDrop < bEndVal )
					{
						// Flugente: it is now possible to use airdrops with soldiers after they have arrived in Arulco. In that case, they might have an animation that breaks EVENT_InitNewSoldierAnim prematurely.
						// In the worst case, this can cause the game to be unable to finsih the airdrop. For that reason, we set all those soldier to the STANDING aniamtion. 
						MercPtrs[ gusHeliSeats[ gbCurDrop ] ]->usAnimState = STANDING;

						//sWorldX = CenterX( gsGridNoSweetSpot );
						//sWorldY = CenterY( gsGridNoSweetSpot );
						MercPtrs[ gusHeliSeats[ gbCurDrop ] ]->EVENT_InitNewSoldierAnim( HELIDROP, 0 , FALSE );

						// Change insertion code
						MercPtrs[ gusHeliSeats[ gbCurDrop ] ]->ubStrategicInsertionCode = INSERTION_CODE_GRIDNO;
						MercPtrs[ gusHeliSeats[ gbCurDrop ] ]->usStrategicInsertionData = gsGridNoSweetSpot;

						// HEADROCK HAM 3.5: Externalized!
						UpdateMercInSector( MercPtrs[ gusHeliSeats[ gbCurDrop ] ], gGameExternalOptions.ubDefaultArrivalSectorX, gGameExternalOptions.ubDefaultArrivalSectorY, startingZ );
						RevealRoofsAndItems( MercPtrs[ gusHeliSeats[ gbCurDrop ] ], TRUE, FALSE, 0, TRUE );
						//EVENT_SetSoldierPosition( MercPtrs[ gusHeliSeats[ gbCurDrop ] ], sWorldX, sWorldY );

						// IF the first guy down, set squad!
						if ( gfFirstGuyDown )
						{
							gfFirstGuyDown = FALSE;
							SetCurrentSquad( MercPtrs[ gusHeliSeats[ gbCurDrop ] ]->bAssignment, TRUE );
						}
						ScreenMsg( FONT_MCOLOR_WHITE, MSG_INTERFACE, TacticalStr[ MERC_HAS_ARRIVED_STR ], MercPtrs[ gusHeliSeats[ gbCurDrop ] ]->GetName() );

						gbCurDrop++;

						gfIngagedInDrop = TRUE;
					}
					else
					{
						if( gbExitCount == 0 )
						{
							gbExitCount = 2;
						}
						else
						{
							gbExitCount--;

							if ( gbExitCount == 1 )
							{
								// Goto leave
								gsHeliScript				= -1;
								gubHeliState				= HELI_ENDDROP;

							}
						}
					}
				}
			}

			switch( ubScriptCode )
			{
				case HELI_REST:

					break;

				case HELI_MOVE_DOWN:

					gdHeliZPos -= 1;
					if ( gpHeli && gpHeli->pLevelNode )
						gpHeli->pLevelNode->sRelativeZ = ( INT16 )gdHeliZPos;
					break;

				case HELI_MOVE_UP:

					gdHeliZPos += 1;
					if ( gpHeli && gpHeli->pLevelNode )
						gpHeli->pLevelNode->sRelativeZ = ( INT16 )gdHeliZPos;
					break;

				case HELI_MOVESMALL_DOWN:

					gdHeliZPos -= 0.25;
					if ( gpHeli && gpHeli->pLevelNode )
						gpHeli->pLevelNode->sRelativeZ = ( INT16 )gdHeliZPos;
					break;

				case HELI_MOVESMALL_UP:

					gdHeliZPos += 0.25;
					if ( gpHeli && gpHeli->pLevelNode )
						gpHeli->pLevelNode->sRelativeZ = ( INT16 )gdHeliZPos;
					break;


				case HELI_MOVEY:

					if ( gpHeli )
						gpHeli->sRelativeY += 4;
					break;

				case HELI_MOVELARGERY:

					if ( gpHeli )
						gpHeli->sRelativeY += 6;
					break;

				case HELI_GOTO_BEGINDROP:

					gsHeliScript				= -1;
					gubHeliState				= HELI_BEGINDROP;
					break;

				case HELI_SHOW_HELI:

					// Start animation
					memset( &AniParams, 0, sizeof( ANITILE_PARAMS ) );
					AniParams.sGridNo							= gsGridNoSweetSpot;
					AniParams.ubLevelID						= ANI_SHADOW_LEVEL;
					AniParams.sDelay							= 90;
					AniParams.sStartFrame					= 0;
					AniParams.uiFlags							= ANITILE_CACHEDTILE | ANITILE_FORWARD | ANITILE_LOOPING;
					AniParams.sX									= gsHeliXPos;
					AniParams.sY									= gsHeliYPos;
					AniParams.sZ									= (INT16)gdHeliZPos;
					strcpy( AniParams.zCachedFile, "TILECACHE\\HELI_SH.STI" );

					gpHeli = FileExists( AniParams.zCachedFile ) ? CreateAnimationTile( &AniParams ) : NULL;
					if ( gfChopperExtractMode && !gpHeli && FileExists( AniParams.zCachedFile ) )
					{
						FinishChopperExtract();
						return;
					}
					break;

				case HELI_GOTO_DROP:

					// Goto drop animation
					gdHeliZPos -= 0.25;
					if ( gpHeli && gpHeli->pLevelNode )
						gpHeli->pLevelNode->sRelativeZ = ( INT16 )gdHeliZPos;
					gsHeliScript				= -1;
					gubHeliState				= HELI_DROP;
					break;

				case HELI_GOTO_MOVETO:

					// Goto drop animation
					gsHeliScript				= -1;
					gubHeliState				= HELI_MOVETO;
					break;

				case HELI_GOTO_MOVEAWAY:

					// Goto drop animation
					gsHeliScript				= -1;
					gubHeliState				= HELI_MOVEAWAY;
					break;

				case HELI_GOTO_EXIT:

					if ( gbCurDrop < gbNumHeliSeatsOccupied )
					{
						// Start another run......
						INT16 sX, sY;

						ConvertGridNoToCenterCellXY( gsGridNoSweetSpot, &sX, &sY );

						gsHeliXPos					= sX - ( 2 * CELL_X_SIZE );
						gsHeliYPos					= sY - ( 10 * CELL_Y_SIZE );
						gdHeliZPos					= 0;
						gsHeliScript				= 0;
						gbExitCount					= 0;
						gubHeliState				= HELI_APPROACH;
						gbHeliRound++;

						// Ahh, but still delete the heli!
						if ( gpHeli )
							DeleteAniTile( gpHeli );
						gpHeli = NULL;
					}
					else
					{
						// Goto drop animation
						gsHeliScript				= -1;
						gubHeliState				= HELI_EXIT;

						// Delete helicopter image!
						if ( gpHeli )
							DeleteAniTile( gpHeli );
						gpHeli = NULL;
						gfIgnoreScrolling = FALSE;

						// Select our first guy
						if ( !gfChopperExtractMode )
							SelectSoldier( gusHeliSeats[ 0 ], FALSE, TRUE );
					}
					break;

				case HELI_DONE:

					// End
					fFadingHeliOut			= TRUE;

					// HEADROCK HAM 3.5: Update now, in case the LZ is still in a "RED" airspace sector. This is only
					// required if the sector is free of enemies... but still required. Will run immediately after the
					// helicopter is gone.
					if ( !gfChopperExtractMode )
						UpdateAirspaceControl( );
					break;
			}

			gsHeliScript++;

		}
	}
}


void BeginMercEntering( SOLDIERTYPE *pSoldier, INT32 sGridNo )
{
	ResetHeliSeats( );

	AddMercToHeli( pSoldier->ubID );
	
	StartHelicopterRun();

	// Make sure AI does nothing.....
	PauseAIUntilManuallyUnpaused();
}


void HandleFirstHeliDropOfGame( )
{
	// Flugente: always call people to area
	CallAvailableEnemiesTo( gsGridNoSweetSpot );

	// Are we in the first heli drop?
	if ( gfFirstHeliRun )
	{
		SyncStrategicTurnTimes();

		// Move to header file...
		// HEADROCK HAM 3.5: Externalized!
		AddExtraItems( (UINT8)gGameExternalOptions.ubDefaultArrivalSectorX, (UINT8)gGameExternalOptions.ubDefaultArrivalSectorY, startingZ, true );

		// HEADROCK HAM 3.5: Starting sector externalized - might not contain enemies at all!
		if (NumEnemyInSector( ) > 0)
		//if ( NumEnemiesInAnySector( gWorldSectorX, gWorldSectorY, 0 ) > 0 )
		{
			// Say quote.....
			SayQuoteFromAnyBodyInSector( QUOTE_ENEMY_PRESENCE );
			
			// Start music
#ifdef ENABLE_ZOMBIES
			UseCreatureMusic(HostileZombiesPresent());
#endif
			#ifdef NEWMUSIC
			GlobalSoundID  = MusicSoundValues[ SECTOR( gWorldSectorX, gWorldSectorY ) ].SoundTacticalTensor[gbWorldSectorZ];
			if ( MusicSoundValues[ SECTOR( gWorldSectorX, gWorldSectorY ) ].SoundTacticalTensor[gbWorldSectorZ] != -1 )
				SetMusicModeID( MUSIC_TACTICAL_ENEMYPRESENT, MusicSoundValues[ SECTOR( gWorldSectorX, gWorldSectorY ) ].SoundTacticalTensor[gbWorldSectorZ] );
			else
			#endif
				SetMusicMode( MUSIC_TACTICAL_ENEMYPRESENT );

		}
		else
		{
			// Say quote.....
			SayQuoteFromAnyBodyInSector( QUOTE_MERC_REACHED_DESTINATION );
			// Start music
			#ifdef NEWMUSIC
			GlobalSoundID  = MusicSoundValues[ SECTOR( gWorldSectorX, gWorldSectorY ) ].SoundTacticalNothing[gbWorldSectorZ];
			if ( MusicSoundValues[ SECTOR( gWorldSectorX, gWorldSectorY ) ].SoundTacticalNothing[gbWorldSectorZ] != -1 )
				//SetMusicMode( MUSIC_TACTICAL_VICTORY );
				SetMusicModeID( MUSIC_TACTICAL_NOTHING, MusicSoundValues[ SECTOR( gWorldSectorX, gWorldSectorY ) ].SoundTacticalNothing[gbWorldSectorZ] );
			else
			#endif
			SetMusicMode( MUSIC_TACTICAL_NOTHING );
		}

		gfFirstHeliRun = FALSE;
	}

	// Send message to turn on ai again....
	CharacterDialogueWithSpecialEvent( 0, 0, 0, DIALOGUE_TACTICAL_UI , FALSE , FALSE , DIALOGUE_SPECIAL_EVENT_ENABLE_AI ,0, 0 );
}



