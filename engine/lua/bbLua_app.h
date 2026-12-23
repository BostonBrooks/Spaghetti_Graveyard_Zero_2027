#ifndef BB_LUA_APP_H
#define BB_LUA_APP_H
#include <lua.h>

#include "engine/common/bbFlag.h"

typedef struct bbGraphics_app bbGraphics_app;
typedef struct bbGUI_app bbGUI_app;

typedef struct bbLua_app {

    lua_State* L;
    bbGUI_app* gui_app;
    bbGraphics_app* graphics_app;
} bbLua_app;

bbFlag bbLua_app_init(bbLua_app* lua_app, bbGraphics_app* graphics_app, bbGUI_app* gui_app);


#endif //BB_LUA_APP_H