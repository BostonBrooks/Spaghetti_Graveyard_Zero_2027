#include <stdio.h>

#include "engine/common/bbString.h"
#include "engine/common/bbTerminal.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"


int main(void)
{
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbLua_doFile(gui_app.lua.L,"lua_scripts/test_script.lua");



    bbWidgets_list(&gui_app,NULL);

    bbWidgets_draw_fnArgs args;
    args.widgets = &gui_app.widgets;
    args.gui_app = &gui_app;

    bbWidgets_draw(
        &gui_app,
        &gui_app.widgets.tree,
        bbWidgets_draw_fn,
        &args);

    sfRenderWindow_display(gui_app.window);

    sfSleep(sfSeconds(2.f));


    return 0;
}

