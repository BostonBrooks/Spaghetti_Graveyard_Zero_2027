#include "engine/gui/bbWidgets.h"

#include <stdalign.h>
#include <stdlib.h>

#include "bbGUI.h"
#include "engine/dependencies/CSFML.h"
#include "engine/common/bbDynamicArray.h"
#include "engine/common/bbDiagnostics.h"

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


bbFlag bbWidget_newEmpty(bbGUI_app* gui_app, bbWidget** widget, const char* key) {

    bbAssert(gui_app != NULL, "Passing null gui object\n");
    bbAssert(widget != NULL, "Passing null widget pointer\n");
    bbAssert(key != NULL, "Passing null key\n");

    bbWidget* new_widget;
    bbFlag flag = bbSegmentedPool_alloc(gui_app->widgets.pool, NULL,(void**)&new_widget);
    if (flag != bbSuccess) {
        bbWarning(false,"segmented pool allocation failed\n");
        return flag;
    }

    bbHandle new_handle;
    new_handle.ptr = new_widget;
    bbHandle dict_handle;
    flag = bbDictionary_add(gui_app->widgets.dict,key,new_handle,&dict_handle);
    bbAssert(flag == bbSuccess, "bbDictionary_add() failed\n");
    new_widget->dict_handle = dict_handle;

    bbArray_init(&new_widget->frames);

    bbFrame new_frame;
    new_frame.draw_function = 0;

    bbHack("Move this into its own lua function");
    //bbArray_push(&new_widget->frames,new_frame);

    // new_widget->frames = calloc(8, sizeof(bbFrame));
    // new_widget->frame_capacity = 8;
    // new_widget->frames[0].draw_function = 0;
    // new_widget->used_frames = 1;

    *widget = new_widget;
    return bbSuccess;
}

bbFlag bbWidget_setRoot(bbGUI_app* gui_app, U32 window, const char* widget_key){

    //TODO set U32 window

    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app->widgets.dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");

    flag = bbTree_setRoot(&gui_app->windows[window].widget_tree,widget_handle.ptr);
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
    flag = bbTreeNode_setParent(&gui_app->windows->widget_tree,widget,parent_widget);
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