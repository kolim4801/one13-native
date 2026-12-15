#ifdef JA2_PLUS_AI
#include "ja2_plus_ai.h"
#include "ja2_plus_ai_helpers.h"
#include "ai.h"
#include "Animation Control.h"
#include "Buildings.h"
#include "DEBUG.H"
#include "Drugs And Alcohol.h"
#include "GameSettings.h"
#include "Items.h"
#include "Overhead.h"
#include "Points.h"
#include "AIInternals.h"
#include "Init.h"
#include "PATHAI.H"
#include "Render Fun.h"
#include "Structure Internals.h"
#include "TileDat.h"
#include "Font Control.h"
#include <codecvt>
#include <locale>
#include "random.h"
#include "SmokeEffects.h"
#include "Soldier Profile.h"
#include "TeamTurns.h"
#include "World Items.h"
#include "WorldDat.h"
#include "message.h"
#include "renderworld.h"
#include "strategicmap.h"
#include "structure.h"
#include "worlddef.h"
#include "worldman.h"
#include "wstr16.h"
#include <cmath>
#include <ctime>
#include <strings.h>

time_t gtTimeSinceMercAIStart = 0;
INT8 gbSmokeTestLevel = 0;
INT32 giSmokeTestSpot = NOWHERE;
INT32 gsLastBulletSpot = NOWHERE;

// Action labels in sevenfm/Ja2_AI enum order.
STR16 gStrAction[] = {
	const_cast<STR16>(u"AI_ACTION_NONE"),

	const_cast<STR16>(u"AI_ACTION_RANDOM_PATROL"),
	const_cast<STR16>(u"AI_ACTION_SEEK_FRIEND"),
	const_cast<STR16>(u"AI_ACTION_SEEK_OPPONENT"),
	const_cast<STR16>(u"AI_ACTION_TAKE_COVER"),
	const_cast<STR16>(u"AI_ACTION_GET_CLOSER"),

	const_cast<STR16>(u"AI_ACTION_POINT_PATROL"),
	const_cast<STR16>(u"AI_ACTION_LEAVE_WATER_GAS"),
	const_cast<STR16>(u"AI_ACTION_SEEK_NOISE"),
	const_cast<STR16>(u"AI_ACTION_ESCORTED_MOVE"),
	const_cast<STR16>(u"AI_ACTION_RUN_AWAY"),

	const_cast<STR16>(u"AI_ACTION_KNIFE_MOVE"),
	const_cast<STR16>(u"AI_ACTION_APPROACH_MERC"),
	const_cast<STR16>(u"AI_ACTION_TRACK"),
	const_cast<STR16>(u"AI_ACTION_EAT"),
	const_cast<STR16>(u"AI_ACTION_PICKUP_ITEM"),

	const_cast<STR16>(u"AI_ACTION_SCHEDULE_MOVE"),
	const_cast<STR16>(u"AI_ACTION_WALK"),
	const_cast<STR16>(u"AI_ACTION_RUN"),
	const_cast<STR16>(u"AI_ACTION_WITHDRAW"),
	const_cast<STR16>(u"AI_ACTION_FLANK_LEFT"),
	const_cast<STR16>(u"AI_ACTION_FLANK_RIGHT"),
	const_cast<STR16>(u"AI_ACTION_MOVE_TO_CLIMB"),

	const_cast<STR16>(u"AI_ACTION_CHANGE_FACING"),

	const_cast<STR16>(u"AI_ACTION_CHANGE_STANCE"),

	const_cast<STR16>(u"AI_ACTION_YELLOW_ALERT"),
	const_cast<STR16>(u"AI_ACTION_RED_ALERT"),
	const_cast<STR16>(u"AI_ACTION_CREATURE_CALL"),
	const_cast<STR16>(u"AI_ACTION_PULL_TRIGGER"),

	const_cast<STR16>(u"AI_ACTION_USE_DETONATOR"),
	const_cast<STR16>(u"AI_ACTION_FIRE_GUN"),
	const_cast<STR16>(u"AI_ACTION_TOSS_PROJECTILE"),
	const_cast<STR16>(u"AI_ACTION_KNIFE_STAB"),
	const_cast<STR16>(u"AI_ACTION_THROW_KNIFE"),

	const_cast<STR16>(u"AI_ACTION_GIVE_AID"),
	const_cast<STR16>(u"AI_ACTION_WAIT"),
	const_cast<STR16>(u"AI_ACTION_PENDING_ACTION"),
	const_cast<STR16>(u"AI_ACTION_DROP_ITEM"),
	const_cast<STR16>(u"AI_ACTION_COWER"),

	const_cast<STR16>(u"AI_ACTION_STOP_COWERING"),
	const_cast<STR16>(u"AI_ACTION_OPEN_OR_CLOSE_DOOR"),
	const_cast<STR16>(u"AI_ACTION_UNLOCK_DOOR"),
	const_cast<STR16>(u"AI_ACTION_LOCK_DOOR"),
	const_cast<STR16>(u"AI_ACTION_LOWER_GUN"),

	const_cast<STR16>(u"AI_ACTION_ABSOLUTELY_NONE"),
	const_cast<STR16>(u"AI_ACTION_CLIMB_ROOF"),
	const_cast<STR16>(u"AI_ACTION_END_TURN"),
	const_cast<STR16>(u"AI_ACTION_END_COWER_AND_MOVE"),
	const_cast<STR16>(u"AI_ACTION_TRAVERSE_DOWN"),
	const_cast<STR16>(u"AI_ACTION_OFFER_SURRENDER"),
	const_cast<STR16>(u"AI_ACTION_RAISE_GUN"),
	const_cast<STR16>(u"AI_ACTION_STEAL_MOVE"),

	const_cast<STR16>(u"AI_ACTION_RELOAD_GUN"),

	const_cast<STR16>(u"AI_ACTION_JUMP_WINDOW"),
	const_cast<STR16>(u"AI_ACTION_FREE_PRISONER"),
	const_cast<STR16>(u"AI_ACTION_USE_SKILL"),
	const_cast<STR16>(u"AI_ACTION_DOCTOR"),
	const_cast<STR16>(u"AI_ACTION_DOCTOR_SELF"),
	const_cast<STR16>(u"AI_ACTION_SELFDETONATE"),
	const_cast<STR16>(u"AI_ACTION_SWITCH_FLASHLIGHT"),
	const_cast<STR16>(u"AI_ACTION_FAKE_ALERT"),
	const_cast<STR16>(u"AI_ACTION_STOP_MEDIC"),
	const_cast<STR16>(u"AI_ACTION_DRINK_CANTEEN"),
	const_cast<STR16>(u"AI_ACTION_USE_DRUG"),
	const_cast<STR16>(u"AI_ACTION_CANCEL_DRAG"),
	const_cast<STR16>(u"AI_ACTION_HANDLE_ITEM"),
	const_cast<STR16>(u"AI_ACTION_PLANT_BOMB"),
	const_cast<STR16>(u"AI_ACTION_STOP_FOCUS")
};
static_assert(sizeof(gStrAction) / sizeof(gStrAction[0]) == AI_ACTION_LAST + 1);

