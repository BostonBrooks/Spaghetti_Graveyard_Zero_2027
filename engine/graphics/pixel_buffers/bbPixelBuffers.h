#ifndef BB_PIXEL_BUFFERS_H
#define BB_PIXEL_BUFFERS_H

#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct {
    GLuint shared_texture;
    GLuint shared_fbo;
    GLenum internal_format;

    U32 width;
    U32 height;

    bbHandle dictionary_handle;

    //Optional window presentation
    sfWindow* window;
    GLuint local_fbo;
} bbPixelBuffer;

typedef struct {
    bbSegmentedPool* pool;
    bbDictionary* dict;
} bbPixelBuffers;

bbFlag bbPixelBuffers_init(bbPixelBuffers* pixel_buffers);

bbFlag bbPixelBuffer_new(
    bbPixelBuffers* pixel_buffers,
    bbPixelBuffer** pixel_buffer,
    bbHandle* handle,
    U32 width, U32 height,
    GLenum internal_format,
    const char* key);

bbFlag bbPixelBuffer_newWindow(
    bbGraphics_app* graphics_app,
    bbHandle* handle, U32 width, U32 height, char* key);

bbFlag bbPixelBuffer_resize(
    bbGraphics_app* graphics_app,
    bbPixelBuffer* buffer, U32 width, U32 height);

bbFlag bbPixelBuffer_newFromFile(
    bbPixelBuffers* pixel_buffers,
    const char* file_name,
    const char* key,
    bbPixelBuffer** buffer,
    bbHandle* handle);


static inline bbFlag bbPixelBuffer_lookup(
    bbPixelBuffers* buffers,
    bbHandle handle,
    bbPixelBuffer** buffer) {
    return bbSegmentedPool_lookup(buffers->pool,handle,(void**)buffer);
}
#endif //BB_PIXEL_BUFFERS_H