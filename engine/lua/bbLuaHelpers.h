#ifndef BB_LUA_HELPERS_H
#define BB_LUA_HELPERS_H

#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include <stdlib.h>

static void set_global_integer(
    lua_State* L,
    char* name,
    lua_Number value)
{
    lua_pushinteger(L,value);
    lua_setglobal(L,name);
}

#define bbLua_call(L, nargs, nresults) do {                 \
    int status = lua_pcall((L), (nargs), (nresults), 0);   \
    bbAssert(status == LUA_OK, "Lua error: %s\n",          \
             lua_tostring((L), -1));                       \
} while (0)


#define bbLua_dostring(L, str) do {                 \
    int status = luaL_dostring((L), (str));   \
    bbAssert(status == LUA_OK, "Lua error: %s\n",          \
             lua_tostring((L), -1));                       \
} while (0)

#endif
