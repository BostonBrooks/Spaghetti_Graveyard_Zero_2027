
#include "bbLua_app.h"
#include "engine/gui/bbGUI_registerLua.h"

#include "engine/gui/bbLuaGui.h"

#include "engine/dependencies/Lua.h"
#include "engine/gui/bbGUI.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics.h"
#include "engine/gui/bbWidget_addDrawFunction.h"
#include "engine/gui/bbWindows_lua.inc"

_Static_assert(sizeof(lua_Integer) == sizeof(bbHandle),
               "Incompatible handle size");

static bbFlag bbLuaGui_getWidgetHandle(lua_State* L, int argument_index, bbHandle* out_handle)
{

    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));

    switch (lua_type(L, argument_index)) {
    case LUA_TSTRING: {

        const char* widget_name = luaL_checkstring(L, argument_index);


        //Weirdly, widget_ptr_handle holds a pointer to a widget
        bbHandle widget_ptr_handle;
        bbTry(
            bbDictionary_lookup(
                luaGui->gui->widgets.dict,
                widget_name,
                &widget_ptr_handle,
                NULL)
        );
        bbHandle widget_handle;
        bbTry(bbSegmentedPool_reverseLookup(luaGui->gui->widgets.pool,widget_ptr_handle.ptr,&widget_handle));


        *out_handle = widget_handle;
        return bbSuccess;
    }
    case LUA_TNUMBER:
        {
            bbHandle widget_handle;
            widget_handle.u64 = (U64)luaL_checkinteger(L, argument_index);
            *out_handle = widget_handle;
            return bbSuccess;
        }
    default:
        bbAssert(false);
        return bbFail;
    }
}

static int bbLuaGui_newEmpty(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));

    const char* key = luaL_checkstring(L, 1);

    bbGUI_app* gui_app = luaGui->gui;
    bbWidget* widget;
    bbHandle new_handle;
    bbFlag flag = bbWidget_newEmpty(
        gui_app, &widget, &new_handle, (char*)key);

    if (flag != bbSuccess)
        return luaL_error(L, "Failed to create widget '%s'", key);

    lua_pushinteger(L, (lua_Integer)new_handle.u64);
    return 1;
}

#define TODO_CONST 0

 static int bbLuaGui_setRoot(lua_State* L)
 {
     bbLuaGui* luaGui =
         lua_touserdata(L, lua_upvalueindex(1));
     bbGUI_app* gui_app = luaGui->gui;

     const char* key = luaL_checkstring(L, 1);

     bbFlag flag = bbWidget_setRoot(gui_app,TODO_CONST,(char*)key);

     if (flag != bbSuccess)
         return luaL_error(L, "Failed to create widget '%s'", key);

     return 0;
 }

static int bbLuaGui_windowSetRoot(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app = luaGui->gui;

    const char* window_key = luaL_checkstring(L, 1);

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 2, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L, "Failed to lookup widget", window_key);

    U32 index;
    flag = (bbWindow_lookup(gui_app, &index, window_key));
    if (flag != bbSuccess)
        return luaL_error(L, "Failed to lookup window '%s'", window_key);

    bbWidgetHandle_setRoot(gui_app, index, widget_handle);


    return 0;
}

static int bbLuaGui_setParent(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app = luaGui->gui;


    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to lookup widget");
    bbHandle parent_handle;
    flag = bbLuaGui_getWidgetHandle(L, 2, &parent_handle);
    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to lookup parent widget");

    flag = bbWidgetHandle_setParent(
        gui_app, widget_handle, parent_handle);

    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to set parent of widget ");

    return 0;
}


