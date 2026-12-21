// Modified 2026-12-14 by the JA2 Native Port contributors: validate Legion 2 scripted item class table bounds.
// Modified 2026-12-02 by the JA2 Native Port contributors: Legion 2 Lua compatibility.
#include "lua_legion2.h"

#ifndef JA2UB
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <set>
#include <string>
#include <type_traits>

#include "lua.hpp"
#include "Campaign Types.h"
#include "Dialogue Control.h"
#include "FieldWeb.h"
#include "GameSettings.h"
#include "LuaInitNPCs.h"
#include "Soldier Control.h"
#include "World Items.h"
#include "Items.h"
#include "Handle Items.h"
#include "Overhead.h"
#include "Quests.h"
#include "Soldier Profile.h"
#include "Strategic Movement.h"
#include "Store Inventory.h"
#include "Weapons.h"
#include "history.h"
#include "strategic.h"
#include "worlddef.h"
#include <vfs/Core/vfs.h>
#include "lua_state.h"
#include <vfs/Tools/vfs_property_container.h>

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

struct ScriptItem
{
	uint16_t index;
	INVTYPE item{};
	WEAPONTYPE weapon{};
	UINT8 newStock = 0;
	UINT8 usedStock = 0;
	INT16 rateOfFire = 0;
};

template<typename T>
void ReadNumber(lua_State *L, const char *name, T &destination)
{
	lua_getfield(L, 1, name);
	if (!lua_isnil(L, -1))
	{
		const double value = std::is_floating_point<T>::value && lua_isnumber(L, -1)
			? lua_tonumber(L, -1) : Integer(L, -1);
		const bool valid = std::is_floating_point<T>::value
			? InRange(value, std::numeric_limits<T>::lowest(), std::numeric_limits<T>::max())
			: value >= std::numeric_limits<T>::lowest() && value < std::ldexp(1.0, std::numeric_limits<T>::digits);
		if (!valid) luaL_error(L, "Invalid Legion 2 numeric field %s", name);
		destination = static_cast<T>(value);
	}
	lua_pop(L, 1);
}

void ReadFlag(lua_State *L, const char *name, BOOLEAN &destination)
{
	lua_getfield(L, 1, name);
	if (!lua_isnil(L, -1))
	{
		const double value = Flag(L, -1);
		if (!InRange(value, 0, 1)) luaL_error(L, "Invalid Legion 2 boolean field %s", name);
		destination = static_cast<BOOLEAN>(value);
	}
	lua_pop(L, 1);
}

ScriptItem &ReadScriptIndex(lua_State *L)
{
	luaL_checktype(L, 1, LUA_TTABLE);
	auto &definition = *static_cast<ScriptItem *>(lua_touserdata(L, lua_upvalueindex(1)));
	uint16_t index = 0;
	ReadNumber(L, "Index", index);
	if (index != definition.index) luaL_error(L, "Legion 2 item index differs from its filename");
	return definition;
}

int SetNewItem(lua_State *L)
{
	auto &definition = ReadScriptIndex(L);
	INVTYPE item{};
	item.uiIndex = definition.index;
#define ITEM_NUMBER(field) ReadNumber(L, #field, item.field)
	ITEM_NUMBER(usItemClass);
	ITEM_NUMBER(nasLayoutClass);
	ITEM_NUMBER(ubClassIndex);
	ITEM_NUMBER(ubCursor);
	ITEM_NUMBER(ubGraphicType);
	ITEM_NUMBER(ubGraphicNum);
	ITEM_NUMBER(ubWeight);
	ITEM_NUMBER(ubPerPocket);
	ITEM_NUMBER(ItemSize);
	ITEM_NUMBER(usPrice);
	ITEM_NUMBER(ubCoolness);
	ITEM_NUMBER(bReliability);
	ITEM_NUMBER(bRepairEase);
	ITEM_NUMBER(usOverheatingCooldownFactor);
#undef ITEM_NUMBER
#define ITEM_FLAG(field) ReadFlag(L, #field, item.field)
	ITEM_FLAG(attachment);
	ITEM_FLAG(biggunlist);
	ITEM_FLAG(damageable);
	ITEM_FLAG(electronic);
	ITEM_FLAG(medical);
	ITEM_FLAG(medicalkit);
	ITEM_FLAG(metal);
	ITEM_FLAG(notbuyable);
	ITEM_FLAG(repairable);
	ITEM_FLAG(showstatus);
	ITEM_FLAG(sinks);
	ITEM_FLAG(unaerodynamic);
	ITEM_FLAG(walkman);
	ITEM_FLAG(waterdamages);
#undef ITEM_FLAG
	ReadNumber(L, "BR_NewInventory", definition.newStock);
	ReadNumber(L, "BR_UsedInventory", definition.usedStock);
	ReadNumber(L, "BR_ROF", definition.rateOfFire);
	if (!item.usItemClass) return luaL_error(L, "Missing Legion 2 item class");
	definition.item = item;
	return Boolean(L, true);
}

