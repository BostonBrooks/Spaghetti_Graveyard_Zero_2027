#include <stdio.h>

#include "engine/dependencies/CSFML.h"


static void test_OpenGL(void) {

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

int main(void) {

    test_OpenGL();
    printf("All enabled OpenGL tests passed!\n");

    return 0;
}