// Adapted from sevenfm/Ja2_AI.

INT8 FindUsableItemWithFlag(SOLDIERTYPE * pSoldier, UINT32 iFlag)
{
	INT8 invsize = (INT8)pSoldier->inv.size();
	for (INT8 bLoop = 0; bLoop < invsize; ++bLoop)
	{
		if (pSoldier->inv[bLoop].exists() &&
			HasItemFlag(pSoldier->inv[bLoop].usItem, iFlag) &&
			pSoldier->inv[bLoop][0]->data.objectStatus >= USABLE)
		{
			return(bLoop);
		}
	}
	return(NO_SLOT);
}

INT8 FindAIUsableObjClass(SOLDIERTYPE * pSoldier, UINT32 usItemClass, BOOLEAN fSidearm)
{
	// finds the first object of the specified class which does NOT have
	// the "unusable by AI" flag set.
	// uses & rather than == so that this function can search for any weapon

	INT8 bBestSlot = NO_SLOT;
	INT8 bInvSize = (INT8)pSoldier->inv.size();

	for (INT8 bLoop = 0; bLoop < bInvSize; ++bLoop)
	{
		const UINT16 usItem = pSoldier->inv[bLoop].usItem;
		if (pSoldier->inv[bLoop].exists() && usItem < MAXITEMS)
		{
			if ((Item[usItem].usItemClass & usItemClass) &&
				!(pSoldier->inv[bLoop].fFlags & OBJECT_AI_UNUSABLE) &&
				(pSoldier->inv[bLoop][0]->data.objectStatus >= USABLE))
			{
				// if not searching for gun, return first usable of required type
				if (usItemClass != IC_GUN)
				{
					bBestSlot = bLoop;
					break;
				}
				const UINT16 usWeapon = Item[usItem].ubClassIndex;
				// Do not consider tank cannons or rocket launchers to be "guns" for AI
				if (usWeapon >= sizeof(Weapon) / sizeof(Weapon[0]) || EXPLOSIVE_GUN(usItem))
					continue;

				if (bBestSlot == NO_SLOT)
				{
					bBestSlot = bLoop;
					continue;
				}
				const UINT16 usBestWeapon = Item[pSoldier->inv[bBestSlot].usItem].ubClassIndex;
				if (usBestWeapon >= sizeof(Weapon) / sizeof(Weapon[0]))
					continue;
				// Prefer the longest range, or the fastest weapon when choosing a sidearm.
				if ((!fSidearm && Weapon[usWeapon].usRange > Weapon[usBestWeapon].usRange) ||
					(fSidearm && Weapon[usWeapon].ubReadyTime + BaseAPsToShootOrStab(APBPConstants[DEFAULT_APS], APBPConstants[DEFAULT_AIMSKILL], &pSoldier->inv[bLoop], pSoldier) <
					Weapon[usBestWeapon].ubReadyTime + BaseAPsToShootOrStab(APBPConstants[DEFAULT_APS], APBPConstants[DEFAULT_AIMSKILL], &pSoldier->inv[bBestSlot], pSoldier)))
				{
					bBestSlot = bLoop;
				}
			}
		}
	}
	return bBestSlot;
}

