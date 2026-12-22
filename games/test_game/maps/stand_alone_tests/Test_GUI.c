
#include <stdio.h>
#include <stdlib.h>

#include "engine/dependencies/CSFML.h"

#include "engine/common/bbDiagnostics.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/storage/segmented/bbSegmentedPool.h"




static void test_draw_GUI(void) {

    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbFlag flag;

    bbScreenPointsRect rect;
    rect.position.x = 0 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.position.y = 0 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.size.x = 720 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.size.y = 480 * BB_SCREEN_POINTS_PER_PIXEL;

    bbWidget* widget;
    flag = bbWidget_newEmpty(&gui_app.widgets, &widget, NULL, "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");

    flag = bbWidget_setRect(&gui_app.widgets, "ROOT", rect);
    bbAssert(flag == bbSuccess, "bbWidget_setRect() failed\n");
    flag = bbWidget_setColor(&gui_app.widgets, "ROOT",sfWhite);
    bbAssert(flag == bbSuccess, "bbWidget_setColor() failed\n");
    flag = bbWidget_setRoot(&gui_app.widgets, "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setRoot() failed\n");


    rect.position.x = 0 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.position.y = 0 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.size.x = 150 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.size.y = 100 * BB_SCREEN_POINTS_PER_PIXEL;

    flag = bbWidget_newEmpty(&gui_app.widgets, &widget,NULL,  "CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");

    flag = bbWidget_setRect(&gui_app.widgets, "CHILD", rect);
    bbAssert(flag == bbSuccess, "bbWidget_setRect() failed\n");
    flag = bbWidget_setColor(&gui_app.widgets, "CHILD",sfRed);
    bbAssert(flag == bbSuccess, "bbWidget_setColor() failed\n");
    flag = bbWidget_setParent(&gui_app.widgets, "CHILD", "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");



    flag = bbWidget_newEmpty(&gui_app.widgets, &widget, NULL, "SECOND_CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    widget->visibility.visit_element = false;
    flag = bbWidget_setParent(&gui_app.widgets, "SECOND_CHILD", "ROOT");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");


    rect.position.x = 75 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.position.y = 50 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.size.x = 150 * BB_SCREEN_POINTS_PER_PIXEL;
    rect.size.y = 100 * BB_SCREEN_POINTS_PER_PIXEL;


    flag = bbWidget_newEmpty(&gui_app.widgets, &widget,NULL,  "GRANDCHILD");
    bbAssert(flag == bbSuccess, "bbWidget_newEmpty() failed\n");
    flag = bbWidget_setRect(&gui_app.widgets, "GRANDCHILD", rect);
    bbAssert(flag == bbSuccess, "bbWidget_setRect() failed\n");
    flag = bbWidget_setColor(&gui_app.widgets, "GRANDCHILD",sfBlue);
    bbAssert(flag == bbSuccess, "bbWidget_setColor() failed\n");
    flag = bbWidget_setParent(&gui_app.widgets, "GRANDCHILD", "SECOND_CHILD");
    bbAssert(flag == bbSuccess, "bbWidget_setParent() failed\n");

    bbWidgets_list(&gui_app.widgets,NULL);

    bbDrawFunction_cl args;
    args.widgets = &gui_app.widgets;
    args.gui_app = &gui_app;

    bbWidgets_draw(
        &gui_app.widgets,
        bbWidgets_draw_fn,
        &args);

    sfRenderWindow_display(gui_app.windows);
    sfSleep(sfSeconds(3.f));

    printf("test_draw_GUI\n");
}

int main (void) {
    test_draw_GUI();
    printf("all GUI tests passed\n");


}
