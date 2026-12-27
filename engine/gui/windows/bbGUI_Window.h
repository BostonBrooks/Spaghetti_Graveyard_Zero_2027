#ifndef BB_WINDOW_H
#define BB_WINDOW_H

#include  "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/storage/tree/bbTree.h"
#include "engine/common/bbString.h"
typedef struct bbGUI_app bbGUI_app;
typedef struct bbRenderingPipeline bbRenderingPipeline;

typedef struct bbGUI_Window
{
    char name[KEY_LENGTH];
    U32 width;
    U32 height;
    bbTree widget_tree;
    bbRenderingPipeline* rendering_pipeline;

} bbGUI_Window;


bbFlag bbGUI_Window_new(bbGUI_app *gui_app, U32 index, U32 width, U32 height, const char* name);

bbFlag bbGUI_Window_lookup(bbGUI_app *gui_app, U32* index, const char* window_key);
bbFlag bbGUI_Window_draw(bbGUI_app *gui_app, U32 index);
bbFlag bbGUI_Windows_draw(bbGUI_app *gui_app);

bbFlag bbGUI_Window_resizeWidgets(bbGUI_app *gui_app, U32 index, U32 width, U32 height);


#endif //BB_WINDOW_H