
#include "engine/common/bbDiagnostics.h"




#include "engine/lua/bbLua_graphics.h"
#include "bbLua_app.h"

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/lua/bbLuaHelpers.h"

/// call bbGraphics_init()
static int bbLuaGraphics_init(lua_State* L);

///call bbLuaGraphics_newTextures()
static int bbLuaGraphics_newTextures(lua_State* L);

///call bbLuaGraphics_newWidgetSprites()
static int bbLuaGraphics_newWidgetSprites(lua_State* L);


/// call bbGraphics_init()
static int bbLuaGraphics_init(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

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

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    U32 new_index;
    U32 parent_index;

    const char* new_name = luaL_checkstring(L,2);
    const char* directory = luaL_checkstring(L,3);

    switch (lua_type(L, 1)) {
        case LUA_TSTRING: {

            const char* parent_name = luaL_checkstring(L, 1);
            bbFlag flag = bbGraphics_getTextures(graphics_app,NULL,&parent_index,parent_name);
            bbAssert(flag == bbSuccess || flag == bbNullHandle,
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

    //bbHere();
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


static int bbLuaGraphics_newWidgetSprites(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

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
            bbAssert(flag == bbSuccess || flag == bbNullHandle,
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

    //bbHere();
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


static int bbLuaGraphics_newWorldSprites(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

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
        bbFlag flag = bbGraphics_getWorldSprites(graphics_app,NULL,&parent_index,parent_name);
        bbAssert(flag == bbSuccess || flag == bbNullHandle,
            "unexpected flag from bbGraphics_getWorldSprites()\n");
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

    //bbHere();
    bbFlag flag = bbGraphics_newWorldSprites(
        graphics_app,
        NULL,
        &new_index,
        textures_index,
        parent_index,
        new_name);

    bbAssert(flag == bbSuccess, "bbGraphics_newWorldSprites failed\n");

    lua_pushinteger(L, new_index);
    return 1;

}


static int bbLuaGraphics_registerTexture(lua_State* L) {


    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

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

bbLuaTexture_ref bbTexture_ref_to_bbLuaTexture_ref(bbGraphics_app* app,bbTexture_ref texture_ref) {

    bbTextures* owner = texture_ref.owner;
    bbTexture* texture = texture_ref.texture;

    bbAssert(owner != NULL && texture != NULL,
        "Passing invalid bbTexture_ref\n");

    bbHandle texture_handle;
    bbTextures* search;

    U32 i = 0;
    for (; i < app->textures.capacity; i++) {
        search = app->textures.tables[i];

        if (search == owner) {break;}
    }
    bbAssert(i < app->textures.capacity,
        "bbTextures not found in bbGraphics_app\n");

    bbFlag flag =
        bbSegmentedPool_reverseLookup(owner->pool,texture,&texture_handle);
    bbAssert(flag == bbSuccess,
        "bbSegmentedPool_reverseLookup failed\n");
    bbLuaTexture_ref lua_ref;
    lua_ref.owner = i;
    lua_ref.texture_handle = texture_handle;

    return lua_ref;

}

bbTexture_ref bbLuaTexture_ref_to_bbTexture_ref(bbGraphics_app* app,bbLuaTexture_ref lua_texture_ref) {
    bbAssert(lua_texture_ref.owner < app->textures.capacity,
        "Index out of bounds\n");

    bbTextures* textures = app->textures.tables[lua_texture_ref.owner];
    bbTexture* texture;
    bbFlag flag = bbSegmentedPool_lookup(
        textures->pool,lua_texture_ref.texture_handle,(void**)&texture);

    bbAssert(flag == bbSuccess,"bbSegmentedPool_lookup failed\n");

    return (bbTexture_ref){.owner = textures,.texture = texture};
}

static int bbLuaGraphics_lookupTexture(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    const char* key = luaL_checkstring(L, 2);

    bbTextures* textures;
    U32 textures_index;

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

    bbTexture_ref texture_ref;
    bbTexture_getRef(textures, &texture_ref, key);




    bbLuaTexture_ref lua_texture_ref =
        bbTexture_ref_to_bbLuaTexture_ref(graphics_app, texture_ref);


 //return return lua_texture_ref to Lua
    bbLuaTexture_ref* userdata =
        lua_newuserdatauv(L, sizeof(bbLuaTexture_ref), 0);

    *userdata = lua_texture_ref;

    luaL_setmetatable(L, "bbTexture_ref");

    return 1;


}

static int bbLuaGraphics_acquireTexture(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    bbLuaTexture_ref lua_texture_ref =
        *(bbLuaTexture_ref*)luaL_checkudata(L, 1, "bbTexture_ref");

    bbTexture_ref texture_ref =
        bbLuaTexture_ref_to_bbTexture_ref(graphics_app, lua_texture_ref);

    bbTexture_acquireRef( &texture_ref);
    return 0;
}

static int bbLuaGraphics_releaseTexture(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    bbLuaTexture_ref lua_texture_ref =
        *(bbLuaTexture_ref*)luaL_checkudata(L, 1, "bbTexture_ref");

    bbTexture_ref texture_ref =
        bbLuaTexture_ref_to_bbTexture_ref(graphics_app, lua_texture_ref);

    bbTexture_release( &texture_ref);
    return 0;
}

static bbPixelRect bbLua_checkPixelRect(lua_State* L, int index) {
    index = lua_absindex(L, index);
    luaL_checktype(L, index, LUA_TTABLE);

    bbPixelRect rect;

    lua_getfield(L, index, "x");
    rect.position.x = bbLua_checkU32(L, -1);
    lua_pop(L, 1);

    lua_getfield(L, index, "y");
    rect.position.y = bbLua_checkU32(L, -1);
    lua_pop(L, 1);

    lua_getfield(L, index, "width");
    rect.size.x = bbLua_checkU32(L, -1);
    lua_pop(L, 1);

    lua_getfield(L, index, "height");
    rect.size.y = bbLua_checkU32(L, -1);
    lua_pop(L, 1);

    return rect;
}

static int bbLuaGraphics_registerWidgetSprite(lua_State* L) {


    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    // arg 1 bbWidgetSprites
    U32 sprites_index;
    switch (lua_type(L, 1)) {
        case LUA_TSTRING: {

            const char* parent_name = luaL_checkstring(L, 1);
            bbFlag flag = bbGraphics_getWidgetSprites(graphics_app,NULL,&sprites_index,parent_name);
            bbAssert(flag == bbSuccess,
                "Must declare valid bbWidgetSprites\n");
        }
        break;
        case LUA_TNUMBER:
            sprites_index = bbLua_checkU32(L, 1);
            break;

        default:
            return luaL_argerror(L, 1, "expected number or string");
    }
    bbWidgetSprites* sprites;
    bbFlag flag = bbGraphics_getWidgetSpritesByIndex(graphics_app,&sprites,sprites_index);
    bbAssert(flag == bbSuccess, "Could not find valid bbWigdetSprites");
    // arg 2 sprite name
    const char* sprite_name = luaL_checkstring(L, 2);
    // arg 3 texture name
    const char* texture_name = luaL_checkstring(L, 3);
    // arg 4 draw by
    bbPixelRect draw_by = bbLua_checkPixelRect(L, 4);
    // arg 5 scale by
    bbPixelRect scale_by = lua_isnoneornil(L, 5)
        ? draw_by
        : bbLua_checkPixelRect(L, 5);

    flag = bbWidgetSprite_register(
        sprites,
        sprite_name,
        texture_name,
        draw_by,
        scale_by);

    bbAssert(flag == bbSuccess,"bbWidgetSprite_register failed");
    return 0;
}


static int bbLuaGraphics_registerWorldSprite(lua_State* L) {


    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    // arg 1 bbWidgetSprites
    U32 sprites_index;
    switch (lua_type(L, 1)) {
    case LUA_TSTRING: {

        const char* parent_name = luaL_checkstring(L, 1);
        bbFlag flag = bbGraphics_getWorldSprites(graphics_app,NULL,&sprites_index,parent_name);
        bbAssert(flag == bbSuccess,
            "Must declare valid bbWorldSprites\n");
    }
    break;
    case LUA_TNUMBER:
        sprites_index = bbLua_checkU32(L, 1);
        break;

    default:
        return luaL_argerror(L, 1, "expected number or string");
    }
    bbWorldSprites* sprites;
    bbFlag flag = bbGraphics_getWorldSpritesByIndex(graphics_app,&sprites,sprites_index);
    bbAssert(flag == bbSuccess, "Could not find valid bbWorldSprites");
    // arg 2 sprite name
    const char* sprite_name = luaL_checkstring(L, 2);
    // arg 3 texture name
    const char* texture_name = luaL_checkstring(L, 3);
    // arg 4 draw by
    bbPixelRect draw_by = bbLua_checkPixelRect(L, 4);
    // arg 5 scale by
    bbPixelRect scale_by = lua_isnoneornil(L, 5)
        ? draw_by
        : bbLua_checkPixelRect(L, 5);

    flag = bbWorldSprite_register(
        sprites,
        sprite_name,
        texture_name,
        draw_by,
        scale_by);

    bbAssert(flag == bbSuccess,"bbWorldSprite_register failed");
    return 0;
}



static int bbLuaGraphics_newPixelBuffer(lua_State* L) {

    bbLua_app* lua_app = lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;

    bbHandle buffer_handle = {0};

    const char* key = luaL_checkstring(L, 1);
    lua_Integer width = bbLua_checkU32(L, 2);
    lua_Integer height =  bbLua_checkU32(L, 3);

    GLenum internal_format =
    (GLenum)luaL_optinteger(L, 4, GL_RGBA8);

    switch (internal_format) {
        case GL_RGBA8:
        case GL_R32F:
            break;

        default:
            return luaL_error(L, "Unsupported buffer format");
    }

    bbAssert(!bbPixelBuffer_new(&graphics_app->pixel_buffers,NULL,&buffer_handle,
    width,height,internal_format,key));


    //push buffer handle
    lua_pushinteger(L, (lua_Integer)buffer_handle.u64);
    return 1;
}

static const luaL_Reg graphicsFunctions[] =
{
    {"init", bbLuaGraphics_init},
    {"newTextures", bbLuaGraphics_newTextures},
    {"newWidgetSprites", bbLuaGraphics_newWidgetSprites},
    {"newWorldSprites", bbLuaGraphics_newWorldSprites},
    {"registerTexture", bbLuaGraphics_registerTexture},
    {"lookupTexture", bbLuaGraphics_lookupTexture},
    {"acquireTexture", bbLuaGraphics_acquireTexture},
    {"releaseTexture", bbLuaGraphics_releaseTexture},
    {"registerWidgetSprite", bbLuaGraphics_registerWidgetSprite},
    {"registerWorldSprite", bbLuaGraphics_registerWorldSprite},
    {"newPixelBuffer", bbLuaGraphics_newPixelBuffer},
    {NULL, NULL}
};




bbFlag bbLuaGraphics_register(bbLua_app* lua_app)
{
    lua_State* L = lua_app->L;
    lua_newtable(L);
    lua_pushlightuserdata(L, lua_app);
    luaL_setfuncs(L,graphicsFunctions,1);

    lua_pushinteger(L, GL_RGBA8);
    lua_setfield(L, -2, "RGBA8");

    lua_pushinteger(L, GL_R32F);
    lua_setfield(L, -2, "R32F");

    lua_setglobal(L, "graphics");

    luaL_newmetatable(L, "bbTexture_ref");
    lua_pop(L, 1);

    return bbSuccess;
}

