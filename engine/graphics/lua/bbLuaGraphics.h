#ifndef BB_LUA_GRAPHICS_H
#define BB_LUA_GRAPHICS_H

#include "engine/dependencies/Lua.h"
#include "engine/graphics/bbGraphics.h"


typedef struct {
    U32 owner;
    bbHandle texture_handle;
} bbLuaTexture_ref ;

bbFlag bbLuaGraphics_register(bbGraphics_app* graphics_app, lua_State* L);



#endif