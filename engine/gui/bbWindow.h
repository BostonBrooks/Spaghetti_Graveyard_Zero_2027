#ifndef BB_WINDOW_H
#define BB_WINDOW_H


#define BB_MAX_WINDOWS 4
#include "engine/dependencies/CSFML.h"

#include "batched_rendering/bbRenderingBuffers.h"
#include "bbGUI.h"
#include "bbWidgets.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbString.h"
#include "engine/storage/tree/bbTree.h"

typedef struct bbGUI_app bbGUI_app;
typedef struct bbGraphicsWindow bbGraphicsWindow;

typedef struct bbWindow
{
    char name[KEY_LENGTH];
    bbGraphicsWindow *graphicsWindow;
    U32 height;
    U32 width;
    bbTree widget_tree;
    bbRenderingBuffers rendering_buffers;
    bbRenderingEnvironment rendering_environment;
} bbWindow;


bbFlag bbWindow_init(bbGUI_app *gui_app, U32 index, U32 height, U32 width, char* name);

bbFlag bbWindow_lookup(bbGUI_app *gui_app, U32* index, const char* window_key);
bbFlag bbWindow_draw(bbGUI_app *gui_app, U32 index);
bbFlag bbWindows_draw(bbGUI_app *gui_app);
bbFlag bbWindow_render(bbGUI_app *gui_app, U32 index);
bbFlag bbWindows_render(bbGUI_app *gui_app);
bbFlag bbWindows_display(bbGUI_app *gui_app);

bbFlag bbWindow_resizeWidgets(bbGUI_app *gui_app, U32 index, U32 height, U32 width);


#endif //BB_WINDOW_H