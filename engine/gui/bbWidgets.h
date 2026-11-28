#include <SFML/Graphics/Color.h>

#include "engine/storage/tree/bbTree.h"
#include "engine/graphics/bbScreenCoords.h"
typedef struct bbWidget {
    bbTreeNode node;
    bbScreenPointsRect rect;
    sfColor color;
    bool visible;
    bool children_visible;

} bbWidget;

typedef struct bbWidgets {
    bbSegmentedPool* pool;
    bbTree tree;
} bbWidgets;

bbFlag bbWidget_initFn(
    bbSegmentedPool *pool,
    void *object,
    void *cl) ;

bbFlag bbWidgets_init(bbWidgets* widgets);

bbFlag bbWidget_newEmpty(bbWidgets* widgets, bbWidget** widget, char* key);