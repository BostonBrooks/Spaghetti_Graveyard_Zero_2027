
#ifndef BB_NEW_LUA_GUI_H
#define BB_NEW_LUA_GUI_H



#include "engine/common/bbFlag.h"
#include "engine/gui/bbGUI_app.h"

bbFlag bbLuaGUI_register(bbLua_app* lua_app);

bbFlag bbLuaGUI_resizeWidgets(bbLua_app* lua_app, U32 i, U32 height, U32 width);
#endif //BB_NEW_LUA_GUI_H