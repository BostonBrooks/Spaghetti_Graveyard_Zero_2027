#include "engine/gui/windows/bbWindow.h"

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/windows/bbGraphicsWindow.h"
#include "engine/gui/bbGUI_app.h"


bbFlag bbWindow_new(bbGUI_app *gui_app, U32 index, U32 height, U32 width, char* name) {


    bbAssert(gui_app != NULL);
    bbAssert(gui_app->windows[index] == NULL);
    bbAssert(index < BB_MAX_WINDOWS, "I've only allocated space for 4 windows!\n");


    bbWindow* window =
        malloc(sizeof(bbWindow));

    bbAssert(window != NULL);

    bbFlag flag = bbTree_init(&window->widget_tree,gui_app->widgets.pool, offsetof(bbWidget,node));
    bbAssert(flag == bbSuccess, "bbTree_init() failed\n");


    bbTry(bbGraphicsWindow_new(
    gui_app->graphics_app,
    &window->graphics_window,
    index, height, width,name));

    gui_app->windows[index] = window;

    return bbSuccess;

}
