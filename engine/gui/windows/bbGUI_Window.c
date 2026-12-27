#include "engine/gui/windows/bbGUI_Window.h"

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/gui/widgets/bbWidgets_draw.h"


bbFlag bbGUI_Window_new(bbGUI_app *gui_app, U32 index, U32 width, U32 height, const char* name) {


    bbAssert(gui_app != NULL);
    bbAssert(gui_app->windows[index] == NULL);
    bbAssert(index < BB_MAX_WINDOWS, "I've only allocated space for 4 rendering_pipelines!\n");


    bbGUI_Window* window =
        malloc(sizeof(bbGUI_Window));

    bbAssert(window != NULL);

    window->width = width;
    window->height = height;

    bbStr_setStr(window->name, name, KEY_LENGTH);

    bbFlag flag = bbTree_init(&window->widget_tree,gui_app->widgets.pool, offsetof(bbWidget,node));
    bbAssert(flag == bbSuccess, "bbTree_init() failed\n");


    bbTry(bbRenderingPipeline_newWindow(
    gui_app->graphics_app,
    &window->rendering_pipeline,
    index, width, height, name));

    gui_app->windows[index] = window;

    return bbSuccess;

}


bbFlag bbGUI_Windows_draw(bbGUI_app *gui_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (gui_app->windows[i] != NULL)
        {
            bbGUI_Window_draw(gui_app, i);
        }
    }

    return bbSuccess;
}

bbFlag bbGUI_Window_draw(bbGUI_app* gui_app, U32 index)
{
    bbGUI_Window* window = gui_app->windows[index];

    bbDrawFunction_cl draw_cl;

    draw_cl.window = window;
    draw_cl.gui_app = gui_app;

    return bbWidgets_draw(
        gui_app,
        &window->widget_tree,
        bbWidgets_draw_fn,
        &draw_cl);
}

bbFlag bbGUI_Window_lookup(bbGUI_app *gui_app, U32* index, const char* window_key) {

    for (U32 i = 0; i < BB_MAX_WINDOWS; i++) {
        if (gui_app->windows[i] == NULL) {continue;}
        if (strcmp(gui_app->windows[i]->name, window_key) == 0) {
            *index = i;
            return bbSuccess;
        }
    }

    return bbFail;
}
