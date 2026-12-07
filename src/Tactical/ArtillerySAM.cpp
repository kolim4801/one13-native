// Modified 2026-12-03 by the JA2 Native Port contributors: Tactical AI Plus port (sevenfm/Ja2_AI, travnik/Ja2_AI_travnik).
/**
 * @file
 * @author travnik
 *
 * @brief	Артиллерийский налёт через захваченную базу ПВО (см. ArtillerySAM.h)
 */

#ifdef PRECOMPILEDHEADERS
#include "Tactical All.h"
#else
#include "builddefines.h"
#include <stdio.h>
#include <string.h>
#include "WCheck.h"
#include "Types.h"
#include "ArtillerySAM.h"
#include "Soldier Control.h"
#include "Overhead.h"
#include "strategicmap.h"
#include "Campaign Types.h"
#include "GameSettings.h"
#include "Game Clock.h"
#include "Map Screen Interface Map.h"
#include "Queen Command.h"
#include "Explosion Control.h"
#include "Items.h"
#include "Item Types.h"
#include "World Items.h"
#include "Handle Items.h"
#include "Text.h"
#include "message.h"
#include "Sound Control.h"
#include "finances.h"
#include "LaptopSave.h"
#include "CampaignStats.h"	// travnik: INCIDENT_ARTILLERY_* flags
#include "Campaign.h"
#include "Map Information.h"	// travnik: gMapInformation for launch gridno
#include "physics.h"
#include "Weapons.h"
#include "random.h"
#include "DEBUG.H"
#include "Map Screen Helicopter.h"
#endif
#include "Isometric Utils.h"
#include "strategic.h"

// travnik: таблица зон поражения ПВО (extern отсутствует в заголовках, определена в strategicmap.cpp)
extern UINT8 ubSAMControlledSectors[ MAP_WORLD_Y ][ MAP_WORLD_X ];

// travnik: SAM-сайты нумеруются с 1 в ubSAMControlledSectors и таблицах gpSamSectorX/Y
#define SAM_ARTILLERY_MIN_ID		1

static bool LimitOldTraitsEnemyStrike( UINT8 bTeam )
{
	return bTeam == ENEMY_TEAM && !gGameOptions.fNewTraitSystem;
}

#ifdef JA2_PLUS_AI
static UINT16 GetArtilleryAmmoExplosiveType( UINT8 ubAmmoIndex )
{
	switch ( ubAmmoIndex )
	{
	case ARTILLERY_AMMO_SMOKE:      return EXPLOSV_SMOKE;
	case ARTILLERY_AMMO_TEARGAS:    return EXPLOSV_TEARGAS;
	case ARTILLERY_AMMO_MUSTARDGAS: return EXPLOSV_MUSTGAS;
	case ARTILLERY_AMMO_NAPALM:     return EXPLOSV_BURNABLEGAS;
	default:                      return EXPLOSV_NORMAL;
	}
}

static UINT16 GetMortarShellOfType( UINT16 usType )
{
	for ( UINT16 i = 0; i < gMAXITEMS_READ; ++i )
	{
		if ( Item[i].ubCoolness > 0 && ItemIsMortarShell( i ) &&
			Explosive[Item[i].ubClassIndex].ubType == usType )
			return i;
	}

	return 0;
}
#endif

BOOLEAN SAMArtillery::IsEnabled()
{
	// travnik: мастер-выключатель - общий флаг артиллерии и отдельный флаг для SAM-налётов
	return gSkillTraitValues.fROAllowArtillery && gSkillTraitValues.fROSAMArtillery;
}

BOOLEAN SAMArtillery::IsSAMSiteControlledByTeam( INT8 ubSamId, UINT8 bTeam )
{
	// travnik: корректность индекса
	if ( ubSamId < SAM_ARTILLERY_MIN_ID || ubSamId > NUMBER_OF_SAMS )
		return FALSE;

	INT16 sSamX = gpSamSectorX[ubSamId - 1];
	INT16 sSamY = gpSamSectorY[ubSamId - 1];
	StrategicMapElement* pSAMStrategicMap = &(StrategicMap[CALCULATE_STRATEGIC_INDEX(sSamX, sSamY)]);

	// travnik: база должна быть под контролем заказчика налёта
	// (игрок или противник; ополчение налёты ПВО не заказывает)
	if ( bTeam == ENEMY_TEAM )
		return pSAMStrategicMap->fEnemyControlled;

	if ( bTeam == OUR_TEAM )
		return !pSAMStrategicMap->fEnemyControlled;

	return FALSE;
}

