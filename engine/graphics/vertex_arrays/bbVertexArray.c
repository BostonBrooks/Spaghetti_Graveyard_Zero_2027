#include "engine/graphics/vertex_arrays/bbVertexArray.h"

#include <stdalign.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics_app.h"


bbFlag bbVertexArrays_init(bbVertexArrays* vertex_arrays) {

    bbTry(bbSegmentedPool_new(
    &vertex_arrays->pool,
    sizeof(bbVertexArray),
    alignof(bbVertexArray),
    256,
    35,
    NULL,
    NULL));

    bbTry(bbDictionary_new(
        &vertex_arrays->dict, 193, 8));


    return bbSuccess;
}

bbFlag bbVertexArray_new(
    bbGraphics_app* graphics_app,//Not sure if i need this yet
    bbVertexArrays* arrays,
    bbVertexArray** array,
    bbHandle* handle,
    U32 buffer_capacity,
    const char* key) {

    bbAssert(buffer_capacity > 0);

    bbHandle array_handle;
    bbVertexArray* new_array;

    bbTry(bbSegmentedPool_alloc(
    arrays->pool,
    &array_handle,
    (void**)&new_array));

    new_array->buffer_capacity = buffer_capacity;
    new_array->primitive_type = GL_TRIANGLES;
    new_array->vertex_count = 0;

    sfContext_setActive(graphics_app->default_context, sfTrue);

    glCreateVertexArrays(1, &new_array->vao);
    glCreateBuffers(1, &new_array->vbo);

    glNamedBufferStorage(
    new_array->vbo,
    buffer_capacity * sizeof(bbVertex),
    NULL,
    GL_DYNAMIC_STORAGE_BIT);

    glVertexArrayVertexBuffer(
    new_array->vao,
    0, // Binding index
    new_array->vbo,
    0, // Offset
    sizeof(bbVertex)); // Stride

    //How am I going?
    // Position
    glEnableVertexArrayAttrib(new_array->vao, 0);

    glVertexArrayAttribFormat(
        new_array->vao, 0, 3,
        GL_FLOAT, GL_FALSE, 0);

    glVertexArrayAttribBinding(new_array->vao, 0, 0);

    bbHandle dict_handle = {0};
    if (strcmp(key, "ANON") != 0) {
        //A good candidate for bbTryGoto - free the allocated buffer
        bbTry(bbDictionary_add(arrays->dict,
            key, array_handle,&dict_handle));
    }

    new_array->dictionary_handle = dict_handle;

    if (array != NULL) {*array = new_array;}
    if (handle != NULL) {*handle = array_handle;}


    return bbSuccess;
}

bbFlag bbVertexArray_newFromHeightMap(
    bbGraphics_app* graphics_app,
    const bbHeightMap* height_map,
    bbSquareCoords square,
    bbVertexArray** array,
    bbHandle* handle) {

    bbAssert(graphics_app != NULL && height_map != NULL && (handle != NULL || array != NULL));

    U32 buffer_capacity = TILES_PER_SQUARE * TILES_PER_SQUARE * 6;
    bbVertex vertices[buffer_capacity];

    bbVertexArray* new_array;
    bbHandle array_handle;

    bbFlag flag = bbVertexArray_new(graphics_app,
        &graphics_app->vertex_arrays,
        &new_array,&array_handle,
        buffer_capacity,
        "ANON");

    bbAssert(flag == bbSuccess);

    U32 index = 0;

    //j is descending because we are going from further to nearer
    for (I32 j = TILES_PER_SQUARE - 1; j >= 0 ; j--) {
        for (I32 i = 0; i < TILES_PER_SQUARE; i++) {
            bbTileVertices tile_vertices;
            bbTileCoords tile_coords;
            tile_coords.i = (I32)square.i * TILES_PER_SQUARE + i;
            tile_coords.j = (I32)square.j * TILES_PER_SQUARE + j;

            bbHeightMap_getTileVertices(
                height_map,
                tile_coords,
                tile_vertices);


            for (U32 k = 0; k < 6; k++) {
                vertices[index].i = tile_vertices[k].i;
                vertices[index].j = tile_vertices[k].j;
                vertices[index].k = tile_vertices[k].k;

                index++;
            }

        }
    }

    new_array->vertex_count = index;

    bbAssert(index == buffer_capacity);

    glNamedBufferSubData(
    new_array->vbo,
    0,
    sizeof(vertices),
    vertices);

    if(handle != NULL) *handle = array_handle;
    if(array != NULL) *array = new_array;


    return bbSuccess;
}


bbFlag bbVertexArray_lookup(
    bbVertexArrays* arrays,
    bbHandle handle,
    bbVertexArray** array) {
    return bbSegmentedPool_lookup(arrays->pool,handle,(void**)array);
}