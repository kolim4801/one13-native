// Modified 2026-10-30 by the JA2 Native Port contributors: missing DifficultySettings.xml is not fatal; built-in r7609-equivalent defaults are used instead.
#ifdef PRECOMPILEDHEADERS
	#include "Tactical All.h"
#else
	#include "sgp.h"
	#include "Debug Control.h"
	#include "expat.h"
	#include "XML.h"
	#include "Interface.h"
	#include "Text.h"
	#include "GameInitOptionsScreen.h"
#endif

struct
{
	PARSE_STAGE	curElement;

	CHAR8		szCharData[MAX_CHAR_DATA_LENGTH+1];
	DIFFICULTY_SETTINGS_VALUES	curDifficultySettings;
	DIFFICULTY_SETTINGS_VALUES *	curArray;

	UINT32			maxArraySize;
	UINT32			curIndex;
	UINT32			currentDepth;
	UINT32			maxReadDepth;
}
typedef difficultySettingsParseData;

BOOLEAN DifficultySettings_TextOnly;

static void XMLCALL
DifficultySettingsParseDataStartElementHandle(void *userData, const XML_Char *name, const XML_Char **atts)
{
	difficultySettingsParseData * pData = (difficultySettingsParseData *)userData;

	if(pData->currentDepth <= pData->maxReadDepth) //are we reading this element?
	{
		if(strcmp(name, "DIFFICULTY_SETTINGS") == 0 && pData->curElement == ELEMENT_NONE)
		{
			pData->curElement = ELEMENT_LIST;

			pData->maxReadDepth++; //we are not skipping this element
		}
		else if(strcmp(name, "DIFFICULTY") == 0 && pData->curElement == ELEMENT_LIST)
		{
			pData->curElement = ELEMENT;

			pData->maxReadDepth++; //we are not skipping this element
		}
		else if(pData->curElement == ELEMENT &&
			   (strcmp(name, "uiIndex") == 0 ||
				strcmp(name, "Name") == 0 ||
				strcmp(name, "ConfirmText") == 0 ||	
				strcmp(name, "StartingCash") == 0 ||
				strcmp(name, "EnemyAPBonus") == 0 ||
				strcmp(name, "NumKillsPerProgressPoint") == 0 ||
				strcmp(name, "InitialGarrisonPercentages") == 0 ||
				strcmp(name, "MinEnemyGroupSize") == 0 ||
				strcmp(name, "UnlimitedPoolOfTroops") == 0 ||
				strcmp(name, "QueensInitialPoolOfTroops") == 0 ||
				strcmp(name, "QueenPoolIncrementPerDifficultyLevel") == 0 ||
				strcmp(name, "EnemyStartingAlertLevel") == 0 ||
				strcmp(name, "EnemyAlertDecay") == 0 ||
				strcmp(name, "NumAwareBattles") == 0 ||
				strcmp(name, "BaseDelayInMinutesBetweenEvaluations") == 0 ||
				strcmp(name, "EvaluationDelayVariance") == 0 ||
				strcmp(name, "GracePeriodInHoursAfterSectorLiberation") == 0 ||
				strcmp(name, "GracePeriodInDaysAfterPatrolDestroyed") == 0 ||
				strcmp(name, "AggressiveQueenAi") == 0 ||
				strcmp(name, "MaxMercDeaths") == 0 ||
				strcmp(name, "CreatureSpreadTime") == 0 ||
				strcmp(name, "QueenReproductionBase") == 0 ||
				strcmp(name, "QueenReproductionBonus") == 0 ||
				strcmp(name, "QueenInitBonusSpread") == 0 ||
				strcmp(name, "CreaturePopulationModifier") == 0 ||
				strcmp(name, "CreatureTownAggressiveness") == 0	||
				strcmp(name, "SectorJ9B1NumTroops") == 0	||
				strcmp(name, "SectorJ9B2NumCreatures") == 0	||
				strcmp(name, "SectorK4B1NumTroops") == 0	||
				strcmp(name, "SectorK4B2NumElites") == 0	||
				strcmp(name, "SectorO3B1NumTroops") == 0	||
				strcmp(name, "SectorO3B2NumElites") == 0	||
				strcmp(name, "SectorP3B1NumElites") == 0	||
				strcmp(name, "StrategicAiActionWakeQueen") == 0	||
				strcmp(name, "UpdateLastDayOfPlayerActivity") == 0	||
				strcmp(name, "ChanceOfEnemyAmbushes") == 0	||
				strcmp(name, "AllowReinforcements") == 0	||
				strcmp(name, "AllowReinforcementsOmerta") == 0	||
				strcmp(name, "PopulationLevel2") == 0	||
				strcmp(name, "PopulationLevel3") == 0	||
				strcmp(name, "PercentElitesBonus") == 0	||
				strcmp(name, "WeaponCacheTroops1") == 0	||
				strcmp(name, "WeaponCacheTroops2") == 0	||
				strcmp(name, "WeaponCacheTroops3") == 0	||
				strcmp(name, "WeaponCacheTroops4") == 0	||
				strcmp(name, "WeaponCacheTroops5") == 0	||
				strcmp(name, "UpgradeAdminsToTroops") == 0	||
				strcmp(name, "UpgradeGarrisonsAdminsToTroops") == 0	||
				strcmp(name, "QueenAttackLosingControlOfSector") == 0	||
				strcmp(name, "BloodcatAmbushSectors") == 0	||
				strcmp(name, "AirRaidLookForDive") == 0	||
				strcmp(name, "NumberOfTurnsPowerGenFanWillBeStoppedFor") == 0 ||
				strcmp(name, "RadioSightings") == 0	||
				strcmp(name, "RadioSightings2") == 0 ||
				strcmp(name, "EnemyMoraleWorried") == 0 ||
				strcmp(name, "CthConstantsAimDifficulty") == 0	||
				strcmp(name, "CthConstantsBaseDifficulty") == 0	
				))
		{
			pData->curElement = ELEMENT_PROPERTY;

			pData->maxReadDepth++; //we are not skipping this element
		}

		pData->szCharData[0] = '\0';
	}

	pData->currentDepth++;

}

