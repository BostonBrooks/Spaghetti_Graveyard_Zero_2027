#include <stdio.h>
#define BB_FLAG_IMPLEMENTATION
#define BB_DIAGNOSTICS_IMPLEMENTATION
#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbDynamicArray.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/bbGraphics.h"
#include "engine/graphics/lua/bbLuaGraphics.h"
#include "engine/common/bbProfiling.h"
#include "engine/gui/batched_rendering/bbRenderingBuffers.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/windows/bbGraphicsWindow.h"
#include "engine/gui/batched_rendering/bbRenderingEnvironment.h"



int main(void) {
    debug_off = false;
    bbProfiling_newClock(load_time);
    bbProfiling_startClock(load_time);
    /////////////////////////////////////////////
    printf("Initialising Lua\n");

    bbGUI_app gui_app;
    bbGUI_init(&gui_app);
    bbGraphics_app graphics_app;
    gui_app.graphics_app = &graphics_app;
    bbLuaGraphics_register(&graphics_app, gui_app.lua.L);


    //Spawn one widget with 100000 sprites
    bbLua_doFile(gui_app.lua.L, "lua_scripts/test_batchedWindows.lua");








    bbWidgets_list(&gui_app,NULL);

    sfWindow_setActive(gui_app.windows[0].graphics_window->window, sfTrue);
    sfWindow_setVerticalSyncEnabled(gui_app.windows[0].graphics_window->window, sfFalse);
    sfWindow_setFramerateLimit(gui_app.windows[0].graphics_window->window,0);

    sfWindow_setActive(gui_app.windows[1].graphics_window->window, sfTrue);
    sfWindow_setVerticalSyncEnabled(gui_app.windows[1].graphics_window->window, sfFalse);
    sfWindow_setFramerateLimit(gui_app.windows[1].graphics_window->window,0);




    bbProfiling_stopClock(load_time);
    bbProfiling_newCounter(sprites_drawn);
    bbProfiling_newClock(draw_time);
    bbProfiling_newClock(render_time);
    bbProfiling_newClock(render_time2);
    bbProfiling_newClock(display);

    //for (U32 i = 0; i < 100; i++){
    while (1) {
        bbProfiling_accumulateCounter(sprites_drawn, 10000);
        for (U32 i = 0; i < BB_MAX_WINDOWS; i++) {

            if (gui_app.windows[i].graphics_window == NULL) continue;

            sfEvent event;

            while (sfWindow_pollEvent(gui_app.windows[i].graphics_window->window, &event)) {
                if (event.type == sfEvtClosed)
                    exit(0);

                if (event.type == sfEvtResized) {
#ifdef BB_CSFML3
                    U32 new_width = event.size.size.x;
                    U32 new_height = event.size.size.y;
#else
                    U32 new_width = event.size.width;
                    U32 new_height = event.size.height;

#endif

                    sfFloatRect visibleArea = {
                        0.f, 0.f,
                        (float)new_width,
                        (float)new_height
                    };
                    gui_app.windows[i].width = new_width;
                    gui_app.windows[i].height = new_height;

                    sfView* view = sfView_createFromRect(visibleArea);
                    //sfWindow_setView(gui_app.windows[i].window, view);
                    sfView_destroy(view);

                    bbWindow_resizeWidgets(&gui_app, i, new_height, new_width);
                }
            }
        }


        //TODO
        //bbWindows_clear
        //bbWindows_draw
        //bbWindows_render
        //bbWindows_display

        bbProfiling_startClock(draw_time);
        bbAssert(glGetError() == GL_NO_ERROR);

        bbWindows_draw(&gui_app);
        bbAssert(glGetError() == GL_NO_ERROR);

        bbProfiling_stopClock(draw_time);
        bbProfiling_startClock(render_time);


        bbWindows_render(&gui_app);
        bbAssert(glGetError() == GL_NO_ERROR);

        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display);

        bbWindows_display(&gui_app);


        bbProfiling_stopClock(display);

    }

    bbProfiling_printClock(load_time);
    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display);

    return 0;
}
