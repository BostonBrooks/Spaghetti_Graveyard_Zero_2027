#include "engine/gui/bbWindow.h"

#include <string.h>

#include "engine/gui/bbGUI.h"
#include "bbGUI.h"
#include "batched_rendering/bbRenderingBuffers.h"
#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/gui/bbWidgets_draw.h"



bbFlag bbWindow_init(bbGUI_app *gui_app, U32 index, U32 height, U32 width, char* name)
{
    bbAssert(index < BB_MAX_WINDOWS, "I've only allocated spase for 4 windows!\n");
    bbAssert(gui_app->windows[index].window == NULL, "window at index %u already initialized!\n", index);

    sfVideoMode mode;
#ifdef BB_CSFML3
    mode.size.x = width;
    mode.size.y = height;
    mode.bitsPerPixel = 32;
#endif
#ifndef BB_CSFML3
    mode.height = height;
    mode.width = width;
    mode.bitsPerPixel = 32;
#endif

    sfWindow* window;
#ifdef BB_CSFML3
    window = sfRenderWindow_create(mode, name, sfResize | sfClose,sfWindowed, NULL);
#endif
#ifndef BB_CSFML3

    bbHack();

    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;


    window = sfWindow_create(mode, name, sfResize | sfClose, &settings);
#endif
    bbAssert(window != NULL, "sfWindow_create() failed\n");

    bbFlag flag = bbTree_init(&gui_app->windows[index].widget_tree,gui_app->widgets.pool, offsetof(bbWidget,node));
    bbAssert(flag == bbSuccess, "bbTree_init() failed\n");

    

    bbRenderingBuffers_init(&gui_app->windows[index].rendering_buffers);
    bbRenderingEnvironment_init(&gui_app->windows[index].rendering_environment);

    bbStr_setStr(gui_app->windows[index].name, name, KEY_LENGTH);
    gui_app->windows[index].window = window;
    gui_app->windows[index].width = width;
    gui_app->windows[index].height = height;

    //sfWindow_clear(window,sfBlue);

    glClearColor(1.f, 0.f, 1.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);
    sfWindow_display(window);

    return bbSuccess;
}

bbFlag bbWindow_draw(bbGUI_app* gui_app, U32 index)
{
    bbWindow* window = &gui_app->windows[index];

    bbDrawFunction_cl draw_cl;

    draw_cl.window = window->window;
    draw_cl.widgets = &gui_app->widgets;
    draw_cl.gui_app = gui_app;
    draw_cl.window_height = window->height;
    draw_cl.window_width = window->width;
    draw_cl.rendering_buffers = &window->rendering_buffers;

    return bbWidgets_draw(
        gui_app,
        &window->widget_tree,
        bbWidgets_draw_fn,
        &draw_cl);
}



bbFlag bbWindows_draw(bbGUI_app *gui_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (gui_app->windows[i].window != NULL)
        {
            bbWindow_draw(gui_app, i);
        }
    }

    return bbSuccess;
}

bbFlag bbWindows_display(bbGUI_app *gui_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (gui_app->windows[i].window != NULL)
        {
            sfWindow_display(gui_app->windows[i].window);
        }
    }

    return bbSuccess;
}


bbFlag bbWindow_lookup(bbGUI_app *gui_app, U32* index, const char* window_key) {

    for (U32 i = 0; i < BB_MAX_WINDOWS; i++) {
        if (strcmp(gui_app->windows[i].name, window_key) == 0) {
            *index = i;
            return bbSuccess;
        }
    }

    return bbFail;
}


bbFlag bbWindow_resizeWidgets(bbGUI_app *gui_app, U32 window, U32 height, U32 width) {

    lua_State* L = gui_app->lua.L;
    lua_getglobal(L, "resize_widgets2");

    lua_pushinteger(L, window);
    lua_pushinteger(L, width);
    lua_pushinteger(L, height);

    if (lua_pcall(L, 3, 0, 0) != LUA_OK) {
        fprintf(stderr, "Lua error: %s\n", lua_tostring(L, -1));
        lua_pop(L, 1);
    }

    return bbSuccess;
}


bbFlag bbWindow_render(bbGUI_app *gui_app, U32 index) {
    bbRenderingBuffers_render(&gui_app->windows[index].rendering_buffers,
                          &gui_app->windows[index].rendering_environment,
                          gui_app, index);
    bbAssert(glGetError() == GL_NO_ERROR);
    bbRenderingBuffers_clear(&gui_app->windows[index].rendering_buffers);
}

bbFlag bbWindows_render(bbGUI_app *gui_app){
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (gui_app->windows[i].window != NULL)
        {
            bbWindow_render(gui_app, i);
        }
    }

    return bbSuccess;
}
