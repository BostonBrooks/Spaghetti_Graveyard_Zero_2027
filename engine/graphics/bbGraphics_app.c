#include <stdlib.h>
#include <string.h>
#include "engine/graphics/bbGraphics_app.h"
#include "engine/common/bbDiagnostics.h"


static void APIENTRY bbGL_debugCallback(
    GLenum source,
    GLenum type,
    GLuint id,
    GLenum severity,
    GLsizei length,
    const GLchar* message,
    const void* userParam);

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


    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(bbGL_debugCallback, NULL);

    glDebugMessageControl(
    GL_DONT_CARE,
    GL_DONT_CARE,
    GL_DEBUG_SEVERITY_NOTIFICATION,
    0, NULL, GL_FALSE
);

    graphics_app->default_context = context;

    GLint max_texture_units;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &max_texture_units);
    printf("max texture units: %d\n", max_texture_units);
    graphics_app->max_texture_units = max_texture_units;



    flag = bbTextureHeap_new(&graphics_app->heap,atlas_width,atlas_height,layers_per_segment);
    bbAssert(flag == bbSuccess, "bbTextureHeap_new failed\n");
    flag = bbDictionary_new(&graphics_app->textures.names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    flag = bbDictionary_new(&graphics_app->widget_sprites.names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    flag = bbDictionary_new(&graphics_app->world_sprites.names,19,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");

    bbAssert(!bbPixelBuffers_init(&graphics_app->pixel_buffers));

    bbAssert(!bbVertexArrays_init(&graphics_app->vertex_arrays));

    bbAssert(!bbRenderPass_init(&graphics_app->render_pass));



    return bbSuccess;
}

static U32 bbGraphics_getEmptyTexturesSlot(bbGraphics_app* app) {
    U32 i = 0;
    U32 old_capacity = app->textures.capacity;

    for (; i < old_capacity; i++) {
        if (app->textures.tables[i] == NULL) { return i;}
    }

    U32 new_capacity = old_capacity == 0 ?
                           8 : old_capacity * 2;

    bbTextures** new_textures = realloc(app->textures.tables, new_capacity * sizeof(bbTextures*));
    bbAssert(new_textures != NULL, "realloc failed\n");

    for (U32 j = old_capacity; j < new_capacity; j++) {
        new_textures[j] = NULL;
    }

    app->textures.tables = new_textures;
    app->textures.capacity = new_capacity;
    return i;

}


bbFlag bbGraphics_getTexturesByIndex(bbGraphics_app* app, bbTextures** textures, U32 index) {
    bbAssert(textures != NULL, "Passing null return reference\n");
    bbAssert(app!=NULL, "passing null bbGraphics_app\n");
    if (index == NO_INDEX) {
        *textures = NULL;
        return bbNullHandle;
    }
    bbAssert(index < app->textures.capacity,
        "Array index out of bounds\n");
    bbTextures* found_textures = app->textures.tables[index];
    bbAssert(found_textures != NULL,
        "index points to null element\n");

    *textures = found_textures;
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
        app->textures.names,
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
        flag = bbDictionary_add(app->textures.names,name,slot_handle,NULL);
        bbAssert(flag == bbSuccess,
            "bbDictionary_add failed, probable name collision\n");
    }
    app->textures.tables[slot] = new_textures;
    if (textures!=NULL) *textures = new_textures;
    if (index != NULL) *index = slot;
    return bbSuccess;
}


static U32 bbGraphics_getEmptyWidgetSpritesSlot(bbGraphics_app* app) {
    U32 i = 0;
    U32 old_capacity = app->widget_sprites.capacity;
    for (; i < old_capacity; i++) {
        if (app->widget_sprites.tables[i] == NULL) { return i;}
    }

    U32 new_capacity = old_capacity == 0 ?
                           8 : old_capacity * 2;

    bbWidgetSprites** new_widget_sprites = realloc(app->widget_sprites.tables, new_capacity * sizeof(bbWidgetSprites*));
    bbAssert(new_widget_sprites != NULL, "realloc failed\n");

    for (U32 j = old_capacity; j < new_capacity; j++) {
        new_widget_sprites[j] = NULL;
    }

    app->widget_sprites.tables = new_widget_sprites;
    app->widget_sprites.capacity = new_capacity;
    return i;

}


bbFlag bbGraphics_getWidgetSpritesByIndex(bbGraphics_app* app, bbWidgetSprites** sprites, U32 index) {

    bbAssert(app!=NULL, "passing null bbGraphics_app\n");
    bbAssert(sprites != NULL, "Passing null return reference\n");
    if (index == NO_INDEX) {
        *sprites = NULL;
        return bbNullHandle;
    }
    bbAssert(index < app->widget_sprites.capacity,
        "Array index out of bounds\n");
    bbWidgetSprites* found_sprites = app->widget_sprites.tables[index];
    bbAssert(found_sprites != NULL,
        "index points to null element\n");

    *sprites = found_sprites;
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
        app->widget_sprites.names,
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
        flag = bbDictionary_add(app->widget_sprites.names,name,slot_handle,NULL);
        bbAssert(flag == bbSuccess,
            "bbDictionary_add failed, probable name collision\n");
    }
    app->widget_sprites.tables[slot] = new_sprites;
    if (sprites != NULL) *sprites = new_sprites;
    if (index != NULL) *index = slot;
    return bbSuccess;
}