BOOLEAN SAMArtillery::IsSAMSiteOperationalForTeam( INT8 ubSamId, UINT8 bTeam )
{
	// travnik: корректность индекса
	if ( ubSamId < SAM_ARTILLERY_MIN_ID || ubSamId > NUMBER_OF_SAMS )
		return FALSE;

	// travnik: база должна быть под контролем заказчика налёта
	if ( !IsSAMSiteControlledByTeam( ubSamId, bTeam ) )
		return FALSE;

	INT16 sSamX = gpSamSectorX[ubSamId - 1];
	INT16 sSamY = gpSamSectorY[ubSamId - 1];
	StrategicMapElement* pSAMStrategicMap = &(StrategicMap[CALCULATE_STRATEGIC_INDEX(sSamX, sSamY)]);

	// travnik: компьютер (центр управления) не должен быть взорван/повреждён
	if ( pSAMStrategicMap->bSAMCondition < MIN_CONDITION_FOR_SAM_SITE_TO_WORK )
		return FALSE;

	return TRUE;
}

BOOLEAN SAMArtillery::IsSectorInSAMRange( INT8 ubSamId, INT16 sX, INT16 sY )
{
	// travnik: корректность индекса и координат
	if ( ubSamId < SAM_ARTILLERY_MIN_ID || ubSamId > NUMBER_OF_SAMS )
		return FALSE;

	if ( sX < 1 || sX > 16 || sY < 1 || sY > 16 )
		return FALSE;

	// travnik: именно эта база ПВО должна контролировать сектор
	return ubSAMControlledSectors[sY][sX] == ubSamId;
}

INT8 SAMArtillery::FindOperationalSAMIdForTeamAtSector( UINT8 bTeam, INT16 sX, INT16 sY )
{
	for ( INT8 ubSamId = SAM_ARTILLERY_MIN_ID; ubSamId <= NUMBER_OF_SAMS; ++ubSamId )
	{
		if ( IsSAMSiteOperationalForTeam(ubSamId, bTeam) && IsSectorInSAMRange(ubSamId, sX, sY) )
			return ubSamId;
	}

	return 0;
}

BOOLEAN SAMArtillery::CanTeamOrderSAMArtilleryStrike( INT16 sRadioX, INT16 sRadioY, UINT8 bTeam, const SOLDIERTYPE* pSoldier )
{
	if ( !IsEnabled() )
		return FALSE;

	// travnik: налёты только на поверхности
	if ( gbWorldSectorZ > 0 )
		return FALSE;

	// travnik: ополчение не заказывает налёты ПВО - только игрок и ИИ противника
	if ( bTeam == MILITIA_TEAM )
		return FALSE;

	// travnik: игрок не может заказать налёт, если тип боеприпаса недоступен (нет снаряда/прогресс)
	// или на счету не хватает денег - иначе пункт меню оставался бы активным, хотя налёт невозможен
	if ( bTeam == OUR_TEAM || bTeam == ENEMY_TEAM )
	{
		if ( LimitOldTraitsEnemyStrike( bTeam ) && HighestPlayerProgressPercentage() < 40 )
			return FALSE;
		if ( !IsSAMArtilleryAmmoAvailable() )
			return FALSE;
	}

	if ( bTeam == OUR_TEAM )
	{
		UINT32 uiCost = GetSAMArtilleryCost();
		if ( uiCost > 0 && LaptopSaveInfo.iCurrentBalance < (INT32)uiCost )
			return FALSE;
	}

	// travnik: без сигнального снаряда налёт не состоится
	if ( !IsSignalShellAvailable() )
		return FALSE;

	if ( FindOperationalSAMIdForTeamAtSector( bTeam, sRadioX, sRadioY ) <= 0 )
		return FALSE;

	// travnik: артиллерия сектора перезаряжается - тот же таймер, что и у налётов ополчения/противника.
	// Проверяем здесь, чтобы ИИ не тратил ход на приказ, который всё равно будет отклонён в OrderSAMArtilleryStrike
	const SECTORINFO* pSector = &SectorInfo[ SECTOR( sRadioX, sRadioY ) ];
	if ( GetWorldTotalMin() < pSector->uiTimeAIArtillerywasOrdered + gSkillTraitValues.bVOArtillerySectorFrequency )
		return FALSE;

	// travnik: индивидуальный кулдаун радиста (только для AI) - как в CanAnyArtilleryStrikeBeOrdered
	if ( pSoldier != NULL && bTeam != gbPlayerNum && pSoldier->usSkillCounter[SOLDIER_COUNTER_RADIO_ARTILLERY] )
		return FALSE;

	return TRUE;
}

