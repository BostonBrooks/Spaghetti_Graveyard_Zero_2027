#ifndef BB_WINDOW_H
#define BB_WINDOW_H


#define MAX_WINDOWS 4
#include <CSFML/Graphics/Types.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbString.h"
#include "engine/storage/tree/bbTree.h"

typedef struct bbGUI_app bbGUI_app;
typedef struct bbWindows
{
    char name[KEY_LENGTH];
    sfRenderWindow *window;
    bbTree widget_tree;
} bbWindow;


bbFlag bbWindow_init(bbGUI_app *gui, U32 index, U32 height, U32 width, char* name);





#endif //BB_WINDOW_H