INT8 FindThrowableGrenade( SOLDIERTYPE * pSoldier, UINT8 ubGrenadeType, UINT8 ubMinDamage )
{
	INT8 bLoop;
	BOOLEAN fCheckForFlares = FALSE;
	UINT16 usItem;
	INT8 invsize = (INT8)pSoldier->inv.size();
	UINT16 usDamage;

	// JA2Gold: give some priority to looking for flares when at night
	// this is AI only so we can put in some customization for night
	// sevenfm: use flare only if cannot see opponent
	if( NightLight() &&
		pSoldier->aiData.bOppCnt == 0 &&
		ubGrenadeType == EXPLOSV_ANY_TYPE &&
		Chance(50) )
	{
		fCheckForFlares = TRUE;
	}

	INT8 bFoundSlot = NO_SLOT;
	UINT8 ubType;
	UINT8 ubFoundType;

	for (bLoop = 0; bLoop < invsize; ++bLoop)
	{
		if (pSoldier->inv[bLoop].exists())
		{
			usItem = pSoldier->inv[ bLoop ].usItem;
			if (usItem >= MAXITEMS || !(Item[usItem].usItemClass & IC_GRENADE) ||
				Item[usItem].ubClassIndex >= sizeof(Explosive) / sizeof(Explosive[0]))
				continue;

			ubType = (UINT8)Explosive[ Item[ usItem ].ubClassIndex ].ubType;
			usDamage = Explosive[Item[usItem].ubClassIndex].ubDamage;

			if( Item[ usItem ].ubCursor == TOSSCURS &&
				GetLauncherFromLaunchable( usItem) == NOTHING &&
				(!Item[ usItem].flare || NightLight()) &&
				usDamage >= ubMinDamage &&
				(ubGrenadeType == EXPLOSV_ANY_TYPE || ubType == ubGrenadeType) )
			{
				// return if flare grenade has priority
				if( fCheckForFlares && Item[ usItem].flare )
				{
					return bLoop;
				}

				// return if found needed type
				if( ubType == ubGrenadeType )
				{
					return bLoop;
				}

				// always prefer normal type
				// smoke grenades have low priority
				// mustard gas has priority over tear gas
				// red smoke has lowest priority if artillery strikes not possible
				if( bFoundSlot == NO_SLOT ||
					ubType == EXPLOSV_NORMAL && ubFoundType != EXPLOSV_NORMAL ||
					ubType != EXPLOSV_SMOKE && ubFoundType == EXPLOSV_SMOKE ||
					ubType != EXPLOSV_SIGNAL_SMOKE && ubFoundType == EXPLOSV_SIGNAL_SMOKE && !gSkillTraitValues.fROAllowArtillery ||
					ubType == EXPLOSV_MUSTGAS && ubFoundType == EXPLOSV_TEARGAS)
				{
					bFoundSlot = bLoop;
					ubFoundType = ubType;
				}
			}
		}
	}

	return( bFoundSlot );
}

UINT8 CountThrowableGrenades(SOLDIERTYPE * pSoldier, UINT8 ubGrenadeType, UINT8 ubMinDamage)
{
	INT8 bLoop;
	UINT16 usItem;
	INT8 invsize = (INT8)pSoldier->inv.size();
	UINT16 usDamage;

	INT8 bFoundSlot = NO_SLOT;
	UINT8 ubType;
	//UINT8 ubFoundType;
	UINT8 ubCnt = 0;

	for (bLoop = 0; bLoop < invsize; ++bLoop)
	{
		if (pSoldier->inv[bLoop].exists() == true)
		{
			usItem = pSoldier->inv[bLoop].usItem;
			if (usItem >= MAXITEMS || !(Item[usItem].usItemClass & IC_GRENADE) ||
				Item[usItem].ubClassIndex >= sizeof(Explosive) / sizeof(Explosive[0]))
				continue;

			ubType = (UINT8)Explosive[Item[usItem].ubClassIndex].ubType;
			usDamage = Explosive[Item[usItem].ubClassIndex].ubDamage;

			if (Item[usItem].ubCursor == TOSSCURS &&
				GetLauncherFromLaunchable(usItem) == NOTHING &&
				(!Item[usItem].flare || NightLight()) &&
				usDamage >= ubMinDamage &&
				(ubGrenadeType == EXPLOSV_ANY_TYPE || ubType == ubGrenadeType))
			{
				ubCnt++;
			}
		}
	}

	return ubCnt;
}

INT8 FindWirecutters(SOLDIERTYPE * pSoldier)
{
	Assert(pSoldier);

	for (INT8 bLoop = 0; bLoop < NUM_INV_SLOTS; bLoop++)
	{
		if (pSoldier->inv[bLoop].exists() == true)
		{
			if ((Item[pSoldier->inv[bLoop].usItem].usItemClass & IC_MISC) && Item[pSoldier->inv[bLoop].usItem].wirecutters)
			{
				return(bLoop);
			}
		}
	}

	return NO_SLOT;
}

INT8 FindTNT(SOLDIERTYPE * pSoldier)
{
	Assert(pSoldier);

	for (INT8 bLoop = 0; bLoop < static_cast<INT8>(pSoldier->inv.size()); bLoop++)
	{
		if (pSoldier->inv[bLoop].exists() && pSoldier->inv[bLoop].usItem == TNT)
		{
			return(bLoop);
		}
	}

	return NO_SLOT;
}

