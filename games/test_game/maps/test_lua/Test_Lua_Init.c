#include <stdio.h>

#include "engine/common/bbString.h"
#include "engine/common/bbTerminal.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"


int main(void)
{
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbLua_dostring(gui_app.lua.L, "gui.initWindow(0, 480, 720, 'Main')\n"
                                  "gui.newEmpty('ROOT')\n"
                                 "gui.setRoot('ROOT')\n"
                                 "gui.setRect('ROOT',0,0,5760,3840)\n"
                                 "gui.setColor('ROOT',Color.White)");





    bbLua_dostring(gui_app.lua.L, "gui.newEmpty('CHILD')\n"
                                 "gui.setParent('CHILD', 'ROOT')\n"
                                 "gui.setRect('CHILD',400,400,800,800)\n"
                                 "gui.setColor('CHILD',Color.Cyan)");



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