int SetNewWeapon(lua_State *L)
{
	auto &definition = ReadScriptIndex(L);
	WEAPONTYPE weapon{};
	weapon.uiIndex = definition.index;
#define WEAPON_NUMBER(field) ReadNumber(L, #field, weapon.field)
	WEAPON_NUMBER(ubWeaponClass);
	WEAPON_NUMBER(ubWeaponType);
	WEAPON_NUMBER(ubCalibre);
	WEAPON_NUMBER(ubShotsPer4Turns);
	WEAPON_NUMBER(ubBulletSpeed);
	WEAPON_NUMBER(ubImpact);
	WEAPON_NUMBER(ubDeadliness);
	WEAPON_NUMBER(ubMagSize);
	WEAPON_NUMBER(usRange);
	WEAPON_NUMBER(usReloadDelay);
	WEAPON_NUMBER(ubAttackVolume);
	WEAPON_NUMBER(ubHitVolume);
	WEAPON_NUMBER(sSound);
	WEAPON_NUMBER(sBurstSound);
	WEAPON_NUMBER(sSilencedBurstSound);
	WEAPON_NUMBER(sReloadSound);
	WEAPON_NUMBER(sLocknLoadSound);
	WEAPON_NUMBER(bBurstAP);
	WEAPON_NUMBER(APsToReload);
	WEAPON_NUMBER(maxdistformessydeath);
	WEAPON_NUMBER(ManualReloadSound);
	WEAPON_NUMBER(usOverheatingJamThreshold);
	WEAPON_NUMBER(usOverheatingDamageThreshold);
	WEAPON_NUMBER(usOverheatingSingleShotTemperature);
#undef WEAPON_NUMBER
	ReadNumber(L, "BurstAniDelay", weapon.sAniDelay);
	ReadFlag(L, "swapClips", weapon.swapClips);
	if (!InRange(weapon.ubWeaponClass, HANDGUNCLASS, NUM_WEAPON_CLASSES - 1) ||
	    !InRange(weapon.ubWeaponType, GUN_PISTOL, GUN_SHOTGUN) || !weapon.ubMagSize || !weapon.ubShotsPer4Turns)
		return luaL_error(L, "Invalid Legion 2 weapon definition");
	weapon.bBurstAP = DynamicAdjustAPConstants(weapon.bBurstAP, weapon.bBurstAP);
	weapon.APsToReload = DynamicAdjustAPConstants(weapon.APsToReload, weapon.APsToReload);
	definition.weapon = weapon;
	return Boolean(L, true);
}

void ReportItemError(lua_State *L, const char *filename)
{
	const char *error = lua_tostring(L, -1);
	std::fprintf(stderr, "[ja2n] legion2-lua: could not load %s%s%s\n",
		filename, error ? ": " : "", error ? error : "");
}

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

