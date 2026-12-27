// Modified 2026-12-27 by the JA2 Native Port contributors: select the fullest drum in stacked water drums when filling canteens.
// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifdef PRECOMPILEDHEADERS
	#include "Tactical All.h"
#else
	#include <math.h>
	#include "sgp.h"
	#include "Soldier Profile.h"
	#include "Items.h"
	#include "Morale.h"
	#include "Points.h"
	#include "message.h"
	#include "GameSettings.h" // SANDRO - had to add this, dammit!
	#include "random.h"
	#include "Text.h"
	#include "Interface.h"
	#include "Dialogue Control.h"
	#include "Sound Control.h"
	#include "Assignments.h"
	#include "Overhead.h"
	#include "Isometric Utils.h"
	#include "Campaign Types.h"
	#include "Drugs And Alcohol.h"
	#include "environment.h"
	#include "Soldier macros.h"
	#include "strategicmap.h"
#endif

#include "PATHAI.H"
#include "Keys.h"
#include "Isometric Utils.h"
#include "PostalService.h"
#include <cstdlib>
#include <vector>
#include "Food.h"
#include "Facilities.h"
#include "DynamicDialogue.h"			// added by Flugente
#include "WorldDat.h"
#include "Map Information.h"
#include "Animation Data.h"
#include "mapscreen.h"
#include "Soldier Create.h"
#include "Interface Items.h"
#include "Handle Items.h"
#include "World Items.h"
#include "worlddef.h"
#include "worldman.h"
#include "Render Fun.h"
#include "structure.h"
#include "Structure Internals.h"
#include "tiledef.h"
#include "World Tileset Enums.h"

//forward declarations of common classes to eliminate includes
class OBJECTTYPE;
class SOLDIERTYPE;

FOODOPINIONS FoodOpinions[NUM_PROFILES];

extern MoraleEvent gbMoraleEvent[NUM_MORALE_EVENTS];

extern BOOLEAN GetSectorFlagStatus( INT16 sMapX, INT16 sMapY, UINT8 bMapZ, UINT32 uiFlagToSet );
extern BOOLEAN IsVehicle(SOLDIERTYPE *pSoldier);

extern SECTOR_EXT_DATA	SectorExternalData[256][4];

#define FOOD_MORALE_DRINK_TO_FOOD_RATIO				1.0f
#define FOOD_FACILITY_WATER_FACTOR					3.0f		// in a facility that serves food, only the food value is specified in the xml. drink value is food value multiplied by this

#define FOOD_POW_MULTIPLICATOR						1.2f		// multiplicator to the water we get when POWs (so many times our water digestion rate, so we will barely survive)
#define FOOD_WATER_POISONOUS_TEMPERATURE			20000.0f	// termperature value of water taken out of swamps etc.

// these midifiers are applied separately for both food and water
// apart from the ubStatDamageChance values, be careful not to set any modifiers below -50 or above 0 unless you know what you are doing!!!
FoodMoraleMod FoodMoraleMods[NUM_FOOD_MORALE_TYPES] =
{
	{ 100000,	-8,		+3,		-20,	-35,	2},		//	FOOD_STUFFED
	{ 7500,		-5,		+2,		-5,		-5,		0},		//	FOOD_EXTREMELY_FULL
	{ 5000,		0,		+1,		-2,		-2,		0},		//	FOOD_VERY_FULL
	{ 2500,		2,		+1,		-1,		0,		0},		//	FOOD_FULL
	{ 1000,		5,		0,		0,		0,		0},		//	FOOD_SLIGHTLY_FULL

	{ 0,		0,		0,		0,		0,		0},		//	FOOD_NORMAL

	{ -1000,	0,		0,		0,		0,		0},		//	FOOD_LOW
	{ -2500,	-2,		0,		0,		0,		0},		//	FOOD_EVEN_LOWER
	{ -5000,	-8,		+1,		-10,	-18,	5},		//	FOOD_VERY_LOW
	{ -7500,	-15,	+2,		-20,	-15,	25},	//	FOOD_DANGER
	{ -8750,	-25,	+2,		-35,	-30,	75},	//	FOOD_DESPERATE
	{ -10000,	-40,	+3,		-45,	-45,	100},	//	FOOD_STARVING
};

// Flugente: LootFragg had a nice idea: food intake should be non-linear.
// The idea is that for a starving person, a piece of food raises the food percentage more than it would for somebody overfed.
// I thus created the 'food integral'. The points we get from food depend on the situation we are in when we eat something
// As a result, we dont have to stuff unholy amounts of food in when we ar elow on food, but overfeeding gets harder.
// It is thus more reasonable to eat when you are hungry instead of stuffing like a bear before hibernation.

FLOAT FoodEfficiency_Primitive( FLOAT aVal )
{
	return aVal - aVal*aVal/FOOD_HALF_RANGE + aVal*aVal*aVal/(3*FOOD_HALF_RANGE*FOOD_HALF_RANGE);
}

FLOAT FoodIntegral( INT32 a, INT32 b )
{
	if ( a >= b )
		return 0.0;

	if ( a < FOOD_MIN ) a = FOOD_MIN;
	if ( b > FOOD_MAX ) b = FOOD_MAX;

	return ( FoodEfficiency_Primitive( (FLOAT)b ) - FoodEfficiency_Primitive( (FLOAT)a ) );
}

void AddFoodpoints( INT32& arCurrentFood, INT32 aVal )
{
	// the amount of points we get depends on our current food situation and the amount of food points
	INT32 intake = FoodIntegral( arCurrentFood, arCurrentFood + aVal );

	arCurrentFood = min(arCurrentFood + intake, FOOD_MAX);
	arCurrentFood = max(arCurrentFood, FOOD_MIN);
}

BOOLEAN ApplyFood( SOLDIERTYPE *pSoldier, OBJECTTYPE *pObject, BOOLEAN fForce, BOOLEAN fForceFromDrugs )
{
	// static variables to remember the last food someone was forced to eat
	static UINT8 lasteater = 0;
	static UINT16 lastitem = 0;

	// how did this even happen?
	if ( !pSoldier || !pObject || !(pObject->exists() ) || (*pObject)[0]->data.objectStatus < 1 )
		return( FALSE);

	// dont feed our machines
	if ( pSoldier->ubProfile == ROBOT || IsVehicle(pSoldier) )
		return( FALSE);

	UINT32 foodtype = Item[pObject->usItem].foodtype;

	// if not a food item, nothing to see here
	if ( foodtype == 0 || foodtype > FOOD_TYPE_MAX )
		return( FALSE);
		
	// workaround: canteens with 1% status are treated as 'empty'. They cannot be consumed, but refilled
	if ( Item[pObject->usItem].canteen == TRUE && (*pObject)[0]->data.objectStatus == 1 )
		return( FALSE);

	// do we eat or drink this stuff?
	UINT8 type = AP_EAT;
	if ( Food[foodtype].bDrinkPoints > Food[foodtype].bFoodPoints )
		type = AP_DRINK;

	// return if we don't have enough APs
	if ( !fForceFromDrugs && !EnoughPoints( pSoldier, APBPConstants[type], 0, TRUE ) )
	{
		return( FALSE );
	}
	 
	// check if we are willing to eat this: if we're filled, the merc refuses
	if ( !fForceFromDrugs && ( ( Food[foodtype].bFoodPoints > 0 && pSoldier->bFoodLevel > FoodMoraleMods[FOOD_MERC_REFUSAL].bThreshold ) || Food[foodtype].bFoodPoints <= 0 ) && ( ( Food[foodtype].bDrinkPoints > 0 && pSoldier->bDrinkLevel > FoodMoraleMods[FOOD_MERC_REFUSAL].bThreshold ) || Food[foodtype].bDrinkPoints <= 0 ) )
	{
		// Say quote!
		TacticalCharacterDialogue( pSoldier, 61 );

		return( FALSE);
	}

	// we have to determine wether the food is rotten, that might influence its condition and poison us
	FLOAT foodcondition = (*pObject)[0]->data.bTemperature / OVERHEATING_MAX_TEMPERATURE;
	
	// food in bad condition is harmful!
	if ( !fForceFromDrugs && foodcondition < FOOD_BAD_THRESHOLD )
	{
		// if we can choose to reject a food and haven't yet done so with this type of bad food, do so. Works only once
		if ( !fForce && ( lasteater != pSoldier->ubID || lastitem != pObject->usItem) )
		{
			lasteater = pSoldier->ubID;
			lastitem = pObject->usItem;

			// notification
			if ( type == AP_EAT )
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_DONOTWANT_EAT], pSoldier->GetName(), Item[pObject->usItem].szItemName );
			else
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_DONOTWANT_DRINK], pSoldier->GetName(), Item[pObject->usItem].szItemName );

			// Say quote!
			TacticalCharacterDialogue( pSoldier, 61 );

			return( FALSE);
		}

		// determine the max nutritional value
		INT32 maxpts = max(Food[foodtype].bFoodPoints, Food[foodtype].bDrinkPoints);

		// divide by 100 (poison sum is in [0, 99]
		// multiply with 0.25 for more reasonable values
		INT8 poisonadd = (INT8)(maxpts * (1.0 - foodcondition) * 0.025 );

		// added a max threshold to food poisoning
		poisonadd = min(poisonadd, gGameExternalOptions.usFoodMaxPoisoning),

		pSoldier->AddPoison(poisonadd);

		// we might get a disease from this...
		FLOAT modifier = 1.0f - 2 * foodcondition;
		HandlePossibleInfection( pSoldier, NULL, type == AP_EAT ? INFECTION_TYPE_BADFOOD : INFECTION_TYPE_BADWATER, modifier );
	}

	FLOAT conditionmodifier = 0.5f * (1.0f + sqrt(foodcondition));

	FLOAT percentualsize = min(Food[foodtype].ubPortionSize, (*pObject)[0]->data.objectStatus) / 100.0f;

	INT32 foodpts  = (INT32) (Food[foodtype].bFoodPoints  * percentualsize * conditionmodifier );
	INT32 drinkpts = (INT32) (Food[foodtype].bDrinkPoints * percentualsize * conditionmodifier );

	// eat it!
	AddFoodpoints(pSoldier->bFoodLevel, foodpts);
	AddFoodpoints(pSoldier->bDrinkLevel, drinkpts);

	/////////////////// MORALE //////////////////////
	// morale can now be defined for each profile and food individually - default value is always 0
	INT8 moralemod = 0;
	if ( pSoldier->ubProfile != NO_PROFILE )
		moralemod = FoodOpinions[pSoldier->ubProfile].sFoodOpinion[foodtype];

	// if food is rotting, we get a morale penalty
	if ( foodcondition < FOOD_BAD_THRESHOLD )
		moralemod -= (FOOD_BAD_THRESHOLD - foodcondition) * 10;
	
	if ( moralemod > 0 )
	{
		while ( moralemod > 0 && moralemod >= gMoraleSettings.bValues[MORALE_GOOD_FOOD] )
		{
			HandleMoraleEvent( pSoldier, MORALE_GOOD_FOOD, pSoldier->sSectorX, pSoldier->sSectorY, pSoldier->bSectorZ );
			moralemod -= gMoraleSettings.bValues[MORALE_GOOD_FOOD];
		}

		while ( moralemod > 0 && moralemod >= gMoraleSettings.bValues[MORALE_FOOD] )
		{
			HandleMoraleEvent( pSoldier, MORALE_FOOD, pSoldier->sSectorX, pSoldier->sSectorY, pSoldier->bSectorZ );
			moralemod -= gMoraleSettings.bValues[MORALE_FOOD];
		}
	}
	else if ( moralemod < 0 )
	{
		while ( moralemod < 0 && moralemod <= gMoraleSettings.bValues[MORALE_LOATHSOME_FOOD] )
		{
			HandleMoraleEvent( pSoldier, MORALE_LOATHSOME_FOOD, pSoldier->sSectorX, pSoldier->sSectorY, pSoldier->bSectorZ );
			moralemod -= gMoraleSettings.bValues[MORALE_LOATHSOME_FOOD];
		}

		while ( moralemod < 0 && moralemod <= gMoraleSettings.bValues[MORALE_BAD_FOOD] )
		{
			HandleMoraleEvent( pSoldier, MORALE_BAD_FOOD, pSoldier->sSectorX, pSoldier->sSectorY, pSoldier->bSectorZ );
			moralemod -= gMoraleSettings.bValues[MORALE_BAD_FOOD];
		}
	}
	/////////////////// MORALE //////////////////////

	// notification
	if ( type == AP_EAT )
		ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_ATE], pSoldier->GetName(), Item[pObject->usItem].szItemName );
	else
		ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_DRANK], pSoldier->GetName(), Item[pObject->usItem].szItemName );

	// Flugente: if this guy has the disease, infect object
	if ( pSoldier->sDiseasePoints[0] > 0 )
		(*pObject)[0]->data.sObjectFlag |= INFECTED;
	// if object is infected, infect the victim
	else if ( (*pObject)[0]->data.sObjectFlag & INFECTED )
		pSoldier->Infect( 0 );
	
	// now remove a portion of the food item (or the whole item altogether)
	UINT16 ptsconsumed = UseKitPoints( pObject, Food[foodtype].ubPortionSize, pSoldier );

	INT32 sBPAdjustment = 0;
	// if the food is more of a drink, we also restore breath points
	if ( Food[foodtype].bDrinkPoints > Food[foodtype].bFoodPoints )
	{
		sBPAdjustment = 2 * ptsconsumed * -(100 - pSoldier->bBreath);
	}

	DeductPoints( pSoldier, APBPConstants[type], sBPAdjustment );

	// let it be known that we are eating
	if ( pSoldier->bTeam == gbPlayerNum && gGameExternalOptions.fFoodEatingSounds )
	{
		if ( type == AP_EAT )
		{
			// Play sound
			PlayJA2SampleFromFile( "Sounds\\eat1.wav", RATE_11025, HIGHVOLUME, 1, MIDDLEPAN );
		}
		else
		{
			if ( gMercProfiles[ pSoldier->ubProfile ].bSex == MALE )
			{
				  PlayJA2Sample( DRINK_CANTEEN_MALE, RATE_11025, MIDVOLUME, 1, MIDDLEPAN );
			}
			else
			{
				  PlayJA2Sample( DRINK_CANTEEN_FEMALE, RATE_11025, MIDVOLUME, 1, MIDDLEPAN );
			}
		}
	}

	return( TRUE );
}

