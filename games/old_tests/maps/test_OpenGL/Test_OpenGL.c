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


static void test_OpenGL_fromImage(void) {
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


GLuint compileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char log[4096];

        glGetShaderInfoLog(shader, sizeof(log), NULL, log);

        fprintf(stderr, "Shader compilation failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    return shader;
}

const char* vertexSource =
    "#version 450 core\n"
    "layout(location = 0) in vec2 position;\n"
    "layout(location = 1) in vec2 texCoord;\n"
    "out vec2 UV;\n"
    "void main()\n"
    "{\n"
    "    gl_Position = vec4(position, 0.0, 1.0);\n"
    "    UV = texCoord;\n"
    "}\n";

const char* fragmentSource =
    "#version 450 core\n"
    "in vec2 UV;\n"
    "layout(binding = 0) uniform sampler2DArray textures;\n"
    "uniform int layer;\n"
    "out vec4 fragColour;\n"
    "void main()\n"
    "{\n"
    "    fragColour = texture(textures, vec3(UV, float(layer)));\n"
    "}\n";

GLuint createProgram(void)
{
    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, vertexSource);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragmentSource);

    GLuint program = glCreateProgram();

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char log[4096];

        glGetProgramInfoLog(program, sizeof(log), NULL, log);

        fprintf(stderr, "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

GLfloat vertices[] = {
    // Position       // UV
    -1.f,  1.f,       0.f, 0.f,
    -1.f, -1.f,       0.f, 1.f,
     1.f, -1.f,       1.f, 1.f,

    -1.f,  1.f,       0.f, 0.f,
     1.f, -1.f,       1.f, 1.f,
     1.f,  1.f,       1.f, 0.f
};

static void test_OpenGL_textureArray(void) {

    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, NULL);


    GLuint texture_array;

    glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &texture_array);

    glTextureStorage3D(
    texture_array,
    1,          // Mipmap levels
    GL_RGBA8,   // Internal format
    1024,       // Width
    1024,       // Height
    8           // Number of layers
    );

    glTextureParameteri(texture_array, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(texture_array, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    U8 colour[4] = {0, 0, 0, 0};

    glClearTexImage(
        texture_array,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        colour
    );

    sfImage* image = sfImage_createFromFile("./graphics/CherryBlossom.png");

    if (image == NULL)
        exit(EXIT_FAILURE);

    sfVector2u size = sfImage_getSize(image);

    glTextureSubImage3D(
        texture_array,
        0,                          // Mipmap level
        0,                          // X offset
        0,                          // Y offset
        3,                          // Layer index
        size.x,                     // Width
        size.y,                     // Height
        1,                          // Number of layers to upload
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        sfImage_getPixelsPtr(image)
    );

    glBindTextureUnit(0, texture_array);

    sfImage_destroy(image);


    GLuint vao;
    GLuint vbo;

    glCreateVertexArrays(1, &vao);
    glCreateBuffers(1, &vbo);

    glNamedBufferStorage(
        vbo,
        sizeof(vertices),
        vertices,
        0
    );

    glVertexArrayVertexBuffer(
         vao,
        0,                       // Binding index
        vbo,
        0,                       // Offset
        4 * sizeof(GLfloat)      // Stride
    );

    glEnableVertexArrayAttrib(vao, 0);

    glVertexArrayAttribFormat(
        vao, 0, 2, GL_FLOAT, GL_FALSE, 0);

    glVertexArrayAttribBinding(vao, 0, 0);

    glEnableVertexArrayAttrib(vao, 1);

    glVertexArrayAttribFormat(
        vao, 1, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(GLfloat));

    glVertexArrayAttribBinding(vao, 1, 0);

    GLuint program = createProgram();

    GLint layerLocation =
        glGetUniformLocation(program, "layer");

    glClearColor(0.2f, 0.2f, 0.2f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(program);

    glBindTextureUnit(0, texture_array);

    glUniform1i(layerLocation, 3);

    glBindVertexArray(vao);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    sfRenderWindow_display(window);

    sfSleep(sfSeconds(2.f));
}

int main(void) {

    test_OpenGL_parameters();
    //test_OpenGL_toScreen();
    //test_OpenGL_fromImage();
    //test_OpenGL_textureArray();
    printf("All enabled OpenGL tests passed!\n");

    return 0;
}