static U32 bbGraphics_getEmptyWorldSpritesSlot(bbGraphics_app* app) {
    U32 i = 0;
    U32 old_capacity = app->world_sprites.capacity;
    for (; i < old_capacity; i++) {
        if (app->world_sprites.tables[i] == NULL) { return i;}
    }

    U32 new_capacity = old_capacity == 0 ?
                           8 : old_capacity * 2;

    bbWorldSprites** new_world_sprites = realloc(app->world_sprites.tables, new_capacity * sizeof(bbWorldSprites*));
    bbAssert(new_world_sprites != NULL, "realloc failed\n");

    for (U32 j = old_capacity; j < new_capacity; j++) {
        new_world_sprites[j] = NULL;
    }

    app->world_sprites.tables = new_world_sprites;
    app->world_sprites.capacity = new_capacity;
    return i;

}


bbFlag bbGraphics_getWorldSpritesByIndex(bbGraphics_app* app, bbWorldSprites** sprites, U32 index) {

    bbAssert(app!=NULL, "passing null bbGraphics_app\n");
    bbAssert(sprites != NULL, "Passing null return reference\n");
    if (index == NO_INDEX) {
        *sprites = NULL;
        return bbNullHandle;
    }
    bbAssert(index < app->world_sprites.capacity,
        "Array index out of bounds\n");
    bbWorldSprites* found_sprites = app->world_sprites.tables[index];
    bbAssert(found_sprites != NULL,
        "index points to null element\n");

    *sprites = found_sprites;
    return bbSuccess;
}


bbFlag bbGraphics_getWorldSprites(
    bbGraphics_app* app,
    bbWorldSprites** sprites,
    U32* index,
    const char* name) {
    bbAssert(app != NULL && name != NULL,
    "Passing null arguments to bbGraphics_getWorldSprites");

    if (strcmp(name,"NULL") == 0) {
        if (sprites != NULL) *sprites = NULL;
        if (index != NULL) *index = NO_INDEX;
        return bbNullHandle;
    }
    bbHandle handle;

    bbFlag flag = bbDictionary_lookup(
        app->world_sprites.names,
        name,
        &handle,
        NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");
    bbAssert(handle.u64 <= UINT32_MAX, "Dictionary handle way out of bounds\n");

    bbWorldSprites* found_sprites;
    bbGraphics_getWorldSpritesByIndex(app, &found_sprites, handle.u64);


    if (sprites != NULL) *sprites = found_sprites;
    if (index != NULL) *index = handle.u64;
    return bbSuccess;

}


bbFlag bbGraphics_newWorldSprites(
    bbGraphics_app* app,
    bbWorldSprites** sprites,
    U32* index,
    U32 textures,
    U32 parent,
    const char* name) {

    bbAssert(app != NULL &&
        name != NULL,
        "Passing null arguments to bbGraphics_newWorldSprites\n");

    bbAssert(strcmp(name,"NULL") != 0,
        "world_sprites lookup table name cannot be 'NULL'");

    bbTextures* textures_ptr;
    bbFlag flag = bbGraphics_getTexturesByIndex(app, &textures_ptr, textures);
    bbAssert(flag == bbSuccess, "bbGraphics_getTexturesByIndex failed\n");

    bbWorldSprites* parent_ptr;
    bbGraphics_getWorldSpritesByIndex(app, &parent_ptr, parent);



    bbWorldSprites* new_sprites = malloc(sizeof(bbWorldSprites));
    bbAssert(new_sprites != NULL, "malloc failed\n");

    flag = bbWorldSprites_init(new_sprites,parent_ptr,textures_ptr);
    bbAssert(flag == bbSuccess, " bbWorldSprites_init failed\n");


    U32 slot = bbGraphics_getEmptyWorldSpritesSlot(app);

    if (strcmp(name, "ANON") != 0) {
        bbHandle slot_handle = {.u64 = slot};
        flag = bbDictionary_add(app->world_sprites.names,name,slot_handle,NULL);
        bbAssert(flag == bbSuccess,
            "bbDictionary_add failed, probable name collision\n");
    }
    app->world_sprites.tables[slot] = new_sprites;
    if (sprites != NULL) *sprites = new_sprites;
    if (index != NULL) *index = slot;
    return bbSuccess;
}

static void APIENTRY bbGL_debugCallback(
    GLenum source,
    GLenum type,
    GLuint id,
    GLenum severity,
    GLsizei length,
    const GLchar* message,
    const void* userParam)
{
    fprintf(stderr, "OpenGL: %s\n", message);
    if (type == GL_DEBUG_TYPE_ERROR)
    {
        bbDebug("OpenGL error: %s", message);
        bbAssert(false);
    }
}