void GetFoodSituation( SOLDIERTYPE *pSoldier, UINT8* pFoodSituation, UINT8* pWaterSituation )
{
	*pFoodSituation = FOOD_NORMAL;
	*pWaterSituation = FOOD_NORMAL;

	if ( !pSoldier )
		return;

	for ( UINT8 i = FOOD_STUFFED; i < NUM_FOOD_MORALE_TYPES; ++i )
	{
		if ( pSoldier->bFoodLevel < FoodMoraleMods[i].bThreshold )
			*pFoodSituation = i;

		if ( pSoldier->bDrinkLevel < FoodMoraleMods[i].bThreshold )
			*pWaterSituation = i;
	}
}

void FoodMaxMoraleModifiy( SOLDIERTYPE *pSoldier, UINT8* pubMaxMorale )
{
	if ( !pSoldier )
		return;

	UINT8 foodsituation;
	UINT8 watersituation;
	GetFoodSituation( pSoldier, &foodsituation, &watersituation );

	INT8 foodmod  = FoodMoraleMods[foodsituation].bMoraleModifier;
	INT8 watermod = FoodMoraleMods[watersituation].bMoraleModifier;

	(*pubMaxMorale) = max(1, (*pubMaxMorale) + foodmod + watermod);
}

void FoodNeedForSleepModifiy( SOLDIERTYPE *pSoldier, UINT8* pubNeedForSleep )
{
	if ( !pSoldier )
		return;

	UINT8 foodsituation;
	UINT8 watersituation;
	GetFoodSituation( pSoldier, &foodsituation, &watersituation );
	
	(*pubNeedForSleep) = max(1, (INT16)((*pubNeedForSleep) + FoodMoraleMods[foodsituation].bSleepModifier + FoodMoraleMods[watersituation].bSleepModifier ));
}

void ReducePointsForHunger( SOLDIERTYPE *pSoldier, UINT32 *pusPoints )
{
	UINT8 foodsituation;
	UINT8 watersituation;
	GetFoodSituation( pSoldier, &foodsituation, &watersituation );

	INT8 foodmod  = FoodMoraleMods[foodsituation].bAssignmentEfficiencyModifier;
	INT8 watermod = FoodMoraleMods[watersituation].bAssignmentEfficiencyModifier;

	*pusPoints = (UINT32)((*pusPoints) * (100 + foodmod + watermod)/100);
}

void ReduceBPRegenForHunger( SOLDIERTYPE *pSoldier, INT32 *psPoints )
{
	UINT8 foodsituation;
	UINT8 watersituation;
	GetFoodSituation( pSoldier, &foodsituation, &watersituation );

	INT8 foodmod  = FoodMoraleMods[foodsituation].bBreathRegenModifier;
	INT8 watermod = FoodMoraleMods[watersituation].bBreathRegenModifier;

	*psPoints = (INT32)((*psPoints) * (100 + foodmod + watermod)/100);
}

