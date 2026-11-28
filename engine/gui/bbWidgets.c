#include "engine/gui/bbWidgets.h"

#include <stdalign.h>
#include <stdlib.h>

#include "engine/common/bbTerminal.h"

bbFlag bbWidget_initFn(
    bbSegmentedPool *pool,
    void *object,
    void *cl) {

    (void)pool;
    (void)cl;
    bbWidget* widget = (bbWidget*)object;
    *widget = (bbWidget){0};
    bbTreeNode_init(&widget->node);

    return bbSuccess;
}


bbFlag bbWidgets_init(bbWidgets* widgets) {
    bbSegmentedPool_new(
    &widgets->pool,
    sizeof(bbWidget),
    alignof(bbWidget),
    1024,
    32,
    bbWidget_initFn,
    NULL);

    bbTree_init(&widgets->tree,widgets->pool, offsetof(bbWidget,node));


}


bbFlag bbWidget_newEmpty(bbWidgets* widgets, bbWidget** widget, char* key) {
    bbAssert(widgets != NULL, "Passing null widgets object\n");
    bbAssert(widget != NULL, "Passing null widget pointer\n");
    bbAssert(key != NULL, "Passing null key\n");

    bbWidget* new_widget;
    bbHandle new_handle;
    bbFlag flag = bbSegmentedPool_alloc(widgets->pool, &new_handle,(void**)&new_widget);
    if (flag != bbSuccess) {
        bbWarning(false,"segmented pool allocation failed\n");
        return flag;
    }
    *widget = new_widget;
    return bbSuccess;
}