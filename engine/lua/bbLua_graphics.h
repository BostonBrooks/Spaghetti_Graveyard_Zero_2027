#ifndef BB_LUA_GRAPHICS_H
#define BB_LUA_GRAPHICS_H

#include <lua.h>

#include "engine/common/bbHandle.h"
#include "engine/gui/bbGUI_app.h"

typedef struct {
    U32 owner;
    bbHandle texture_handle;
} bbLuaTexture_ref ;

bbFlag bbLuaGraphics_register(bbLua_app* lua_app);

#endif //BB_LUA_GRAPHICS_H