void HourlyFoodSituationUpdate( SOLDIERTYPE *pSoldier )
{
	if ( !pSoldier )
		return;

	// determine our current activity level
	FLOAT activitymodifier = gGameExternalOptions.sFoodDigestionOnDuty;
	if ( pSoldier->flags.fMercAsleep == TRUE )
		activitymodifier = gGameExternalOptions.sFoodDigestionSleep;
	else if ( !pSoldier->bInSector )
	{
		if( pSoldier->bAssignment == VEHICLE )
			activitymodifier = gGameExternalOptions.sFoodDigestionTravelVehicle;
		else
			activitymodifier = gGameExternalOptions.sFoodDigestionTravel;
	}
	else if ( pSoldier->bAssignment > DOCTOR )
		activitymodifier = gGameExternalOptions.sFoodDigestionAssignment;
	else if ( (gTacticalStatus.uiFlags & INCOMBAT) )
		activitymodifier = gGameExternalOptions.sFoodDigestionCombat;
		
	// for some odd reason, the time isn't even needed here, so we just use 0 :-)
	INT8 sectortemperaturemod = SectorTemperature( 0, pSoldier->sSectorX, pSoldier->sSectorY, pSoldier->bSectorZ );

	// if we are heat intolerant, increase modifier
	if ( sectortemperaturemod > 0 && (gMercProfiles[ pSoldier->ubProfile ].bDisability == HEAT_INTOLERANT || MercUnderTheInfluence(pSoldier, DRUG_TYPE_HEATINTOLERANT) ) )
		++sectortemperaturemod;

	FLOAT  temperaturemodifier  = (FLOAT)(3 + sectortemperaturemod)/3;
	
	FLOAT specialfoodmodifier  = 100.0 + pSoldier->GetBackgroundValue(BG_PERC_FOOD);
	FLOAT specialdrinkmodifier = 100.0 + pSoldier->GetBackgroundValue(BG_PERC_WATER);

	for ( int i = 0; i < NUM_DISEASES; ++i )
	{
		specialfoodmodifier  += Disease[i].sFoodModifier  * pSoldier->GetDiseaseMagnitude( i );
		specialdrinkmodifier += Disease[i].sDrinkModifier * pSoldier->GetDiseaseMagnitude( i );
	}

	specialfoodmodifier /= 100.0;
	specialdrinkmodifier /= 100.0;
	
	// due to digestion, reduce our food and drink levels
	pSoldier->bFoodLevel  = max(pSoldier->bFoodLevel  - (INT32) (specialfoodmodifier  * activitymodifier * gGameExternalOptions.usFoodDigestionHourlyBaseFood), FOOD_MIN);
	pSoldier->bDrinkLevel = max(pSoldier->bDrinkLevel - (INT32) (specialdrinkmodifier * activitymodifier * temperaturemodifier * gGameExternalOptions.usFoodDigestionHourlyBaseDrink), FOOD_MIN);

	// there is a chance that we take damage to our health and strength stats if we are starving (or insanely obese :-) )
	UINT8 foodsituation;
	UINT8 watersituation;
	GetFoodSituation( pSoldier, &foodsituation, &watersituation );

	// we do this separately. first for food
	UINT8 statdamagechance = FoodMoraleMods[foodsituation].ubStatDamageChance;
	
	if ( statdamagechance > 0 )
	{
		// these reductions can be healed, but only if we are in a sufficient food situation again
		// damage strength
		if ( Random(100) < statdamagechance )
		{
			UINT8 numberofreduces = 1;
			// if starving, we lose stats a LOT faster
			if ( foodsituation == FOOD_STARVING )
				numberofreduces += Random(2);
						
			INT8 oldval = pSoldier->stats.bStrength;
			pSoldier->stats.bStrength = max(1, pSoldier->stats.bStrength - numberofreduces);
			pSoldier->usStarveDamageStrength += oldval - pSoldier->stats.bStrength;

			// Update Profile
			gMercProfiles[ pSoldier->ubProfile ].bStrength	= pSoldier->stats.bStrength;
			gMercProfiles[ pSoldier->ubProfile ].records.usTimesStatDamaged++;

			// make stat RED for a while...
			pSoldier->timeChanges.uiChangeStrengthTime = GetJA2Clock();
			pSoldier->usValueGoneUp &= ~( STRENGTH_INCREASE );

			if ( foodsituation < FOOD_NORMAL )
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_STR_DAMAGE_FOOD_TOO_MUCH], pSoldier->GetName() );
			else
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_STR_DAMAGE_FOOD_TOO_LESS], pSoldier->GetName() );
		}

		// damage health
		if ( Random(100) < statdamagechance )
		{
			UINT8 numberofreduces = 1;
			// if starving, we lose stats a LOT faster
			if ( foodsituation == FOOD_STARVING )
				numberofreduces += 1 + 2 * Random(2);

			INT8 oldlife = pSoldier->stats.bLife;

			pSoldier->stats.bLifeMax = max(2, pSoldier->stats.bLifeMax - numberofreduces);
			pSoldier->stats.bLife = min(pSoldier->stats.bLife, pSoldier->stats.bLifeMax);
			pSoldier->bBleeding = min(pSoldier->bBleeding, pSoldier->stats.bLifeMax);

			// adjust poison values
			pSoldier->bPoisonSum = min(pSoldier->bPoisonSum, pSoldier->stats.bLifeMax);
			pSoldier->bPoisonLife = min(pSoldier->bPoisonLife, pSoldier->bPoisonSum);
			pSoldier->bPoisonBleeding = min(pSoldier->bPoisonBleeding, pSoldier->bBleeding);

			pSoldier->usStarveDamageHealth += oldlife - pSoldier->stats.bLifeMax;

			// Update Profile
			gMercProfiles[ pSoldier->ubProfile ].bLifeMax	= pSoldier->stats.bLifeMax;
			gMercProfiles[ pSoldier->ubProfile ].records.usTimesStatDamaged++;

			if ( foodsituation < FOOD_NORMAL )
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_HEALTH_DAMAGE_FOOD_TOO_MUCH], pSoldier->GetName() );
			else
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_HEALTH_DAMAGE_FOOD_TOO_LESS], pSoldier->GetName() );

			// if we fall below OKLIFE, we start bleeding...
			// Reason for this is that 
			if ( pSoldier->stats.bLife < OKLIFE )
			{
				pSoldier->bBleeding = max(1, pSoldier->stats.bLife - 1);
				pSoldier->stats.bLife = 1;

				// Update Profile
				gMercProfiles[ pSoldier->ubProfile ].bLifeMax	= pSoldier->stats.bLifeMax;
				pSoldier->usStarveDamageHealth += oldlife - pSoldier->stats.bLifeMax;

				return;
			}

			// make stat RED for a while...
			pSoldier->timeChanges.uiChangeStrengthTime = GetJA2Clock();
			pSoldier->usValueGoneUp &= ~( HEALTH_INCREASE );						
		}
	}

	// now for water
	statdamagechance = FoodMoraleMods[watersituation].ubStatDamageChance;
	
	if ( statdamagechance > 0 )
	{
		// these reductions can be healed, but only if we are in a sufficient food situation again
		// damage strength
		if ( Random(100) < statdamagechance )
		{
			UINT8 numberofreduces = 1;
			// if starving, we lose stats a LOT faster
			// SANDRO - shouldn't it be "watersituation" here?
			//if ( foodsituation == FOOD_STARVING )
			if ( watersituation == FOOD_STARVING )
				numberofreduces += Random(2);
						
			INT8 oldval = pSoldier->stats.bStrength;
			pSoldier->stats.bStrength = max(1, pSoldier->stats.bStrength - numberofreduces);
			pSoldier->usStarveDamageStrength += oldval - pSoldier->stats.bStrength;

			// Update Profile
			gMercProfiles[ pSoldier->ubProfile ].bStrength	= pSoldier->stats.bStrength;
			gMercProfiles[ pSoldier->ubProfile ].records.usTimesStatDamaged++;

			// make stat RED for a while...
			pSoldier->timeChanges.uiChangeStrengthTime = GetJA2Clock();
			pSoldier->usValueGoneUp &= ~( STRENGTH_INCREASE );

			if ( watersituation < FOOD_NORMAL )
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_STR_DAMAGE_DRINK_TOO_MUCH], pSoldier->GetName() );
			else
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_STR_DAMAGE_DRINK_TOO_LESS], pSoldier->GetName() );
		}

		// damage health
		if ( Random(100) < statdamagechance )
		{
			UINT8 numberofreduces = 1;
			// if starving, we lose stats a LOT faster
			// SANDRO - shouldn't it be "watersituation" here?
			//if ( foodsituation == FOOD_STARVING )
			if ( watersituation == FOOD_STARVING )
				numberofreduces += 1 + 2 * Random(2);

			INT8 oldlife = pSoldier->stats.bLife;

			pSoldier->stats.bLifeMax = max(2, pSoldier->stats.bLifeMax - numberofreduces);
			pSoldier->stats.bLife = min(pSoldier->stats.bLife, pSoldier->stats.bLifeMax);
			pSoldier->bBleeding = min(pSoldier->bBleeding, pSoldier->stats.bLifeMax);

			// adjust poison values
			pSoldier->bPoisonSum = min(pSoldier->bPoisonSum, pSoldier->stats.bLifeMax);
			pSoldier->bPoisonLife = min(pSoldier->bPoisonLife, pSoldier->bPoisonSum);
			pSoldier->bPoisonBleeding = min(pSoldier->bPoisonBleeding, pSoldier->bBleeding);

			pSoldier->usStarveDamageHealth += oldlife - pSoldier->stats.bLifeMax;

			// Update Profile
			gMercProfiles[ pSoldier->ubProfile ].bLifeMax	= pSoldier->stats.bLifeMax;
			gMercProfiles[ pSoldier->ubProfile ].records.usTimesStatDamaged++;
			
			if ( watersituation < FOOD_NORMAL )
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_HEALTH_DAMAGE_DRINK_TOO_MUCH], pSoldier->GetName() );
			else
				ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, szFoodTextStr[STR_FOOD_HEALTH_DAMAGE_DRINK_TOO_LESS], pSoldier->GetName() );

			// if we fall below OKLIFE, we start bleeding...
			// Reason for this is that 
			if ( pSoldier->stats.bLife < OKLIFE )
			{
				pSoldier->bBleeding = max(1, pSoldier->stats.bLife - 1);
				pSoldier->stats.bLife = 1;

				// Update Profile
				gMercProfiles[ pSoldier->ubProfile ].bLifeMax	= pSoldier->stats.bLifeMax;
				pSoldier->usStarveDamageHealth += oldlife - pSoldier->stats.bLifeMax;

				return;
			}

			// make stat RED for a while...
			pSoldier->timeChanges.uiChangeStrengthTime = GetJA2Clock();
			pSoldier->usValueGoneUp &= ~( HEALTH_INCREASE );						
		}
	}
}


void HourlyFoodAutoDigestion( SOLDIERTYPE *pSoldier )
{
	if ( !pSoldier )
		return;

	// don't eat if not necessary ( note that if the play decides to eat manually, he can achieve better results. This is intended to award micro-management)
	if ( pSoldier->bFoodLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && pSoldier->bDrinkLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold )
		return;

	// if we're a prisoner, we can't feed ourself, and the player can't do that either. Instead the army provides food (not much and of bad quality)
	if (pSoldier->bAssignment == ASSIGNMENT_POW)
	{
		INT16 powwater   = gGameExternalOptions.usFoodDigestionHourlyBaseDrink * gGameExternalOptions.sFoodDigestionAssignment * FOOD_POW_MULTIPLICATOR;
		INT16 powfoodadd = powwater * gGameExternalOptions.usFoodDigestionHourlyBaseFood / max(1, gGameExternalOptions.usFoodDigestionHourlyBaseDrink);

		// if we're thirsty or hungry, and this is nutritious, consume it
		if ( pSoldier->bDrinkLevel < FoodMoraleMods[FOOD_VERY_LOW].bThreshold  )
			AddFoodpoints(pSoldier->bDrinkLevel, powwater);

		if ( pSoldier->bFoodLevel < FoodMoraleMods[FOOD_VERY_LOW].bThreshold )
			AddFoodpoints(pSoldier->bFoodLevel, powfoodadd);
	}
	else
	{
		// no eating if not able to!
		if ( pSoldier->flags.fMercAsleep == TRUE || pSoldier->stats.bLife < OKLIFE )
			return;

		// In certain facilities, we can also eat
		BOOLEAN eatinginfacility = FALSE;
		for (UINT16 cnt = 0; cnt < NUM_FACILITY_TYPES; ++cnt)
		{
			// Is this facility here?
			if (gFacilityLocations[SECTOR(pSoldier->sSectorX, pSoldier->sSectorY)][cnt].fFacilityHere)
			{
				// Does it allow training militia?
				if (gFacilityTypes[cnt].AssignmentData[FAC_FOOD].sCantinaFoodModifier > 0)
				{
					if (cnt == (UINT16)pSoldier->sFacilityTypeOperated && // Soldier is operating this facility
						GetSoldierFacilityAssignmentIndex( pSoldier ) != -1) 
					{
						eatinginfacility = TRUE;
						INT16 cantinafoodadd = gFacilityTypes[cnt].AssignmentData[FAC_FOOD].sCantinaFoodModifier;
						INT16 cantinawater   = cantinafoodadd * FOOD_FACILITY_WATER_FACTOR;

						// if we're thirsty or hungry, and this is nutritious, consume it. When in a cantina, we are willing to eat a bit more
						if ( pSoldier->bDrinkLevel < FoodMoraleMods[FOOD_MERC_STOP_FACILITY].bThreshold  )
							AddFoodpoints(pSoldier->bDrinkLevel, cantinawater);

						if ( pSoldier->bFoodLevel < FoodMoraleMods[FOOD_MERC_STOP_FACILITY].bThreshold )
							AddFoodpoints(pSoldier->bFoodLevel, cantinafoodadd);
					}
				}
			}
		}

		// search inventory for food, and eat it
		if ( !eatinginfacility )
		{
			SoldierAutoFillCanteens(pSoldier);

			EatFromInventory( pSoldier, FALSE );
		}

		// dynamic opinions: if we're still really hungry  an someone in this sector has food, we get a lwoer opinion of him, as he obviously doesn't share
		HandleDynamicOpinionChange( pSoldier, OPINIONEVENT_NOSHARINGFOOD, FALSE, FALSE );
	}	
}

