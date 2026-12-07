#pragma once

#ifdef JA2_PLUS_AI
#include "Types.h"
#include <cstdint>
#include <ctime>
#include <string>

class SOLDIERTYPE;

#define MIN_CHANCE_TO_ACCIDENTALLY_HIT_SOMEONE 3
#define MIN_HEALABLE_INJURY MIN_AI_HEALABLE_INJURY
#define NORMAL_RANGE (gGameExternalOptions.usNormalRange)
#define AMMOFLAG_FLAME AMMO_FLAME
#define CONSIDERED_NEUTRAL_TEAM(team, them) \
	(((them)->aiData.bNeutral || ((them)->usSoldierFlagMask & (SOLDIER_COVERT_CIV | SOLDIER_COVERT_SOLDIER | SOLDIER_POW))) && \
	 ((team) != CREATURE_TEAM || ((them)->flags.uiStatusFlags & SOLDIER_VEHICLE) || (them)->ubBodyType == CROW))

constexpr UINT8 SKILLS_FOCUS = 9;
constexpr UINT64 DELAYED_GRENADE_EXPLOSION = 0x0000002000000000ULL;
constexpr INT8 NEVER_SEEN = 0;
constexpr INT8 SEEN_UNCOVERED = 2;
constexpr UINT32 TACTICAL_STATUS_DEADLOCK_WARNING = 1u;
constexpr UINT8 EXPLOSV_ANY_TYPE = 13;
constexpr UINT16 WORLD_ITEM_SEEN_BOMB = 0x0020;
constexpr INT8 CORPSE_WARNING_DIST = 5;
constexpr bool TOPTION_BULLET_HIT_CORPSE = true;

inline CHAR16 MSG113_ENEMY_ALERT[] = u"Enemy raises alert!";
inline CHAR16 MSG113_ENEMY_ALERT_HANDCUFF[] = u"Enemy found %s in handcuffs! Alert!";
inline CHAR16 MSG113_ENEMY_ALERT_JAMMER[] = u"Enemy discovered jammer! Alert!";
inline CHAR16 MSG113_ENEMY_ALERT_MANY_KILLED[] = u"Enemy found that many soldiers are killed! Alert!";
inline CHAR16 MSG113_ENEMY_ALERT_BOMB[] = u"%s found bomb!";
inline CHAR16 MSG113_ENEMY_ALERT_SMOKE[] = u"Enemy found smoke!";
inline CHAR16 MSG113_ENEMY_ALERT_DRUGGED[] = u"Enemy found drugged %s! Alert!";
inline CHAR16 MSG113_AI_DEADLOCK[] = u"Press ESC to break AI deadlock";

extern time_t gtTimeSinceMercAIStart;
extern INT8 gbSmokeTestLevel;
extern INT32 giSmokeTestSpot;
extern INT32 gsLastBulletSpot;

UINT8 ja2n_plus_ai_combat_turn();
void ja2n_plus_ai_next_combat_turn();
void ja2n_plus_ai_reset_combat_turn();

void ja2n_plus_ai_mark_hit_pending(std::uint8_t soldierID);
void ja2n_plus_ai_clear_hit_pending(std::uint8_t soldierID);
bool ja2n_plus_ai_has_hit_pending(std::uint8_t soldierID);

INT8 FindUsableItemWithFlag(SOLDIERTYPE * pSoldier, UINT32 iFlag);
INT8 FindAIUsableObjClass(SOLDIERTYPE * pSoldier, UINT32 usItemClass, BOOLEAN fSidearm);
INT8 FindThrowableGrenade( SOLDIERTYPE * pSoldier, UINT8 ubGrenadeType, UINT8 ubMinDamage = 0 );
UINT8 CountThrowableGrenades(SOLDIERTYPE * pSoldier, UINT8 ubGrenadeType = EXPLOSV_ANY_TYPE, UINT8 ubMinDamage = 0);
INT8 FindWirecutters(SOLDIERTYPE * pSoldier);
INT8 FindTNT(SOLDIERTYPE * pSoldier);
UINT16 GetHandGrenadeOfType(UINT16 usDefaultItem, UINT16 usType);
UINT16 GetFirstAidKit(UINT16 usDefaultItem);
INT8 FindCanteen(SOLDIERTYPE * pSoldier);
INT8 FindDrug(SOLDIERTYPE * pSoldier, UINT32 usDrugType);
void DrinkFromInventory(SOLDIERTYPE *pSoldier);
void UseDrugFromInventory(SOLDIERTYPE *pSoldier, UINT32 usDrugType);
INT16 GetAPsToFocus(SOLDIERTYPE *pSoldier, INT32 sSpot);
INT16 GetAPsToUseFlashlight(void);
INT16 GetAPsToSelfDetonate(void);
INT16 GetAPsToUseSkill(void);
void MovementPenaltyDir( SOLDIERTYPE *pSoldier, SOLDIERTYPE *pTarget, INT16 &sDistanceMoved, FLOAT &iPenaltyCoeff );
UINT8 GetDirectionToSpot( INT32 sSpot, SOLDIERTYPE *pSoldier );
UINT8 GetDirection( INT32 sSpot1, INT32 sSpot2 );
BOOLEAN TeamIsScanning(INT8 bTeam);
void StopCoweringAnimation( SOLDIERTYPE* pSoldier);
BOOLEAN FindConcertina(INT32 sSpot);
BOOLEAN FindStruct(INT32 sSpot, INT8 bLevel, UINT16 usIndex);
BOOLEAN FindStructFlag(INT32 sSpot, INT8 bLevel, UINT32 uiFlag);
BOOLEAN FindNotDeepWaterNearby( INT32 sSpot, BOOLEAN bLevel );
BOOLEAN FindNotWaterNearby(INT32 sSpot, BOOLEAN bLevel);
UINT8 StructureDensity(INT32 sSpot, INT8 bLevel);
UINT8 StructureArmour(INT32 sSpot, INT8 bLevel);
INT32 FindClosestBuildingClimbPoint( SOLDIERTYPE *pSoldier, INT32 sStartGridNo, INT32 sDesiredGridNo, BOOLEAN fClimbUp );
BOOLEAN CheckSmokeEffect( INT32 sGridNo, INT8 bLevel, INT8 bType );
BOOLEAN CheckSmokeEffectWithRadiusAndRoomCheck( INT32 sGridNo, INT8 bLevel, INT8 bType );
BOOLEAN RoofEdge(INT32 sGridNo);
BOOLEAN FindRemoteBombsInSector(void);
INT8 CalcInterruptDuelPts(SOLDIERTYPE* soldier, UINT8 opponent, BOOLEAN useWatchSpots, BOOLEAN log);
std::string GetProfileNameS(UINT8 profile);
void AddTacticalAIMessage(CHAR16* message);
void AddTacticalDebugMessage(CHAR16* message);
#endif