bool LoadNpcIniPlacement(int id, unsigned variant)
{
	static const char *const suffixes[] = {"", "_a", "_b", "_c", "_d"};
	if (id < 0 || id >= NUM_PROFILES || variant >= sizeof suffixes / sizeof *suffixes)
		return false;

	char filename[64];
	std::snprintf(filename, sizeof filename, "TableData/Profile/npc/prof%03d%s.ini", id, suffixes[variant]);
	vfs::PropertyContainer properties;
	if (!properties.initFromIniFile(vfs::Path(filename))) return false;

	const auto x = properties.getIntProperty("PROF", "SectorX", -1);
	const auto y = properties.getIntProperty("PROF", "SectorY", -1);
	const auto z = properties.getIntProperty("PROF", "SectorZ", -1);
	// The zero tuple is used by the mod to keep a profile off the map.
	if (!(x == 0 && y == 0 && z == 0) &&
	    !(InRange(x, MINIMUM_VALID_X_COORDINATE, MAXIMUM_VALID_X_COORDINATE) &&
	      InRange(y, MINIMUM_VALID_Y_COORDINATE, MAXIMUM_VALID_Y_COORDINATE) && InRange(z, 0, 3)))
		return false;

	auto &npc = gMercProfiles[id];
	npc.sSectorX = static_cast<UINT16>(x);
	npc.sSectorY = static_cast<UINT16>(y);
	npc.bSectorZ = static_cast<INT8>(z);
	return true;
}

int LoadNpcIni(lua_State *L)
{
	const double variant = lua_isnoneornil(L, 2) ? 0 : Integer(L, 2);
	return Boolean(L, InRange(variant, 0, 4) &&
	                  LoadNpcIniPlacement(Profile(L), static_cast<unsigned>(variant)));
}

SOLDIERTYPE *FindProfileSoldier(int profile)
{
	return profile >= 0 ? FindSoldierByProfileID(static_cast<UINT8>(profile), FALSE) : nullptr;
}

