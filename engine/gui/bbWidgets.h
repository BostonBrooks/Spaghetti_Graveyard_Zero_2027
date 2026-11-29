#ifndef BB_WIDGETS_H
#define BB_WIDGETS_H

#include <SFML/Graphics/Color.h>

#include "engine/storage/tree/bbTree.h"
#include "engine/graphics/bbScreenCoords.h"
#include "engine/storage/dictionary/bbDictionary.h"
typedef struct bbWidget {
    bbTreeNode node;
    bbScreenPointsRect rect;
    sfColor color;
    bbHandle dict_handle;
    bool visible;
    bool children_visible;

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

bbFlag bbWidget_newEmpty(bbWidgets* widgets, bbWidget** widget, char* key);

bbFlag bbWidget_setRoot(bbWidgets* widgets, char* widget);
bbFlag bbWidget_setParent(bbWidgets* widgets, char* widget, char* parent);


#endif //BB_WIDGETS_H