static bool IsHandGrenadeOfType(UINT16 item, UINT16 type)
{
	return item > NOTHING && item < MAXITEMS &&
		(Item[item].usItemClass & IC_GRENADE) &&
		Item[item].ubCursor == TOSSCURS &&
		GetLauncherFromLaunchable(item) == NOTHING &&
		Item[item].ubCoolness > 0 &&
		Explosive[Item[item].ubClassIndex].ubType == type;
}

UINT16 GetHandGrenadeOfType(UINT16 usDefaultItem, UINT16 usType)
{
	if (IsHandGrenadeOfType(usDefaultItem, usType))
		return usDefaultItem;

	for (UINT16 item = 1; item < gMAXITEMS_READ; ++item)
	{
		if (IsHandGrenadeOfType(item, usType))
			return item;
	}

	return NOTHING;
}

UINT16 GetFirstAidKit(UINT16 usDefaultItem)
{
	if (usDefaultItem > NOTHING && usDefaultItem < MAXITEMS &&
		Item[usDefaultItem].ubCoolness > 0 &&
		(Item[usDefaultItem].usItemClass & IC_MEDKIT) &&
		Item[usDefaultItem].firstaidkit)
		return usDefaultItem;

	for (UINT16 i = 0; i < (INT32)gMAXITEMS_READ; i++)
	{
		if (Item[i].ubCoolness > 0 &&
			(Item[i].usItemClass & IC_MEDKIT) &&
			Item[i].firstaidkit)
			return i;
	}

	return 0;
}

INT8 FindCanteen(SOLDIERTYPE * pSoldier)
{
	INT8 invsize = (INT8)pSoldier->inv.size();

	for (INT8 bLoop = 0; bLoop < invsize; ++bLoop)
	{
		if (pSoldier->inv[bLoop].exists() && Item[pSoldier->inv[bLoop].usItem].canteen)
		{
			OBJECTTYPE * pObj = &(pSoldier->inv[bLoop]);

			if (pObj && TotalPoints(pObj) > 1)
			{
				return(bLoop);
			}
		}
	}

	return(NO_SLOT);
}

INT8 FindDrug(SOLDIERTYPE * pSoldier, UINT32 usDrugType)
{
	INT8 invsize = (INT8)pSoldier->inv.size();

	for (INT8 bLoop = 0; bLoop < invsize; ++bLoop)
	{
		if (pSoldier->inv[bLoop].exists() && Item[pSoldier->inv[bLoop].usItem].drugtype & usDrugType)
		{
			OBJECTTYPE * pObj = &(pSoldier->inv[bLoop]);

			// canteens should have at least 1 status point to be used
			if (!Item[pSoldier->inv[bLoop].usItem].canteen || pObj && TotalPoints(pObj) > 1)
			{
				return(bLoop);
			}
		}
	}

	return(NO_SLOT);
}

void DrinkFromInventory(SOLDIERTYPE *pSoldier)
{
	if (!pSoldier)
		return;

	BOOLEAN fGoodAPs = FALSE;
	// search for food in our inventory
	INT8 invsize = (INT8)pSoldier->inv.size();								// remember inventory size, so we don't call size() repeatedly

	for (INT8 bLoop = 0; bLoop < invsize; ++bLoop)							// ... for all items in our inventory ...
	{
		// ... if Item exists and is food ...
		if (pSoldier->inv[bLoop].exists() && Item[pSoldier->inv[bLoop].usItem].canteen)
		{
			OBJECTTYPE * pObj = &(pSoldier->inv[bLoop]);						// ... get pointer for this item ...

			if (pObj && TotalPoints(pObj) > 1)
			{
				//ScreenMsg(FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, Message[STR_DRINKS], pSoldier->GetName());
				if (ApplyCanteen(pSoldier, pObj, &fGoodAPs, TRUE) && fGoodAPs)
					pSoldier->usSoldierFlagMask2 |= SOLDIER_USED_CANTEEN;
				return;
			}
		}
	}
}

void UseDrugFromInventory(SOLDIERTYPE *pSoldier, UINT32 usDrugType)
{
	if (!pSoldier)
		return;

	BOOLEAN fGoodAPs = FALSE;
	// search for food in our inventory
	INT8 invsize = (INT8)pSoldier->inv.size();

	for (INT8 bLoop = 0; bLoop < invsize; ++bLoop)
	{
		if (pSoldier->inv[bLoop].exists() && Item[pSoldier->inv[bLoop].usItem].drugtype & usDrugType)
		{
			OBJECTTYPE * pObj = &(pSoldier->inv[bLoop]);

			if (!Item[pSoldier->inv[bLoop].usItem].canteen || pObj && TotalPoints(pObj) > 1)
			{
				ApplyDrugs(pSoldier, pObj);
				return;
			}
		}
	}
}

INT16 GetAPsToFocus(SOLDIERTYPE *pSoldier, INT32 sSpot)
{
	if (TileIsOutOfBounds(sSpot))
		return APBPConstants[AP_SPOTTER];

	INT16 sBaseDistance = TACTICAL_RANGE / 2;
	INT16 sDistance = PythSpacesAway(pSoldier->sGridNo, sSpot);
	INT16 sBaseAP = APBPConstants[AP_MAXIMUM] / 4;

	return max(APBPConstants[AP_SPOTTER], min(APBPConstants[AP_MAXIMUM], sBaseAP * sDistance / sBaseDistance));
}

