// Modified 2026-12-02 by the JA2 Native Port contributors: Legion 2 Lua compatibility.
#include "lua_legion2.h"

#ifndef JA2UB
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <set>
#include <string>

#include "lua.hpp"
#include "Campaign Types.h"
#include "Dialogue Control.h"
#include "LuaInitNPCs.h"
#include "Soldier Control.h"
#include "World Items.h"
#include "Items.h"
#include "Handle Items.h"
#include "Overhead.h"
#include "Quests.h"
#include "Soldier Profile.h"
#include "Strategic Movement.h"
#include "history.h"
#include "strategic.h"
#include "worlddef.h"

namespace
{
constexpr int Legion2EndDaySlot = 999;

double Integer(lua_State *L, int arg)
{
	const double value = lua_tonumber(L, arg);
	return lua_isnumber(L, arg) && std::isfinite(value) && std::trunc(value) == value
		? value : std::numeric_limits<double>::quiet_NaN();
}

double Flag(lua_State *L, int arg)
{
	return lua_isboolean(L, arg) ? lua_toboolean(L, arg) : Integer(L, arg);
}

bool InRange(double value, double min, double max) { return value >= min && value <= max; }
int Boolean(lua_State *L, bool value) { lua_pushboolean(L, value); return 1; }
int Result(lua_State *L, int value) { lua_pushinteger(L, value); return 1; }
int Unsupported(lua_State *L)
{
	static std::set<std::string> logged;
	const char *name = lua_tostring(L, lua_upvalueindex(1));
	if (logged.emplace(name).second)
		std::fprintf(stderr, "[ja2n] legion2-lua: unsupported hook %s ignored\n", name);
	return Boolean(L, false);
}

SECTORINFO *Sector(lua_State *L)
{
	const double x = Integer(L, 1), y = Integer(L, 2);
	return InRange(x, MINIMUM_VALID_X_COORDINATE, MAXIMUM_VALID_X_COORDINATE) &&
		InRange(y, MINIMUM_VALID_Y_COORDINATE, MAXIMUM_VALID_Y_COORDINATE)
		? &SectorInfo[SECTOR(static_cast<int>(x), static_cast<int>(y))] : nullptr;
}

int Profile(lua_State *L, int arg = 1)
{
	const double id = Integer(L, arg);
	return InRange(id, 0, NUM_PROFILES - 1) ? static_cast<int>(id) : -1;
}

SOLDIERTYPE *Soldier(int profile)
{
	return profile >= 0 ? FindSoldierByProfileID(static_cast<UINT8>(profile), FALSE) : nullptr;
}

int SetDialogue(lua_State *L)
{
	const double quote = Integer(L, 1);
	auto *merc = Soldier(Profile(L, 2));
	if (merc && InRange(quote, 0, std::numeric_limits<UINT16>::max()))
		TacticalCharacterDialogue(merc, static_cast<UINT16>(quote));
	return 0;
}

int AddEnemyToSector(lua_State *L)
{
	auto *sector = Sector(L);
	const double troops = Integer(L, 3), elites = Integer(L, 4), admins = Integer(L, 5);
	if (sector && std::isfinite(troops) && std::isfinite(elites) && std::isfinite(admins))
	{
		sector->ubNumTroops = static_cast<UINT8>(std::max(0.0, std::min(troops, 255.0)));
		sector->ubNumElites = static_cast<UINT8>(std::max(0.0, std::min(elites, 255.0)));
		sector->ubNumAdmins = static_cast<UINT8>(std::max(0.0, std::min(admins, 255.0)));
	}
	return 0;
}

int SectorEnemyControlled(lua_State *L)
{
	const double index = Integer(L, 1);
	return Boolean(L, InRange(index, 0, MAP_WORLD_X * MAP_WORLD_Y - 1) &&
		StrategicMap[static_cast<int>(index)].fEnemyControlled != 0);
}

int AltNewMap(lua_State *L)
{
	auto *sector = Sector(L);
	const double flag = Flag(L, 3);
	if (sector && std::isfinite(flag))
	{
		if (flag) sector->uiFlags |= SF_USE_ALTERNATE_MAP;
		else sector->uiFlags &= ~SF_USE_ALTERNATE_MAP;
	}
	return 0;
}

int SetBadSectorsList(lua_State *L)
{
	auto *sector = Sector(L);
	const double flag = Flag(L, 3);
	if (sector && std::isfinite(flag) && flag)
		sector->ubTraversability[THROUGH_STRATEGIC_MOVE] = EDGEOFWORLD;
	return 0;
}

int SetTravelRatingSector(lua_State *L)
{
	auto *sector = Sector(L);
	const double rating = Integer(L, 3);
	if (sector && InRange(rating, 0, 255)) sector->ubTravelRating = static_cast<UINT8>(rating);
	return 0;
}

int SetTraversabilitySector(lua_State *L)
{
	auto *sector = Sector(L);
	const double dir = Integer(L, 3), value = Integer(L, 4);
	if (sector && InRange(dir, 0, 4) && InRange(value, 0, 255))
		sector->ubTraversability[static_cast<int>(dir)] = static_cast<UINT8>(value);
	return 0;
}

int SetNumberOfBloodCatsInSector(lua_State *L)
{
	auto *sector = Sector(L);
	const double num = Integer(L, 3), placements = Integer(L, 4);
	if (sector && InRange(num, -1, 127) && InRange(placements, -1, 127))
	{
		sector->bBloodCats = static_cast<INT8>(num);
		sector->bBloodCatPlacements = static_cast<INT8>(placements);
	}
	return 0;
}

int CheckLegionFact(lua_State *L)
{
	const double fact = Integer(L, 1), profile = Integer(L, 2);
	return Boolean(L, InRange(fact, 0, MAX_FACTS - 1) && InRange(profile, 0, NUM_PROFILES - 1) &&
		CheckFact(static_cast<UINT16>(fact), static_cast<UINT8>(profile)) != 0);
}

int SetEndDay(lua_State *L)
{
	const double days = Integer(L, 1);
	if (InRange(days, INT32_MIN, INT32_MAX))
		gLuaGlobal[Legion2EndDaySlot].iGlobalLuaVal = static_cast<INT32>(days);
	return 0;
}

int GetEndDay(lua_State *L)
{
	return Result(L, static_cast<INT32>(gLuaGlobal[Legion2EndDaySlot].iGlobalLuaVal));
}

int AddModfHistoryToPlayersLog(lua_State *L)
{
	const double code = Integer(L, 1), detail = Integer(L, 2), date = Integer(L, 3);
	const double x = Integer(L, 4), y = Integer(L, 5);
	if ((code == HISTORY_TALKED_TO_MINER || code == HISTORY_LIBERATED_TOWN ||
	     InRange(code, HISTORY_MINE_RUNNING_OUT, HISTORY_MINE_REOPENED)) &&
	    !InRange(detail, 0, MAX_TOWNS - 1))
		return 0;
	if (InRange(code, 0, TEXT_NUM_HISTORY - 1) && InRange(detail, 0, NUM_PROFILES - 1) &&
	    InRange(date, 0, UINT32_MAX) && InRange(x, -1, MAXIMUM_VALID_X_COORDINATE) &&
	    InRange(y, -1, MAXIMUM_VALID_Y_COORDINATE))
		AddHistoryToPlayersLog(static_cast<UINT8>(code), static_cast<UINT8>(detail),
			static_cast<UINT32>(date), static_cast<INT16>(x), static_cast<INT16>(y));
	return 0;
}

int CheckMercID(lua_State *L)
{
	const auto id = gusSelectedSoldier;
	return Result(L, id != NOBODY && id < TOTAL_SOLDIERS && MercPtrs[id]
		? MercPtrs[id]->ubProfile : NO_PROFILE);
}

int GetPlayerMercIDFromSlotID(lua_State *L)
{
	const double slot = Integer(L, 1);
	const auto *merc = InRange(slot, 0, TOTAL_SOLDIERS - 1) ? MercPtrs[static_cast<int>(slot)] : nullptr;
	return Result(L, merc && merc->bActive && merc->bTeam == gbPlayerNum ? merc->ubProfile : -1);
}

template<bool Maximum>
int SoldierLife(lua_State *L)
{
	const int id = Profile(L);
	if (id < 0) return Result(L, 0);
	const auto *merc = Soldier(id);
	if (merc) return Result(L, Maximum ? merc->stats.bLifeMax : merc->stats.bLife);
	return Result(L, Maximum ? gMercProfiles[id].bLifeMax : gMercProfiles[id].bLife);
}

int SetSoldierLife(lua_State *L)
{
	const int id = Profile(L);
	const double life = Integer(L, 2);
	if (id >= 0 && std::isfinite(life))
	{
		auto &profile = gMercProfiles[id];
		if (profile.bLife > 0)
		{
			const int profileMaxLife = std::max<int>(1, profile.bLifeMax);
			profile.bLife = static_cast<INT8>(std::min<double>(profileMaxLife, std::max(1.0, life)));
		}
		auto *merc = Soldier(id);
		if (merc && merc->stats.bLife > 0)
		{
			const int maxLife = std::max<int>(1, merc->stats.bLifeMax);
			merc->stats.bLife = static_cast<INT8>(std::min<double>(maxLife, std::max(1.0, life)));
		}
	}
	return 0;
}

int FindMercItem(lua_State *L)
{
	SOLDIERTYPE *merc = Soldier(Profile(L));
	const double item = Integer(L, 2);
	if (!merc) return Boolean(L, false);
	if (InRange(item, 1, MAXITEMS - 1))
		for (unsigned int i = 0; i < merc->inv.size(); ++i)
			if (merc->inv[i].usItem == item) return Boolean(L, true);
	return Boolean(L, false);
}

template<bool AllowRemove>
int FindProfileItem(lua_State *L)
{
	const int id = Profile(L);
	const double item = Integer(L, 2);
	if (id < 0 || !InRange(item, 1, MAXITEMS - 1)) return Boolean(L, false);
	auto &profile = gMercProfiles[id];
	const double remove = AllowRemove ? Flag(L, 3) : 0;
	for (size_t slot = 0; slot < profile.inv.size(); ++slot)
	{
		if (profile.inv[slot] != item) continue;
		if (std::isfinite(remove) && remove)
		{
			profile.inv[slot] = 0;
			if (slot < profile.bInvStatus.size()) profile.bInvStatus[slot] = 0;
			if (slot < profile.bInvNumber.size()) profile.bInvNumber[slot] = 0;
		}
		return Boolean(L, true);
	}
	return Boolean(L, false);
}

int AddMercInventory(lua_State *L)
{
	auto *merc = Soldier(Profile(L));
	const double slot = Integer(L, 2), item = Integer(L, 3), status = Integer(L, 4), count = Integer(L, 5);
	if (!merc || !InRange(item, 1, MAXITEMS - 1) || item > gMAXITEMS_READ ||
	    !InRange(status, 1, 100) || !InRange(count, 1, 255))
		return 0;
	OBJECTTYPE object;
	if (CreateItems(static_cast<UINT16>(item), static_cast<INT16>(status), static_cast<UINT8>(count), &object))
	{
		if (!InRange(slot, 0, static_cast<double>(merc->inv.size()) - 1) ||
		    merc->inv[static_cast<size_t>(slot)].exists() ||
		    !PlaceObject(merc, static_cast<INT8>(slot), &object))
			AutoPlaceObject(merc, &object, FALSE);
	}
	return 0;
}

int DelAllMercInventory(lua_State *L)
{
	auto *merc = Soldier(Profile(L));
	const double slot = Integer(L, 2), all = Flag(L, 3);
	if (!merc) return 0;
	if (std::isfinite(all) && all)
		for (unsigned int i = 0; i < merc->inv.size(); ++i) merc->inv[i].initialize();
	else if (InRange(slot, 0, static_cast<double>(merc->inv.size()) - 1))
		merc->inv[static_cast<size_t>(slot)].initialize();
	return 0;
}

int DropMoney(lua_State *L)
{
	const double amount = Integer(L, 1), drop = Flag(L, 2), grid = Integer(L, 3), level = Integer(L, 4);
	if (gpWorldLevelData && InRange(amount, 1, UINT32_MAX) && std::isfinite(drop) && drop &&
	    InRange(grid, 0, WORLD_MAX - 1) && InRange(level, 0, 1))
	{
		OBJECTTYPE money;
		if (CreateMoney(static_cast<UINT32>(amount), &money))
			AddItemToPool(static_cast<INT32>(grid), &money, VISIBLE, static_cast<UINT8>(level), 0, 0);
	}
	return 0;
}

int SetTacticalStatusGroupAttack(lua_State *L)
{
	const double group = Integer(L, 2), flag = Flag(L, 3);
	if (InRange(group, 0, NUM_CIV_GROUPS - 1) && InRange(flag, 0, CIV_GROUP_HOSTILE))
		gTacticalStatus.fCivGroupHostile[static_cast<int>(group)] = static_cast<BOOLEAN>(flag);
	return 0;
}
} // namespace
#endif

