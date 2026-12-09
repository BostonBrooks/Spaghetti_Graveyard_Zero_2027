#include "engine/gui/bbWidgets_draw.h"

#include <stdio.h>
#include "engine/dependencies/CSFML.h"

#include "bbGUI.h"


bbTreeVisibility visibility_func (bbTree* tree, void* element, void* cl) {
    (void) tree;
    (void) cl;
    bbWidget* widget = element;
    return widget->visibility;

}

bbFlag bbWidgets_list_fn(bbTree* tree, void* element, void* cl) {
    bbWidget* widget = (bbWidget*) element;
    bbWidgets_draw_cl* args = (bbWidgets_draw_cl*) cl;
    char key[32];
    bbFlag flag = bbDictionary_getKey(args->widgets->dict, key, widget->dict_handle);
    if (flag != bbSuccess) {return bbBreak;}
    printf("%s\n", key);
    return bbContinue;
}


bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl) {
    bbWidget* widget = (bbWidget*) element;
    bbWidgets_draw_cl* args = (bbWidgets_draw_cl*) cl;

    sfRectangleShape* rectangle = sfRectangleShape_create();

    sfVector2f size = bbScreenPoints_getV2F(widget->rect.size);
    sfVector2f position = bbScreenPoints_getV2F(widget->rect.position);

    sfRectangleShape_setPosition(rectangle,position);
    sfRectangleShape_setSize(rectangle,size);
    sfRectangleShape_setFillColor(rectangle,widget->color);

    sfRenderWindow_drawRectangleShape(args->window,rectangle,NULL);

    sfRectangleShape_destroy(rectangle);

    for(U32 i = 0; i < widget->used_frames; i++) {

        bbGUI_app* app = args->gui_app;
        bbDrawFunctions* draw_functions = &app->draw_functions;
        bbDrawFunction* function = draw_functions->functions[widget->frames[i].draw_function];
        function(widget, &widget->frames[i], cl);

    }


    return bbContinue;
}

bbFlag bbWidgets_list(bbGUI_app* gui_app, void* render_target) {

    for (int i = 0; i < BB_MAX_WINDOWS; i++) {

        if (gui_app->windows[i].window == NULL) continue;
        bbWidgets_draw_cl args = {
            .gui_app = gui_app,
            .widgets = &gui_app->widgets,
            .window = NULL,
        };

        printf("window: %s\n", gui_app->windows[i].name);

        bbFlag flag = bbTree_preOrderMapVisible(
             &gui_app->windows[i].widget_tree,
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
    bbWidgets_draw_cl* render_target) {

    bbFlag flag = bbTree_preOrderMapVisible(
         tree,
        NULL,
        draw_function,
        render_target,
        visibility_func,
        NULL);

    if (flag == bbFail) return bbFail;

    return bbSuccess;
}