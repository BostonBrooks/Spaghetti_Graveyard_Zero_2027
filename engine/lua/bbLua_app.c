#include "engine/lua/bbLua_app.h"

#include "bbLuaHelpers.h"
#include "engine/dependencies/Lua.h"


bbFlag bbLua_app_init(bbLua_app* lua_app, bbGraphics_app* graphics_app, bbGUI_app* gui_app) {
    lua_app->graphics_app = graphics_app;
    lua_app->gui_app = gui_app;


    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_app->L = L;
    bbLua_dostring(L, "print('Hello from Lua!')");
    bbLuaGui_registerColors(L);
    return bbSuccess;
}