static int bbLuaGui_setRect(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));

    bbGUI_app* gui_app = luaGui->gui;

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to lookup widget");

    const lua_Integer position_x = luaL_checkinteger(L, 2);
    const lua_Integer position_y = luaL_checkinteger(L, 3);
    const lua_Integer size_x = luaL_checkinteger(L, 4);
    const lua_Integer size_y = luaL_checkinteger(L, 5);

    bbScreenPointsRect rect;
    rect.position.x = (I32)position_x;
    rect.position.y = (I32)position_y;
    rect.size.x = (I32)size_x;
    rect.size.y = (I32)size_y;

    flag = bbWidgetHandle_setRect(gui_app, widget_handle, rect);

    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to set position of widget");

    return 0;
}

static int bbLuaGui_setColor(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app = luaGui->gui;

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,
            "Failed to lookup widget");

    lua_Integer value = luaL_checkinteger(L, 2);

    if (value < 0 || value > UINT32_MAX)
    {
        return luaL_error(L, "Invalid RGBA color");
    }

    sfColor color = sfColor_fromInteger((uint64_t)value);

    flag = bbWidgetHandle_setColor(gui_app, widget_handle, color);

    if (flag != bbSuccess)
        return luaL_error(L,"failed to set color of widget");

    return 0;
}

static int bbLuaGui_addSprite(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app = luaGui->gui;


    const char* widget_sprites_key = luaL_checkstring(L, 2);
    const char* sprite_key = luaL_checkstring(L, 3);

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to lookup widget");

    bbWidget* widget;
    bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget);

    bbWidgetSprites* sprites;
    bbAssert(!bbGraphics_getWidgetSprites(
        gui_app->graphics_app,
        &sprites,
        NULL,
        widget_sprites_key));

    bbWidgetSprite_ref sprite_ref;
    bbHack("gui_app->graphics_app->widget_sprites[0] is hard coded\n");
    flag = bbWidgetSprite_getRef(sprites,&sprite_ref,sprite_key);
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRef failed\n");

    bbWidget_addDrawFunction_sprite(
        &luaGui->gui->draw_functions,
        widget,
        sprite_ref);

    return 0;
}


static int bbLuaGui_addBatched(lua_State* L)
{
    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app = luaGui->gui;


    const char* widget_sprites_key = luaL_checkstring(L, 2);
    const char* sprite_key = luaL_checkstring(L, 3);

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to lookup widget");

    bbWidget* widget;
    bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget);

    bbWidgetSprites* sprites;
    bbAssert(!bbGraphics_getWidgetSprites(
        gui_app->graphics_app,
        &sprites,
        NULL,
        widget_sprites_key));

    bbWidgetSprite_ref sprite_ref;
    bbHack("gui_app->graphics_app->widget_sprites[0] is hard coded\n");
    flag = bbWidgetSprite_getRef(sprites,&sprite_ref,sprite_key);
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRef failed\n");

    bbWidget_addDrawFunction_batched(
        &luaGui->gui->draw_functions,
        widget,
        sprite_ref);

    return 0;
}

static const luaL_Reg guiFunctions[] =
{
    {"newEmpty", bbLuaGui_newEmpty},
    {"setRoot", bbLuaGui_setRoot},
    {"setParent", bbLuaGui_setParent},
    {"setRect", bbLuaGui_setRect},
    {"setColor", bbLuaGui_setColor},
    {"initWindow", bbLuaGui_initWindow},
    {"windowSetRoot", bbLuaGui_windowSetRoot},
    {"addSprite", bbLuaGui_addSprite},
    {"addBatched", bbLuaGui_addBatched},
    {NULL, NULL}
};


/*
bbFlag bbLuaGUI_register(bbGUI_app* gui_app)
{
    lua_State* L = gui_app->lua.L;


    lua_newtable(L);
    lua_pushlightuserdata(L, &gui_app->lua);
    luaL_setfuncs(L,guiFunctions,1);
    lua_setglobal(L, "gui");

    return bbSuccess;
}
*/

bbFlag bbLuaGUI_register(bbLua_app* lua_app) {
    lua_State* L = lua_app->L;
    lua_newtable(L);
    lua_pushlightuserdata(L, lua_app->gui_app);
    luaL_setfuncs(L,guiFunctions,1);
    lua_setglobal(L, "gui");

}