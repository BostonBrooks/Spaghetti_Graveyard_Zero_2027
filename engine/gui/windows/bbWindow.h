#ifndef BB_WINDOW_H
#define BB_WINDOW_H

#include  "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/storage/tree/bbTree.h"
#include "engine/common/bbString.h"
typedef struct bbGUI_app bbGUI_app;
typedef struct bbGraphicsWindow bbGraphicsWindow;

typedef struct bbWindow
{
    char name[KEY_LENGTH];
    U32 width;
    U32 height;
    bbTree widget_tree;
    bbGraphicsWindow* graphics_window;

} bbWindow;


bbFlag bbWindow_new(bbGUI_app *gui_app, U32 index, U32 width, U32 height, const char* name);

bbFlag bbWindow_lookup(bbGUI_app *gui_app, U32* index, const char* window_key);
bbFlag bbWindow_draw(bbGUI_app *gui_app, U32 index);
bbFlag bbWindows_draw(bbGUI_app *gui_app);

bbFlag bbWindow_resizeWidgets(bbGUI_app *gui_app, U32 index, U32 width, U32 height);


#endif //BB_WINDOW_H