// eat stuff from the inventory. if fcanteensonly = TRUE, only drink from canteen items
void EatFromInventory( SOLDIERTYPE *pSoldier, BOOLEAN fcanteensonly )
{
	if ( !pSoldier )
		return;

	// don't eat if not necessary (note that if the player decides to eat manually, he can achieve better results. This is intended to award micro-management)
	if ( pSoldier->bFoodLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && pSoldier->bDrinkLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold )
		return;

	// search for food in our inventory
	INT8 invsize = (INT8)pSoldier->inv.size();									// remember inventorysize, so we don't call size() repeatedly

	// on the first loop, we omit food in bad condition, and refillable canteens and canned food
	for ( INT8 bLoop = 0; bLoop < invsize; ++bLoop)							// ... for all items in our inventory ...
	{
		// ... if Item exists and is food ...
		if (pSoldier->inv[bLoop].exists() == true && Item[pSoldier->inv[bLoop].usItem].foodtype > 0 )
		{
			OBJECTTYPE * pObj = &(pSoldier->inv[bLoop]);						// ... get pointer for this item ...

			if ( pObj != NULL )													// ... if pointer is not obviously useless ...
			{
				UINT32 foodtype = Item[pObj->usItem].foodtype;

				// if fcanteensonly is TRUE, omit everything that is not a canteen
				if ( fcanteensonly )
				{
					if ( Item[pObj->usItem].canteen == FALSE )
						continue;
				}
				else
				{
					// omit non-degrading food (save it for later!)
					if ( Food[foodtype].usDecayRate <= 0.0f )
						continue;

					// omit bad food (we don't like that and will eat it only if we have to)
					FLOAT foodcondition = (*pObj)[0]->data.bTemperature / OVERHEATING_MAX_TEMPERATURE;
					if ( foodcondition < FOOD_BAD_THRESHOLD )
						continue;

					if ( Item[pObj->usItem].canteen == TRUE )
						continue;
				}

				// if we're thirsty or hungry, and this is nutritious, consume it
				if ( ( pSoldier->bDrinkLevel < FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && Food[foodtype].bDrinkPoints > 0 ) || ( pSoldier->bFoodLevel < FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && Food[foodtype].bFoodPoints > 0 ) )
				{
					while ( (*pObj)[0]->data.objectStatus > 1 )
					{
						// if food is also a drug, ApplyDrugs will also call ApplyFood
						if ( Item[pObj->usItem].drugtype > 0 )
							ApplyDrugs( pSoldier, pObj );
						else
							ApplyFood( pSoldier, pObj, TRUE, FALSE );		// cannot reject to eat this, we chose to eat this ourself!

						// if we're full, finish
						if ( pSoldier->bFoodLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && pSoldier->bDrinkLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold )
							return;
					}
				}					
			}
		}
	}

	// second loop: consume anything to feed
	for ( INT8 bLoop = 0; bLoop < invsize; ++bLoop)							// ... for all items in our inventory ...
	{
		// ... if Item exists and is food ...
		if (pSoldier->inv[bLoop].exists() == true && Item[pSoldier->inv[bLoop].usItem].foodtype > 0 )
		{
			OBJECTTYPE * pObj = &(pSoldier->inv[bLoop]);						// ... get pointer for this item ...

			if ( pObj != NULL )													// ... if pointer is not obviously useless ...
			{
				UINT32 foodtype = Item[pObj->usItem].foodtype;
				
				// if fcanteensonly is TRUE, omit everything that is not a canteen
				if ( fcanteensonly )
				{
					if ( Item[pObj->usItem].canteen == FALSE )
						continue;
				}

				// if we're thirsty or hungry, and this is nutritious, consume it
				if ( ( pSoldier->bDrinkLevel < FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && Food[foodtype].bDrinkPoints > 0 ) || ( pSoldier->bFoodLevel < FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold && Food[foodtype].bFoodPoints > 0 ) )
				{
					while ( (*pObj)[0]->data.objectStatus > 1 )
					{
						// if food is also a drug, ApplyDrugs will also call ApplyFood
						if ( Item[pObj->usItem].drugtype > 0 )
							ApplyDrugs( pSoldier, pObj );
						else
							ApplyFood( pSoldier, pObj, TRUE, FALSE );		// cannot reject to eat this, we chose to eat this ourself!

						// if we're full, finish
						if ( ( pSoldier->bFoodLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold || Food[foodtype].bFoodPoints == 0 ) && ( pSoldier->bDrinkLevel > FoodMoraleMods[FOOD_MERC_START_CONSUME].bThreshold|| Food[foodtype].bDrinkPoints == 0 ) )
							return;
					}
				}
			}
		}
	}
}

void HourlyFoodUpdate( void )
{
	INT8									bMercID, bLastTeamID;
	SOLDIERTYPE *							pSoldier = NULL;

	bMercID = gTacticalStatus.Team[ gbPlayerNum ].bFirstID;
	bLastTeamID = gTacticalStatus.Team[ gbPlayerNum ].bLastID;

	// loop through all mercs to calculate their morale
	for ( pSoldier = MercPtrs[ bMercID ]; bMercID <= bLastTeamID; ++bMercID, ++pSoldier)
	{
		//if the merc is active, and in Arulco
		if ( pSoldier && pSoldier->bActive && !AM_AN_EPC(pSoldier) && pSoldier->ubProfile != ROBOT && !IsVehicle(pSoldier) && !(pSoldier->bAssignment == IN_TRANSIT || pSoldier->bAssignment == ASSIGNMENT_DEAD ) )
		{			
			// digestion
			HourlyFoodSituationUpdate( pSoldier );

			// if hungry, eat something automatically from the inventory
			HourlyFoodAutoDigestion( pSoldier );
		}
	}
}

static const char* KitchenTileName(UINT16 index, UINT16 &sub);
static BOOLEAN SectorHasCantina(UINT8 sector);
static BOOLEAN LoadedSectorHasWater();
static int sCampaignWaterCache = -1;

static BOOLEAN CampaignHasConfiguredWater()
{
	if (sCampaignWaterCache >= 0) return sCampaignWaterCache ? TRUE : FALSE;

	BOOLEAN hasWater = FALSE;
	const BOOLEAN alternate = gfUseAlternateMap;
	for (INT16 y = 1; y <= 16 && !hasWater; ++y)
		for (INT16 x = 1; x <= 16; ++x)
		{
			if (SectorExternalData[SECTOR(x, y)][0].usWaterType == WATER_NONE) continue;

			CHAR8 bFile[256];
			gfUseAlternateMap = (SectorInfo[SECTOR(x, y)].uiFlags & SF_USE_ALTERNATE_MAP) != 0;
			GetMapFileName(x, y, 0, bFile, FALSE, TRUE);
			BOOLEAN exists = MapExists((UINT8*)bFile);
			gfUseAlternateMap = alternate;
			if (exists) { hasWater = TRUE; break; }
		}
	gfUseAlternateMap = alternate;
	sCampaignWaterCache = hasWater ? 1 : 0;
	return hasWater;
}

UINT8 GetWaterQuality(INT16 asMapX, INT16 asMapY, INT8 asMapZ)
{
	if (asMapX < 1 || asMapX > 16 || asMapY < 1 || asMapY > 16) return WATER_NONE;

	UINT8 waterquality = WATER_NONE;
	UINT8 ubSectorId = SECTOR(asMapX, asMapY);
	const BOOLEAN fCampaignWater = CampaignHasConfiguredWater();
	if (asMapZ == 0)
		waterquality = SectorExternalData[ubSectorId][asMapZ].usWaterType;

	if (waterquality == WATER_NONE && !fCampaignWater)
	{
		if (asMapZ == 0 && (SectorHasCantina(ubSectorId) || GetTownIdForSector(asMapX, asMapY) != BLANK_SECTOR)) return WATER_DRINKABLE;
		if (asMapX == gWorldSectorX && asMapY == gWorldSectorY && asMapZ == gbWorldSectorZ &&
			gfWorldLoaded && gpWorldLevelData != NULL && WORLD_MAX > 0 && LoadedSectorHasWater())
			return WATER_DRINKABLE;
	}
	return waterquality;
}

static BOOLEAN IsValidFoodItem(UINT16 id);

static INT64 WaterDrumPoints(OBJECTTYPE* pDrum)
{
	INT64 maxPoints = 0;
	if (pDrum && pDrum->exists() && HasItemFlag(pDrum->usItem, WATER_DRUM) && IsValidFoodItem(pDrum->usItem) &&
		Food[Item[pDrum->usItem].foodtype].bDrinkPoints > 0)
		for (INT16 slot = 0; slot < pDrum->ubNumberOfObjects; ++slot)
		{
			const INT64 points = ((*pDrum)[slot]->data.objectStatus - 1) * (INT64)Food[Item[pDrum->usItem].foodtype].bDrinkPoints;
			if (points > maxPoints) maxPoints = points;
		}
	return maxPoints;
}

static INT16 FindFullestDrumSlot(OBJECTTYPE* pDrum)
{
	INT16 bestSlot = -1;
	INT16 bestStatus = 1;
	if (pDrum && pDrum->exists() && HasItemFlag(pDrum->usItem, WATER_DRUM) && IsValidFoodItem(pDrum->usItem))
		for (INT16 slot = 0; slot < pDrum->ubNumberOfObjects; ++slot)
			if ((*pDrum)[slot]->data.objectStatus > bestStatus)
			{
				bestStatus = (*pDrum)[slot]->data.objectStatus;
				bestSlot = slot;
			}
	return bestSlot;
}

