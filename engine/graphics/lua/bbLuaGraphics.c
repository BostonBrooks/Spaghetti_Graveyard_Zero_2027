


#include "engine/dependencies/Lua.h"
#include "engine/common/bbTerminal.h"
#include "engine/graphics/bbGraphics.h"
#include "engine/lua/bbLuaHelpers.h"

/// call bbGraphics_init()
static int bbLuaGraphics_init(lua_State* L);

///call bbLuaGraphics_newTextures()
static int bbLuaGraphics_newTextures(lua_State* L);

///call bbLuaGraphics_newWidgetSprites()
static int bbLuaGraphics_newWidgetSprites(lua_State* L);


/// call bbGraphics_init()
static int bbLuaGraphics_init(lua_State* L) {

    bbGraphics_app* graphics_app = lua_touserdata(L, lua_upvalueindex(1));

    const lua_Integer atlas_width = bbLua_checkU32(L, 1);
    const lua_Integer atlas_height = bbLua_checkU32(L, 2);
    const lua_Integer layers_per_segment = bbLua_checkU32(L, 3);

    bbHere();

    bbFlag flag = bbGraphics_init(graphics_app, atlas_width, atlas_height, layers_per_segment);

    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to init bbGraphics_app\n");

    return 0;
}

///call bbLuaGraphics_newTextures()
static int bbLuaGraphics_newTextures(lua_State* L) {
    bbGraphics_app* graphics_app = lua_touserdata(L, lua_upvalueindex(1));

    U32 new_index;
    U32 parent_index;

    const char* new_name = luaL_checkstring(L,2);
    const char* directory = luaL_checkstring(L,3);

    switch (lua_type(L, 1)) {
        case LUA_TSTRING: {

            const char* parent_name = luaL_checkstring(L, 1);
            bbFlag flag = bbGraphics_getTextures(graphics_app,NULL,&parent_index,parent_name);
            bbAssert(flag == bbSuccess || flag == bbNull,
                "unexpected flag from bbGraphics_getTextures()\n");

        }
        break;
        case LUA_TNUMBER:
            parent_index = bbLua_checkU32(L, 1);
            break;
        case LUA_TNIL:
            parent_index = NO_INDEX;
            break;
        default:
            return luaL_argerror(L, 1, "expected number, string or nil");
    }

    bbHere();
    bbFlag flag =  bbGraphics_newTextures(
        graphics_app,
        NULL,
        &new_index,
        parent_index,
        new_name,
        directory);

    bbAssert(flag == bbSuccess, "bbGraphics_newTextures failed\n");

    lua_pushinteger(L, new_index);
    return 1;
}
///call bbLuaGraphics_newWidgetSprites()
static int bbLuaGraphics_newWidgetSprites(lua_State* L) {
    bbGraphics_app* graphics_app = lua_touserdata(L, lua_upvalueindex(1));

    U32 new_index;
    U32 parent_index;
    U32 textures_index;

    const char* new_name = luaL_checkstring(L,3);

    switch (lua_type(L, 1)) {
        case LUA_TSTRING: {

            const char* textures_name = luaL_checkstring(L, 1);
            bbFlag flag = bbGraphics_getTextures(graphics_app,NULL,&textures_index,textures_name);
            bbAssert(flag == bbSuccess,
                "must supply a valid textures name or index\n");
        }
        break;
        case LUA_TNUMBER:
            textures_index = bbLua_checkU32(L, 1);
            bbAssert(textures_index != NO_INDEX,
                "textures_index must point to a real bbTextures\n");

            break;
        default:
            return luaL_argerror(L, 1, "expected number or string");
    }

    switch (lua_type(L, 2)) {
        case LUA_TSTRING: {

            const char* parent_name = luaL_checkstring(L, 2);
            bbFlag flag = bbGraphics_getWidgetSprites(graphics_app,NULL,&parent_index,parent_name);
            bbAssert(flag == bbSuccess || flag == bbNull,
                "unexpected flag from bbGraphics_getWidgetSprites()\n");
        }
        break;
        case LUA_TNUMBER:
            parent_index = bbLua_checkU32(L, 2);
            break;
        case LUA_TNIL:
            parent_index = NO_INDEX;
            break;
        default:
            return luaL_argerror(L, 2, "expected number, string or nil");
    }

    bbHere();
    bbFlag flag = bbGraphics_newWidgetSprites(
        graphics_app,
        NULL,
        &new_index,
        textures_index,
        parent_index,
        new_name);

    bbAssert(flag == bbSuccess, "bbGraphics_newWidgetSprites failed\n");

    lua_pushinteger(L, new_index);
    return 1;

}

static int bbLuaGraphics_registerTexture(lua_State* L) {

    bbGraphics_app* graphics_app = lua_touserdata(L, lua_upvalueindex(1));

    U32 textures_index;
    const char* key = luaL_checkstring(L, 2);
    const char* filename = luaL_checkstring(L, 3);
    bbTextures* textures;

    switch (lua_type(L, 1)) {
        case LUA_TSTRING: {

            const char* textures_name = luaL_checkstring(L, 1);
            bbFlag flag = bbGraphics_getTextures(graphics_app,&textures,&textures_index,textures_name);
            bbAssert(flag == bbSuccess,
                "must supply a valid textures name or index\n");
        }
        break;
        case LUA_TNUMBER:
            textures_index = bbLua_checkU32(L, 1);            bbAssert(textures_index != NO_INDEX,
                "textures_index must point to a real bbTextures\n");
            bbFlag flag = bbGraphics_getTexturesByIndex(graphics_app,&textures,textures_index);
            bbAssert(flag == bbSuccess,"bbGraphics_getTexturesByIndex failed\n");
            break;
        default:
            return luaL_argerror(L, 1, "expected number or string");
    }

    bbFlag flag = bbTexture_register(textures, key, filename);
    bbAssert(flag == bbSuccess, "bbTexture_register failed\n");

    return 0;
}

static const luaL_Reg graphicsFunctions[] =
{
    {"init", bbLuaGraphics_init},
    {"newTextures", bbLuaGraphics_newTextures},
    {"newWidgetSprites", bbLuaGraphics_newWidgetSprites},
    {"registerTexture", bbLuaGraphics_registerTexture},
    {NULL, NULL}
};




bbFlag bbLuaGraphics_register(bbGraphics_app* graphics_app, lua_State* L)
{

    lua_newtable(L);
    lua_pushlightuserdata(L, graphics_app);
    luaL_setfuncs(L,graphicsFunctions,1);
    lua_setglobal(L, "graphics");

    return bbSuccess;
}