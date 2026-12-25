#ifndef BB_OFFSCREEN_BUFFERS_H
#define BB_OFFSCREEN_BUFFERS_H

#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

typedef struct {
    GLuint texture_id;
    GLuint framebuffer_id;
    GLenum internal_format;
    U32 width;
    U32 height;
    bbHandle dictionary_handle;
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