// The graphics stack is not thread-safe.
// Each bbGraphics_app instance may be accessed by
// only its owning thread.

#ifndef BB_GRAPHICS_H
#define BB_GRAPHICS_H

#define NO_INDEX UINT32_MAX
#include "widget_sprites/bbWidgetSprite.h"
#include "texture_heap/bbTextureHeap.h"
#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "vertex_arrays/bbVertexArray.h"

#include "engine/graphics/render_pass/bbRenderPass.h"

typedef struct bbGUI_app bbGUI_app;

typedef struct bbLua_app bbLua_app;
typedef struct bbRenderingPipeline bbRenderingPipeline;

#define BB_MAX_WINDOWS 4


typedef struct bbGraphics_app{

    //bbGUI_app* gui_app;
    //bbLua_app* lua_graphics;

    sfContext* default_context;
    //This is the heap that stores texture data
    bbTextureHeap* heap;

    //Each bbTextures is a lookup table containing texture filenames
    //A null pointer is unused and may be overwritten
    bbTextures** textures;
    //keep track of the number of bbTextures pointers are allocated
    U32 textures_capacity;
    //each lookup table has a name
    bbDictionary* textures_names;

    //Each bbWidgetSprites is a lookup table containing sprite definittions
    //A null pointer is unused and may be overwritten
    bbWidgetSprites** widget_sprites;
    //keep track of the number of bbWidgetSprites pointers are allocated
    U32 widget_sprites_capacity;
    //each lookup table has a name
    bbDictionary* widget_sprites_names;

    bbRenderingPipeline* windows[BB_MAX_WINDOWS];

    bbPixelBuffers pixel_buffers;

    bbVertexArrays vertex_arrays;

    bbRenderPass render_pass;

} bbGraphics_app ;

bbFlag bbGraphics_init(bbGraphics_app* graphics_app,
    U32 atlas_width,
    U32 atlas_height,
    U32 layers_per_segment);

bbFlag bbGraphics_destroy(bbGraphics_app* app);

bbFlag bbGraphics_getTexturesByIndex(
    bbGraphics_app* app,
    bbTextures** textures,
    U32 index);

bbFlag bbGraphics_getWidgetSpritesByIndex(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    U32 index);


///allow parent == "NULL" but not parent == NULL
bbFlag bbGraphics_newTextures(
    bbGraphics_app* app,
    bbTextures** textures,
    U32* index,
    U32 parent,
    const char* name,
    const char* directory);

bbFlag bbGraphics_getTextures(
    bbGraphics_app* app,
    bbTextures** textures,
    U32* index,
    const char* name);

bbFlag bbGraphics_newWidgetSprites(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    U32* index,
    U32 textures,
    U32 parent,
    const char* name);

bbFlag bbGraphics_getWidgetSprites(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    U32* index,
    const char* name) ;





#endif //BB_GRAPHICS_H