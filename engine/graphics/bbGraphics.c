#include "engine/graphics/bbGraphics.h"

#include "engine/common/bbTerminal.h"

#define BB_HEAP_WIDTH 1024

bbFlag bbGraphics_init(bbGraphics_app* app,
    U32 atlas_width,
    U32 atlas_height,
    U32 layers_per_segment) {
    *app = (bbGraphics_app){0};
    bbFlag flag;
    flag = bbTextureHeap_new(&app->heap,atlas_width,atlas_height,layers_per_segment);
    bbAssert(flag == bbSuccess, "bbTextureHeap_new failed\n");
    flag = bbDictionary_new(&app->textures_names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    flag = bbDictionary_new(&app->widget_sprites_names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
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
        if (app->textures[i] == NULL) { return i;}
    }

    U32 new_capacity = old_capacity == 0 ?
                           8 : old_capacity * 2;

    bbWidgetSprites** new_widget_sprites = realloc(app->widget_sprites, new_capacity * sizeof(bbWidgetSprites*));
    bbAssert(new_widget_sprites != NULL, "realloc failed\n");

    for (U32 j = old_capacity; j < new_capacity; j++) {
        new_widget_sprites[j] = NULL;
    }

    app->widget_sprites = new_widget_sprites;
    app->app->widget_sprites_capacity = new_capacity;
    return i;

}


bbFlag bbGraphics_getTextures(
    bbGraphics_app* app,
    bbTextures** textures,
    const char* name)
{
    bbAssert(app != NULL && textures != NULL && name != NULL,
        "Passing null arguments to bbGraphics_getTextures");

    if (strcmp(name,"NULL") == 0) {
        *textures = NULL;
        return bbNull;
    }
    bbHandle handle;

    bbFlag flag = bbDictionary_lookup(
        app->textures_names,
        name,
        &handle,
        NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");
    bbAssert(handle.u64 < app->textures_capacity,
        "returned index out of bounds\n");

    bbTextures* found_textures = app->textures[handle.u64];
    bbAssert(found_textures != NULL,
        "name points to null textures lookup table\n");
    *textures = found_textures;
    return bbSuccess;

}

bbFlag bbGraphics_newTextures(
    bbGraphics_app* app,
    bbTextures** textures,
    const char* parent,
    const char* name,
    const char* directory)
{

    bbAssert(app != NULL &&
        textures != NULL &&
        parent != NULL &&
        name != NULL &&
        directory != NULL,
        "Passing null arguments to bbGraphics_newTextures");

    bbAssert(strcmp(name,"NULL") != 0,
        "textures lookup table name cannot be 'NULL'");

    bbFlag flag;
    bbTextures* parent_textures;
    bbGraphics_getTextures(app,&parent_textures,parent);



    bbTextures* new_textures = malloc(sizeof(bbTextures));
    bbAssert(new_textures != NULL, "malloc failed\n");
    flag = bbTextures_init(new_textures,parent_textures,app->heap,directory);
    bbAssert(flag == bbSuccess, "bbTextures_init failed\n");


    U32 slot = bbGraphics_getEmptyTexturesSlot(app);
    bbHandle slot_handle = {.u64 = slot};
    flag = bbDictionary_add(app->textures_names,name,slot_handle,NULL);
    bbAssert(flag == bbSuccess,
        "bbDictionary_add failed, probable name collision\n");

    app->textures[slot] = new_textures;
    *textures = new_textures;

    return bbSuccess;
}


bbFlag bbGraphics_getWidgetSprites(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    const char* name) {
    bbAssert(app != NULL && sprites != NULL && name != NULL,
    "Passing null arguments to bbGraphics_getWidgetSprites");

    if (strcmp(name,"NULL") == 0) {
        *sprites = NULL;
        return bbNull;
    }
    bbHandle handle;

    bbFlag flag = bbDictionary_lookup(
        app->widget_sprites_names,
        name,
        &handle,
        NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");
    bbAssert(handle.u64 < app->widget_sprites_capacity,
        "returned index out of bounds\n");

    bbWidgetSprites* found_sprites = app->widget_sprites[handle.u64];
    bbAssert(found_sprites != NULL,
        "name points to null widget sprites lookup table\n");
    *sprites = found_sprites;
    return bbSuccess;

}


bbFlag bbGraphics_newWidgetSprites(
    bbGraphics_app* app,
    bbWidgetSprites** sprites,
    const char* textures,
    const char* parent,
    const char* name) {

    bbAssert(app != NULL &&
        sprites != NULL &&
        textures != NULL &&
        parent != NULL &&
        name != NULL,
        "Passing null arguments to bbGraphics_newWidgetSprites\n");

    bbAssert(strcmp(name,"NULL") != 0,
        "sprites lookup table name cannot be 'NULL'");

    bbTextures* textures_ptr;
    bbFlag flag = bbGraphics_getTextures(app,&textures_ptr,textures);

    bbAssert(flag == bbSuccess,
        "bbGraphics_getTextures failed\n");

    bbWidgetSprites* parent_ptr;
    flag = bbGraphics_getWidgetSprites(app,&parent_ptr,parent);
    bbAssert(flag == bbSuccess || flag == bbNull,
        "unexpected flag from bbGraphics_getWidgetSprites\n");



    bbWidgetSprites* new_sprites = malloc(sizeof(bbWidgetSprites));
    bbAssert(new_sprites != NULL, "malloc failed\n");

    flag = bbWidgetSprites_init(new_sprites,parent_ptr,textures_ptr);
    bbAssert(flag == bbSuccess, " bbWidgetSprites_init failed\n");


    U32 slot = bbGraphics_getEmptyWidgetSpritesSlot(app);
    bbHandle slot_handle = {.u64 = slot};
    flag = bbDictionary_add(app->widget_sprites_names,name,slot_handle,NULL);
    bbAssert(flag == bbSuccess,
        "bbDictionary_add failed, probable name collision\n");

    app->widget_sprites[slot] = new_sprites;
    *sprites = new_sprites;

    return bbSuccess;
}