static BOOLEAN FillCanteenSlotFromDrums(OBJECTTYPE* pObj, INT16 slot, INT32 canteensize,
                                        OBJECTTYPE*& pWaterDrum, INT16& drumSlot, INT32& drumsize)
{
    while ((*pObj)[slot]->data.objectStatus < 100)
    {
        const INT64 ptsneeded = (INT64)(100 - (*pObj)[slot]->data.objectStatus) * canteensize;
        const INT64 ptsinwaterdrum = (INT64)((*pWaterDrum)[drumSlot]->data.objectStatus - 1) * drumsize;

        // OBJECTDATA::objectStatus is a persisted 1..100 integer with no sub-percent storage;
        // rounding remaining drum status down matches upstream JA2 1.13 and prevents free-water exploits.
        if (ptsneeded < ptsinwaterdrum)
        {
            (*pObj)[slot]->data.objectStatus = 100;
            (*pWaterDrum)[drumSlot]->data.objectStatus = max((INT16)1, min((INT16)100, (INT16)(1 + (ptsinwaterdrum - ptsneeded) / drumsize)));
        }
        else if (ptsinwaterdrum >= canteensize)
        {
            const INT64 addedStatus = min((INT64)(100 - (*pObj)[slot]->data.objectStatus), ptsinwaterdrum / canteensize);
            const INT64 transferredPts = addedStatus * canteensize;
            (*pObj)[slot]->data.objectStatus = (INT16)((*pObj)[slot]->data.objectStatus + addedStatus);
            (*pWaterDrum)[drumSlot]->data.objectStatus = max((INT16)1, (INT16)((ptsinwaterdrum - transferredPts) / drumsize + 1));
        }
        else
            break;

        (*pObj)[slot]->data.bTemperature = ((*pObj)[slot]->data.bTemperature + (*pWaterDrum)[drumSlot]->data.bTemperature) / 2;

        pWaterDrum = GetUsableWaterDrumInSector();
        drumSlot = FindFullestDrumSlot(pWaterDrum);
        if (drumSlot < 0) return FALSE;
        drumsize = Food[Item[pWaterDrum->usItem].foodtype].bDrinkPoints;
        if (drumsize <= 0) return FALSE;
    }
    return TRUE;
}

void SectorFillCanteens( void )
{
	// no functionality if not in tactical or in combat, or nobody is here
	// can be called from a messagebox, thus the check for MSG_BOX_SCREEN
	if ( (guiCurrentScreen != GAME_SCREEN && guiCurrentScreen != MSG_BOX_SCREEN) || (gTacticalStatus.uiFlags & INCOMBAT) || gusSelectedSoldier == NOBODY )
		return;

	// determine if there are any patches of water in this sector.
	// If so, fill up all refillable water containers (= canteens) (there is no way to check if this is actually fresh water, we just assume it is)
	// If not, see if there is a water drum, and fill up the canteens from that one
	UINT8 waterquality = GetWaterQuality(gWorldSectorX, gWorldSectorY, gbWorldSectorZ);

	// search for a water drum
	BOOLEAN waterdrumfound = FALSE;
	OBJECTTYPE* pWaterDrum = GetUsableWaterDrumInSector();
	if ( pWaterDrum && (pWaterDrum->exists()) )
		waterdrumfound = TRUE;

	// drink from sector if water is ok, or it is poisonous but we haven't found a useable water drum
	if ( waterquality == WATER_DRINKABLE || (waterquality == WATER_POISONOUS && !waterdrumfound) )
	{
		// the temperature of the water in this sector (temperature reflects the quality)
		FLOAT addtemperature = OVERHEATING_MAX_TEMPERATURE;

		// if the water in this sector is poisoned, we add a different temperature - resulting in worsening of the item's decay status
		if ( waterquality == WATER_POISONOUS )
			addtemperature = FOOD_WATER_POISONOUS_TEMPERATURE;

		// first step: fill all canteens in inventories
		INT8									bMercID, bLastTeamID;
		SOLDIERTYPE *							pSoldier = NULL;

		bMercID = gTacticalStatus.Team[ gbPlayerNum ].bFirstID;
		bLastTeamID = gTacticalStatus.Team[ gbPlayerNum ].bLastID;

		// loop through all mercs
		for ( pSoldier = MercPtrs[ bMercID ]; bMercID <= bLastTeamID; ++bMercID, pSoldier++)
		{
			//if the merc is in this sector
			if ( pSoldier->bActive && pSoldier->ubProfile != NO_PROFILE && pSoldier->bInSector && ( pSoldier->sSectorX == gWorldSectorX ) && ( pSoldier->sSectorY == gWorldSectorY ) && ( pSoldier->bSectorZ == gbWorldSectorZ) )
			{
				INT8 invsize = (INT8)pSoldier->inv.size();									// remember inventorysize, so we don't call size() repeatedly

				for ( INT8 bLoop = 0; bLoop < invsize; ++bLoop)								// ... for all items in our inventory ...
				{
					// ... if Item exists and is canteen (that can have drink points) ...
					if (pSoldier->inv[bLoop].exists() == true && IsValidFoodItem(pSoldier->inv[bLoop].usItem) && Item[pSoldier->inv[bLoop].usItem].canteen && Food[Item[pSoldier->inv[bLoop].usItem].foodtype].bDrinkPoints > 0)
					{
						OBJECTTYPE* pObj = &(pSoldier->inv[bLoop]);							// ... get pointer for this item ...

						if ( pObj != NULL )													// ... if pointer is not obviously useless ...
						{
							for(INT16 i = 0; i < pObj->ubNumberOfObjects; ++i)				// ... there might be multiple items here (item stack), so for each one ...
							{
								UINT16 status = (*pObj)[i]->data.objectStatus;
								UINT16 statusmmissing = max(0, 100 - status);
								FLOAT temperature = (*pObj)[i]->data.bTemperature;
																
								(*pObj)[i]->data.objectStatus = 100;						// refill canteen
								(*pObj)[i]->data.bTemperature = (status * temperature + statusmmissing * addtemperature)/100;
							}
						}
					}
				}

				// it would be pretty pointless to fill our canteens and then not to drink from them even though we are hungry. If there is an unlimited water source in this sector, drink from our 
				// freshly filled canteens. Thus calling this function repeatedly will cause us to drink till we're full, and restore our canteens to full level
				if ( gGameOptions.fFoodSystem )
					EatFromInventory( pSoldier, TRUE );
			}
		}

		// second step: fill canteens in sector
		for( UINT32 uiCount = 0; uiCount < guiNumWorldItems; ++uiCount )				// ... for all items in the world ...
		{
			if( gWorldItems[ uiCount ].fExists )										// ... if item exists ...
			{
				// ... if Item exists and is a canteen (only those are refillable) ...
				if ( IsValidFoodItem(gWorldItems[ uiCount ].object.usItem) && Item[gWorldItems[ uiCount ].object.usItem].canteen && Food[Item[gWorldItems[ uiCount ].object.usItem].foodtype].bDrinkPoints > 0)
				{
					OBJECTTYPE* pObj = &(gWorldItems[ uiCount ].object);				// ... get pointer for this item ...

					if ( pObj != NULL )													// ... if pointer is not obviously useless ...
					{
						for(INT16 i = 0; i < pObj->ubNumberOfObjects; ++i)				// ... there might be multiple items here (item stack), so for each one ...
						{
							UINT16 status = (*pObj)[i]->data.objectStatus;
							UINT16 statusmmissing = max(0, 100 - status);
							FLOAT temperature = (*pObj)[i]->data.bTemperature;
																
							(*pObj)[i]->data.objectStatus = 100;						// refill canteen
							(*pObj)[i]->data.bTemperature = (status * temperature + statusmmissing * addtemperature)/100;
						}
					}
				}
			}
		}
	}
	else if ( waterdrumfound )
	{
		INT16 drumSlot = FindFullestDrumSlot(pWaterDrum);
		if (drumSlot < 0) return;
		if (!IsValidFoodItem(pWaterDrum->usItem) || Food[Item[pWaterDrum->usItem].foodtype].bDrinkPoints <= 0) return;
		INT32 drumsize = Food[Item[pWaterDrum->usItem].foodtype].bDrinkPoints;

		// first step: fill all canteens in inventories
		INT8									bMercID, bLastTeamID;
		SOLDIERTYPE *							pSoldier = NULL;

		bMercID = gTacticalStatus.Team[ gbPlayerNum ].bFirstID;
		bLastTeamID = gTacticalStatus.Team[ gbPlayerNum ].bLastID;

		// loop through all mercs
		for ( pSoldier = MercPtrs[ bMercID ]; bMercID <= bLastTeamID; ++bMercID, pSoldier++)
		{
			//if the merc is in this sector
			if ( pSoldier->bActive && pSoldier->ubProfile != NO_PROFILE && pSoldier->bInSector && ( pSoldier->sSectorX == gWorldSectorX ) && ( pSoldier->sSectorY == gWorldSectorY ) && ( pSoldier->bSectorZ == gbWorldSectorZ) )
			{
				INT8 invsize = (INT8)pSoldier->inv.size();								// remember inventorysize, so we don't call size() repeatedly

				for ( INT8 bLoop = 0; bLoop < invsize; ++bLoop)							// ... for all items in our inventory ...
				{
					// ... if Item exists and is canteen and is NOT a water drum...
					if (pSoldier->inv[bLoop].exists() == true && IsValidFoodItem(pSoldier->inv[bLoop].usItem) && Item[pSoldier->inv[bLoop].usItem].canteen && (Food[Item[pSoldier->inv[bLoop].usItem].foodtype].bDrinkPoints > 0) && !HasItemFlag(pSoldier->inv[bLoop].usItem, (WATER_DRUM)))
					{
						OBJECTTYPE* pObj = &(pSoldier->inv[bLoop]);							// ... get pointer for this item ...

						if ( pObj != NULL && pObj->exists() )								// ... if pointer is not obviously useless ...
						{
							INT32 canteensize = Food[Item[pObj->usItem].foodtype].bDrinkPoints;

							for(INT16 i = 0; i < pObj->ubNumberOfObjects; ++i)			// ... there might be multiple items here (item stack), so for each one ...
							{
								if (!FillCanteenSlotFromDrums(pObj, i, canteensize, pWaterDrum, drumSlot, drumsize)) return;
							}
						}
					}
				}
			}
		}

		// second step: fill canteens in sector
		for( UINT32 uiCount = 0; uiCount < guiNumWorldItems; ++uiCount )				// ... for all items in the world ...
		{
			if( gWorldItems[ uiCount ].fExists )										// ... if item exists ...
			{
				// ... if Item exists and is a canteen (only those are refillable) ...
				if ( IsValidFoodItem(gWorldItems[ uiCount ].object.usItem) && Item[gWorldItems[ uiCount ].object.usItem].canteen )
				{
					OBJECTTYPE* pObj = &(gWorldItems[ uiCount ].object);				// ... get pointer for this item ...

					if ( pObj != NULL && pObj->exists() )								// ... if pointer is not obviously useless ...
					{
						if ( (Food[Item[pObj->usItem].foodtype].bDrinkPoints > 0) && !HasItemFlag(pObj->usItem, (WATER_DRUM)) )					// ... if item is NOT a water drum...
						{
							INT32 canteensize = Food[Item[pObj->usItem].foodtype].bDrinkPoints;

							for(INT16 i = 0; i < pObj->ubNumberOfObjects; ++i)			// ... there might be multiple items here (item stack), so for each one ...
							{
								if (!FillCanteenSlotFromDrums(pObj, i, canteensize, pWaterDrum, drumSlot, drumsize)) return;
							}
						}
					}
				}
			}
		}
	}
}

