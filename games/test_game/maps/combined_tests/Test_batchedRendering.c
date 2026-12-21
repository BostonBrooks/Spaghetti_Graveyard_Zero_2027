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
#include "engine/gui/batched_rendering/bbBatchedRendering.h"
#include "engine/common/bbFlag.h"


bbBatchedRendering global_batched_rendering;

int main(void) {

    /////////////////////////////////////////////
    printf("Initialising Lua\n");

    bbBatchedRendering_init(&global_batched_rendering);
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);
    bbGraphics_app graphics_app;
    gui_app.graphics_app = &graphics_app;
    bbLuaGraphics_register(&graphics_app, gui_app.lua.L);

    //Spawn one widget with 100000 sprites
    bbLua_doFile(gui_app.lua.L, "lua_scripts/test_batchedRendering.lua");


    bbWidgets_list(&gui_app,NULL);
    bbWindows_draw(&gui_app);
    //while (1) {

    bbProfiling_newCounter(sprites_drawn);
    bbProfiling_newClock(total_time);
    bbProfiling_startClock(total_time);
    for (U32 i = 0; i < 10; i++){
        bbProfiling_accumulateCounter(sprites_drawn, 100000);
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


        bbWindows_draw(&gui_app);

    }

    bbProfiling_stopClock(total_time);
    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(total_time);

    return 0;
}
