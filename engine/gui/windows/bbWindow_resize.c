#include "engine/gui/windows/bbWindow_resize.h"
#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_GUI.h"

bbFlag bbWindow_resize(bbGUI_app* gui_app, U32 i, U32 height, U32 width)
{
//Not much to do here...
    gui_app->windows[i]->height = height;
    gui_app->windows[i]->width = width;

    return bbSuccess;
}
bbFlag bbWindow_resizeWidgets(bbGUI_app* gui_app, U32 i, U32 height, U32 width)
{
    bbTry(bbLuaGUI_resizeWidgets(gui_app->lua_app, i, height, width));

    return bbSuccess;
}