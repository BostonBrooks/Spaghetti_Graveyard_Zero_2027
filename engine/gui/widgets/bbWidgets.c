

#include "bbWidgets.h"

#include <stdalign.h>
#include <stdlib.h>

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbDynamicArray.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

bbFlag bbWidget_initFn(
    bbSegmentedPool *pool,
    void *object,
    void *cl) {

    (void)pool;
    (void)cl;
    bbWidget* widget = (bbWidget*)object;
    *widget = (bbWidget){0};
    bbTreeNode_init(&widget->node);
    widget->visibility.visit_element = true;
    widget->visibility.visit_children = true;


    return bbSuccess;
}


bbFlag bbWidgets_init(bbGUI_app* gui_app, bbWidgets* widgets) {
    bbSegmentedPool_new(
    &widgets->pool,
    sizeof(bbWidget),
    alignof(bbWidget),
    1024,
    32,
    bbWidget_initFn,
    NULL);

    bbFlag flag;
    flag = bbDictionary_new(&widgets->dict,193,8);
    bbAssert(flag == bbSuccess, "bbDictionary_new() failed\n");

    return bbSuccess;
}


bbFlag bbWidget_newEmpty(bbGUI_app* gui_app, bbWidget** widget, bbHandle* out_handle, const char* key) {

    bbAssert(gui_app != NULL, "Passing null gui object\n");
    bbAssert(widget != NULL, "Passing null widget pointer\n");
    bbAssert(key != NULL, "Passing null key\n");

    bbHandle widget_handle;
    bbWidget* new_widget;
    bbFlag flag = bbSegmentedPool_alloc(gui_app->widgets.pool, &widget_handle,(void**)&new_widget);
    if (flag != bbSuccess) {
        bbWarning(false,"segmented pool allocation failed\n");
        return flag;
    }

    bbHandle new_handle;
    new_handle.ptr = new_widget;
    bbHandle dict_handle;
    new_widget->dict_handle.u64 = 0;
    if (strcmp(key, "ANON") != 0)
    {
        flag = bbDictionary_add(gui_app->widgets.dict,key,new_handle,&dict_handle);
        bbAssert(flag == bbSuccess, "bbDictionary_add() failed\n");
        new_widget->dict_handle = dict_handle;
    }

    bbArray_init(&new_widget->frames);

    if (widget!= NULL) *widget = new_widget;
    if (out_handle != NULL) *out_handle = widget_handle;
    return bbSuccess;
}

bbFlag bbWidget_setRoot(bbGUI_app* gui_app, U32 window, const char* widget_key){

    //TODO set U32 window

    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app->widgets.dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");

    bbNotImplemented();
    //flag = bbTree_setRoot(&gui_app->windows[window].widget_tree,widget_handle.ptr);
    bbAssert(flag == bbSuccess, "bbTreeNode_setRoot() failed\n");

    return bbSuccess;

}

bbFlag bbWidget_setParent(bbGUI_app* gui_app, const  char* widget_key, const  char* parent_key) {
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app->widgets.dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *widget = (bbWidget *) widget_handle.ptr;
    bbHandle parent_handle;
    flag = bbDictionary_lookup(gui_app->widgets.dict,parent_key,&parent_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *parent_widget = (bbWidget *) parent_handle.ptr;


    bbNotImplemented();
    //flag = bbTreeNode_setParent(&gui_app->windows->widget_tree,widget,parent_widget);
    bbAssert(flag == bbSuccess, "bbTreeNode_setParent() failed\n");

    return bbSuccess;

}


bbFlag bbWidget_setRect(bbGUI_app* gui_app, const  char* widget_key, bbScreenPointsRect rect) {
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app->widgets.dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *widget = widget_handle.ptr;
    widget->rect = rect;
    return bbSuccess;
}



bbFlag bbWidget_setColor(bbGUI_app* gui_app, const  char* widget_key, sfColor color) {
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app->widgets.dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *widget = widget_handle.ptr;
    widget->color = color;
    return bbSuccess;
}


bbFlag bbWidgetHandle_setRoot(bbGUI_app* gui_app, U32 window, bbHandle widget_handle){

    bbWidget *widget;
    bbTry(bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget));


    bbNotImplemented();
    //bbTry( bbTree_setRoot(&gui_app->windows[window].widget_tree,widget));

    return bbSuccess;

}
bbFlag bbWidgetHandle_setParent(bbGUI_app* gui_app, bbHandle widget_handle, bbHandle parent_handle){

    bbWidget *widget;
    bbTry(bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget));

    bbWidget *parent_widget;
    bbTry(bbSegmentedPool_lookup(gui_app->widgets.pool,parent_handle,(void**)&parent_widget));

    bbNotImplemented();
    //bbTry(bbTreeNode_setParent(&gui_app->windows->widget_tree,widget,parent_widget));

    return bbSuccess;

}
bbFlag bbWidgetHandle_setRect(bbGUI_app* gui_app, bbHandle widget_handle, bbScreenPointsRect rect){
    bbWidget *widget;
    bbTry(bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget));
    widget->rect = rect;
    return bbSuccess;
}
bbFlag bbWidgetHandle_setColor(bbGUI_app* gui_app, bbHandle widget_handle, sfColor color)
{
    bbWidget *widget;
    bbSegmentedPool_lookup(gui_app->widgets.pool,widget_handle,(void**)&widget);
    widget->color = color;
    return bbSuccess;
}