#ifndef BB_VERTEX_ARRAY_H
#define BB_VERTEX_ARRAY_H


#include "engine/dependencies/CSFML.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbIntTypes.h"
#include "engine/geometry/bbHeightMap.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedPool.h"


typedef struct bbGraphics_app bbGraphics_app;


typedef struct {
    GLfloat i, j, k;
} bbVertex;

typedef struct {
    GLuint vao;
    GLuint vbo;
    U32 vertex_count;
    U32 buffer_capacity;
    GLenum primitive_type;
    bbHandle dictionary_handle;
} bbVertexArray;


typedef struct {
    bbSegmentedPool* pool;
    bbDictionary* dict;
} bbVertexArrays;


bbFlag bbVertexArrays_init(bbVertexArrays* vertex_arrays);

bbFlag bbVertexArray_new(
    bbGraphics_app* graphics_app,//Not sure if i need this yet
    bbVertexArrays* arrays,
    bbVertexArray** array,
    bbHandle* handle,
    U32 buffer_capacity,
    const char* key);

bbFlag bbVertexArray_newFromHeightMap(
    bbGraphics_app* graphics_app,
    const bbHeightMap* height_map,
    bbSquareCoords square,
    bbVertexArray** array,
    bbHandle* handle);



static inline bbFlag bbVertexArray_lookup(
    bbVertexArrays* arrays,
    bbHandle handle,
    bbVertexArray** array) {
    return bbSegmentedPool_lookup(arrays->pool,handle,(void**)array);
}
#endif //BB_VERTEX_ARRAY_H