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
#include "engine/gui/batched_rendering/bbRenderingEnvironment.h"



int main(void) {
    debug_off = true;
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

    bbRenderingEnvironment rendering_environment;
    bbRenderingEnvironment_init(&rendering_environment);

    bbWidgets_list(&gui_app,NULL);
    bbWindows_draw(&gui_app);
    sfRenderWindow_setVerticalSyncEnabled(gui_app.windows[0].window, sfFalse);
    sfRenderWindow_setFramerateLimit(gui_app.windows[0].window,0);
    sfRenderWindow_setVerticalSyncEnabled(gui_app.windows[1].window, sfFalse);
    sfRenderWindow_setFramerateLimit(gui_app.windows[1].window,1);

    bbProfiling_stopClock(load_time);
    bbProfiling_newCounter(sprites_drawn);
    bbProfiling_newClock(draw_time);
    bbProfiling_newClock(render_time);
    bbProfiling_newClock(render_time2);
    //for (U32 i = 0; i < 100; i++){
    while (1) {
        bbProfiling_accumulateCounter(sprites_drawn, 10000);
        for (U32 i = 0; i < BB_MAX_WINDOWS; i++) {

            if (gui_app.windows[i].window == NULL) continue;

            sfEvent event;

            while (sfRenderWindow_pollEvent(gui_app.windows[i].window, &event)) {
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
                    sfRenderWindow_setView(gui_app.windows[i].window, view);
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

        bbWindows_draw(&gui_app);


        bbProfiling_stopClock(draw_time);
        bbProfiling_startClock(render_time);

        bbRenderingBuffers_render(&gui_app.windows[0].rendering_buffers,
                                  &rendering_environment,
                                  &gui_app, 0);

        bbRenderingBuffers_clear(&gui_app.windows[0].rendering_buffers);


        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(render_time2);

        bbRenderingBuffers_render(&gui_app.windows[1].rendering_buffers,
                                  &rendering_environment,
                                  &gui_app, 1);

        bbRenderingBuffers_clear(&gui_app.windows[1].rendering_buffers);


        bbProfiling_stopClock(render_time2);

        bbWindows_display(&gui_app);

    }

    bbProfiling_printClock(load_time);
    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(render_time);

    return 0;
}
