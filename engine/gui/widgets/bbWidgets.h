#ifndef BB_WIDGETS_H
#define BB_WIDGETS_H

#include "engine/dependencies/CSFML.h"

#include "engine/storage/tree/bbTree.h"
#include "engine/gui/bbScreenCoords.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/gui/widgets/bbFrame.h"

typedef struct bbGUI_app bbGUI_app;
typedef struct bbFrame bbFrame;

typedef struct bbWidget {
    bbTreeNode node;
    bbScreenPointsRect rect;
    sfColor color;
    bbHandle dict_handle;
    bbTreeVisibility visibility;

    bbFrames frames;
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

bbFlag bbWidget_newEmpty(bbGUI_app* gui_app, bbWidget** widget, bbHandle* out_handle, const char* widget_key);

bbFlag bbWidget_setRoot(bbGUI_app* gui_app, U32 window, const char* widget_key);
bbFlag bbWidget_setParent(bbGUI_app* gui_app, const char* widget_key, const char* parent_key);
bbFlag bbWidget_setRect(bbGUI_app* gui_app, const char* widget_key, bbScreenPointsRect rect);
bbFlag bbWidget_setColor(bbGUI_app* gui_app, const char* widget_key, sfColor color);


bbFlag bbWidgetHandle_setRoot(bbGUI_app* gui_app, U32 window, bbHandle widget_handle);
bbFlag bbWidgetHandle_setParent(bbGUI_app* gui_app, bbHandle widget_handle, bbHandle parent_handle);
bbFlag bbWidgetHandle_setRect(bbGUI_app* gui_app, bbHandle widget_handle, bbScreenPointsRect rect);
bbFlag bbWidgetHandle_setColor(bbGUI_app* gui_app, bbHandle widget_handle, sfColor color);

#endif //BB_WIDGETS_H