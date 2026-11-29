#include "engine/gui/bbWidgets_lua.h"
#include "engine/gui/bbLuaGui.h"

#include "engine/gui/bbGUI.h"
#include "engine/common/bbTerminal.h"



static int bbLuaGui_newEmpty(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));

    const char* key = luaL_checkstring(L, 1);

    bbWidget* widget;

    bbFlag flag = bbWidget_newEmpty(
        luaGui->widgets, &widget, (char*)key);

    if (flag != bbSuccess)
        return luaL_error(L, "Failed to create widget '%s'", key);

    return 0;
}

static int bbLuaGui_newEmpty(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));

    const char* key = luaL_checkstring(L, 1);

    bbWidget* widget;

    bbFlag flag = bbWidget_newEmpty(
        luaGui->widgets, &widget, (char*)key);

    if (flag != bbSuccess)
        return luaL_error(L, "Failed to create widget '%s'", key);

    return 0;
}

static const luaL_Reg guiFunctions[] =
{
    {"newEmpty",  bbLuaGui_newEmpty},
   // {"setRoot",   bbLuaGui_setRoot},
   // {"setParent", bbLuaGui_setParent},
   // {"setRect",   bbLuaGui_setRect},
   // {"setColor",  bbLuaGui_setColor},
    {NULL, NULL}
};

bbFlag bbWidgetsLua_init(bbLuaGui* lua_gui)
{
    lua_State* L = lua_gui->L;

    lua_newtable(L);
    lua_pushlightuserdata(L, lua_gui);
    luaL_setfuncs(L,guiFunctions,1);
    lua_setglobal(L, "gui");

    return bbSuccess;
}
