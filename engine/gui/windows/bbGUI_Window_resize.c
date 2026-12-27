#include "engine/gui/windows/bbGUI_Window_resize.h"
#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_GUI.h"

bbFlag bbGUI_Window_resize(bbGUI_app* gui_app, U32 i, U32 width, U32 height)
{
//Not much to do here...
    gui_app->windows[i]->width = width;
    gui_app->windows[i]->height = height;

    return bbSuccess;
}


bbFlag bbGUI_Window_resizeWidgets(bbGUI_app* gui_app, U32 i, U32 width, U32 height)
{
    resize_callback_context context;
    context.gui_app = gui_app;
    context.i = i;
    context.width = width;
    context.height = height;

    bbTry(bbCallback_execute(&context, &gui_app->on_window_resize));

   // bbTry(bbLuaGUI_resizeWidgets(gui_app->lua_app, i, width, height));

    return bbSuccess;
}