INT16 GetAPsToUseFlashlight(void)
{
	return APBPConstants[AP_MINIMUM] / 4;
}

INT16 GetAPsToSelfDetonate(void)
{
	return APBPConstants[AP_MINIMUM] / 2;
}

INT16 GetAPsToUseSkill(void)
{
	return APBPConstants[AP_MINIMUM] / 2;
}

void MovementPenaltyDir( SOLDIERTYPE *pSoldier, SOLDIERTYPE *pTarget, INT16 &sDistanceMoved, FLOAT &iPenaltyCoeff )
{
	//	INT16 sPenalty;
	sDistanceMoved = 0;
	iPenaltyCoeff = 0;

	// calculate shooting angle
	FLOAT	dStartX = (FLOAT) CenterX( pSoldier->sGridNo );
	FLOAT	dStartY = (FLOAT) CenterY( pSoldier->sGridNo );
	FLOAT	dEndX = (FLOAT) CenterX( pTarget->sGridNo );
	FLOAT	dEndY = (FLOAT) CenterY( pTarget->sGridNo );

	FLOAT dDeltaX = dEndX - dStartX;
	FLOAT dDeltaY = dEndY - dStartY;

	DOUBLE	ddShootingAngle = atan2( dDeltaY, dDeltaX );

	if (pTarget->sOldXPos == 0 && pTarget->sOldYPos == 0)
	{
		pTarget->sOldXPos = CenterX( pTarget->sGridNo );
		pTarget->sOldYPos = CenterY( pTarget->sGridNo );

		sDistanceMoved = 0;
		iPenaltyCoeff = 0.5;
		return;
	}

	// Find previous position of this soldier, recorded when his/her last turn started.
	INT16 sStartPosX = pTarget->sOldXPos;
	INT16 sStartPosY = pTarget->sOldYPos;

	// Find the current position of this soldier.
	INT16 sCurPosX = 0;
	INT16 sCurPosY = 0;
	ConvertGridNoToCenterCellXY( pTarget->sGridNo, &sCurPosX, &sCurPosY );

	// Figure out the difference between the two coordinates.
	INT32 sDeltaX = sStartPosX - sCurPosX;
	INT32 sDeltaY = sStartPosY - sCurPosY;

	sDistanceMoved = (INT16)sqrt((double)(sDeltaX*sDeltaX + sDeltaY*sDeltaY));

	DOUBLE ddMovementAngle;
	DOUBLE ddRelativeAngle;

	if( sDistanceMoved > 0 )
	{
		// Figure out the angle of movement compared to positive X axis of the tile grid. The result is in RADIANS.
		ddMovementAngle = atan2( (DOUBLE)sDeltaY, (DOUBLE)sDeltaX );
		ddRelativeAngle = ddMovementAngle - ddShootingAngle;
		iPenaltyCoeff = (FLOAT)sin(ddRelativeAngle);
	}
	else
	{
		// the target not moved, or returned to the same spot
		iPenaltyCoeff = 0.5;
	}

	// cannot have less than 0.25 penalty coeff, even if moving directly to the shooter
	iPenaltyCoeff = max((FLOAT)fabs(iPenaltyCoeff), 0.25f);

	// convert sDistanceMoved to tiles
	sDistanceMoved = sDistanceMoved / CELL_X_SIZE;
}

UINT8 GetDirectionToSpot( INT32 sSpot, SOLDIERTYPE *pSoldier )
{
	INT16 sXPos, sYPos;

	ConvertGridNoToXY( sSpot, &sXPos, &sYPos );

	return( GetDirectionFromXY( sXPos, sYPos, pSoldier ) );
}

UINT8 GetDirection( INT32 sSpot1, INT32 sSpot2 )
{
	INT16 sXPos1, sYPos1;
	INT16 sXPos2, sYPos2;

	ConvertGridNoToXY(sSpot1, &sXPos1, &sYPos1);
	ConvertGridNoToXY(sSpot2, &sXPos2, &sYPos2);

	return(atan8(sXPos1, sYPos1, sXPos2, sYPos2));
}

BOOLEAN TeamIsScanning(INT8 bTeam)
{
	if( bTeam < 0 || bTeam >= MAXTEAMS )
	{
		return FALSE;
	}

	INT32 cnt = gTacticalStatus.Team[ bTeam ].bFirstID;
	INT32 lastid = gTacticalStatus.Team[ bTeam ].bLastID;
	if (cnt < 0 || cnt > lastid || lastid >= MAX_NUM_SOLDIERS)
		return FALSE;

	for ( ; cnt <= lastid; ++cnt )
	{
		SOLDIERTYPE* pSoldier = MercPtrs[cnt];
		if (!pSoldier)
			continue;

		if ( pSoldier->bActive && pSoldier->bInSector && pSoldier->sSectorX == gWorldSectorX && pSoldier->sSectorY == gWorldSectorY && pSoldier->bSectorZ == gbWorldSectorZ && pSoldier->stats.bLife > 0 && pSoldier->IsScanning() )
			return TRUE;
	}

	return FALSE;
}

