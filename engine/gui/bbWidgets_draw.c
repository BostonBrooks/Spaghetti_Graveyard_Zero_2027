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
    bbWidgets_draw_fnArgs* args = (bbWidgets_draw_fnArgs*) cl;
    char key[32];
    bbFlag flag = bbDictionary_getKey(args->widgets->dict, key, widget->dict_handle);
    if (flag != bbSuccess) {return bbBreak;}
    printf("%s\n", key);
    return bbContinue;
}


bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl) {
    bbWidget* widget = (bbWidget*) element;
    bbWidgets_draw_fnArgs* args = (bbWidgets_draw_fnArgs*) cl;

    sfRectangleShape* rectangle = sfRectangleShape_create();

    sfVector2f size = bbScreenPoints_getV2F(widget->rect.size);
    sfVector2f position = bbScreenPoints_getV2F(widget->rect.position);

    sfRectangleShape_setPosition(rectangle,position);
    sfRectangleShape_setSize(rectangle,size);
    sfRectangleShape_setFillColor(rectangle,widget->color);

    sfRenderWindow_drawRectangleShape(args->gui_app->windows->window,rectangle,NULL);

    sfRectangleShape_destroy(rectangle);

    return bbContinue;
}

bbFlag bbWidgets_list(bbGUI_app* gui_app, void* render_target) {

    bbWidgets_draw_fnArgs args = {
        .gui_app = gui_app,
        .widgets = &gui_app->widgets,
        .window = NULL,
    };

    bbFlag flag = bbTree_preOrderMapVisible(
         &gui_app->windows->widget_tree,
        NULL,
        bbWidgets_list_fn,
        &args,
        visibility_func,
        NULL);

    if (flag == bbFail) return bbFail;

    return bbSuccess;
}
bbFlag bbWidgets_draw(
    bbGUI_app* gui_app,
    bbTree* tree,
    bbTreeFunction* draw_function,
    bbWidgets_draw_fnArgs* render_target) {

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