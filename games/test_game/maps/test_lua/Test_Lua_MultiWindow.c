#include <stdio.h>

#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/dependencies/CSFML.h"

int main(void) {
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbLua_doFile(gui_app.lua.L, "lua_scripts/test_multiwindow.lua");


    set_global_integer(gui_app.lua.L, "window_height", 480);
    set_global_integer(gui_app.lua.L, "window_width", 720);
    set_global_integer(gui_app.lua.L, "points_per_pixel", 8);

    bbLua_dostring(gui_app.lua.L, "load_widgets()");
    bbLua_dostring(gui_app.lua.L, "resize_widgets()");

    bbWidgets_list(&gui_app,NULL);

    bbWindows_draw(&gui_app);
    while (1) {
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
        //bbWindows_display(&gui_app);

    }

    return 0;
}
