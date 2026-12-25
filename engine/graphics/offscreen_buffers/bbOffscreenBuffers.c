#include "engine/graphics/offscreen_buffers/bbOffscreenBuffers.h"

#include <stdalign.h>
#include <string.h>

#include "engine/common/bbDiagnostics.h"


bbFlag bbOffscreenBuffers_init(bbOffscreenBuffers *offscreen_buffers) {
    bbTry(bbSegmentedPool_new(
        &offscreen_buffers->pool,
        sizeof(bbOffscreenBuffer),
        alignof(bbOffscreenBuffer),
        256,
        33,
        NULL,
        NULL));

    bbTry(bbDictionary_new(
        &offscreen_buffers->dict, 193, 8));


    return bbSuccess;
}

///current context should be graphics_app.default_context
bbFlag bbOffscreenBuffer_new(
    bbOffscreenBuffers* offscreen_buffers,
    bbOffscreenBuffer** buffer,
    bbHandle* handle,
    U32 width, U32 height,
    GLenum internal_format,
    const char* key)

{
    bbAssert(offscreen_buffers!= NULL, "Passing null offscreen buffers pointer\n");
    bbAssert(key != NULL, "Passing null key / buffer name\n");
    bbAssert(width > 0 && height > 0);

    bbHandle new_handle;
    bbOffscreenBuffer* new_buffer;

    bbTry(bbSegmentedPool_alloc(
        offscreen_buffers->pool,
        &new_handle,
        (void**)&new_buffer));


    new_buffer->width = width;
    new_buffer->height = height;

    ////// Create texture, framebuffer ///////////////////

    GLuint texture, framebuffer;

    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    glTextureStorage2D(
        texture, 1, internal_format, width, height);

    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glCreateFramebuffers(1, &framebuffer);

    glNamedFramebufferTexture(
        framebuffer,
        GL_COLOR_ATTACHMENT0,
        texture,
        0);

    bbAssert(
        glCheckNamedFramebufferStatus(framebuffer, GL_FRAMEBUFFER)
        == GL_FRAMEBUFFER_COMPLETE);

    const float green[] = {0.f, 1.f, 0.f, 1.f};

    glClearNamedFramebufferfv(
        framebuffer, GL_COLOR, 0, green);

    bbDebug("Creating buffer texture texture %u\n",
        texture);

    new_buffer->texture_id = texture;
    new_buffer->framebuffer_id = framebuffer;

    //TODO internal format is hard coded
    new_buffer->internal_format = internal_format;

    ///////////////////////////////////////////////////////

    bbHandle dict_handle = {0};
    if (strcmp(key, "ANON") != 0) {
        //A good candidate for bbTryGoto - free the allocated buffer
        bbTry(bbDictionary_add(offscreen_buffers->dict,
            key, new_handle,&dict_handle));
    }

    new_buffer->dictionary_handle = dict_handle;

    if (buffer != NULL) {*buffer = new_buffer;}
    if (handle != NULL) {*handle = new_handle;}

    return bbSuccess;

}
