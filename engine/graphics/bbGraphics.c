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