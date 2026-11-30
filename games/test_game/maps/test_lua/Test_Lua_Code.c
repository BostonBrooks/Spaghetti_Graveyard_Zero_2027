#include <stdio.h>

#include "engine/common/bbString.h"
#include "engine/common/bbTerminal.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"


int main(void)
{
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbLua_doFile(gui_app.lua.L,"lua_scripts/test_code.lua");


    set_global_integer(gui_app.lua.L,"window_height",480);
    set_global_integer(gui_app.lua.L,"window_width",720);
    set_global_integer(gui_app.lua.L,"points_per_pixel",8);

    bbLua_dostring(gui_app.lua.L,"load_widgets()");
    bbLua_dostring(gui_app.lua.L,"resize_widgets()");

    bbWidgets_list(&gui_app,NULL);

    bbWidgets_draw_fnArgs args;
    args.widgets = &gui_app.widgets;
    args.gui_app = &gui_app;
    args.window = gui_app.windows->window;

    bbWidgets_draw(
        &gui_app,
        &gui_app.windows->widget_tree,
        bbWidgets_draw_fn,
        &args);

    sfRenderWindow_display(gui_app.windows->window);

    sfSleep(sfSeconds(2.f));


    return 0;
}

