#ifndef BB_OFFSCREEN_BUFFERS_H
#define BB_OFFSCREEN_BUFFERS_H

#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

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
} bbOffscreenBuffer;

typedef struct {
    bbSegmentedPool* pool;
    bbDictionary* dict;
} bbOffscreenBuffers;

bbFlag bbOffscreenBuffers_init(bbOffscreenBuffers* offscreen_buffers);

bbFlag bbOffscreenBuffer_new(
    bbOffscreenBuffers* offscreen_buffers,
    bbOffscreenBuffer** buffer,
    bbHandle* handle,
    U32 width, U32 height,
    GLenum internal_format,
    const char* key);

#endif //BB_OFFSCREEN_BUFFERS_H