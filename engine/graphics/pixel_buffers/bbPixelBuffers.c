#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

#include <stdalign.h>
#include <string.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/dependencies/stb_image.h"
#include "engine/graphics/bbGraphics_app.h"


bbFlag bbPixelBuffers_init(bbPixelBuffers *pixel_buffers) {
    bbTry(bbSegmentedPool_new(
        &pixel_buffers->pool,
        sizeof(bbPixelBuffer),
        alignof(bbPixelBuffer),
        256,
        33,
        NULL,
        NULL));

    bbTry(bbDictionary_new(
        &pixel_buffers->dict, 193, 8));


    return bbSuccess;
}

///current context should be graphics_app.default_context
bbFlag bbPixelBuffer_new(
    bbPixelBuffers* pixel_buffers,
    bbPixelBuffer** pixel_buffer,
    bbHandle* handle,
    U32 width, U32 height,
    GLenum internal_format,
    const char* key)

{
    bbAssert(pixel_buffers!= NULL);
    bbAssert(key != NULL, "Passing null key / buffer name\n");
    bbAssert(width > 0 && height > 0);

    bbHandle new_handle;
    bbPixelBuffer* new_buffer;

    bbTry(bbSegmentedPool_alloc(
        pixel_buffers->pool,
        &new_handle,
        (void**)&new_buffer));


    new_buffer->width = width;
    new_buffer->height = height;
    new_buffer->window = NULL;
    new_buffer->local_fbo = 0;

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

    new_buffer->shared_texture = texture;
    new_buffer->shared_fbo = framebuffer;
    new_buffer->internal_format = internal_format;

    ///////////////////////////////////////////////////////

    bbHandle dict_handle = {0};
    if (strcmp(key, "ANON") != 0) {
        //A good candidate for bbTryGoto - free the allocated buffer
        bbTry(bbDictionary_add(pixel_buffers->dict,
            key, new_handle,&dict_handle));
    }

    new_buffer->dictionary_handle = dict_handle;

    if (pixel_buffer != NULL) {*pixel_buffer = new_buffer;}
    if (handle != NULL) {*handle = new_handle;}

    return bbSuccess;

}



