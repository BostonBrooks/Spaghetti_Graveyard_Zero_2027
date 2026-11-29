#include "engine/gui/bbWidgets_draw.h"

#include <stdio.h>

typedef struct bbWidgets_draw_fnArgs {
    bbWidgets* widgets;
    void* render_target;
} bbWidgets_draw_fnArgs ;

bbTreeVisibility visibility_func (bbTree* tree, void* element, void* cl) {
    (void) tree;
    (void) cl;
    (void) element;
    return (bbTreeVisibility){true, true};

}

bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl) {
    bbWidget* widget = (bbWidget*) element;
    bbWidgets_draw_fnArgs* args = (bbWidgets_draw_fnArgs*) cl;
    char key[32];
    bbFlag flag = bbDictionary_getKey(args->widgets->dict, key, widget->dict_handle);
    if (flag != bbSuccess) {return bbBreak;}
    printf("%s\n", key);
    return bbContinue;
}

bbFlag bbWidgets_draw(bbWidgets* widgets, void* render_target) {

    bbWidgets_draw_fnArgs args = {
        .widgets = widgets,
        .render_target = render_target,
    };

    bbFlag flag = bbTree_preOrderMapVisible(
         &widgets->tree,
        NULL,
        bbWidgets_draw_fn,
        &args,
        visibility_func,
        NULL);

    if (flag == bbFail) return bbFail;

    return bbSuccess;
}