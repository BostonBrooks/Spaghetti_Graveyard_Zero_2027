
#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/gui/bbWidgets.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/storage/segmented/bbSegmentedPool.h"


static void test_init_widget(void) {
    bbWidgets widgets;
    bbFlag flag;

    flag = bbWidgets_init(&widgets);
    bbAssert(flag == bbSuccess, "bbWidgets_init() failed\n");
    bbWidget* widget;
    flag = bbWidget_newEmpty(&widgets, &widget, NULL, "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    flag = bbWidget_setRoot(&widgets, "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setRoot() failed\n");
    flag = bbWidget_newEmpty(&widgets, &widget, NULL, "CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    flag = bbWidget_setParent(&widgets, "CHILD", "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");


    printf("we got this far\n");
}

static void test_draw_widgets(void) {
    bbWidgets widgets;
    bbFlag flag;

    flag = bbWidgets_init(&widgets);
    bbAssert(flag == bbSuccess, "bbWidgets_init() failed\n");
    bbWidget* widget;
    flag = bbWidget_newEmpty(&widgets, &widget,NULL,  "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    flag = bbWidget_setRoot(&widgets, "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setRoot() failed\n");

    flag = bbWidget_newEmpty(&widgets, &widget, NULL, "CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    flag = bbWidget_setParent(&widgets, "CHILD", "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");

    flag = bbWidget_newEmpty(&widgets, &widget, NULL, "SECOND_CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    widget->visibility.visit_element = false;
    flag = bbWidget_setParent(&widgets, "SECOND_CHILD", "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");



    flag = bbWidget_newEmpty(&widgets, &widget,NULL,  "GRANDCHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    flag = bbWidget_setParent(&widgets, "GRANDCHILD", "SECOND_CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");

    bbWidgets_list(&widgets,NULL);

    printf("test_draw_widget\n");
}

int main (void) {
    test_init_widget();
    test_draw_widgets();
    printf("all widget tests passed\n");


}