BOOLEAN SAMArtillery::OrderEnemyStrike( SOLDIERTYPE* pSoldier, INT32 sTargetGridNo )
{
	if ( !pSoldier || pSoldier->bTeam != ENEMY_TEAM || TileIsOutOfBounds( sTargetGridNo ) ||
		!CanTeamOrderSAMArtilleryStrike( pSoldier->sSectorX, pSoldier->sSectorY, ENEMY_TEAM, pSoldier ) ||
		SectorJammed() )
		return FALSE;

	const INT16 sX = pSoldier->sSectorX;
	const INT16 sY = pSoldier->sSectorY;
	const INT8 bSamId = FindOperationalSAMIdForTeamAtSector( ENEMY_TEAM, sX, sY );
	const INT32 sLaunchGridNo = GetLaunchGridNoTowardsSAM( pSoldier, bSamId );
	UINT16 usSignalShell = 1700;
	if ( TileIsOutOfBounds( sLaunchGridNo ) ||
		(!HasItemFlag( usSignalShell, SIGNAL_SHELL ) && !GetFirstItemWithFlag( &usSignalShell, SIGNAL_SHELL )) ||
		!pSoldier->UseRadio() )
		return FALSE;

	pSoldier->SwitchOffRadio();
	ArtilleryStrike( usSignalShell, pSoldier->ubID, sLaunchGridNo, sTargetGridNo );

	OBJECTTYPE shell;
	CreateItem( GetShellItem(), 100, &shell );
	shell.fFlags |= OBJECT_ARMED_BOMB;
	shell[0]->data.misc.bDetonatorType = BOMB_TIMED;
	shell[0]->data.misc.usBombItem = shell.usItem;
	shell[0]->data.misc.ubBombOwner = pSoldier->ubID + 2;
	shell[0]->data.misc.bDelay = 2;

	INT16 sNumMortars, sNumWaves;
	GetStrikeParams( ENEMY_TEAM, &sNumMortars, &sNumWaves );
	SetShellCountFlags( &shell, sNumMortars );
	for ( INT16 i = 0; i < sNumWaves; ++i )
	{
		AddItemToPool( sLaunchGridNo, &shell, HIDDEN_ITEM, 1, WORLD_ITEM_ARMED_BOMB, 0 );
		if ( gSkillTraitValues.fROArtilleryDistributedOverTurns )
			++shell[0]->data.misc.bDelay;
	}

	SectorInfo[SECTOR( sX, sY )].uiTimeAIArtillerywasOrdered = GetWorldTotalMin();
	pSoldier->usSkillCounter[SOLDIER_COUNTER_RADIO_ARTILLERY] = 2;
	gCurrentIncident.usIncidentFlags |= INCIDENT_ARTILLERY_ENEMY;
	return TRUE;
}

UINT32 SAMArtillery::GetSAMArtilleryCost()
{
	// travnik: базовая цена, масштабируемая прогрессом игры, как у ополченческого артналёта
	INT64 llPercent = 100 + (INT64)gSkillTraitValues.sVOSAMArtilleryCostProgress * HighestPlayerProgressPercentage() / 100;
	if ( llPercent < 0 )
		llPercent = 0;

	return (UINT32)( (INT64)gSkillTraitValues.usVOSAMArtilleryCost * llPercent / 100 );
}

BOOLEAN SAMArtillery::IsSAMArtilleryProgressReached()
{
	return HighestPlayerProgressPercentage() >= gSkillTraitValues.ubVOSAMArtilleryMinProgress;
}

BOOLEAN SAMArtillery::IsSAMArtilleryAmmoAvailable()
{
	// travnik: тип боеприпаса должен быть разрешён настройкой, прогресс достигнут и снаряд должен существовать
	if ( gSkillTraitValues.ubVOSAMArtilleryAmmoType >= ARTILLERY_AMMO_MAX )
		return FALSE;
	if ( !IsSAMArtilleryProgressReached() )
		return FALSE;

	UINT16 usItem = GetShellItem();

	return usItem != 0 && ItemIsMortarShell( usItem );
}

BOOLEAN SAMArtillery::IsSignalShellAvailable()
{
	// travnik: ищем любой предмет с флагом SIGNAL_SHELL (как в OrderArtilleryStrike/OrderSAMArtilleryStrike).
	// Таблица предметов не меняется во время игры, поэтому результат кэшируем, чтобы не сканировать её на каждом решении ИИ
	static INT8 sSignalShellAvailable = -1;
	if ( sSignalShellAvailable < 0 )
	{
		UINT16 usSignalShellIndex = 1700;
		sSignalShellAvailable = ( HasItemFlag( usSignalShellIndex, SIGNAL_SHELL ) || GetFirstItemWithFlag( &usSignalShellIndex, SIGNAL_SHELL ) ) ? 1 : 0;
	}

	return sSignalShellAvailable != 0;
}

