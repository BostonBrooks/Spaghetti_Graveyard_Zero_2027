#include <stdio.h>
#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"
#include "engine/dependencies/CSFML.h"

int main (void) {

    sfVideoMode mode;

    mode.height = 480;
    mode.width = 720;
    mode.bitsPerPixel = 32;

    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;


    sfWindow *window = sfWindow_create(mode, "name", sfResize | sfClose, &settings);

    sfContext* context = sfContext_create();



    sfContext_setActive(context, sfTrue);
    printf("OpenGL version: %s\n", glGetString(GL_VERSION));
    GLuint texture;
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    glTextureStorage2D(
        texture,1,GL_RGBA8,mode.width,mode.height);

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
        0, 0, mode.width, mode.height,
        0, 0, mode.width, mode.height,
        GL_COLOR_BUFFER_BIT, GL_NEAREST);

    sfWindow_display(window);

    sfSleep(sfSeconds(1.f));
}
