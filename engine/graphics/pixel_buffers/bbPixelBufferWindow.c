#include "engine/common/bbFlag.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/graphics/pixel_buffers/bbPixelBufferWindow.h"
bbFlag bbPixelBuffer_initWindow(bbGraphics_app* graphics_app, bbPixelBuffer* buffer, U32 width, U32 height, char* name) {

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
    window = sfWindow_create(mode, name, sfResize | sfClose,sfWindowed, NULL);
#endif
#ifndef BB_CSFML3
    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;

    window = sfWindow_create(mode, name, sfResize | sfClose, &settings);
#endif //BB_CSFML3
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

    buffer->shared_texture = texture;
    buffer->shared_fbo = fbo;
    buffer->local_fbo = fbo2;
    buffer->window = window;
    buffer->internal_format = GL_RGBA8;
    return bbSuccess;

}

bbFlag bbPixelBuffer_resizeWindow(bbGraphics_app* graphics_app, bbPixelBuffer* buffer, U32 width, U32 height)
{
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

    return bbSuccess;
}