UINT16 SAMArtillery::GetShellItem()
{
	UINT16 usItem = GetMortarShellOfType( GetArtilleryAmmoExplosiveType( gSkillTraitValues.ubVOSAMArtilleryAmmoType ) );

	// travnik: HE может откатиться на стандартный миномётный снаряд
	if ( usItem == 0 && gSkillTraitValues.ubVOSAMArtilleryAmmoType == ARTILLERY_AMMO_HE )
		usItem = MORTAR_SHELL;

	return usItem;
}

void SAMArtillery::GetStrikeParams( UINT8 bTeam, INT16* psNumMortars, INT16* psNumWaves )
{
	const bool fLimitStrike = LimitOldTraitsEnemyStrike( bTeam );
	if ( psNumMortars )
		*psNumMortars = (INT16)max( 1, min( fLimitStrike ? 2 : 4, (INT32)gSkillTraitValues.ubVOSAMArtilleryMortars ) );

	if ( psNumWaves )
		*psNumWaves = fLimitStrike ? 1 : (INT16)max( 1, (INT32)gSkillTraitValues.usVOSAMArtilleryWaves );
}

void SAMArtillery::SetShellCountFlags( OBJECTTYPE* pShellObj, INT16 sNumMortars )
{
	if ( !pShellObj )
		return;

	// travnik: число миномётов кодируется флагами ARTILLERY_STRIKE_COUNT_* (1, 2, 4)
	switch ( max(1, min(4, sNumMortars)) )
	{
	case 1:
		(*pShellObj)[0]->data.ubWireNetworkFlag = ARTILLERY_STRIKE_COUNT_1;
		break;

	case 2:
		(*pShellObj)[0]->data.ubWireNetworkFlag = ARTILLERY_STRIKE_COUNT_2;
		break;

	case 3:
		(*pShellObj)[0]->data.ubWireNetworkFlag = (ARTILLERY_STRIKE_COUNT_1 | ARTILLERY_STRIKE_COUNT_2);
		break;

	case 4:
	default:
		(*pShellObj)[0]->data.ubWireNetworkFlag = ARTILLERY_STRIKE_COUNT_4;
		break;
	}
}

BOOLEAN SAMArtillery::VerifyCost( UINT8 bTeam )
{
	// travnik: деньги платит только игрок; ИИ противника налёты бесплатны
	if ( bTeam != OUR_TEAM )
		return TRUE;

	// travnik: тип боеприпаса/прогресс/наличие снаряда
	if ( !IsSAMArtilleryAmmoAvailable() )
	{
		ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, u"Selected artillery ammo is not available." );
		return FALSE;
	}

	UINT32 uiCost = GetSAMArtilleryCost();

	if ( uiCost > 0 && LaptopSaveInfo.iCurrentBalance < (INT32)uiCost )
	{
		ScreenMsg( FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, u"Not enough money to call artillery." );
		return FALSE;
	}

	return TRUE;
}

void SAMArtillery::ChargeCost( UINT8 bTeam )
{
	// travnik: деньги платит только игрок; ИИ противника налёты бесплатны
	if ( bTeam != OUR_TEAM )
		return;

	UINT32 uiCost = GetSAMArtilleryCost();

	// travnik: списание непосредственно перед исполнением
	if ( uiCost > 0 )
		AddTransactionToPlayersBook( FACILITY_OPERATIONS, 0, GetWorldTotalMin(), -(INT32)uiCost );
}

INT32 SAMArtillery::GetLaunchGridNoTowardsSAM( const SOLDIERTYPE* pSoldier, INT8 ubSamId )
{
	if ( !pSoldier || ubSamId < SAM_ARTILLERY_MIN_ID || ubSamId > NUMBER_OF_SAMS )
		return NOWHERE;

	// travnik: снаряды прилетают от края карты со стороны базы ПВО
	INT16 sSamX = gpSamSectorX[ubSamId - 1];
	INT16 sSamY = gpSamSectorY[ubSamId - 1];

	INT32 sStartingGridNo = gMapInformation.sNorthGridNo;

	if ( sSamY < pSoldier->sSectorY )
		sStartingGridNo = gMapInformation.sNorthGridNo;
	else if ( sSamY > pSoldier->sSectorY )
		sStartingGridNo = gMapInformation.sSouthGridNo;
	else if ( sSamX < pSoldier->sSectorX )
		sStartingGridNo = gMapInformation.sWestGridNo;
	else if ( sSamX > pSoldier->sSectorX )
		sStartingGridNo = gMapInformation.sEastGridNo;

	if ( sStartingGridNo == -1 )
		sStartingGridNo = gMapInformation.sCenterGridNo;

	return sStartingGridNo;
}
