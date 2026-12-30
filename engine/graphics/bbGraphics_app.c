#include <stdlib.h>
#include <string.h>
#include "engine/graphics/bbGraphics_app.h"
#include "engine/common/bbDiagnostics.h"


bbFlag bbGraphics_init(bbGraphics_app* graphics_app,
                       U32 atlas_width,
                       U32 atlas_height,
                       U32 layers_per_segment) {

    bbAssert(graphics_app!=NULL, "passing null bbGraphics_app\n");

    *graphics_app = (bbGraphics_app){0};
    bbFlag flag;

    sfContext* context = sfContext_create();
    bbAssert(context!= NULL);
    sfContext_setActive(context,sfTrue);
    graphics_app->default_context = context;

    flag = bbTextureHeap_new(&graphics_app->heap,atlas_width,atlas_height,layers_per_segment);
    bbAssert(flag == bbSuccess, "bbTextureHeap_new failed\n");
    flag = bbDictionary_new(&graphics_app->textures_names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    flag = bbDictionary_new(&graphics_app->widget_sprites_names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");

    bbAssert(!bbPixelBuffers_init(&graphics_app->pixel_buffers));

    bbAssert(!bbVertexArrays_init(&graphics_app->vertex_arrays));

    bbAssert(!bbRenderPass_init(&graphics_app->render_pass));
    return bbSuccess;
}

static U32 bbGraphics_getEmptyTexturesSlot(bbGraphics_app* app) {
    U32 i = 0;
    U32 old_capacity = app->textures_capacity;

    for (; i < old_capacity; i++) {
        if (app->textures[i] == NULL) { return i;}
    }

    U32 new_capacity = old_capacity == 0 ?
                           8 : old_capacity * 2;

    bbTextures** new_textures = realloc(app->textures, new_capacity * sizeof(bbTextures*));
    bbAssert(new_textures != NULL, "realloc failed\n");

    for (U32 j = old_capacity; j < new_capacity; j++) {
        new_textures[j] = NULL;
    }

    app->textures = new_textures;
    app->textures_capacity = new_capacity;
    return i;

}


static U32 bbGraphics_getEmptyWidgetSpritesSlot(bbGraphics_app* app) {
    U32 i = 0;
    U32 old_capacity = app->widget_sprites_capacity;
    for (; i < old_capacity; i++) {
        if (app->widget_sprites[i] == NULL) { return i;}
    }

    U32 new_capacity = old_capacity == 0 ?
                           8 : old_capacity * 2;

    bbWidgetSprites** new_widget_sprites = realloc(app->widget_sprites, new_capacity * sizeof(bbWidgetSprites*));
    bbAssert(new_widget_sprites != NULL, "realloc failed\n");

    for (U32 j = old_capacity; j < new_capacity; j++) {
        new_widget_sprites[j] = NULL;
    }

    app->widget_sprites = new_widget_sprites;
    app->widget_sprites_capacity = new_capacity;
    return i;

}

bbFlag bbGraphics_getTexturesByIndex(bbGraphics_app* app, bbTextures** textures, U32 index) {
    bbAssert(textures != NULL, "Passing null return reference\n");
    bbAssert(app!=NULL, "passing null bbGraphics_app\n");
    if (index == NO_INDEX) {
        *textures = NULL;
        return bbNullHandle;
    }
    bbAssert(index < app->textures_capacity,
        "Array index out of bounds\n");
    bbTextures* found_textures = app->textures[index];
    bbAssert(found_textures != NULL,
        "index points to null element\n");

    *textures = found_textures;
    return bbSuccess;
}


bbFlag bbGraphics_getWidgetSpritesByIndex(bbGraphics_app* app, bbWidgetSprites** sprites, U32 index) {

    bbAssert(app!=NULL, "passing null bbGraphics_app\n");
    bbAssert(sprites != NULL, "Passing null return reference\n");
    if (index == NO_INDEX) {
        *sprites = NULL;
        return bbNullHandle;
    }
    bbAssert(index < app->widget_sprites_capacity,
        "Array index out of bounds\n");
    bbWidgetSprites* found_sprites = app->widget_sprites[index];
    bbAssert(found_sprites != NULL,
        "index points to null element\n");

    *sprites = found_sprites;
    return bbSuccess;
}

bbFlag bbGraphics_getTextures(
    bbGraphics_app* app,
    bbTextures** textures,
    U32* index,
    const char* name)
{
    bbAssert(app != NULL && name != NULL,
        "Passing null arguments to bbGraphics_getTextures");

    if (strcmp(name,"NULL") == 0) {
        if (textures != NULL) *textures = NULL;
        if (index != NULL) *index = NO_INDEX;
        return bbNullHandle;
    }
    bbHandle handle;

    bbFlag flag = bbDictionary_lookup(
        app->textures_names,
        name,
        &handle,
        NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");

    bbAssert(handle.u64 <= UINT32_MAX, "Dictionary handle way out of bounds\n");
    bbTextures* found_textures;
    bbGraphics_getTexturesByIndex( app, &found_textures, handle.u64);

    if (index != NULL) *index = handle.u64;
    if (textures != NULL) *textures = found_textures;
    return bbSuccess;

}

bbFlag bbGraphics_newTextures(
    bbGraphics_app* app,
    bbTextures** textures,
    U32* index,
    U32 parent,
    const char* name,
    const char* directory)
{

    bbAssert(app != NULL &&
        name != NULL &&
        directory != NULL,
        "Passing null arguments to bbGraphics_newTextures");

    bbAssert(strcmp(name,"NULL") != 0,
        "textures lookup table name cannot be 'NULL'");

    bbFlag flag;
    bbTextures* parent_textures;

    bbGraphics_getTexturesByIndex( app, &parent_textures, parent);


    bbTextures* new_textures = malloc(sizeof(bbTextures));
    bbAssert(new_textures != NULL, "malloc failed\n");
    flag = bbTextures_init(new_textures,parent_textures,app->heap,directory);
    bbAssert(flag == bbSuccess, "bbTextures_init failed\n");


    U32 slot = bbGraphics_getEmptyTexturesSlot(app);

    if (strcmp(name,"ANON") != 0) {
        bbHandle slot_handle = {.u64 = slot};
        flag = bbDictionary_add(app->textures_names,name,slot_handle,NULL);
        bbAssert(flag == bbSuccess,
            "bbDictionary_add failed, probable name collision\n");
    }
    app->textures[slot] = new_textures;
    if (textures!=NULL) *textures = new_textures;
    if (index != NULL) *index = slot;
    return bbSuccess;
}


bbFlag bbGraphics_getWidgetSprites(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    U32* index,
    const char* name) {
    bbAssert(app != NULL && name != NULL,
    "Passing null arguments to bbGraphics_getWidgetSprites");

    if (strcmp(name,"NULL") == 0) {
        if (sprites != NULL) *sprites = NULL;
        if (index != NULL) *index = NO_INDEX;
        return bbNullHandle;
    }
    bbHandle handle;

    bbFlag flag = bbDictionary_lookup(
        app->widget_sprites_names,
        name,
        &handle,
        NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");
    bbAssert(handle.u64 <= UINT32_MAX, "Dictionary handle way out of bounds\n");

    bbWidgetSprites* found_sprites;
    bbGraphics_getWidgetSpritesByIndex(app, &found_sprites, handle.u64);


    if (sprites != NULL) *sprites = found_sprites;
    if (index != NULL) *index = handle.u64;
    return bbSuccess;

}


bbFlag bbGraphics_newWidgetSprites(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    U32* index,
    U32 textures,
    U32 parent,
    const char* name) {

    bbAssert(app != NULL &&
        name != NULL,
        "Passing null arguments to bbGraphics_newWidgetSprites\n");

    bbAssert(strcmp(name,"NULL") != 0,
        "widget_sprites lookup table name cannot be 'NULL'");

    bbTextures* textures_ptr;
    bbFlag flag = bbGraphics_getTexturesByIndex(app, &textures_ptr, textures);
    bbAssert(flag == bbSuccess, "bbGraphics_getTexturesByIndex failed\n");

    bbWidgetSprites* parent_ptr;
    bbGraphics_getWidgetSpritesByIndex(app, &parent_ptr, parent);



    bbWidgetSprites* new_sprites = malloc(sizeof(bbWidgetSprites));
    bbAssert(new_sprites != NULL, "malloc failed\n");

    flag = bbWidgetSprites_init(new_sprites,parent_ptr,textures_ptr);
    bbAssert(flag == bbSuccess, " bbWidgetSprites_init failed\n");


    U32 slot = bbGraphics_getEmptyWidgetSpritesSlot(app);

    if (strcmp(name, "ANON") != 0) {
        bbHandle slot_handle = {.u64 = slot};
        flag = bbDictionary_add(app->widget_sprites_names,name,slot_handle,NULL);
        bbAssert(flag == bbSuccess,
            "bbDictionary_add failed, probable name collision\n");
    }
    app->widget_sprites[slot] = new_sprites;
    if (sprites != NULL) *sprites = new_sprites;
    if (index != NULL) *index = slot;
    return bbSuccess;
}