static void XMLCALL
DifficultySettingsDataHandle(void *userData, const XML_Char *str, int len)
{
	difficultySettingsParseData * pData = (difficultySettingsParseData *)userData;

	if( (pData->currentDepth <= pData->maxReadDepth) &&
		(strlen(pData->szCharData) < MAX_CHAR_DATA_LENGTH)
	){
		strncat(pData->szCharData,str,__min((unsigned int)len,MAX_CHAR_DATA_LENGTH-strlen(pData->szCharData)));
	}
}


static void XMLCALL
difficultySettingsEndElementHandle(void *userData, const XML_Char *name)
{
	difficultySettingsParseData * pData = (difficultySettingsParseData *)userData;

	if(pData->currentDepth <= pData->maxReadDepth) //we're at the end of an element that we've been reading
	{
		if(strcmp(name, "DIFFICULTY_SETTINGS") == 0)
		{
			pData->curElement = ELEMENT_NONE;
		}
		else if(strcmp(name, "DIFFICULTY") == 0)
		{
			pData->curElement = ELEMENT_LIST;
				
			if (!DifficultySettings_TextOnly)
				{
				    wcscpy(zDeffSetting[pData->curDifficultySettings.uiIndex].szDeffName, pData->curDifficultySettings.szDeffName);
					wcscpy(zDeffSetting[pData->curDifficultySettings.uiIndex].szConfirmText, pData->curDifficultySettings.szConfirmText);					
					zDeffSetting[pData->curDifficultySettings.uiIndex].iStartingCash = pData->curDifficultySettings.iStartingCash;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iEnemyAPBonus = pData->curDifficultySettings.iEnemyAPBonus;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iNumKillsPerProgressPoint = pData->curDifficultySettings.iNumKillsPerProgressPoint;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iInitialGarrisonPercentages = pData->curDifficultySettings.iInitialGarrisonPercentages;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iMinEnemyGroupSize = pData->curDifficultySettings.iMinEnemyGroupSize;
					zDeffSetting[pData->curDifficultySettings.uiIndex].bUnlimitedPoolOfTroops = pData->curDifficultySettings.bUnlimitedPoolOfTroops;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iQueensInitialPoolOfTroops = pData->curDifficultySettings.iQueensInitialPoolOfTroops;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iQueenPoolIncrementPerDifficultyLevel = pData->curDifficultySettings.iQueenPoolIncrementPerDifficultyLevel;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iEnemyStartingAlertLevel = pData->curDifficultySettings.iEnemyStartingAlertLevel;				
					zDeffSetting[pData->curDifficultySettings.uiIndex].iEnemyAlertDecay = pData->curDifficultySettings.iEnemyAlertDecay;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iNumAwareBattles = pData->curDifficultySettings.iNumAwareBattles;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iBaseDelayInMinutesBetweenEvaluations = pData->curDifficultySettings.iBaseDelayInMinutesBetweenEvaluations;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iEvaluationDelayVariance = pData->curDifficultySettings.iEvaluationDelayVariance;			
					zDeffSetting[pData->curDifficultySettings.uiIndex].iGracePeriodInHoursAfterSectorLiberation = pData->curDifficultySettings.iGracePeriodInHoursAfterSectorLiberation;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iGracePeriodInDaysAfterPatrolDestroyed = pData->curDifficultySettings.iGracePeriodInDaysAfterPatrolDestroyed;					
					zDeffSetting[pData->curDifficultySettings.uiIndex].bAggressiveQueenAi = pData->curDifficultySettings.bAggressiveQueenAi;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iMaxMercDeaths = pData->curDifficultySettings.iMaxMercDeaths;

					//Creatures Settings
					zDeffSetting[pData->curDifficultySettings.uiIndex].iCreatureSpreadTime = pData->curDifficultySettings.iCreatureSpreadTime;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iQueenReproductionBase = pData->curDifficultySettings.iQueenReproductionBase;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iQueenReproductionBonus = pData->curDifficultySettings.iQueenReproductionBonus;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iQueenInitBonusSpread = pData->curDifficultySettings.iQueenInitBonusSpread;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iCreaturePopulationModifier = pData->curDifficultySettings.iCreaturePopulationModifier;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iCreatureTownAggressiveness = pData->curDifficultySettings.iCreatureTownAggressiveness;			

					//sectors
					zDeffSetting[pData->curDifficultySettings.uiIndex].iJ9B1NumTroops = pData->curDifficultySettings.iJ9B1NumTroops;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iJ9B2NumCreatures = pData->curDifficultySettings.iJ9B2NumCreatures;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iK4B1NumTroops = pData->curDifficultySettings.iK4B1NumTroops;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iK4B1NumElites = pData->curDifficultySettings.iK4B1NumElites;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iO3B1NumTroops = pData->curDifficultySettings.iO3B1NumTroops;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iO3B1NumElites = pData->curDifficultySettings.iO3B1NumElites;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iP3B1NumElites = pData->curDifficultySettings.iP3B1NumElites;
					
					//Other
					zDeffSetting[pData->curDifficultySettings.uiIndex].bStrategicAiActionWakeQueen = pData->curDifficultySettings.bStrategicAiActionWakeQueen;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iUpdateLastDayOfPlayerActivity = pData->curDifficultySettings.iUpdateLastDayOfPlayerActivity;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iChanceOfEnemyAmbushes = pData->curDifficultySettings.iChanceOfEnemyAmbushes;					
					zDeffSetting[pData->curDifficultySettings.uiIndex].bAllowReinforcements = pData->curDifficultySettings.bAllowReinforcements;
					zDeffSetting[pData->curDifficultySettings.uiIndex].bAllowReinforcementsOmerta = pData->curDifficultySettings.bAllowReinforcementsOmerta;				
					zDeffSetting[pData->curDifficultySettings.uiIndex].iPercentElitesBonus = pData->curDifficultySettings.iPercentElitesBonus;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iDesiredPopulationL2 = pData->curDifficultySettings.iDesiredPopulationL2;				
					zDeffSetting[pData->curDifficultySettings.uiIndex].iDesiredPopulationL3 = pData->curDifficultySettings.iDesiredPopulationL3;
						
					zDeffSetting[pData->curDifficultySettings.uiIndex].iWeaponCacheTroops1 = pData->curDifficultySettings.iWeaponCacheTroops1;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iWeaponCacheTroops2 = pData->curDifficultySettings.iWeaponCacheTroops2;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iWeaponCacheTroops3 = pData->curDifficultySettings.iWeaponCacheTroops3;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iWeaponCacheTroops4 = pData->curDifficultySettings.iWeaponCacheTroops4;
					zDeffSetting[pData->curDifficultySettings.uiIndex].iWeaponCacheTroops5 = pData->curDifficultySettings.iWeaponCacheTroops5;
					
					zDeffSetting[pData->curDifficultySettings.uiIndex].bUpgradeAdminsToTroops = pData->curDifficultySettings.bUpgradeAdminsToTroops;
					zDeffSetting[pData->curDifficultySettings.uiIndex].bUpgradeAdminsToTroops2 = pData->curDifficultySettings.bUpgradeAdminsToTroops2;

					zDeffSetting[pData->curDifficultySettings.uiIndex].bQueenLosingControlOfSector = pData->curDifficultySettings.bQueenLosingControlOfSector;

					zDeffSetting[pData->curDifficultySettings.uiIndex].bBloodcatAmbush = pData->curDifficultySettings.bBloodcatAmbush;
					zDeffSetting[pData->curDifficultySettings.uiIndex].bAirRaidLookForDive = pData->curDifficultySettings.bAirRaidLookForDive;
					
				
					zDeffSetting[pData->curDifficultySettings.uiIndex].iGetNumberOfTurnsPowerGenFanWillBeStoppedFor = pData->curDifficultySettings.iGetNumberOfTurnsPowerGenFanWillBeStoppedFor;
					
					
					zDeffSetting[pData->curDifficultySettings.uiIndex].bRadioSightings = pData->curDifficultySettings.bRadioSightings;
					zDeffSetting[pData->curDifficultySettings.uiIndex].bRadioSightings2 = pData->curDifficultySettings.bRadioSightings2;

					zDeffSetting[pData->curDifficultySettings.uiIndex].NewDifficualtySetingsAIM_DIFFICULTY = pData->curDifficultySettings.NewDifficualtySetingsAIM_DIFFICULTY;
					zDeffSetting[pData->curDifficultySettings.uiIndex].NewDifficualtySetingsBASE_DIFFICULTY = pData->curDifficultySettings.NewDifficualtySetingsBASE_DIFFICULTY;
					
					zDeffSetting[pData->curDifficultySettings.uiIndex].bEnemyMoraleWorried = pData->curDifficultySettings.bEnemyMoraleWorried;
								
				}
				else
				{			
					wcscpy(zDeffSetting[pData->curDifficultySettings.uiIndex].szDeffName, pData->curDifficultySettings.szDeffName);
					wcscpy(zDeffSetting[pData->curDifficultySettings.uiIndex].szConfirmText, pData->curDifficultySettings.szConfirmText);
				}			
		
		}
		else if(strcmp(name, "uiIndex") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.uiIndex	= (UINT16) atol(pData->szCharData);
			MaxDifficultySettingsValues++; 
		}
		else if(strcmp(name, "Name") == 0 )
		{
			pData->curElement = ELEMENT;

			MultiByteToWideChar( CP_UTF8, 0, pData->szCharData, -1, pData->curDifficultySettings.szDeffName, sizeof(pData->curDifficultySettings.szDeffName)/sizeof(pData->curDifficultySettings.szDeffName[0]) );
			pData->curDifficultySettings.szDeffName[sizeof(pData->curDifficultySettings.szDeffName)/sizeof(pData->curDifficultySettings.szDeffName[0]) - 1] = '\0';
		}
		else if(strcmp(name, "ConfirmText") == 0 )
		{
			pData->curElement = ELEMENT;

			MultiByteToWideChar( CP_UTF8, 0, pData->szCharData, -1, pData->curDifficultySettings.szConfirmText, sizeof(pData->curDifficultySettings.szConfirmText)/sizeof(pData->curDifficultySettings.szConfirmText[0]) );
			pData->curDifficultySettings.szConfirmText[sizeof(pData->curDifficultySettings.szConfirmText)/sizeof(pData->curDifficultySettings.szConfirmText[0]) - 1] = '\0';
		}		
		else if(strcmp(name, "StartingCash") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iStartingCash	= (INT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "EnemyAPBonus") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iEnemyAPBonus	= (INT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "NumKillsPerProgressPoint") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iNumKillsPerProgressPoint	= (UINT16) atol(pData->szCharData);
		}
		else if(strcmp(name, "InitialGarrisonPercentages") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iInitialGarrisonPercentages	= (INT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "MinEnemyGroupSize") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iMinEnemyGroupSize	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "PercentElitesBonus") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iPercentElitesBonus	= (INT32) atol(pData->szCharData);
		}	
		else if(strcmp(name, "UnlimitedPoolOfTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bUnlimitedPoolOfTroops	= (BOOLEAN) atol(pData->szCharData);
		}
		else if(strcmp(name, "QueensInitialPoolOfTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iQueensInitialPoolOfTroops	= (INT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "QueenPoolIncrementPerDifficultyLevel") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iQueenPoolIncrementPerDifficultyLevel	= (UINT32) atol(pData->szCharData);
		}		
		else if(strcmp(name, "EnemyStartingAlertLevel") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iEnemyStartingAlertLevel	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "EnemyAlertDecay") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iEnemyAlertDecay	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "NumAwareBattles") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iNumAwareBattles	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "BaseDelayInMinutesBetweenEvaluations") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iBaseDelayInMinutesBetweenEvaluations	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "EvaluationDelayVariance") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iEvaluationDelayVariance	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "GracePeriodInHoursAfterSectorLiberation") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iGracePeriodInHoursAfterSectorLiberation	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "GracePeriodInDaysAfterPatrolDestroyed") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iGracePeriodInDaysAfterPatrolDestroyed	= (UINT32) atol(pData->szCharData);
		}
		else if(strcmp(name, "AggressiveQueenAi") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bAggressiveQueenAi	= (BOOLEAN) atol(pData->szCharData);
		}
		else if(strcmp(name, "MaxMercDeaths") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iMaxMercDeaths	= (INT32) atol(pData->szCharData);
		}
		//Creatures Settings
		else if(strcmp(name, "CreatureSpreadTime") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iCreatureSpreadTime	= (UINT16) atol(pData->szCharData);
		}	
		else if(strcmp(name, "QueenReproductionBase") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iQueenReproductionBase	= (UINT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "QueenReproductionBonus") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iQueenReproductionBonus	= (UINT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "QueenInitBonusSpread") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iQueenInitBonusSpread	= (UINT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "CreaturePopulationModifier") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iCreaturePopulationModifier	= (INT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "CreatureTownAggressiveness") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iCreatureTownAggressiveness	= (INT8) atol(pData->szCharData);
		}	
		//sectors
		else if(strcmp(name, "SectorJ9B1NumTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iJ9B1NumTroops	= (UINT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "SectorJ9B2NumCreatures") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iJ9B2NumCreatures	= (UINT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "SectorK4B1NumTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iK4B1NumTroops	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "SectorK4B1NumElites") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iK4B1NumElites	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "SectorO3B1NumTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iO3B1NumTroops	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "SectorO3B1NumElites") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iO3B1NumElites	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "SectorP3B1NumElites") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iP3B1NumElites	= (UINT8) atol(pData->szCharData);
		}
		//Sector
		else if(strcmp(name, "StrategicAiActionWakeQueen") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bStrategicAiActionWakeQueen	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "UpdateLastDayOfPlayerActivity") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iUpdateLastDayOfPlayerActivity	= (UINT16) atol(pData->szCharData);
		}				
		else if(strcmp(name, "ChanceOfEnemyAmbushes") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iChanceOfEnemyAmbushes	= (INT32) atol(pData->szCharData);
		}	
		else if(strcmp(name, "AllowReinforcements") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bAllowReinforcements	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "AllowReinforcementsOmerta") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bAllowReinforcementsOmerta	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "PopulationLevel2") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iDesiredPopulationL2	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "PopulationLevel3") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iDesiredPopulationL3	= (BOOLEAN) atol(pData->szCharData);
		}		
		else if(strcmp(name, "WeaponCacheTroops1") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iWeaponCacheTroops1	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "WeaponCacheTroops2") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iWeaponCacheTroops2	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "WeaponCacheTroops3") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iWeaponCacheTroops3	= (UINT8) atol(pData->szCharData);
		}		
		else if(strcmp(name, "WeaponCacheTroops4") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iWeaponCacheTroops4	= (UINT8) atol(pData->szCharData);
		}
		else if(strcmp(name, "WeaponCacheTroops5") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iWeaponCacheTroops5	= (UINT8) atol(pData->szCharData);
		}	
		else if(strcmp(name, "UpgradeAdminsToTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bUpgradeAdminsToTroops2	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "UpgradeGarrisonsAdminsToTroops") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bUpgradeAdminsToTroops	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "QueenAttackLosingControlOfSector") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bQueenLosingControlOfSector	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "BloodcatAmbushSectors") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bBloodcatAmbush	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "AirRaidLookForDive") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bAirRaidLookForDive	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "NumberOfTurnsPowerGenFanWillBeStoppedFor") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.iGetNumberOfTurnsPowerGenFanWillBeStoppedFor	= (UINT32) atol(pData->szCharData);
		}		
		else if(strcmp(name, "RadioSightings") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bRadioSightings	= (BOOLEAN) atol(pData->szCharData);
		}			
		else if(strcmp(name, "RadioSightings2") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bRadioSightings2	= (BOOLEAN) atol(pData->szCharData);
		}	
		else if(strcmp(name, "EnemyMoraleWorried") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.bEnemyMoraleWorried	= (BOOLEAN) atol(pData->szCharData);
		}			
		else if(strcmp(name, "CthConstantsAimDifficulty") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.NewDifficualtySetingsAIM_DIFFICULTY	= (FLOAT) atol(pData->szCharData);
		}	
		else if(strcmp(name, "CthConstantsBaseDifficulty") == 0)
		{
			pData->curElement = ELEMENT;
			pData->curDifficultySettings.NewDifficualtySetingsBASE_DIFFICULTY	= (FLOAT) atol(pData->szCharData);
		}			
		pData->maxReadDepth--;
	}
	pData->currentDepth--;
}

