#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"


char vertex_shader[] =
    "#version 330 compatibility\n"
    "out vec2 uv;\n"
    "void main()\n"
    "{\n"
    "gl_Position = gl_Vertex;\n"
    "uv = gl_MultiTexCoord0.xy;\n"
     "}";

char fragment_shader[] =
    "#version 330 compatibility\n"
    "uniform sampler2DArray atlas;\n"
    "uniform int layer;\n"
    "in vec2 uv;\n"
    "out vec4 fragColor;\n"
    "void main()\n"
    "{\n"
    "fragColor = texture(atlas, vec3(uv, float(layer)));\n"
    "}";


GLuint compile_shader(GLenum type, const char* source)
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


GLuint createProgram(void)
{
    GLuint vertex = compile_shader(
        GL_VERTEX_SHADER, vertex_shader);

    GLuint fragment = compile_shader(
        GL_FRAGMENT_SHADER, fragment_shader);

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

static void drawQuad(float left, float top,
                     float right, float bottom)
{
    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(left, top);

    glTexCoord2f(1, 0);
    glVertex2f(right, top);

    glTexCoord2f(1, 1);
    glVertex2f(right, bottom);

    glTexCoord2f(0, 1);
    glVertex2f(left, bottom);

    glEnd();
}

static void test_bbTextureHeap(void) {

    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;

    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, &settings);

    GLint profile;
    glGetIntegerv(GL_CONTEXT_PROFILE_MASK, &profile);

    bbAssert(
        profile & GL_CONTEXT_COMPATIBILITY_PROFILE_BIT,
        "Expected compatibility profile\n");

    bbTextureHeap* heap;
    bbTextureHeap_new(&heap, 128, 512, 2);

    bbHandle textures[16];
    for (U32 i = 0; i < 16; i++) {
        bbTextureHeap_newTexture(heap, &textures[i], 128,128);
    }

    U8 pixels[128*128*4];
    U8 color[4];

    color[0] = UINT8_MAX;
    color[1] = 0;
    color[2] = 0;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[0],pixels);

    color[0] = 0;
    color[1] = UINT8_MAX;
    color[2] = 0;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[5],pixels);



    color[0] = 0;
    color[1] = 0;
    color[2] = UINT8_MAX;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[10],pixels);

    color[0] = UINT8_MAX;
    color[1] = UINT8_MAX;
    color[2] = 0;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[15],pixels);

// draw 2 textures with 2 layers each to the screen

    GLuint program = createProgram();

    GLint layerLocation =
        glGetUniformLocation(program, "layer");

    GLint atlasLocation =
        glGetUniformLocation(program, "atlas");

    bbTextureRect texture_rect;

    glUseProgram(program);

    glUniform1i(atlasLocation, 0);

    bbTextureHeap_getTextureRect(heap, textures[0], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(-1.0f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(-0.5f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(-0.5f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(-1.0f, -1.0f);

    glEnd();


    bbTextureHeap_getTextureRect(heap, textures[4], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(-0.5f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(0.f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(-0.f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(-0.5f, -1.0f);

    glEnd();


    bbTextureHeap_getTextureRect(heap, textures[8], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(0.f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(0.5f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(0.5f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(0.f, -1.0f);

    glEnd();


    bbTextureHeap_getTextureRect(heap, textures[12], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(0.5f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(1.f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(1.f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(0.5f, -1.0f);

    glEnd();


    sfRenderWindow_display(window);

    sfSleep(sfSeconds(2.f));


//    bbTextureHeap_destroy(heap);
}

static void fillPixels(
    U8* pixels,
    U32 num_pixels,
    U8 r, U8 g, U8 b, U8 a)
{
    for (U32 i = 0; i < num_pixels; i++) {
        pixels[i*4+0] = r;
        pixels[i*4+1] = g;
        pixels[i*4+2] = b;
        pixels[i*4+3] = a;
    }
}

static void test_bbTextureHeap2(void) {

    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;

    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, &settings);

    GLint profile;
    glGetIntegerv(GL_CONTEXT_PROFILE_MASK, &profile);

    bbAssert(
        profile & GL_CONTEXT_COMPATIBILITY_PROFILE_BIT,
        "Expected compatibility profile\n");

    bbTextureHeap* heap;
    bbTextureHeap_new(&heap, 128, 512, 2);


    U8 pixels[128*512*4];
    bbHandle textures[16];

    bbTextureHeap_newTexture(heap, &textures[0], 320,128);
    fillPixels(pixels, 128*512,UINT8_MAX,0,0,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[0],pixels);

    bbTextureHeap_newTexture(heap, &textures[1], 128,64);
    fillPixels(pixels, 128*512,0,UINT8_MAX,0,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[1],pixels);

    bbTextureHeap_newTexture(heap, &textures[2], 256,96);
    fillPixels(pixels, 128*512,0,0,UINT8_MAX,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[2],pixels);

    bbTextureHeap_newTexture(heap, &textures[3], 192,32);
    fillPixels(pixels, 128*512,UINT8_MAX,UINT8_MAX,0,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[3],pixels);

    bbTextureHeap_newTexture(heap, &textures[4], 384,128);
    fillPixels(pixels, 128*512,UINT8_MAX,0,UINT8_MAX,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[4],pixels);

    bbTextureHeap_newTexture(heap, &textures[5], 96,80);
    fillPixels(pixels, 128*512,0,UINT8_MAX,UINT8_MAX,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[5],pixels);

    bbTextureHeap_newTexture(heap, &textures[6], 256,112);
    fillPixels(pixels, 128*512,UINT8_MAX,UINT8_MAX/2,0,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[6],pixels);

    bbTextureHeap_newTexture(heap, &textures[7], 128,48);
    fillPixels(pixels, 128*512,UINT8_MAX,UINT8_MAX,UINT8_MAX,UINT8_MAX);
    bbTextureHeap_uploadImage(heap,textures[7],pixels);



// draw 2 textures with 2 layers each to the screen

    GLuint program = createProgram();

    GLint layerLocation =
        glGetUniformLocation(program, "layer");

    GLint atlasLocation =
        glGetUniformLocation(program, "atlas");

    bbTextureRect texture_rect;

    glUseProgram(program);

    glUniform1i(atlasLocation, 0);

    bbTextureHeap_getTextureRect(heap, textures[0], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(-1.0f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(-0.5f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(-0.5f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(-1.0f, -1.0f);

    glEnd();


    bbTextureHeap_getTextureRect(heap, textures[2], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(-0.5f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(0.f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(-0.f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(-0.5f, -1.0f);

    glEnd();


    bbTextureHeap_getTextureRect(heap, textures[4], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(0.f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(0.5f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(0.5f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(0.f, -1.0f);

    glEnd();


    bbTextureHeap_getTextureRect(heap, textures[6], &texture_rect);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(layerLocation, texture_rect.array_layer);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(0.5f,  1.0f);

    glTexCoord2f(1, 0);
    glVertex2f(1.f,  1.0f);

    glTexCoord2f(1, 1);
    glVertex2f(1.f, -1.0f);

    glTexCoord2f(0, 1);
    glVertex2f(0.5f, -1.0f);

    glEnd();


    sfRenderWindow_display(window);

    sfSleep(sfSeconds(2.f));


//    bbTextureHeap_destroy(heap);
}


int main(void) {
    test_bbTextureHeap();
    test_bbTextureHeap2();

    printf("all bbTextureHeap tests passed\n");

    exit(0);
}