bbFlag bbPixelBuffer_newWindow(bbGraphics_app* graphics_app, bbHandle* handle, U32 width, U32 height, char* key)
{
    bbAssert(graphics_app != NULL);
    bbAssert(handle != NULL);
    bbAssert(key != NULL, "Passing null key / buffer name\n");
    bbAssert(width > 0 && height > 0);

    bbPixelBuffers* pixel_buffers = &graphics_app->pixel_buffers;
    bbHandle new_handle;
    bbPixelBuffer* new_buffer;

    bbTry(bbSegmentedPool_alloc(
        pixel_buffers->pool,
        &new_handle,
        (void**)&new_buffer));



    sfVideoMode mode;

#ifdef BB_CSFML3
    mode.size.x = width;
    mode.size.y = height;
    mode.bitsPerPixel = 32;
#endif
#ifndef BB_CSFML3
    mode.width = width;
    mode.height = height;
    mode.bitsPerPixel = 32;
#endif

    sfWindow* window;
#ifdef BB_CSFML3
    window = sfWindow_create(mode, key, sfResize | sfClose,sfWindowed, NULL);
#endif
#ifndef BB_CSFML3
    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;

    window = sfWindow_create(mode, key, sfResize | sfClose, &settings);
#endif //BB_CSFML3

    bbAssert(window != NULL);
    sfContext* context = graphics_app->default_context;

    sfContext_setActive(context, sfTrue);
    bbDebug("OpenGL version: %s\n", glGetString(GL_VERSION));
    GLuint texture;
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    glTextureStorage2D(
        texture,1,GL_RGBA8,width,height);

    GLuint fbo;
    glCreateFramebuffers(1, &fbo);

    glNamedFramebufferTexture(
        fbo, GL_COLOR_ATTACHMENT0, texture, 0);

    bbAssert(glCheckNamedFramebufferStatus(
    fbo, GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);

    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    glClearColor(1.f, 0.f, 1.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glFinish();

    sfWindow_setActive(window, sfTrue);

    GLuint fbo2;
    glCreateFramebuffers(1, &fbo2);

    glNamedFramebufferTexture(
        fbo2, GL_COLOR_ATTACHMENT0, texture, 0);
    bbAssert(glCheckNamedFramebufferStatus(
    fbo2, GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);

    glBlitNamedFramebuffer(
        fbo2, 0,
        0, 0, width, height,
        0, 0, width, height,
        GL_COLOR_BUFFER_BIT, GL_NEAREST);

    sfWindow_display(window);

    sfContext_setActive(context, sfTrue);

    bbHandle dict_handle = {0};
    if (strcmp(key, "ANON") != 0) {
        //A good candidate for bbTryGoto - free the allocated buffer
        bbTry(bbDictionary_add(pixel_buffers->dict,
            key, new_handle,&dict_handle));
    }

    new_buffer->dictionary_handle = dict_handle;

    new_buffer->shared_texture = texture;
    new_buffer->shared_fbo = fbo;
    new_buffer->local_fbo = fbo2;
    new_buffer->window = window;
    new_buffer->width = width;
    new_buffer->height = height;
    new_buffer->internal_format = GL_RGBA8;

    *handle = new_handle;
    return bbSuccess;
}

bbFlag bbPixelBuffer_resize(bbGraphics_app* graphics_app, bbPixelBuffer* buffer, U32 width, U32 height)
{
    bbAssert(graphics_app != NULL);
    bbAssert(buffer != NULL);
    bbAssert(width > 0 && height > 0);

    if (buffer->window != NULL) {
        sfContext* context = graphics_app->default_context;
        GLuint old_texture = buffer->shared_texture;
        GLuint old_shared_fbo = buffer->shared_fbo;
        GLuint old_local_fbo = buffer->local_fbo;
        sfWindow* window = buffer->window;
        sfContext_setActive(context, sfTrue);
        GLuint new_texture;
        glCreateTextures(GL_TEXTURE_2D, 1, &new_texture);
        glTextureStorage2D(
            new_texture,1,GL_RGBA8,width,height);
        glNamedFramebufferTexture(
        old_shared_fbo, GL_COLOR_ATTACHMENT0, new_texture, 0);
        sfWindow_setActive(window, sfTrue);
        glNamedFramebufferTexture(
            old_local_fbo , GL_COLOR_ATTACHMENT0, new_texture, 0);
        glDeleteTextures(1, &old_texture);
        sfContext_setActive(context, sfTrue);
        buffer->shared_texture = new_texture;
    } else {
        bbNotImplemented();
    }

    return bbSuccess;
}


bbFlag bbPixelBuffer_newFromFile(
    bbPixelBuffers* pixel_buffers,
    const char* file_name,
    const char* key,
    bbPixelBuffer** buffer,
    bbHandle* handle) {

    int is_16bit = stbi_is_16_bit(file_name);

    int width, height, channels;

    if (!is_16bit) {
        stbi_uc* pixels = stbi_load(
            file_name,
            &width,
            &height,
            &channels,
            0);

        if (pixels == NULL) {
            bbDebug("Image loading failed: %s\n", stbi_failure_reason());
            return bbFail;
        }

        if (channels == 4){

            bbPixelBuffer* pixel_buffer;
            bbHandle pixel_buffer_handle;
            bbTry(bbPixelBuffer_new(
                pixel_buffers,
                &pixel_buffer,
                &pixel_buffer_handle,
                width, height,
                GL_RGBA8,
                key));

            glTextureSubImage2D(
                pixel_buffer->shared_texture,  // Texture handle
                0,                       // Mipmap level
                0,                       // X offset
                0,                       // Y offset
                width,                   // Image width
                height,                  // Image height
                GL_RGBA,                 // Source pixel format
                GL_UNSIGNED_BYTE,        // Source component type
                pixels                   // Pointer to image data
            );

            stbi_image_free(pixels);

            if (buffer != NULL) {*buffer = pixel_buffer;}
            if (handle != NULL) {*handle = pixel_buffer_handle;}

            return bbSuccess;
        } else {
            stbi_image_free(pixels);
            bbNotImplemented();
            return bbFail;
        }
    } else {
        stbi_us* pixels = stbi_load_16(
            file_name,
            &width,
            &height,
            &channels,
            0);

        if (pixels == NULL) {
            bbDebug("Image loading failed: %s\n", stbi_failure_reason());
            return bbFail;
        }

        if (channels == 1){

            bbPixelBuffer* pixel_buffer;
            bbHandle pixel_buffer_handle;
            bbTry(bbPixelBuffer_new(
                pixel_buffers,
                &pixel_buffer,
                &pixel_buffer_handle,
                width, height,
                GL_R16,
                key));
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTextureSubImage2D(
                pixel_buffer->shared_texture,  // Texture handle
                0,                       // Mipmap level
                0,                       // X offset
                0,                       // Y offset
                width,                   // Image width
                height,                  // Image height
                GL_RED,                 // Source pixel format
                GL_UNSIGNED_SHORT,        // Source component type
                pixels                   // Pointer to image data
            );

            stbi_image_free(pixels);

            if (buffer != NULL) {*buffer = pixel_buffer;}
            if (handle != NULL) {*handle = pixel_buffer_handle;}

            return bbSuccess;
        } else {
            stbi_image_free(pixels);
            bbNotImplemented();
            return bbFail;
        }}
    return bbFail;
}


bbFlag bbPixelBuffer_lookup(
    bbPixelBuffers* buffers,
    bbHandle handle,
    bbPixelBuffer** buffer) {
    return bbSegmentedPool_lookup(buffers->pool,handle,(void**)buffer);
}