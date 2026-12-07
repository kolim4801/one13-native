// B-D11a: exercise the r7609 cash globals through the production Lua registry.
#include "Types.h"
#include "GameInitOptionsScreen.h"

#include <cstdio>

extern "C" {
#include "lua.h"
#include "lauxlib.h"
}

void IniFunction(lua_State *L, BOOLEAN bQuests);

namespace {
struct CashCase {
  const char *name;
  int difficulty;
  INT32 cash;
};

constexpr CashCase cases[] = {
  {"GetStartingCashNovice", DIF_LEVEL_EASY, 91357},
  {"GetStartingCashExperienced", DIF_LEVEL_MEDIUM, 32678},
  {"GetStartingCashExpert", DIF_LEVEL_HARD, 56129},
  {"GetStartingCashInsane", DIF_LEVEL_INSANE, 20743},
};

bool check_cash(lua_State *L, const CashCase &test) {
  lua_getglobal(L, test.name);
  if (!lua_isfunction(L, -1)) {
    std::fprintf(stderr, "%s is missing from the Lua registry\n", test.name);
    return false;
  }
  if (lua_pcall(L, 0, LUA_MULTRET, 0) != 0) {
    const char *error = lua_tostring(L, -1);
    std::fprintf(stderr, "%s failed: %s\n", test.name, error ? error : "non-string Lua error");
    return false;
  }
  if (lua_gettop(L) != 1 || lua_type(L, 1) != LUA_TNUMBER) {
    std::fprintf(stderr, "%s must return exactly one number\n", test.name);
    return false;
  }
  const lua_Number actual = lua_tonumber(L, 1);
  if (actual != test.cash) {
    std::fprintf(stderr, "%s returned %.17g, expected %d\n", test.name, actual, test.cash);
    return false;
  }
  return true;
}
}

int main() {
  for (const CashCase &test : cases) {
    zDeffSetting[test.difficulty].iStartingCash = test.cash;
  }

  lua_State *L = luaL_newstate();
  if (!L) {
    std::fputs("Could not create Lua state\n", stderr);
    return 1;
  }
  IniFunction(L, TRUE);

  bool passed = true;
  for (const CashCase &test : cases) {
    if (!check_cash(L, test)) passed = false;
    lua_settop(L, 0);
  }
  lua_close(L);
  return passed ? 0 : 1;
}
