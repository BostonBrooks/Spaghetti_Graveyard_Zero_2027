#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"

static void test_OpenGL_parameters(void) {

    sfVideoMode mode;
    mode.width = 1280;
    mode.height = 720;
    mode.bitsPerPixel = 32;

    sfRenderWindow *window = sfRenderWindow_create(mode, "lets try opengl", sfResize | sfClose, NULL);

    sfRenderWindow_clear(window, sfBlue);
    sfRenderWindow_display(window);

    GLint max_texture_size;
    GLint max_fragment_textures;
    GLint max_vertex_textures;
    GLint max_geometry_textures;
    GLint max_combined_textures;
    GLint max_array_layers;

    glGetIntegerv(GL_MAX_TEXTURE_SIZE,
                  &max_texture_size);

    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS,
                  &max_fragment_textures);

    glGetIntegerv(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS,
                  &max_vertex_textures);

    glGetIntegerv(GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS,
                  &max_geometry_textures);

    glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS,
                  &max_combined_textures);

    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS,
                  &max_array_layers);

    printf("GPU: %s\n", glGetString(GL_RENDERER));
    printf("Vendor: %s\n", glGetString(GL_VENDOR));
    printf("OpenGL: %s\n", glGetString(GL_VERSION));
    printf("GLSL: %s\n",
           glGetString(GL_SHADING_LANGUAGE_VERSION));

    printf("Maximum texture size: %d x %d\n",
           max_texture_size, max_texture_size);

    printf("Fragment texture units: %d\n",
           max_fragment_textures);

    printf("Vertex texture units: %d\n",
           max_vertex_textures);

    printf("Geometry texture units: %d\n",
           max_geometry_textures);

    printf("Combined texture units: %d\n",
           max_combined_textures);

    printf("Maximum texture array layers: %d\n",
           max_array_layers);

    sfRenderWindow_destroy(window);


}

void drawTexture(GLuint texture)
{
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);

    glColor4f(1.f, 1.f, 1.f, 1.f);

    glBegin(GL_QUADS);

    glTexCoord2f(0.f, 0.f);
    glVertex2f(-1.f, 1.f);

    glTexCoord2f(1.f, 0.f);
    glVertex2f(1.f, 1.f);

    glTexCoord2f(1.f, 1.f);
    glVertex2f(1.f, -1.f);

    glTexCoord2f(0.f, 1.f);
    glVertex2f(-1.f, -1.f);

    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

static void test_OpenGL_toScreen(void) {
    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, NULL);

    GLuint texture;

    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    glTextureStorage2D(
        texture,
        1,          // Number of mipmap levels
        GL_RGBA8,   // Internal pixel format
        1024,       // Width
        1024        // Height
    );

    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    U8 colour[4] = {0, 0, 0, 0};

    glClearTexImage(
        texture,
        0,                  // Mipmap level
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        colour
    );

    U8 pixels[128 * 128 * 4];

    for (U32 i = 0; i < 128 * 128; i++) {
        pixels[i * 4 + 0] = 255;
        pixels[i * 4 + 1] = 0;
        pixels[i * 4 + 2] = 0;
        pixels[i * 4 + 3] = 255;
    }

    glTextureSubImage2D(
        texture,
        0,                  // Mipmap level
        256, 128,           // X and Y offset
        128, 128,           // Width and height
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        pixels
    );

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    drawTexture(texture);

    sfRenderWindow_display(window);

    sfSleep(sfSeconds(2.f));

    glDeleteTextures(1, &texture);
}


static void test_OpenGL_fromTexture(void) {
    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, NULL);

    GLuint texture;

    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    glTextureStorage2D(
        texture,
        1,          // Number of mipmap levels
        GL_RGBA8,   // Internal pixel format
        1024,       // Width
        1024        // Height
    );

    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    U8 colour[4] = {0, 0, 0, 0};

    glClearTexImage(
        texture,
        0,                  // Mipmap level
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        colour
    );

    sfImage* image = sfImage_createFromFile("./graphics/CherryBlossom.png");
    if (image == NULL)
    {
        printf("Failed to load image\n");
        exit(EXIT_FAILURE);
    }

    sfVector2u size = sfImage_getSize(image);

    const sfUint8* pixels = sfImage_getPixelsPtr(image);

    glTextureSubImage2D(
    texture,
    0,                  // Mipmap level
    0, 0,               // X and Y offset
    size.x,
    size.y,
    GL_RGBA,
    GL_UNSIGNED_BYTE,
    pixels
);

    drawTexture(texture);

    sfRenderWindow_display(window);

    sfSleep(sfSeconds(2.f));
    sfImage_destroy(image);
    glDeleteTextures(1, &texture);
}

int main(void) {

    //test_OpenGL_parameters();
    test_OpenGL_toScreen();
    test_OpenGL_fromTexture();
    printf("All enabled OpenGL tests passed!\n");

    return 0;
}