OBJECTTYPE* GetUsableWaterDrumInSector( void )
{
	OBJECTTYPE* pFullestDrum = NULL;
	INT64 maxPoints = 0;
	for( UINT32 uiCount = 0; uiCount < guiNumWorldItems; ++uiCount )				// ... for all items in the world ...
	{
		if( gWorldItems[ uiCount ].fExists )										// ... if item exists ...
		{
			// ... if Item exists and is a canteen (only those are refillable) ...
			if ( Item[gWorldItems[ uiCount ].object.usItem].canteen )
			{
				OBJECTTYPE* pObj = &(gWorldItems[ uiCount ].object);				// ... get pointer for this item ...

				if ( pObj != NULL && pObj->exists() )								// ... if pointer is not obviously useless ...
				{
					if ( HasItemFlag(pObj->usItem, (WATER_DRUM)) )					// ... if item is a water drum...
					{
						for(INT16 i = 0; i < pObj->ubNumberOfObjects; ++i)			// ... there might be multiple items here (item stack), so for each one ...
						{
							if ( (*pObj)[i]->data.objectStatus > 1 )				// ... and status is > 1 (1 means that it is empty, but still usable)
							{
								const INT64 points = WaterDrumPoints(pObj);
								if (points > maxPoints)
								{
									maxPoints = points;
									pFullestDrum = pObj;
								}
							}
						}
					}
				}
			}
		}
	}

	return( pFullestDrum );
}

// soldier refills canteen while auto-consuming. Only clean sector water souces are consumed, and sector inventory is not touched (sector is likely not loaded)
void SoldierAutoFillCanteens(SOLDIERTYPE *pSoldier)
{
	// no functionality if in combat, invalid/travelling/asleep/non-profile soldier
	if ( (gTacticalStatus.uiFlags & INCOMBAT) || !pSoldier || !pSoldier->bActive || pSoldier->flags.fMercAsleep || pSoldier->ubProfile == NO_PROFILE )
		return;

	// determine if there are any patches of water in this sector.
	// If so, fill up all refillable water containers (= canteens)
	UINT8 waterquality = GetWaterQuality(pSoldier->sSectorX, pSoldier->sSectorY, pSoldier->bSectorZ);

	// drink from sector only if water is ok - this happens automatically, so if we use poisoned water, we will slowly poison ourselves without the player noticing
	if ( waterquality == WATER_DRINKABLE )
	{
		// the temperature of the water in this sector (temperature reflects the quality)
		FLOAT addtemperature = OVERHEATING_MAX_TEMPERATURE;

		// first step: fill all canteens in inventories	
		INT8 invsize = (INT8)pSoldier->inv.size();									// remember inventorysize, so we don't call size() repeatedly
		for ( INT8 bLoop = 0; bLoop < invsize; ++bLoop)								// ... for all items in our inventory ...
		{
			// ... if Item exists and is canteen (that can have drink points) ...
			if (pSoldier->inv[bLoop].exists() == true && IsValidFoodItem(pSoldier->inv[bLoop].usItem) && Item[pSoldier->inv[bLoop].usItem].canteen && Food[Item[pSoldier->inv[bLoop].usItem].foodtype].bDrinkPoints > 0)
			{
				OBJECTTYPE* pObj = &(pSoldier->inv[bLoop]);							// ... get pointer for this item ...

				if ( pObj != NULL )													// ... if pointer is not obviously useless ...
				{
					for(INT16 i = 0; i < pObj->ubNumberOfObjects; ++i)				// ... there might be multiple items here (item stack), so for each one ...
					{
						UINT16 status = (*pObj)[i]->data.objectStatus;
						UINT16 statusmmissing = max(0, 100 - status);
						FLOAT temperature = (*pObj)[i]->data.bTemperature;
																
						(*pObj)[i]->data.objectStatus = 100;						// refill canteen
						(*pObj)[i]->data.bTemperature = (status * temperature + statusmmissing * addtemperature)/100;
					}
				}
			}
		}
	}
}

BOOLEAN HasFoodInInventory( SOLDIERTYPE *pSoldier, BOOLEAN fCheckFood, BOOLEAN fCheckDrink )
{
	if ( !pSoldier )
		return FALSE;

	if ( !fCheckFood && !fCheckDrink )
		return TRUE;

	// search for food in our inventory
	INT8 invsize = (INT8)pSoldier->inv.size( );									// remember inventorysize, so we don't call size() repeatedly
	for ( INT8 bLoop = 0; bLoop < invsize; ++bLoop )							// ... for all items in our inventory ...
	{
		// ... if Item exists and is food ...
		if ( pSoldier->inv[bLoop].exists( ) && Item[pSoldier->inv[bLoop].usItem].foodtype > 0 )
		{
			if ( fCheckFood && Food[Item[pSoldier->inv[bLoop].usItem].foodtype].bFoodPoints )
				return TRUE;

			if ( fCheckDrink && Food[Item[pSoldier->inv[bLoop].usItem].foodtype].bDrinkPoints )
			{
				if ( Item[pSoldier->inv[bLoop].usItem].canteen )
				{
					// empty canteens retain 1% status, so check ether something is in them
					if ( pSoldier->inv[bLoop][0]->data.objectStatus > 1 )
						return TRUE;
				}
				else
					return TRUE;
			}
		}
	}

	return FALSE;
}
static BOOLEAN IsValidFoodItem(UINT16 id)
{
	return id > 0 && id < MAXITEMS && Item[id].foodtype > 0 && Item[id].foodtype < FOOD_TYPE_MAX;
}

static bool AsciiCaseEq(const char* a, const char* b)
{
	while (*a && *b)
	{
		unsigned char x = (unsigned char)*a++, y = (unsigned char)*b++;
		if (x >= 'A' && x <= 'Z') x += 'a' - 'A';
		if (y >= 'A' && y <= 'Z') y += 'a' - 'A';
		if (x != y) return false;
	}
	return *a == *b;
}

static const char* KitchenTileName(UINT16 index, UINT16 &sub)
{
	if (giCurrentTilesetID < 0 || giCurrentTilesetID >= MAX_TILESETS || giCurrentTilesetID >= gubNumSets) return NULL;
	if (index >= NUMBEROFTILES || !GetSubIndexFromTileIndex(index, &sub)) return NULL;
	UINT32 type = gTileDatabase[index].fType;
	if (type >= NUMBEROFTILETYPES) return NULL;
	const char* name = gTilesets[giCurrentTilesetID].TileSurfaceFilenames[type];
	if (!*name) name = gTilesets[TLS_GENERIC_1].TileSurfaceFilenames[type];
	const char* base = name;
	for (const char* p = name; *p; ++p) if (*p == '/' || *p == '\\') base = p + 1;
	return base;
}

KitchenFixtureKind ClassifyKitchenTile(const char* name, UINT16 n)
{
	if (!name) return KITCHEN_FIXTURE_NONE;
	for (const char* p = name; *p; ++p) if (*p == '/' || *p == '\\') name = p + 1;
#define NAME(s) AsciiCaseEq(name, s)
#define RANGE(a,b) (n >= (a) && n <= (b))
	if (NAME("furn_6.sti")) { if (RANGE(19,22)) return KITCHEN_FIXTURE_FRIDGE; if (RANGE(7,18)) return KITCHEN_FIXTURE_CUPBOARD; if (RANGE(23,24)) return KITCHEN_FIXTURE_STOVE; if (RANGE(1,2)) return KITCHEN_FIXTURE_TABLE; }
	if (NAME("furn_4.sti") && RANGE(14,15)) return KITCHEN_FIXTURE_STOVE;
	if (NAME("m-furn1.sti")) { if (RANGE(1,4) || RANGE(15,20)) return KITCHEN_FIXTURE_MESS_HALL; if (RANGE(5,12)) return KITCHEN_FIXTURE_OUTPOST_CRATE; }
	if (NAME("h-cafe.sti") && (RANGE(1,2) || RANGE(5,10))) return KITCHEN_FIXTURE_MESS_HALL;
	if (NAME("lawless.sti")) { if (n == 1) return KITCHEN_FIXTURE_STOVE; if (n == 8 || RANGE(13,24)) return KITCHEN_FIXTURE_BAR; }
	if (NAME("lawless2.sti") && (RANGE(4,6) || RANGE(15,24))) return KITCHEN_FIXTURE_BAR;
	if (NAME("lawless4.sti") && (RANGE(8,9) || RANGE(16,18))) return KITCHEN_FIXTURE_SHOP_SHELF;
	if (NAME("shop.sti")) { if (RANGE(7,10)) return KITCHEN_FIXTURE_SHOP_COOLER; if (RANGE(1,2)) return KITCHEN_FIXTURE_SHOP_SHELF; }
	if ((NAME("hilfurn1.sti") && (RANGE(1,2) || RANGE(19,20))) || (NAME("p-furn4.sti") && RANGE(9,10)) || (NAME("basefrn1.sti") && RANGE(7,8))) return KITCHEN_FIXTURE_TABLE;
	if (NAME("basefrn1.sti") && RANGE(16,19)) return KITCHEN_FIXTURE_OUTPOST_CRATE;
#undef NAME
#undef RANGE
	return KITCHEN_FIXTURE_NONE;
}

static BOOLEAN SectorHasCantina(UINT8 sector)
{
	for (UINT16 i = 0; i < NUM_FACILITY_TYPES && i < MAX_NUM_FACILITY_TYPES; ++i)
		if (gFacilityLocations[sector][i].fFacilityHere && gFacilityTypes[i].AssignmentData[FAC_FOOD].sCantinaFoodModifier > 0) return TRUE;
	return FALSE;
}

void ResetSectorWaterCache()
{
	sCampaignWaterCache = -1;
}

static STRUCTURE* FirstGroundBlockingStructure(INT32 gridNo)
{
	for (STRUCTURE* s = FindStructure(gridNo, STRUCTURE_BLOCKSMOVES); s; s = FindNextStructure(s, STRUCTURE_BLOCKSMOVES))
	{
		if (!(s->fFlags & (STRUCTURE_PERSON | STRUCTURE_CORPSE)) && s->sCubeOffset == STRUCTURE_ON_GROUND)
			return s;
	}
	return NULL;
}