#ifdef JA2_NATIVE
#include "INIReader.h"
// JA2 Native Port: built-in difficulty table used when DifficultySettings.xml is absent
// (r7609 release data has none). Values follow what the r7609 release executable used:
// the same Ja2_Options.ini / Creatures_Settings.ini / CTHConstants.ini keys with the same
// defaults, and the former hardcoded per-difficulty rules for everything else.
// Tracked as debt B-D8 (see BACKLOG.md, DECISIONS D-028).
static void JA2N_BuiltinDifficultySettings( void )
{
	static const char * const sfx[5] = { "", "NOVICE", "EXPERIENCED", "EXPERT", "INSANE" };
	CIniReader opt("Ja2_Options.ini");
	CIniReader cre("Creatures_Settings.ini");
	CIniReader cth("CTHConstants.ini");
	char key[128];
#define K(base) (sprintf(key, "%s_%s", base, sfx[i]), key)

	memset( zDeffSetting, 0, sizeof(zDeffSetting) );
	wcscpy( zDeffSetting[0].szDeffName, u"Not Used!" );
	wcscpy( zDeffSetting[0].szConfirmText, u"Not Used!" );

	for ( int i = 1; i <= 4; ++i )
	{
		DIFFICULTY_SETTINGS_VALUES & d = zDeffSetting[i];
		d.uiIndex = i;
		wcsncpy( d.szDeffName, gzGIOScreenText[GIO_EASY_TEXT + i - 1], 127 );
		wcsncpy( d.szConfirmText, zGioDifConfirmText[GIO_CFS_NOVICE + i - 1], 254 );

		static const INT32 cash[5] = { 0, 45000, 35000, 30000, 15000 };
		static const INT32 apb[5] = { 0, 0, 0, 0, 0 };
		static const INT32 kills[5] = { 0, 7, 10, 15, 60 };
		static const INT32 garr[5] = { 0, 70, 100, 150, 200 }, garrMax[5] = { 0, 200, 300, 400, 600 };
		static const INT32 grp[5] = { 0, 3, 4, 6, 12 };
		static const INT32 pool[5] = { 0, 150, 200, 400, 8000 };
		static const INT32 alert[5] = { 0, 5, 20, 60, 80 }, decay[5] = { 0, 75, 50, 25, 10 };
		static const INT32 aware[5] = { 0, 1, 2, 3, 4 };
		static const INT32 evalm[5] = { 0, 480, 360, 180, 90 }, evalv[5] = { 0, 240, 180, 120, 60 };
		static const INT32 grace[5] = { 0, 144, 96, 48, 6 }, pgrace[5] = { 0, 16, 12, 8, 2 };
		static const INT32 deaths[5] = { 0, 1, 2, 3, 4 };
		static const INT32 elite[5] = { 0, 0, 0, 25, 50 };
		static const INT32 spread[5] = { 0, 510, 450, 390, 150 };
		static const INT32 rbase[5] = { 0, 6, 7, 9, 15 }, rbonus[5] = { 0, 1, 2, 3, 5 }, ibs[5] = { 0, 1, 2, 3, 5 };
		static const INT32 aggr[5] = { 0, -10, 0, 10, 50 };
		static const FLOAT cthd[5] = { 0.0f, -30.0f, 0.0f, 20.0f, 50.0f };
		static const UINT8 j9[5] = { 0, 8, 11, 15, 20 }, p3[5] = { 0, 8, 10, 14, 20 };
		static const INT32 ambush[5] = { 0, -15, 5, 12, 25 };
		static const UINT32 fan[5] = { 0, 2, 2, 1, 2 }; // r7609 had no INSANE case and fell back to EASY

		d.iStartingCash = opt.ReadInteger("Financial Settings", K("STARTING_CASH"), cash[i], 2000, 0x0FFFFFFF);
		d.iEnemyAPBonus = opt.ReadInteger("Tactical Difficulty Settings", K("ENEMY_AP_BONUS"), apb[i], -128, 127);
		d.iNumKillsPerProgressPoint = opt.ReadInteger("Strategic Progress Settings", K("NUM_KILLS_PER_PROGRESS_POINT"), kills[i], 1, 1000);
		d.iInitialGarrisonPercentages = opt.ReadInteger("Strategic Enemy AI Settings", K("INITIAL_GARRISON_PERCENTAGES"), garr[i], 1, garrMax[i]);
		d.iMinEnemyGroupSize = opt.ReadInteger("Strategic Enemy AI Settings", K("MIN_ENEMY_GROUP_SIZE"), grp[i], 1, 255);
		d.bUnlimitedPoolOfTroops = opt.ReadBoolean("Strategic Enemy AI Settings", K("UNLIMITED_POOL_OF_TROOPS"), i == 4);
		d.iQueensInitialPoolOfTroops = opt.ReadInteger("Strategic Enemy AI Settings", K("QUEENS_INITIAL_POOL_OF_TROOPS"), pool[i], 25, 1000000);
		d.iQueenPoolIncrementPerDifficultyLevel = opt.ReadInteger("Strategic Enemy AI Settings", "QUEEN_POOL_INCREMENT_PER_DIFFICULTY_LEVEL", 60, 1, 100);
		d.iEnemyStartingAlertLevel = opt.ReadInteger("Strategic Enemy AI Settings", K("ENEMY_STARTING_ALERT_LEVEL"), alert[i], 1, 100);
		d.iEnemyAlertDecay = opt.ReadInteger("Strategic Enemy AI Settings", K("ENEMY_ALERT_DECAY"), decay[i], 1, 100);
		d.iNumAwareBattles = opt.ReadInteger("Strategic Enemy AI Settings", K("NUM_AWARE_BATTLES"), aware[i], 1, 10);
		d.iBaseDelayInMinutesBetweenEvaluations = opt.ReadInteger("Strategic Enemy AI Settings", K("BASE_DELAY_IN_MINUTES_BETWEEN_EVALUATIONS"), evalm[i], 10, 1440);
		d.iEvaluationDelayVariance = opt.ReadInteger("Strategic Enemy AI Settings", K("EVALUATION_DELAY_VARIANCE"), evalv[i], 10, 1440);
		d.iGracePeriodInHoursAfterSectorLiberation = opt.ReadInteger("Strategic Enemy AI Settings", K("GRACE_PERIOD_IN_HOURS_AFTER_SECTOR_LIBERATION"), grace[i], 1, 288);
		d.iGracePeriodInDaysAfterPatrolDestroyed = opt.ReadInteger("Strategic Enemy AI Settings", K("GRACE_PERIOD_IN_DAYS_AFTER_PATROL_DESTROYED"), pgrace[i], 1, 100);
		d.bAggressiveQueenAi = opt.ReadBoolean("Strategic Enemy AI Settings", K("AGGRESSIVE_QUEEN_AI"), i == 4);
		d.iMaxMercDeaths = opt.ReadInteger("Recruitment Settings", i == 1 ? "MAX_MERC_DEATHS_EASY" : K("MAX_MERC_DEATHS"), deaths[i], 0, 10);
		d.iPercentElitesBonus = i == 1 ? 0 : opt.ReadInteger("Strategic Enemy AI Settings", K("PERCENT_EXTRA_ELITES"), elite[i], 0, 100);

		d.iCreatureSpreadTime = cre.ReadInteger("Creatures Settings", K("CREATURE_SPREAD_TIME"), spread[i], 5, 14400);
		d.iQueenReproductionBase = cre.ReadInteger("Creatures Settings", K("QUEEN_REPRODUCTION_BASE"), rbase[i], 1, 30);
		d.iQueenReproductionBonus = cre.ReadInteger("Creatures Settings", K("QUEEN_REPRODUCTION_BONUS"), rbonus[i], 0, 10);
		d.iQueenInitBonusSpread = cre.ReadInteger("Creatures Settings", K("QUEEN_INIT_BONUS_SPREAD"), ibs[i], 0, 10);
		d.iCreaturePopulationModifier = cre.ReadInteger("Creatures Settings", K("CREATURE_POPULATION_MODIFIER"), 0, -5, 5);
		d.iCreatureTownAggressiveness = cre.ReadInteger("Creatures Settings", K("CREATURE_TOWN_AGGRESSIVENESS"), aggr[i], -100, 100);

		d.NewDifficualtySetingsBASE_DIFFICULTY = cth.ReadFloat("Base CTH", K("BASE_DIFFICULTY"), cthd[i], -1000.0f, 1000.0f);
		d.NewDifficualtySetingsAIM_DIFFICULTY = cth.ReadFloat("Aiming CTH", K("AIM_DIFFICULTY"), cthd[i], -1000.0f, 1000.0f);

		// Former hardcoded r7609 rules (no INI key existed).
		d.iJ9B1NumTroops = j9[i];
		d.iJ9B2NumCreatures = i;
		d.iK4B1NumTroops = i;  d.iK4B1NumElites = i;
		d.iO3B1NumTroops = i;  d.iO3B1NumElites = i;
		d.iP3B1NumElites = p3[i];
		d.iWeaponCacheTroops1 = d.iWeaponCacheTroops2 = d.iWeaponCacheTroops3 = d.iWeaponCacheTroops4 = d.iWeaponCacheTroops5 = i;
		d.bStrategicAiActionWakeQueen = i >= 3;
		d.iUpdateLastDayOfPlayerActivity = i >= 3 ? 2 : 0;
		d.iChanceOfEnemyAmbushes = ambush[i];
		d.bAllowReinforcements = opt.ReadBoolean("Strategic Gameplay Settings", "ALLOW_REINFORCEMENTS", FALSE);
		d.bAllowReinforcementsOmerta = i == 4;
		d.iDesiredPopulationL2 = i >= 2;
		d.iDesiredPopulationL3 = i >= 3 || ( i == 2 && d.iPercentElitesBonus != 0 );
		d.bUpgradeAdminsToTroops = i > 3;
		d.bUpgradeAdminsToTroops2 = i >= 3;
		d.bQueenLosingControlOfSector = i == 4;
		d.bBloodcatAmbush = FALSE;
		d.bAirRaidLookForDive = i >= 3;
		d.iGetNumberOfTurnsPowerGenFanWillBeStoppedFor = fan[i];
		d.bRadioSightings = d.bRadioSightings2 = i >= 2;
		d.bEnemyMoraleWorried = i == 4;
	}
#undef K
	MaxDifficultySettingsValues = 4; // same count the XML loader leaves for entries 0..4
}
#endif

