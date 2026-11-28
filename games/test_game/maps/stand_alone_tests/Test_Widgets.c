
#include "engine/gui/bbWidgets.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

int main (void) {
    bbWidgets widgets;

    bbWidgets_init(&widgets);

    bbWidget* widget;
    bbWidget_newEmpty(&widgets, &widget, "ROOT");


}