static BOOLEAN LoadedSectorHasWater()
{
	if (!gfWorldLoaded || !gpWorldLevelData || WORLD_MAX <= 0) return FALSE;
	BOOLEAN result = FALSE;
	for (INT32 g = 0; g < WORLD_MAX; ++g)
	{
		UINT8 terrain = GetTerrainType(g);
		if (TERRAIN_IS_WATER(terrain) && GridNoOnVisibleWorldTile(g))
		{
			const INT32 neighbors[] = { g - 1, g + 1, g - WORLD_COLS, g + WORLD_COLS };
			for (size_t i = 0; i < sizeof(neighbors) / sizeof(neighbors[0]); ++i)
			{
				const INT32 adj = neighbors[i];
				if ((i < 2 && adj / WORLD_COLS != g / WORLD_COLS) || TileIsOutOfBounds(adj))
					continue;
				if (GridNoOnVisibleWorldTile(adj) && !TERRAIN_IS_WATER(GetTerrainType(adj)) && !FirstGroundBlockingStructure(adj))
				{
					result = TRUE;
					break;
				}
			}
			if (result) break;
		}
		for (LEVELNODE* node = gpWorldLevelData[g].pStructHead; node; node = node->pNext)
		{
			UINT16 n; const char* name = KitchenTileName(node->usIndex, n);
			if (name && ((AsciiCaseEq(name, "furn_9.sti") && n >= 1 && n <= 16) || (AsciiCaseEq(name, "p-furn3.sti") && n >= 10 && n <= 14))) { result = TRUE; break; }
		}
		if (result) break;
	}
	return result;
}

extern INT32 FindNearestReachableWalkableGrid(INT32 startGrid);

INT32 FindNearestWalkableGroundGrid(INT32 startGrid)
{
	if (!gpWorldLevelData || WORLD_MAX <= 0) return -1;
	const INT32 grid = FindNearestReachableWalkableGrid(startGrid);
	return TileIsOutOfBounds(grid) ? -1 : grid;
}

struct KitchenFixture
{
	INT32 base, sAdjFloor;
	STRUCTURE* baseStruct;
	KitchenFixtureKind kind;
	UINT32 room;
	BOOLEAN fOpenable, fOpen;
	INT8 ubHeight;
};

static INT32 KitchenAdjacentFloor(INT32 base)
{
	if (base < 0 || base >= WORLD_MAX || !GridNoOnVisibleWorldTile(base) || Water(base)) return -1;
	static const UINT8 directions[] = { NORTH, EAST, SOUTH, WEST };
	for (UINT8 dir : directions)
	{
		INT32 adj = NewGridNo(base, DirectionInc(dir));
		if (adj != base && adj >= 0 && adj < WORLD_MAX && GridNoOnVisibleWorldTile(adj) && !Water(adj) &&
			!FirstGroundBlockingStructure(adj) &&
			(!gusWorldRoomInfo[base] || gusWorldRoomInfo[adj] == gusWorldRoomInfo[base])) return adj;
	}
	return -1;
}

static UINT16 PickValidFood(const UINT16* ids, size_t count, BOOLEAN solidOnly = FALSE, BOOLEAN drinkOnly = FALSE)
{
	std::vector<UINT16> valid;
	for (size_t i = 0; i < count; ++i)
		if (IsValidFoodItem(ids[i]) && (!solidOnly || Food[Item[ids[i]].foodtype].bFoodPoints > 0) &&
			(!drinkOnly || Food[Item[ids[i]].foodtype].bDrinkPoints > 0)) valid.push_back(ids[i]);
	return valid.empty() ? 0 : valid[Random((UINT32)valid.size())];
}

static bool IsKitchenStructure(const STRUCTURE* p)
{
	return p->sCubeOffset == STRUCTURE_ON_GROUND &&
		!(p->fFlags & (STRUCTURE_ANYDOOR | STRUCTURE_WALLSTUFF | STRUCTURE_SWITCH));
}

static STRUCTURE* MatchKitchenStructure(INT32 gridNo, UINT16 index)
{
	const DB_STRUCTURE_REF* ref = index < NUMBEROFTILES ? gTileDatabase[index].pDBStructureRef : NULL;
	const UINT32 flags = STRUCTURE_OPENABLE | STRUCTURE_GENERIC;
	STRUCTURE* fallback = NULL;
	for (STRUCTURE* p = FindStructure(gridNo, flags); p; p = FindNextStructure(p, flags))
	{
		if (!IsKitchenStructure(p)) continue;
		if (ref && p->pDBStructureRef == ref) return p;
		if (!fallback) fallback = p;
	}
	return fallback;
}

static bool GetKitchenFixture(STRUCTURE* p, KitchenFixtureKind kind, KitchenFixture& f)
{
	STRUCTURE* baseStruct = FindBaseStructure(p);
	if (!baseStruct || !IsKitchenStructure(baseStruct)) return false;
	const INT32 base = baseStruct->sGridNo;
	const INT32 adj = KitchenAdjacentFloor(base);
	if (adj < 0) return false;

	f.base = base;
	f.sAdjFloor = adj;
	f.baseStruct = baseStruct;
	f.kind = kind;
	f.room = gusWorldRoomInfo[base];
	f.fOpenable = (baseStruct->fFlags & STRUCTURE_OPENABLE) != 0;
	f.fOpen = (baseStruct->fFlags & STRUCTURE_OPEN) != 0;
	f.ubHeight = StructureHeight(baseStruct);
	return true;
}

static BOOLEAN PlaceInContainer(const KitchenFixture& f, UINT16 id, std::vector<UINT8>& gridHasItem)
{
	if (!id || !f.baseStruct || !(f.baseStruct->fFlags & STRUCTURE_OPENABLE) ||
		FirstGroundBlockingStructure(f.base) != f.baseStruct) return FALSE;

	OBJECTTYPE obj;
	CreateItem(id, 100, &obj);
	if (!AddItemToPool(f.base, &obj, f.fOpen ? INVISIBLE : -2, 0, 0, 0)) return FALSE;
	gridHasItem[f.base] = 1;
	return TRUE;
}

static BOOLEAN PlaceOnSurface(INT32 gridNo, STRUCTURE* expectedStruct, UINT16 id, std::vector<UINT8>& gridHasItem)
{
	if (!id || gridNo < 0 || (size_t)gridNo >= gridHasItem.size() || gridHasItem[gridNo]) return FALSE;
	if (FirstGroundBlockingStructure(gridNo) != expectedStruct) return FALSE;
	if (expectedStruct && (!(expectedStruct->fFlags & STRUCTURE_GENERIC) ||
		(expectedStruct->fFlags & STRUCTURE_OPENABLE))) return FALSE;
	OBJECTTYPE obj;
	CreateItem(id, 100, &obj);
	if (!AddItemToPool(gridNo, &obj, INVISIBLE, 0, 0, 0)) return FALSE;
	gridHasItem[gridNo] = 1;
	return TRUE;
}

