#include "engine/gui/bbGUI.h"
#include "engine/gui/bbScreenCoords.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"

const char *vertexSource =
        "#version 450 core\n"
        "layout(location = 0) in vec2 position;\n"
        "layout(location = 1) in vec2 texCoord;\n"
        "out vec2 UV;\n"
        "void main()\n"
        "{\n"
        "     gl_Position = vec4(\n"
        "          position.x * 2.0 - 1.0,\n"
        "          1.0 - position.y * 2.0,\n"
        "          0.0,\n"
        "          1.0\n"
        "     );\n"
        "    UV = texCoord;\n"
        "}\n";

const char *fragmentSource =
        "#version 450 core\n"
        "in vec2 UV;\n"
        "layout(binding = 0) uniform sampler2DArray textures;\n"
        "uniform int layer;\n"
        "out vec4 fragColour;\n"
        "void main()\n"
        "{\n"
        "    fragColour = texture(textures, vec3(UV, float(layer)));\n"
        "}\n";

static GLuint program;


static GLuint compileShader(GLenum type, const char *source) {
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetShaderInfoLog(shader, sizeof(log), NULL, log);

        bbDebug( "Shader compilation failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    return shader;
}

static GLuint createProgram(void) {
    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, vertexSource);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragmentSource);

    program = glCreateProgram();

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetProgramInfoLog(program, sizeof(log), NULL, log);

        bbDebug( "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint program;
    GLint layer_location;
} bbSpriteRenderer;

bbFlag bbDrawFunction_unbatched(bbWidget *widget, bbFrame *frame, bbDrawFunction_cl *target) {

    bbDebug("unbatched draw_function is retired!\n");
    /*
    static I32 initialised = 0;
    static bbSpriteRenderer renderer;
    bbFlag flag;
    if (initialised == 0) {
        initialised = 1;
        renderer.program = createProgram();
        renderer.layer_location = glGetUniformLocation(renderer.program, "layer");

        glCreateVertexArrays(1, &renderer.vao);
        glCreateBuffers(1, &renderer.vbo);

        glNamedBufferStorage(
            renderer.vbo,
            4 * 4 * sizeof(GLfloat),
            NULL,
            GL_DYNAMIC_STORAGE_BIT
        );

        glVertexArrayVertexBuffer(
            renderer.vao,
            0, // Binding index
            renderer.vbo,
            0, // Offset
            4 * sizeof(GLfloat) // Stride
        );

        // Position
        glEnableVertexArrayAttrib(renderer.vao, 0);

        glVertexArrayAttribFormat(
            renderer.vao, 0, 2,
            GL_FLOAT, GL_FALSE, 0);

        glVertexArrayAttribBinding(renderer.vao, 0, 0);

        // Texture coordinates
        glEnableVertexArrayAttrib(renderer.vao, 1);

        glVertexArrayAttribFormat(
            renderer.vao, 1, 2,
            GL_FLOAT, GL_FALSE,
            2 * sizeof(GLfloat));

        glVertexArrayAttribBinding(renderer.vao, 1, 0);
    }

    bbGUI_app *app = target->gui_app;

    bbTextureRect texture_rect;
    flag = bbWidgetSprite_getRect(&frame->widget_sprite, &texture_rect);
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRect failed");

    float u0 = (float) texture_rect.texture_left / texture_rect.atlas_width;
    float u1 = (float) texture_rect.texture_right / texture_rect.atlas_width;

    float v0 = (float) texture_rect.texture_top / texture_rect.atlas_height;
    float v1 = (float) texture_rect.texture_bottom / texture_rect.atlas_height;

    bbNormalisedRect widget_rect =
            bbScreenPointsRect_getNormalised(widget->rect, target->window_width, target->window_height);

    float x0 = widget_rect.position.x;
    float y0 = widget_rect.position.y;

    float x1 = x0 + widget_rect.size.x;
    float y1 = y0 + widget_rect.size.y;

    float vertices[] = {
        // Position   // UV
        x0, y0, u0, v0,
        x1, y0, u1, v0,
        x0, y1, u0, v1,
        x1, y1, u1, v1
    };

    glNamedBufferSubData(
         renderer.vbo,
        0,
         sizeof(vertices),
        vertices
    );

    glUseProgram(renderer.program);

    glBindTextureUnit(0, texture_rect.texture_array);

    glUniform1i(renderer.layer_location, texture_rect.array_layer);
    glBindVertexArray(renderer.vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    return bbSuccess;
    */
}
