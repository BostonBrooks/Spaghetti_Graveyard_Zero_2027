#include "engine/gui/bbLuaGui.h"

#include "engine/gui/bbGUI.h"
#include "engine/common/bbTerminal.h"




bbFlag bbLuaGui_init(bbWidgets* widgets, bbLuaGui* lua_gui)
{
    lua_gui->widgets = widgets;

    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_gui->L = L;
    bbLua_dostring(L, "print('Hello from Lua!')");
    bbLuaGui_registerColors(L);
    return bbSuccess;
}
