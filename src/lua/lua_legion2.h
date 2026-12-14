// Modified 2026-12-02 by the JA2 Native Port contributors: Legion 2 Lua compatibility.
#pragma once

#include <cstdint>
#include <vector>

struct lua_State;

bool IsLegion2Campaign();
std::vector<uint16_t> LoadLegion2Items();
void RegisterLegion2LuaFunctions(lua_State *L);
void RepairLegion2FatimaPlacement(const char *campaign);
