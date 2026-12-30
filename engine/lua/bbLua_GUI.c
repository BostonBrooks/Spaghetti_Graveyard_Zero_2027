
#include "bbLua_app.h"
//#include "engine/gui/bbGUI_registerLua.h"

//#include "engine/gui/bbLuaGui.h"

#include "bbLua_GUI.h"

#include "bbLuaHelpers.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

_Static_assert(sizeof(lua_Integer) == sizeof(bbHandle),
               "Incompatible handle size");

///Take the Lua argument ans convert to a handle to a widget
static bbFlag bbLuaGui_getWidgetHandle(lua_State* L, int argument_index, bbHandle* out_handle)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;


    switch (lua_type(L, argument_index)) {
    case LUA_TSTRING: {

        const char* widget_name = luaL_checkstring(L, argument_index);


        //Weirdly, widget_ptr_handle holds a pointer to a widget
        bbHandle widget_ptr_handle;

        bbHandle widget_handle;
        bbTry(
            bbDictionary_lookup(
                gui_app->widgets.dict,
                widget_name,
                &widget_handle,
                NULL)
        );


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


///Take the Lua argument and convert to a handle to a render target
static bbFlag bbLuaGui_getBufferHandle(lua_State* L, int argument_index, bbHandle* out_handle)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGraphics_app* graphics_app = lua_app->graphics_app;


    switch (lua_type(L, argument_index)) {
        case LUA_TSTRING: {

            const char* pixel_buffer = luaL_checkstring(L, argument_index);


            bbHandle pixel_buffer_handle;
            bbTry(
                bbDictionary_lookup(
                    graphics_app->pixel_buffers.dict,
                    pixel_buffer,
                    &pixel_buffer_handle,
                    NULL)
            );


            *out_handle = pixel_buffer_handle;
            return bbSuccess;
        }
        case LUA_TNUMBER:
        {
            bbHandle buffer_handle;
            buffer_handle.u64 = (U64)luaL_checkinteger(L, argument_index);
            *out_handle = buffer_handle;
            return bbSuccess;
        }
        default:
            bbAssert(false);
            return bbFail;
    }
}

static int bbLuaGui_newEmpty(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;


    const char* key = luaL_checkstring(L, 1);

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


static int bbLuaGui_windowSetRoot(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;

    const char* window_key = luaL_checkstring(L, 1);

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 2, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L, "Failed to lookup widget", window_key);

    U32 index;
    //bbNotHere("Window lookup not implemented");
    flag = (bbGUI_Window_lookup(gui_app, &index, window_key));
    if (flag != bbSuccess)
        return luaL_error(L, "Failed to lookup window '%s'", window_key);

    bbWidgetHandle_setRoot(gui_app, index, widget_handle);


    return 0;
}

static int bbLuaGui_setParent(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;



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
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;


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
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;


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



static int bbLuaGui_addWidgetSprite(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;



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
    flag = bbWidgetSprite_getRef(sprites,&sprite_ref,sprite_key);
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRef failed\n");

    bbWidget_addDrawFunction_widgetSprite(
        &gui_app->draw_functions,
        widget,
        sprite_ref);

    return 0;
}


static int bbLuaGui_addWorldSprite(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;



    const char* world_sprites_key = luaL_checkstring(L, 2);
    const char* sprite_key = luaL_checkstring(L, 3);

    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to lookup widget");

    bbWidget* widget;
    bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget);

    bbWorldSprites* sprites;
    bbAssert(!bbGraphics_getWorldSprites(
        gui_app->graphics_app,
        &sprites,
        NULL,
        world_sprites_key));

    bbWorldSprite_ref sprite_ref;
    flag = bbWorldSprite_getRef(sprites,&sprite_ref,sprite_key);
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRef failed\n");

    bbWidget_addDrawFunction_worldSprite(
        &gui_app->draw_functions,
        widget,
        sprite_ref);

    return 0;
}



static int bbLuaGui_addPixelBuffer(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;


    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to lookup widget");

    bbWidget* widget;
    bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget);

    bbHandle  pixel_buffer_handle;
    bbAssert(!bbLuaGui_getBufferHandle(L, 2, & pixel_buffer_handle));

    bbWidget_addDrawFunction_pixelBuffer(
        &gui_app->draw_functions,
        widget,  pixel_buffer_handle);

    return 0;
}

static int bbLuaGui_addPrintName(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;



    bbHandle widget_handle;
    bbFlag flag = bbLuaGui_getWidgetHandle(L, 1, &widget_handle);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to lookup widget");

    bbWidget* widget;
    flag = bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to lookup widget");

    flag = bbWidget_addDrawFunction_printName(widget);
    if (flag != bbSuccess)
        return luaL_error(L,"Failed to set widget draw function");
    return 0;
}
static int bbLuaGui_initWindow(lua_State* L)
{
    bbLua_app* lua_app =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app =lua_app->gui_app;

    U32 index  = (U32)luaL_checkinteger(L, 1);
    U32 width = (U32)luaL_checkinteger(L, 2);
    U32 height  = (U32)luaL_checkinteger(L, 3);

    const char* name = luaL_checkstring(L, 4);

    bbFlag flag =
        bbGUI_Window_new(gui_app, index, width, height, name);


    if (flag != bbSuccess)
        return luaL_error(L, "Failed to initialise window '%s'", name);

    return 0;
}



static const luaL_Reg guiFunctions[] =
{
    {"newEmpty", bbLuaGui_newEmpty},
    {"setParent", bbLuaGui_setParent},
    {"setRect", bbLuaGui_setRect},
    {"setColor", bbLuaGui_setColor},
    {"initWindow", bbLuaGui_initWindow},
    {"windowSetRoot", bbLuaGui_windowSetRoot},
    {"addWidgetSprite", bbLuaGui_addWidgetSprite},
    {"addWorldSprite", bbLuaGui_addWorldSprite},
    {"addPrintName", bbLuaGui_addPrintName},
    {"addPixelBuffer", bbLuaGui_addPixelBuffer},
    {NULL, NULL}
};



bbFlag bbLuaGUI_register(bbLua_app* lua_app) {
    lua_State* L = lua_app->L;
    lua_newtable(L);
    lua_pushlightuserdata(L, lua_app);
    luaL_setfuncs(L,guiFunctions,1);
    lua_setglobal(L, "gui");

    return bbSuccess;
}


bbFlag bbLuaGUI_resizeWidgets(bbLua_app* lua_app, U32 i, U32 width, U32 height)
{
    lua_State* L = lua_app->L;
    lua_getglobal(L, "resize_widgets2");

    lua_pushinteger(L, i);
    lua_pushinteger(L, width);
    lua_pushinteger(L, height);

    if (lua_pcall(L, 3, 0, 0) != LUA_OK) {
        fprintf(stderr, "Lua error: %s\n", lua_tostring(L, -1));
        lua_pop(L, 1);
    }

    return bbSuccess;
}

bbFlag bbLuaGUI_resizeWidgets_callback(void* context, bbCallback* cb) {

    resize_callback_context* callback_context = context;

    bbGUI_app* gui_app = callback_context->gui_app;
    U32 i = callback_context->i;
    U32 width = callback_context->width;
    U32 height = callback_context->height;

    bbLua_app* lua_app = cb->arg1.ptr;

    return bbLuaGUI_resizeWidgets(lua_app, i, width, height);
}