#include "engine/gui/bbLuaGui.h"

#include "engine/gui/bbGUI.h"
#include "engine/common/bbDiagnostics.h"




bbFlag bbLuaGui_init(bbGUI_app* gui,bbLuaGui* lua_gui)
{
    lua_gui->gui = gui;

    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_gui->L = L;
    bbLua_dostring(L, "print('Hello from Lua!')");
    bbLuaGui_registerColors(L);
    return bbSuccess;
}
