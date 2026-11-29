#include "engine/gui/bbWidgets.h"

#include <stdalign.h>
#include <stdlib.h>

#include "engine/dependencies/CSFML.h"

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
    widget->visibility.visit_element = true;
    widget->visibility.visit_children = true;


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

    bbFlag flag;
    flag = bbTree_init(&widgets->tree,widgets->pool, offsetof(bbWidget,node));
    bbAssert(flag == bbSuccess, "bbTree_init() failed\n");
    flag = bbDictionary_new(&widgets->dict,193,8);
    bbAssert(flag == bbSuccess, "bbDictionary_new() failed\n");

    return bbSuccess;
}


bbFlag bbWidget_newEmpty(bbWidgets* widgets, bbWidget** widget, const char* key) {

    bbDebug("key = %s\n", key);

    bbAssert(widgets != NULL, "Passing null widgets object\n");
    bbAssert(widget != NULL, "Passing null widget pointer\n");
    bbAssert(key != NULL, "Passing null key\n");

    bbWidget* new_widget;
    bbFlag flag = bbSegmentedPool_alloc(widgets->pool, NULL,(void**)&new_widget);
    if (flag != bbSuccess) {
        bbWarning(false,"segmented pool allocation failed\n");
        return flag;
    }

    bbHandle new_handle;
    new_handle.ptr = new_widget;
    bbHandle dict_handle;
    bbDictionary_add(widgets->dict,key,new_handle,&dict_handle);

    new_widget->dict_handle = dict_handle;

    *widget = new_widget;
    return bbSuccess;
}

bbFlag bbWidget_setRoot(bbWidgets* widgets, const char* widget_key){
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(widgets->dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");

    flag = bbTree_setRoot(&widgets->tree,widget_handle.ptr);
    bbAssert(flag == bbSuccess, "bbTreeNode_setRoot() failed\n");

    return bbSuccess;

}

bbFlag bbWidget_setParent(bbWidgets* widgets, const  char* widget_key, const  char* parent_key) {
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(widgets->dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *widget = (bbWidget *) widget_handle.ptr;
    bbHandle parent_handle;
    flag = bbDictionary_lookup(widgets->dict,parent_key,&parent_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *parent_widget = (bbWidget *) parent_handle.ptr;
    flag = bbTreeNode_setParent(&widgets->tree,widget,parent_widget);
    bbAssert(flag == bbSuccess, "bbTreeNode_setParent() failed\n");

    return bbSuccess;

}


bbFlag bbWidget_setRect(bbWidgets* widgets, const  char* widget_key, bbScreenPointsRect rect) {
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(widgets->dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *widget = widget_handle.ptr;
    widget->rect = rect;
    return bbSuccess;
}



bbFlag bbWidget_setColor(bbWidgets* widgets, const  char* widget_key, sfColor color) {
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(widgets->dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    bbWidget *widget = widget_handle.ptr;
    widget->color = color;
    return bbSuccess;
}