void PopulateSectorKitchenFood(INT16 sSectorX, INT16 sSectorY, INT8 bSectorZ)
{
	ResetSectorWaterCache();
	if (!gGameOptions.fFoodSystem || !gpWorldLevelData || !gusWorldRoomInfo || WORLD_MAX <= 0) return;
	std::vector<UINT8> roomHasFood(65536, 0), gridHasItem(WORLD_MAX, 0), seenFixture(WORLD_MAX, 0), seenContainer(WORLD_MAX, 0);
	UINT32 sectorFoodCount = 0;
	for (UINT32 i = 0; i < guiNumWorldItems; ++i)
	{
		if (!gWorldItems[i].fExists) continue;
		INT32 grid = gWorldItems[i].sGridNo;
		if (gWorldItems[i].ubLevel == 0 && grid >= 0 && grid < WORLD_MAX) gridHasItem[grid] = 1;
		UINT16 id = gWorldItems[i].object.usItem;
		if (gWorldItems[i].ubLevel == 0 && IsValidFoodItem(id) && Food[Item[id].foodtype].bFoodPoints > 0)
		{
			++sectorFoodCount;
			if (grid >= 0 && grid < WORLD_MAX)
			{
				UINT32 room = gusWorldRoomInfo[grid];
				if (room < roomHasFood.size()) roomHasFood[room] = 1;
			}
		}
	}
	std::vector<KitchenFixture> fixtures, indoorContainers;
	for (INT32 g = 0; g < WORLD_MAX; ++g)
	{
		for (STRUCTURE* p = FindStructure(g, STRUCTURE_OPENABLE); p; p = FindNextStructure(p, STRUCTURE_OPENABLE))
		{
			KitchenFixture f;
			if (!IsKitchenStructure(p) || !GetKitchenFixture(p, KITCHEN_FIXTURE_NONE, f)) continue;
			if (!f.fOpenable || !f.room || seenContainer[f.base] || FirstGroundBlockingStructure(f.base) != f.baseStruct) continue;
			indoorContainers.push_back(f);
			seenContainer[f.base] = 1;
		}

		for (LEVELNODE* node = gpWorldLevelData[g].pStructHead; node; node = node->pNext)
		{
			UINT16 sub = 0;
			const char* name = KitchenTileName(node->usIndex, sub);
			const KitchenFixtureKind kind = ClassifyKitchenTile(name, sub);
			if (kind == KITCHEN_FIXTURE_NONE) continue;

			STRUCTURE* p = MatchKitchenStructure(g, node->usIndex);
			KitchenFixture f;
			if (!p || !GetKitchenFixture(p, kind, f) || seenFixture[f.base]) continue;
			if (kind != KITCHEN_FIXTURE_STOVE && FirstGroundBlockingStructure(f.base) != f.baseStruct) continue;
			fixtures.push_back(f);
			seenFixture[f.base] = 1;
		}
	}
	std::vector<std::vector<KitchenFixture> > groups;
	std::vector<KitchenFixture> outposts;
	for (size_t i = 0; i < fixtures.size(); ++i)
	{
		const KitchenFixture& f = fixtures[i];
		if (f.kind == KITCHEN_FIXTURE_OUTPOST_CRATE) { if (f.fOpenable) outposts.push_back(f); continue; }
		if (f.room > 0 && f.room < roomHasFood.size() && roomHasFood[f.room]) continue;
		size_t group = 0;
		for (; group < groups.size(); ++group)
		{
			bool match = false;
			for (size_t j = 0; j < groups[group].size(); ++j)
			{
				const KitchenFixture& other = groups[group][j];
				if (f.room != other.room) continue;
				if (f.room || (abs(f.base % WORLD_COLS - other.base % WORLD_COLS) <= 6 && abs(f.base / WORLD_COLS - other.base / WORLD_COLS) <= 6)) { match = true; break; }
			}
			if (match) break;
		}
		if (group == groups.size()) groups.push_back(std::vector<KitchenFixture>());
		groups[group].push_back(f);
	}
	static const UINT16 pantry[] = {1553,1554,1555,1558,1583,1582,1544,1545};
	static const UINT16 fridge[] = {1572,1571,1570,1559,1552,1550,1564,1568,1567,1553,1558};
	static const UINT16 mess[] = {1545,1546,1560,1563,1544,1575,1570,214};
	static const UINT16 bar[] = {1570,1549,1550,1551,1553,1575,1571};
	static const UINT16 shop[] = {1553,1558,1555,1583,1567,1572,1571,1570,1573,214};
	UINT32 spawned = 0, groupsStocked = 0;
	for (size_t n = 0; n < groups.size() && spawned < 16; ++n)
	{
		if (!((sectorFoodCount == 0 && groupsStocked == 0) || Random(100) < 85)) continue;
		std::vector<KitchenFixture>& group = groups[n];
		const UINT16* theme = fridge; size_t themeSize = sizeof(fridge)/sizeof(fridge[0]);
		for (size_t j = 0; j < group.size(); ++j)
		{
			if (group[j].kind == KITCHEN_FIXTURE_BAR) { theme = bar; themeSize = sizeof(bar)/sizeof(bar[0]); break; }
			if (group[j].kind == KITCHEN_FIXTURE_SHOP_SHELF || group[j].kind == KITCHEN_FIXTURE_SHOP_COOLER) { theme = shop; themeSize = sizeof(shop)/sizeof(shop[0]); break; }
			if (group[j].kind == KITCHEN_FIXTURE_MESS_HALL) { theme = mess; themeSize = sizeof(mess)/sizeof(mess[0]); }
		}
		UINT16 items[3] = { PickValidFood(pantry, sizeof(pantry)/sizeof(pantry[0]), TRUE), PickValidFood(theme, themeSize), PickValidFood(theme, themeSize) };
		UINT32 count = 2 + Random(2), placed = 0;
		UINT32 nextItem = 0;
		const KitchenFixture* container = NULL;
		int bestPriority = 6;
		for (const KitchenFixture& f : group)
		{
			if (!f.fOpenable || FirstGroundBlockingStructure(f.base) != f.baseStruct) continue;
			int priority = 2;
			if (f.kind == KITCHEN_FIXTURE_FRIDGE) priority = 0;
			else if (f.kind == KITCHEN_FIXTURE_CUPBOARD || f.kind == KITCHEN_FIXTURE_SHOP_COOLER) priority = 1;
			if (gridHasItem[f.base]) priority += 3;
			if (priority < bestPriority)
			{
				container = &f;
				bestPriority = priority;
			}
		}
		if (container)
		{
			UINT32 containerCount = count;
			bool surface = Random(100) < 35;
			if (surface && containerCount > 1) --containerCount;
			for (; nextItem < containerCount && spawned < 16; ++nextItem)
			{
				if (PlaceInContainer(*container, items[nextItem], gridHasItem))
				{
					++spawned;
					++placed;
				}
			}
			if (!surface) count = containerCount;
		}
		UINT32 surfaceLimit = container ? 1 : 2, surfaces = 0;
		bool hasTable = false;
		for (size_t j = 0; j < group.size(); ++j)
		{
			const KitchenFixture& f = group[j];
			if (f.fOpenable || f.ubHeight > 2 || gridHasItem[f.base] || !(f.baseStruct->fFlags & STRUCTURE_GENERIC) ||
				FirstGroundBlockingStructure(f.base) != f.baseStruct) continue;
			if (f.kind == KITCHEN_FIXTURE_TABLE || f.kind == KITCHEN_FIXTURE_MESS_HALL ||
				f.kind == KITCHEN_FIXTURE_BAR || f.kind == KITCHEN_FIXTURE_SHOP_SHELF)
			{
				hasTable = true;
				while (nextItem < count && items[nextItem] == 0) ++nextItem;
				if (nextItem < count && surfaces < surfaceLimit && spawned < 16 &&
					PlaceOnSurface(f.base, f.baseStruct, items[nextItem], gridHasItem))
				{
					++nextItem;
					++placed;
					++spawned;
					++surfaces;
				}
			}
		}
		if (!container && !hasTable)
			for (size_t j = 0; j < group.size() && placed < 2 && spawned < 16; ++j)
			{
				while (nextItem < count && items[nextItem] == 0) ++nextItem;
				if (nextItem == count)
					break;
				if (group[j].kind == KITCHEN_FIXTURE_STOVE && PlaceOnSurface(group[j].sAdjFloor, NULL, items[nextItem], gridHasItem))
				{
					++nextItem;
					++placed;
					++spawned;
				}
			}
		if (placed) ++groupsStocked;
	}
	const bool arrival = bSectorZ == 0 && sSectorX == gGameExternalOptions.ubDefaultArrivalSectorX && sSectorY == gGameExternalOptions.ubDefaultArrivalSectorY;
	if (!groupsStocked && !sectorFoodCount)
	{
		const std::vector<KitchenFixture>& containers = outposts.empty() ? indoorContainers : outposts;
		const bool surfaceSector = bSectorZ == 0 && sSectorX >= 1 && sSectorX <= 16 && sSectorY >= 1 && sSectorY <= 16;
		if (Random(100) < 80 || arrival || (surfaceSector &&
			(GetTownIdForSector(sSectorX, sSectorY) != BLANK_SECTOR || SectorHasCantina(SECTOR(sSectorX, sSectorY)))))
		{
			static const UINT16 ration[] = {1545,1546,1544,1553,1558}, drinks[] = {1570,214};
			const KitchenFixture* selected[2];
			size_t count = 0;
			for (int occupied = 0; occupied <= 1 && count < 2; ++occupied)
			{
				for (const KitchenFixture& c : containers)
				{
					if (gridHasItem[c.base] != occupied || FirstGroundBlockingStructure(c.base) != c.baseStruct) continue;
					selected[count++] = &c;
					if (count == 2) break;
				}
			}
			for (size_t i = 0; i < count && spawned < 16; ++i)
			{
				const KitchenFixture& c = *selected[i];
				UINT16 id = PickValidFood(ration, sizeof(ration)/sizeof(ration[0]), TRUE, FALSE);
				if (PlaceInContainer(c, id, gridHasItem)) ++spawned;
				if (spawned < 16 && Random(2) &&
					PlaceInContainer(c, PickValidFood(drinks, sizeof(drinks)/sizeof(drinks[0]), FALSE, TRUE), gridHasItem)) ++spawned;
			}
		}
		if (arrival && !spawned)
		{
			INT32 grid = gGameExternalOptions.iInitialMercArrivalLocation;
			INT32 walkableGrid = FindNearestWalkableGroundGrid(grid);
			if (walkableGrid < 0) return;
			static const UINT16 ration[] = {1545, 1553, 1546, 1544};
			static const UINT16 drinks[] = {214, 1570};
			UINT16 ids[] = { PickValidFood(ration, 4, TRUE, FALSE), PickValidFood(drinks, 2, FALSE, TRUE) };
			for (size_t i = 0; i < 2; ++i) if (ids[i])
			{
				OBJECTTYPE obj; CreateItem(ids[i], 100, &obj);
				AddItemToPool(walkableGrid, &obj, VISIBLE, 0, 0, 0);
			}
		}
	}
}

void EnsureMercStartingFood(SOLDIERTYPE *pSoldier)
{
	if (!gGameOptions.fFoodSystem || !pSoldier || !pSoldier->bActive || pSoldier->bTeam != gbPlayerNum || AM_AN_EPC(pSoldier) || pSoldier->ubProfile == ROBOT || IsVehicle(pSoldier)) return;
	OBJECTTYPE obj;
	static const UINT16 drinks[] = {214, 1570};
	static const UINT16 rations[] = {1545, 1553, 1546, 1544};
	UINT16 drinkId = IsValidFoodItem(214) && Food[Item[214].foodtype].bDrinkPoints > 0 ? 214 : PickValidFood(drinks, 2, FALSE, TRUE);
	UINT16 foodId = IsValidFoodItem(1545) && Food[Item[1545].foodtype].bFoodPoints > 0 ? 1545 : PickValidFood(rations, 4, TRUE, FALSE);
	if (!HasFoodInInventory(pSoldier, FALSE, TRUE) && drinkId) { CreateItem(drinkId, 100, &obj); AutoPlaceObject(pSoldier, &obj, FALSE); }
	if (!HasFoodInInventory(pSoldier, TRUE, FALSE) && foodId) { CreateItem(foodId, 100, &obj); AutoPlaceObject(pSoldier, &obj, FALSE); }
}

void MaybeAddEnemyFoodRation(SOLDIERCREATE_STRUCT *pCreateStruct)
{
	if (!gGameOptions.fFoodSystem || !pCreateStruct || pCreateStruct->bTeam != ENEMY_TEAM) return;
	const bool humanEnemy = pCreateStruct->ubSoldierClass == SOLDIER_CLASS_ADMINISTRATOR ||
		pCreateStruct->ubSoldierClass == SOLDIER_CLASS_ARMY || pCreateStruct->ubSoldierClass == SOLDIER_CLASS_ELITE;
	if (!humanEnemy) return;

	constexpr INT8 BODY_RANDOM = -1;
	const INT8 body = pCreateStruct->bBodyType;
	if (!(body == BODY_RANDOM || (body >= REGMALE && body <= REGFEMALE) ||
		(body >= FATCIV && body <= CRIPPLECIV))) return;

	bool hasSolidFood = false, hasDrink = false;
	for (size_t s = 0; s < pCreateStruct->Inv.size(); ++s)
	{
		OBJECTTYPE& obj = pCreateStruct->Inv[s];
		if (!obj.exists() || !IsValidFoodItem(obj.usItem)) continue;
		hasSolidFood |= Food[Item[obj.usItem].foodtype].bFoodPoints > 0;
		hasDrink |= Food[Item[obj.usItem].foodtype].bDrinkPoints > 0;
	}
	static const UINT16 ration[] = {1545,1546,1544,1553,1558}, drinks[] = {214,1570};
	for (int type = 0; type < 2; ++type)
	{
		if ((type == 0 ? hasSolidFood : hasDrink) || Random(100) >= (type == 0 ? 20u : 12u)) continue;
		UINT16 id = type == 0 ? PickValidFood(ration, sizeof(ration)/sizeof(ration[0]), TRUE, FALSE) : PickValidFood(drinks, sizeof(drinks)/sizeof(drinks[0]), FALSE, TRUE);
		if (!id) continue;
		for (size_t s = BIGPOCK1POS; s <= SMALLPOCK8POS && s < pCreateStruct->Inv.size(); ++s)
		{
			OBJECTTYPE& slot = pCreateStruct->Inv[s];
			if ((slot.fFlags & OBJECT_NO_OVERWRITE) || slot.exists()) continue;
			CreateItem(id, 100, &slot);
			break;
		}
	}
}
