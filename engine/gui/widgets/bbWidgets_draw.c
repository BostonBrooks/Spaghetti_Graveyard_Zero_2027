

#include <stdio.h>
#include "engine/dependencies/CSFML.h"

#include "bbWidgets.h"
#include "engine/graphics/windows/bbGraphicsWindow.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/gui/drawfunctions/bbDrawFunctions.h"
#include "engine/storage/tree/bbTree.h"


bbTreeVisibility visibility_func (bbTree* tree, void* element, void* cl) {
    (void) tree;
    (void) cl;
    bbWidget* widget = element;
    return widget->visibility;

}

bbFlag bbWidgets_list_fn(bbTree* tree, void* element, void* cl) {

    bbDebug();
    bbWidget* widget = (bbWidget*) element;
    bbDrawFunction_cl* args = (bbDrawFunction_cl*) cl;
    char key[32];
    if (widget->dict_handle.u64 != 0)
    {
        bbFlag flag = bbDictionary_getKeyN(args->gui_app->widgets.dict, widget->dict_handle, key,32);
        if (flag == bbFull) printf ("(widget name truncated) ");
        printf("%s\n", key);
    }
    return bbContinue;
}


bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl) {

    bbAssert(tree != NULL && element != NULL && cl != NULL);

    bbWidget* widget = (bbWidget*) element;
    bbDrawFunction_cl* args = (bbDrawFunction_cl*) cl;

    bbAssert(args->gui_app != NULL && args->window != NULL);

    bbGUI_app* app = args->gui_app;

    for(U32 i = 0; i < widget->frames.length; i++) {

        bbDrawFunctions* draw_functions = &app->draw_functions;
        bbDrawFunction* function = draw_functions->functions[widget->frames.data[i].draw_function];

        bbAssert(function != NULL);


        function(widget, &widget->frames.data[i], cl);


    }


    return bbContinue;
}

bbFlag bbWidgets_list(bbGUI_app* gui_app, void* render_target) {

    for (int i = 0; i < BB_MAX_WINDOWS; i++) {

        if (gui_app->windows[i] == NULL) continue;
        bbDrawFunction_cl args = {
            .gui_app = gui_app,
            .window = NULL,
        };

        printf("window: %s\n", gui_app->windows[i]->name);

        bbFlag flag = bbTree_preOrderMapVisible(
             &gui_app->windows[i]->widget_tree,
            NULL,
            bbWidgets_list_fn,
            &args,
            visibility_func,
            NULL);

        if (flag == bbFail) return bbFail;
    }
    return bbSuccess;
}
bbFlag bbWidgets_draw(
    bbGUI_app* gui_app,
    bbTree* tree,
    bbTreeFunction* draw_function,
    bbDrawFunction_cl* render_target) {

    bbFlag flag = bbTree_preOrderMapVisible(
         tree,
        NULL,
        draw_function,
        render_target,
        visibility_func,
        NULL);

    bbAssert(glGetError() == GL_NO_ERROR);

    if (flag == bbFail) return bbFail;

    //sfRenderWindow_display(render_target->window);


    return bbSuccess;
}