int SetDialogue(lua_State *L)
{
	const double quote = Integer(L, 1);
	auto *merc = FindProfileSoldier(Profile(L, 2));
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
	const auto *merc = FindProfileSoldier(id);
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
		auto *merc = FindProfileSoldier(id);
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
	SOLDIERTYPE *merc = FindProfileSoldier(Profile(L));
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
	auto *merc = FindProfileSoldier(Profile(L));
	const double slot = Integer(L, 2), item = Integer(L, 3), status = Integer(L, 4), count = Integer(L, 5);
	if (!merc || !InRange(item, 1, MAXITEMS - 1) || item >= gMAXITEMS_READ ||
	    Item[static_cast<UINT16>(item)].usItemClass == IC_NONE || Item[static_cast<UINT16>(item)].usItemClass == 0 ||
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
	auto *merc = FindProfileSoldier(Profile(L));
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

bool IsLegion2Campaign()
{
#ifndef JA2UB
	const char *campaign = std::getenv("JA2N_CAMPAIGN_ID");
	return campaign && std::strcmp(campaign, "tc-legion2") == 0;
#else
	return false;
#endif
}

std::vector<uint16_t> LoadLegion2Items()
{
	std::vector<uint16_t> loaded;
#ifndef JA2UB
	if (!IsLegion2Campaign()) return loaded;

	std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
	if (!state) return loaded;
	auto *L = state.get();
	LuaState script(L);
	ScriptItem definition{};
	lua_pushlightuserdata(L, &definition);
	lua_pushcclosure(L, SetNewItem, 1);
	lua_setglobal(L, "Legion2_SetNewItem");
	lua_pushlightuserdata(L, &definition);
	lua_pushcclosure(L, SetNewWeapon, 1);
	lua_setglobal(L, "Legion2_SetNewWeapon");

	for (auto it = getVFS()->begin("scripts/Legion2_Items/*.lua"); !it.end(); it.next())
	{
		const std::string name = it.value()->getName().to_string();
		const auto suffix = name.find('.');
		if (suffix == std::string::npos || suffix == 0 || name.find_first_not_of("0123456789") != suffix)
			continue;
		const unsigned long index = std::strtoul(name.c_str(), nullptr, 10);
		if (index == 0 || index >= MAXITEMS) continue;

		definition = ScriptItem{static_cast<uint16_t>(index)};
		lua_pushnil(L);
		lua_setglobal(L, "Items");
		const std::string filename = it.value()->getPath().to_string();
		if (!script.EvalFile(filename.c_str()))
		{
			ReportItemError(L, filename.c_str());
			lua_settop(L, 0);
			continue;
		}
		lua_getglobal(L, "Items");
		lua_pushinteger(L, index);
		if (lua_pcall(L, 1, 0, 0) != 0 ||
		    !definition.item.usItemClass ||
		    definition.item.ubClassIndex > MAXITEMS ||
		    ((definition.item.usItemClass & IC_AMMO) &&
		     definition.item.ubClassIndex >= sizeof(Magazine) / sizeof(Magazine[0])) ||
		    ((definition.item.usItemClass & IC_ARMOUR) &&
		     definition.item.ubClassIndex >= sizeof(Armour) / sizeof(Armour[0])) ||
		    ((definition.item.usItemClass & IC_EXPLOSV) &&
		     definition.item.ubClassIndex >= sizeof(Explosive) / sizeof(Explosive[0])) ||
		    ((definition.item.usItemClass & (IC_WEAPON | IC_PUNCH | IC_THROWN)) &&
		     definition.item.ubClassIndex >= sizeof(Weapon) / sizeof(Weapon[0])) ||
		    ((definition.item.usItemClass & IC_LBEGEAR) &&
		     definition.item.ubClassIndex >= LoadBearingEquipment.size()) ||
		    ((definition.item.usItemClass & IC_GUN) &&
		     (definition.item.ubClassIndex != index || definition.weapon.uiIndex != index)))
		{
			ReportItemError(L, filename.c_str());
			lua_settop(L, 0);
			continue;
		}
		Item[index] = definition.item;
		if (definition.weapon.uiIndex) Weapon[index] = definition.weapon;
		StoreInventory[index][0] = definition.newStock;
		StoreInventory[index][1] = definition.usedStock;
		WeaponROF[index] = definition.rateOfFire;
		gMAXITEMS_READ = std::max(gMAXITEMS_READ, static_cast<UINT32>(index + 1));
		loaded.push_back(definition.index);
	}
#endif
	return loaded;
}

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
		{"Legion2_LoadNpcIni", LoadNpcIni},
	};
	for (const auto &entry : functions) lua_register(L, entry.name, entry.func);
	const char *const unsupported[] = {
		"Legion2_CreateTacticalCivType", "Legion2_SetNPCRecordData", "Legion2_RestoreNPCRecord",
		"Legion2_RemoveAllLightEffectFromTile", "Legion2_SetTimeCursor",
		"Legion2_SetSmallFace", "Legion2_AddNewSmallFace",
		"Legion2_SetAltMercName", "Legion2_SetHiddenNames", "Legion2_SetSoundProfile",
		"Legion2_LoadAimIni", "Legion2_LoadMercIni",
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

void RepairLegion2FatimaPlacement(const char *campaign)
{
#ifndef JA2UB
	if (!campaign || std::strcmp(campaign, "tc-legion2") != 0) return;

	const auto &npc = gMercProfiles[FATIMA];
	// Older native builds kept the untouched base profile at A9. Do not move an
	// encountered, recruited or otherwise placed NPC when reading a saved game.
	if (npc.sSectorX == 9 && npc.sSectorY == 1 && npc.bSectorZ == 0 &&
	    npc.bLife > 0 && npc.bMercStatus != MERC_IS_DEAD && !npc.fUseProfileInsertionInfo &&
	    !(npc.ubMiscFlags & (PROFILE_MISC_FLAG_RECRUITED | PROFILE_MISC_FLAG_EPCACTIVE)) &&
	    !HasFieldWebEncounter(FATIMA) && !FindProfileSoldier(FATIMA) &&
	    (_wcsicmp(npc.zNickname, u"Fatima") == 0 || _wcsicmp(npc.zNickname, u"Фатима") == 0))
		LoadNpcIniPlacement(FATIMA, 0);
#else
	(void)campaign;
#endif
}
