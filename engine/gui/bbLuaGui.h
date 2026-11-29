#ifndef BB_LUA_GUI_H
#define BB_LUA_GUI_H


#include "bbWidgets.h"
#include "engine/lua/bbLuaHelpers.h"


#include "engine/common/bbFlag.h"

typedef struct bbGUI_app bbGUI_app;
typedef struct bbLuaGui
{
    lua_State* L;
    bbWidgets* widgets;
} bbLuaGui;


bbFlag bbLuaGui_init(bbWidgets* widgets, bbLuaGui* lua_gui);
#endif //BB_LUA_GUI_H