void StopCoweringAnimation( SOLDIERTYPE* pSoldier)
{
	if ( pSoldier->usAnimState == COWERING )
	{
		if ( gAnimControl[ pSoldier->usAnimState ].ubEndHeight == ANIM_STAND )
		{
			pSoldier->ubDesiredHeight = ANIM_STAND;
			pSoldier->EVENT_InitNewSoldierAnim( END_COWER, 0, FALSE );
		}
		else if ( gAnimControl[ pSoldier->usAnimState ].ubEndHeight == ANIM_CROUCH )
		{
			pSoldier->ubDesiredHeight = ANIM_CROUCH;
			pSoldier->EVENT_InitNewSoldierAnim( END_COWER_CROUCHED, 0, FALSE );
		}
	}
	else if( pSoldier->usAnimState == COWERING_PRONE )
	{
		if ( gAnimControl[ pSoldier->usAnimState ].ubEndHeight == ANIM_PRONE )
		{
			pSoldier->ubDesiredHeight = ANIM_PRONE;
			pSoldier->EVENT_InitNewSoldierAnim( END_COWER_PRONE, 0, FALSE );
		}
	}

	// remove AI cowering flag
	pSoldier->flags.uiStatusFlags &= ~SOLDIER_COWERING;
}

BOOLEAN FindConcertina(INT32 sSpot)
{
	if (TileIsOutOfBounds(sSpot))
		return FALSE;

	STRUCTURE* pStruct = FindStructure(sSpot, (STRUCTURE_GENERIC));
	if (pStruct)
	{
		// if this is a multi-tile structure, be sure to use the base gridno
		if (!(pStruct->fFlags & STRUCTURE_BASE_TILE))
		{
			pStruct = FindBaseStructure(pStruct);
		}

		if (pStruct)
		{
			LEVELNODE* pNode = FindLevelNodeBasedOnStructure(pStruct->sGridNo, pStruct);

			if (pNode)
			{
				UINT32 uiTileType = 0;
				if (GetTileType(pNode->usIndex, &uiTileType))
				{
					const char* tileFilename = gTilesets[giCurrentTilesetID].TileSurfaceFilenames[uiTileType];
					if (!tileFilename[0])
						tileFilename = gTilesets[TLS_GENERIC_1].TileSurfaceFilenames[uiTileType];

					if ((strcmpi(tileFilename, "spot_1.sti") == 0 || strcmpi(tileFilename, "spot_1a.sti") == 0) && pStruct->pDBStructureRef->pDBStructure->usStructureNumber > 1)
					{
						return TRUE;
					}
				}
			}
		}
	}

	return FALSE;
}

BOOLEAN FindStruct(INT32 sSpot, INT8 bLevel, UINT16 usIndex)
{
	if(TileIsOutOfBounds(sSpot))
		return FALSE;

	LEVELNODE	*pStruct = NULL;
	LEVELNODE	*pOldStruct = NULL;

	if(bLevel == 0)
	{
		pStruct = gpWorldLevelData[sSpot].pStructHead;
	}
	else
	{
		pStruct = gpWorldLevelData[sSpot].pOnRoofHead;
	}

	// Look through all structs
	while (pStruct != NULL)
	{
		if (pStruct->usIndex == usIndex)
		{
			return(TRUE);
		}

		pOldStruct = pStruct;
		pStruct = pStruct->pNext;
	}

	return FALSE;
}

BOOLEAN FindStructFlag(INT32 sSpot, INT8 bLevel, UINT32 uiFlag)
{
	if(bLevel > 0)
		return FALSE;

	if(TileIsOutOfBounds(sSpot))
		return FALSE;

	STRUCTURE * pStructure;

	pStructure = FindStructure(sSpot, uiFlag);

	if (pStructure)
	{
		return TRUE;
	}


	return FALSE;
}

BOOLEAN FindNotDeepWaterNearby( INT32 sSpot, BOOLEAN bLevel )
{
	UINT8	ubMovementCost;
	INT32	sTempGridNo;
	UINT8	ubDirection;

	// check adjacent reachable tiles
	for (ubDirection = 0; ubDirection < NUM_WORLD_DIRECTIONS; ubDirection++)
	{
		sTempGridNo = NewGridNo( sSpot, DirectionInc( ubDirection ) );
		ubMovementCost = gubWorldMovementCosts[ sTempGridNo ][ ubDirection ][bLevel ];

		if ( ubMovementCost < TRAVELCOST_BLOCKED &&
			!DeepWater(sTempGridNo, bLevel) )
		{
			return( TRUE );
		}
	}

	return FALSE;
}

BOOLEAN FindNotWaterNearby(INT32 sSpot, BOOLEAN bLevel)
{
	UINT8	ubMovementCost;
	INT32	sTempGridNo;
	UINT8	ubDirection;

	// check adjacent reachable tiles
	for (ubDirection = 0; ubDirection < NUM_WORLD_DIRECTIONS; ubDirection++)
	{
		sTempGridNo = NewGridNo(sSpot, DirectionInc(ubDirection));
		ubMovementCost = gubWorldMovementCosts[sTempGridNo][ubDirection][bLevel];

		if (ubMovementCost < TRAVELCOST_BLOCKED &&
			!Water(sTempGridNo, bLevel))
		{
			return(TRUE);
		}
	}

	return FALSE;
}