void RegisterLegion2LuaFunctions(lua_State *L)
{
#ifndef JA2UB
	const struct { const char *name; int value; bool boolean; } defaults[] = {
		{"Legion2_iniEndDay0", 15, false}, {"Legion2_iniEndDay1", 25, false},
		{"Legion2_iniEndDay2", 30, false}, {"Legion2_iniEndDay3", 40, false},
		{"Legion2_Campaign", 1, true}, {"Legion2_BigMaps", 0, true},
		{"Legion2_NewQuests", 1, true}, {"Legion2_English", 1, true},
		{"Legion2_BobbyRSiteCanBeAccessed", 0, true}, {"Legion2_BriefingRoom", 1, true},
		{"Legion2_InventorySystem", 0, true},
	};
	for (const auto &entry : defaults)
	{
		lua_getglobal(L, entry.name);
		const bool missing = lua_isnil(L, -1);
		lua_pop(L, 1);
		if (!missing) continue;
		if (entry.boolean) lua_pushboolean(L, entry.value);
		else lua_pushinteger(L, entry.value);
		lua_setglobal(L, entry.name);
	}
	const luaL_Reg functions[] = {
		{"Legion2_AddEnemyToSector", AddEnemyToSector}, {"Legion2_SectorEnemyControlled", SectorEnemyControlled},
		{"Legion2_AltNewMap", AltNewMap}, {"Legion2_SetBadSectorsList", SetBadSectorsList},
		{"Legion2_SetTravelRatingSector", SetTravelRatingSector}, {"Legion2_SetTraversabilitySector", SetTraversabilitySector},
		{"Legion2_SetNumberOfBloodCatsInSector", SetNumberOfBloodCatsInSector}, {"Legion2_CheckFact", CheckLegionFact},
		{"Legion2_SetEndDay", SetEndDay}, {"Legion2_GetEndDay", GetEndDay},
		{"Legion2_AddModfHistoryToPlayersLog", AddModfHistoryToPlayersLog}, {"Legion2_CheckMercID", CheckMercID},
		{"Legion2_GetPlayerMercIDFromSlotID", GetPlayerMercIDFromSlotID},
		{"Legion2_CheckSoldierLife", SoldierLife<false>}, {"Legion2_GetSoldierMaxLife", SoldierLife<true>},
		{"Legion2_SetSoldierLife", SetSoldierLife}, {"Legion2_CheckMercInventory", FindMercItem},
		{"Legion2_CheckProfileInventory", FindProfileItem<false>}, {"Legion2_CheckProfilSlotInventory", FindProfileItem<true>},
		{"Legion2_FindItemMercID", FindMercItem}, {"Legion2_AddMercInventory", AddMercInventory},
		{"Legion2_DelAllMercInventory", DelAllMercInventory}, {"Legion2_CreateMoney", DropMoney},
		{"Legion2_SetTacticalStatusGroupAttack", SetTacticalStatusGroupAttack},
		{"Legion2_SetDialogue", SetDialogue},
	};
	for (const auto &entry : functions) lua_register(L, entry.name, entry.func);
	const char *const unsupported[] = {
		"Legion2_CreateTacticalCivType", "Legion2_SetNPCRecordData", "Legion2_RestoreNPCRecord",
		"Legion2_RemoveAllLightEffectFromTile", "Legion2_SetTimeCursor",
		"Legion2_SetSmallFace", "Legion2_AddNewSmallFace",
		"Legion2_SetAltMercName", "Legion2_SetHiddenNames", "Legion2_SetSoundProfile",
		"Legion2_LoadAimIni", "Legion2_LoadMercIni", "Legion2_LoadNpcIni",
		"Legion2_SetNewItem", "Legion2_SetNewWeapon",
	};
	for (const char *name : unsupported)
	{
		lua_getglobal(L, name);
		const bool exists = !lua_isnil(L, -1);
		lua_pop(L, 1);
		if (exists)
			continue;
		lua_pushstring(L, name);
		lua_pushcclosure(L, Unsupported, 1);
		lua_setglobal(L, name);
	}
#else
	(void)L;
#endif
}
