#include <stdio.h>

#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/dependencies/CSFML.h"

int main(void) {
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbLua_doFile(gui_app.lua.L, "lua_scripts/test_code.lua");


    set_global_integer(gui_app.lua.L, "window_height", 480);
    set_global_integer(gui_app.lua.L, "window_width", 720);
    set_global_integer(gui_app.lua.L, "points_per_pixel", 8);

    bbLua_dostring(gui_app.lua.L, "load_widgets()");
    bbLua_dostring(gui_app.lua.L, "resize_widgets()");

    bbWidgets_list(&gui_app,NULL);

    bbDrawFunction_cl args;
    args.widgets = &gui_app.widgets;
    args.gui_app = &gui_app;
    args.window = gui_app.windows->window;

    bbWidgets_draw(
        &gui_app,
        &gui_app.windows->widget_tree,
        bbWidgets_draw_fn,
        &args);

    while (1) {
        sfEvent event;

        while (sfRenderWindow_pollEvent(gui_app.windows->window, &event)) {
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

                sfView* view = sfView_createFromRect(visibleArea);
                sfRenderWindow_setView(gui_app.windows->window, view);
                sfView_destroy(view);

                set_global_integer(gui_app.lua.L,
                                   "window_height", new_height);
                set_global_integer(gui_app.lua.L,
                                   "window_width", new_width);

                bbLua_dostring(gui_app.lua.L, "resize_widgets()");
            }
        }

        sfRenderWindow_clear(gui_app.windows->window, sfBlack);

        bbWidgets_draw(&gui_app,
            &gui_app.windows->widget_tree,
            bbWidgets_draw_fn,
            &args);

        sfRenderWindow_display(gui_app.windows->window);
    }

    return 0;
}