UINT8 StructureDensity(INT32 sSpot, INT8 bLevel)
{
	STRUCTURE	*pCurrent;
	INT16	sDesiredLevel;
	UINT8	ubMax = 0;

	if (bLevel > 0)
		sDesiredLevel = STRUCTURE_ON_ROOF;
	else
		sDesiredLevel = STRUCTURE_ON_GROUND;

	if (!TileIsOutOfBounds(sSpot))
	{
		for (pCurrent = gpWorldLevelData[sSpot].pStructureHead; pCurrent != NULL; pCurrent = pCurrent->pNext)
		{
			if (pCurrent->sCubeOffset == sDesiredLevel &&
				pCurrent->pDBStructureRef != NULL &&
				pCurrent->pDBStructureRef->pDBStructure != NULL &&
				pCurrent->pDBStructureRef->pDBStructure->ubDensity > ubMax)
			{
				ubMax = pCurrent->pDBStructureRef->pDBStructure->ubDensity;
			}
		}
	}

	return ubMax;
}

UINT8 StructureArmour(INT32 sSpot, INT8 bLevel)
{
	STRUCTURE	*pCurrent;
	INT16	sDesiredLevel;
	UINT8	ubMax = 0;

	if (bLevel > 0)
		sDesiredLevel = STRUCTURE_ON_ROOF;
	else
		sDesiredLevel = STRUCTURE_ON_GROUND;

	if (!TileIsOutOfBounds(sSpot))
	{
		for (pCurrent = gpWorldLevelData[sSpot].pStructureHead; pCurrent != NULL; pCurrent = pCurrent->pNext)
		{
			if (pCurrent->sCubeOffset == sDesiredLevel &&
				pCurrent->pDBStructureRef != NULL &&
				pCurrent->pDBStructureRef->pDBStructure != NULL &&
				pCurrent->pDBStructureRef->pDBStructure->ubArmour > ubMax)
			{
				ubMax = pCurrent->pDBStructureRef->pDBStructure->ubArmour;
			}
		}
	}

	return ubMax;
}

INT32 FindClosestBuildingClimbPoint( SOLDIERTYPE *pSoldier, INT32 sStartGridNo, INT32 sDesiredGridNo, BOOLEAN fClimbUp )
{
	BUILDING *		pBuilding;
	INT32			sDistance, sClosestDistance = 1000, sClosestSpot= NOWHERE;

	pBuilding = FindBuilding( sDesiredGridNo );
	if (!pBuilding)
	{
		return( NOWHERE );
	}

	// sevenfm: should not call this function with NULL pSoldier
	if (!pSoldier)
	{
		return NOWHERE;
	}

	// WANNE: This code is from "vanilla" climbing
	UINT8			ubNumClimbSpots;
	INT32 *			psClimbSpots;
	UINT8			ubLoop;

	ubNumClimbSpots = pBuilding->ubNumClimbSpots;

	if (fClimbUp)
	{
		psClimbSpots = pBuilding->sUpClimbSpots;
	}
	else
	{
		psClimbSpots = pBuilding->sDownClimbSpots;
	}

	for ( ubLoop = 0; ubLoop < ubNumClimbSpots; ubLoop++ )
	{
		if( (WhoIsThere2( pBuilding->sUpClimbSpots[ ubLoop ], 0 ) == NOBODY ||
			WhoIsThere2( pBuilding->sUpClimbSpots[ ubLoop ], 0 ) == pSoldier->ubID ) &&
			(WhoIsThere2( pBuilding->sDownClimbSpots[ ubLoop ], 1 ) == NOBODY ||
			WhoIsThere2( pBuilding->sDownClimbSpots[ ubLoop ], 1 ) == pSoldier->ubID) &&
			!InGasSpot( pSoldier, psClimbSpots[ ubLoop], pSoldier->pathing.bLevel ) &&
			!Water( psClimbSpots[ ubLoop], pSoldier->pathing.bLevel) &&
			!InGasSpot(pSoldier, pBuilding->sUpClimbSpots[ubLoop], 0) &&
			!InGasSpot(pSoldier, pBuilding->sDownClimbSpots[ubLoop], 1))
		{
			sDistance = PythSpacesAway( sStartGridNo, psClimbSpots[ ubLoop ] );
			if (sDistance < sClosestDistance )
			{
				sClosestDistance = sDistance;
				sClosestSpot = psClimbSpots[ ubLoop ];
			}
		}
	}

	return( sClosestSpot );
}