BOOLEAN ReadInDifficultySettings( STR fileName, BOOLEAN localizedVersion)
{
	HWFILE		hFile;
	UINT32		uiBytesRead;
	UINT32		uiFSize;
	CHAR8 *		lpcBuffer;
	XML_Parser	parser = XML_ParserCreate(NULL);

	difficultySettingsParseData pData;
	
	MaxDifficultySettingsValues = 0;

	DebugMsg(TOPIC_JA2, DBG_LEVEL_3, "Loading DifficultySettings.xml" );
	
	DifficultySettings_TextOnly = localizedVersion;
	
	// Open file
	hFile = FileOpen( fileName, FILE_ACCESS_READ, FALSE );
	if ( !hFile )
#ifdef JA2_NATIVE
	{
		if ( !localizedVersion )
			JA2N_BuiltinDifficultySettings();
		return( TRUE ); // r7609 release data has no DifficultySettings.xml (see DECISIONS D-028)
	}
#else
		return( localizedVersion );
#endif

	uiFSize = FileGetSize(hFile);
	lpcBuffer = (CHAR8 *) MemAlloc(uiFSize+1);

	//Read in block
	if ( !FileRead( hFile, lpcBuffer, uiFSize, &uiBytesRead ) )
	{
		MemFree(lpcBuffer);
		return( FALSE );
	}

	lpcBuffer[uiFSize] = 0; //add a null terminator

	FileClose( hFile );


	XML_SetElementHandler(parser, DifficultySettingsParseDataStartElementHandle, difficultySettingsEndElementHandle);
	XML_SetCharacterDataHandler(parser, DifficultySettingsDataHandle);


	memset(&pData,0,sizeof(pData));
	XML_SetUserData(parser, &pData);


	if(!XML_Parse(parser, lpcBuffer, uiFSize, TRUE))
	{
		CHAR8 errorBuf[511];

		sprintf(errorBuf, "XML Parser Error in DifficultySettings.xml: %s at line %d", XML_ErrorString(XML_GetErrorCode(parser)), XML_GetCurrentLineNumber(parser));
		LiveMessage(errorBuf);

		MemFree(lpcBuffer);
		return FALSE;
	}

	MemFree(lpcBuffer);


	XML_ParserFree(parser);

	MaxDifficultySettingsValues--; 
	
	return( TRUE );
}
