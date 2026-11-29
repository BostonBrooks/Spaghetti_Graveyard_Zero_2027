#include "engine/gui/bbWidgets.h"

#include <stdalign.h>
#include <stdlib.h>
#include <SFML/Graphics/Text.h>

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

    bbFlag flag;
    flag = bbTree_init(&widgets->tree,widgets->pool, offsetof(bbWidget,node));
    bbAssert(flag == bbSuccess, "bbTree_init() failed\n");
    flag = bbDictionary_new(&widgets->dict,193,8);
    bbAssert(flag == bbSuccess, "bbDictionary_new() failed\n");

    return bbSuccess;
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
    bbHandle dict_handle;
    bbDictionary_add(widgets->dict,key,new_handle,&dict_handle);

    new_widget->dict_handle = dict_handle;

    *widget = new_widget;
    return bbSuccess;
}

bbFlag bbWidget_setRoot(bbWidgets* widgets, char* widget_key){
    bbHandle widget_handle;
    bbWidget* widget;
    bbFlag flag = bbDictionary_lookup(widgets->dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    flag = bbSegmentedPool_lookup(widgets->pool,widget_handle,(void**)&widget);
    bbAssert(flag == bbSuccess, "bbSegmentedPool_lookup() failed\n");
    flag = bbTree_setRoot(&widgets->tree,widget);
    bbAssert(flag == bbSuccess, "bbTreeNode_setParent() failed\n");

    return bbSuccess;

}

bbFlag bbWidget_setParent(bbWidgets* widgets, char* widget_key, char* parent_key) {
    bbHandle widget_handle;
    bbWidget* widget;
    bbFlag flag = bbDictionary_lookup(widgets->dict,widget_key,&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    flag = bbSegmentedPool_lookup(widgets->pool,widget_handle,(void**)&widget);
    bbAssert(flag == bbSuccess, "bbSegmentedPool_lookup() failed\n");
    bbHandle parent_handle;
    bbWidget* parent_widget;
    flag = bbDictionary_lookup(widgets->dict,parent_key,&parent_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup() failed\n");
    flag = bbSegmentedPool_lookup(widgets->pool,parent_handle,(void**)&parent_widget);
    bbAssert(flag == bbSuccess, "bbSegmentedPool_lookup() failed\n");

    flag = bbTreeNode_setParent(&widgets->tree,widget,parent_widget);
    bbAssert(flag == bbSuccess, "bbTreeNode_setParent() failed\n");

    return bbSuccess;

}