#ifndef BB_WIDGETS_H
#define BB_WIDGETS_H

#include "engine/dependencies/CSFML.h"

#include "engine/storage/tree/bbTree.h"
#include "bbScreenCoords.h"
#include "engine/storage/dictionary/bbDictionary.h"
typedef struct bbWidget {
    bbTreeNode node;
    bbScreenPointsRect rect;
    sfColor color;
    bbHandle dict_handle;
    bbTreeVisibility visibility;

} bbWidget;

typedef struct bbWidgets {
    bbSegmentedPool* pool;
    bbTree tree;
    bbDictionary* dict;
} bbWidgets;

bbFlag bbWidget_initFn(
    bbSegmentedPool *pool,
    void *object,
    void *cl) ;

bbFlag bbWidgets_init(bbWidgets* widgets);

bbFlag bbWidget_newEmpty(bbWidgets* widgets, bbWidget** widget, const char* key);

bbFlag bbWidget_setRoot(bbWidgets* widgets, const char* widget);
bbFlag bbWidget_setParent(bbWidgets* widgets, const char* widget, const char* parent);

bbFlag bbWidget_setRect(bbWidgets* widgets, const char* widget, bbScreenPointsRect rect);
bbFlag bbWidget_setColor(bbWidgets* widgets, const char* widget, sfColor color);

#endif //BB_WIDGETS_H