#ifndef BB_WIDGETS_H
#define BB_WIDGETS_H

#include "engine/dependencies/CSFML.h"

#include "engine/storage/tree/bbTree.h"
#include "bbScreenCoords.h"
#include "engine/storage/dictionary/bbDictionary.h"

#define FRAMES_PER_WIDGET 8
typedef struct bbGUI_app bbGUI_app;

typedef struct {
    bbHandle assert_handle;
    U32 draw_function;
} bbFrame;

typedef struct bbWidget {
    bbTreeNode node;
    bbScreenPointsRect rect;
    sfColor color;
    bbHandle dict_handle;
    bbTreeVisibility visibility;

    bbFrame frames[FRAMES_PER_WIDGET];
} bbWidget;

typedef struct bbWidgets {
    bbSegmentedPool* pool;
    bbDictionary* dict;
} bbWidgets;

bbFlag bbWidget_initFn(
    bbSegmentedPool *pool,
    void *object,
    void *cl) ;

bbFlag bbWidgets_init(bbGUI_app* gui_app, bbWidgets* widgets);

bbFlag bbWidget_newEmpty(bbGUI_app* gui_app, bbWidget** widget, const char* widget_key);

bbFlag bbWidget_setRoot(bbGUI_app* gui_app, U32 window, const char* widget_key);
bbFlag bbWidget_setParent(bbGUI_app* gui_app, const char* widget_key, const char* parent_key);

bbFlag bbWidget_setRect(bbGUI_app* gui_app, const char* widget_key, bbScreenPointsRect rect);
bbFlag bbWidget_setColor(bbGUI_app* gui_app, const char* widget_key, sfColor color);

#endif //BB_WIDGETS_H