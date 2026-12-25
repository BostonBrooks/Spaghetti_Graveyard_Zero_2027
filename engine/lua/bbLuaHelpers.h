#ifndef BB_LUA_HELPERS_H
#define BB_LUA_HELPERS_H

#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>

#include "engine/common/bbDiagnostics.h"

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbIntTypes.h"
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

#define bbLua_doFile(L, filename) do {                   \
    int status = luaL_dofile((L), (filename));           \
    bbAssert(status == LUA_OK, "Lua error: %s\n",        \
             lua_tostring((L), -1));                     \
} while (0)

#define BB_LUA_COLOR(L, name) do {                       \
    lua_pushinteger((L), sfColor_toInteger(sf##name));   \
    lua_setfield((L), -2, #name);                        \
} while (0)



static void bbLuaGui_registerColors(lua_State* L)
{
    lua_newtable(L);

    BB_LUA_COLOR(L, Black);
    BB_LUA_COLOR(L, White);
    BB_LUA_COLOR(L, Red);
    BB_LUA_COLOR(L, Green);
    BB_LUA_COLOR(L, Blue);
    BB_LUA_COLOR(L, Yellow);
    BB_LUA_COLOR(L, Magenta);
    BB_LUA_COLOR(L, Cyan);
    BB_LUA_COLOR(L, Transparent);

    lua_setglobal(L, "Color");
}

static U32 bbLua_checkU32(lua_State* L, I32 i) {


    bbAssert(lua_type(L, i) == LUA_TNUMBER, "Lua error: expected number\n");
    lua_Integer u = luaL_checkinteger(L, i);
    bbAssert(u >= 0 && u <= UINT32_MAX,
        "lua_Integer does not fit in a U32\n");

    return u;
}

#endif