BOOLEAN CheckSmokeEffect( INT32 sGridNo, INT8 bLevel, INT8 bType )
{
	UINT32	uiCnt;
	INT8	bSmokeEffectLevel;

	//loop through all smoke effects
	for( uiCnt=0; uiCnt < guiNumSmokeEffects; uiCnt++)
	{
		if( gSmokeEffectData[ uiCnt ].fAllocated &&
			gSmokeEffectData[ uiCnt ].sGridNo == sGridNo &&
			gSmokeEffectData[ uiCnt ].bType == bType )
		{
			if ( gSmokeEffectData[uiCnt].bFlags & SMOKE_EFFECT_ON_ROOF )
				bSmokeEffectLevel = 1;
			else
				bSmokeEffectLevel = 0;

			if( bSmokeEffectLevel == bLevel )
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

BOOLEAN CheckSmokeEffectWithRadiusAndRoomCheck( INT32 sGridNo, INT8 bLevel, INT8 bType )
{
	UINT32	uiCnt;
	INT8	bSmokeEffectLevel;

	if( TileIsOutOfBounds(sGridNo) )
	{
		return FALSE;
	}

	//loop through all smoke effects
	for( uiCnt=0; uiCnt < guiNumSmokeEffects; uiCnt++)
	{
		if( gSmokeEffectData[ uiCnt ].fAllocated &&
			gSmokeEffectData[ uiCnt ].bType == bType )
		{
			if ( gSmokeEffectData[uiCnt].bFlags & SMOKE_EFFECT_ON_ROOF )
				bSmokeEffectLevel = 1;
			else
				bSmokeEffectLevel = 0;

			if (TileIsOutOfBounds(gSmokeEffectData[uiCnt].sGridNo))
				continue;

			UINT16 usRoom = NO_ROOM;
			UINT16 usSmokeRoom = NO_ROOM;
			const BOOLEAN fInRoom = InARoom(sGridNo, &usRoom);
			const BOOLEAN fSmokeInRoom = InARoom(gSmokeEffectData[uiCnt].sGridNo, &usSmokeRoom);
			if( fSmokeInRoom == fInRoom && (!fInRoom || usSmokeRoom == usRoom) &&
				gSmokeEffectData[ uiCnt ].usItem &&
				gSmokeEffectData[uiCnt].usItem < MAXITEMS &&
				(Item[gSmokeEffectData[uiCnt].usItem].usItemClass & IC_EXPLOSV) != 0 &&
				Item[gSmokeEffectData[uiCnt].usItem].ubClassIndex < sizeof(Explosive) / sizeof(Explosive[0]) &&
				PythSpacesAway(sGridNo, gSmokeEffectData[ uiCnt ].sGridNo) <= Explosive[Item[gSmokeEffectData[ uiCnt ].usItem].ubClassIndex].ubRadius &&
				bSmokeEffectLevel == bLevel )
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

BOOLEAN RoofEdge(INT32 sGridNo)
{
	INT32	cnt;
	INT32	sNewGridNo;

	if(TileIsOutOfBounds(sGridNo))
	{
		return FALSE;
	}

	if (FindStructure(sGridNo, STRUCTURE_ROOF) == NULL)
	{
		return FALSE;
	}

	// LOOP THROUGH ALL 8 DIRECTIONS
	for (cnt = 0; cnt < 8; cnt += 2)
	{
		sNewGridNo = NewGridNo(sGridNo, (UINT16)DirectionInc((UINT8)cnt));

		if (sNewGridNo != sGridNo &&
			FindStructure(sNewGridNo, STRUCTURE_ROOF) == NULL)
		{
			return TRUE;
		}
	}

	return(FALSE);
}

BOOLEAN FindRemoteBombsInSector(void)
{
	UINT32	uiWorldBombIndex;
	//UINT32	uiTimeStamp;
	OBJECTTYPE * pObj;

	// Go through all the bombs in the world, and look for remote ones
	for (uiWorldBombIndex = 0; uiWorldBombIndex < guiNumWorldBombs; uiWorldBombIndex++)
	{
		if (gWorldBombs[uiWorldBombIndex].fExists)
		{
			pObj = &(gWorldItems[gWorldBombs[uiWorldBombIndex].iItemIndex].object);
			if ((*pObj)[0]->data.misc.bDetonatorType == BOMB_REMOTE &&
				!((*pObj).fFlags & OBJECT_DISABLED_BOMB) &&
				(*pObj)[0]->data.misc.bFrequency >= 1 &&
				(*pObj)[0]->data.misc.bFrequency <= 4)
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}

static UINT8 combatTurn = 0;

UINT8 ja2n_plus_ai_combat_turn()
{
	return combatTurn;
}

void ja2n_plus_ai_next_combat_turn()
{
	if (combatTurn < 255)
		++combatTurn;
}

void ja2n_plus_ai_reset_combat_turn()
{
	combatTurn = 0;
}

INT8 CalcInterruptDuelPts(SOLDIERTYPE* soldier, UINT8 opponent, BOOLEAN useWatchSpots, BOOLEAN)
{
	return CalcInterruptDuelPts(soldier, opponent, useWatchSpots);
}

std::string GetProfileNameS(UINT8 profile)
{
	return profile == NO_PROFILE ? "NO_PROFILE" : std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.to_bytes(gMercProfiles[profile].zNickname);
}

void AddTacticalAIMessage(CHAR16* message)
{
	ScreenMsg(FONT_MCOLOR_LTYELLOW, MSG_DEBUG, u"%s", message);
}

void AddTacticalDebugMessage(CHAR16* message)
{
	ScreenMsg(FONT_MCOLOR_LTYELLOW, MSG_DEBUG, u"%s", message);
}
#endif
