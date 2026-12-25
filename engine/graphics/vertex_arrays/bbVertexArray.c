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