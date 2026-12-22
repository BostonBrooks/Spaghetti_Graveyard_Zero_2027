#include "bbRenderingBuffers.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbScreenCoords.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/gui/batched_rendering/bbRenderingEnvironment.h"


static const char *renderer_vertexSource =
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

static const char *renderer_fragmentSource =
        "#version 450 core\n"
        "in vec2 UV;\n"
        "layout(binding = 0) uniform sampler2DArray textures;\n"
        "uniform int layer;\n"
        "out vec4 fragColour;\n"
        "void main()\n"
        "{\n"
        "    fragColour = texture(textures, vec3(UV, float(layer)));\n"
        "}\n";



GLuint compileShader(GLenum type, const char *source) {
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

static GLuint program;

GLuint createProgram(void) {
    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, renderer_vertexSource);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, renderer_fragmentSource);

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


bbFlag bbRenderingEnvironment_init(bbRenderingEnvironment *rendering_environment) {

    rendering_environment->program = createProgram();
    rendering_environment->layer_location = glGetUniformLocation(rendering_environment->program, "layer");

    glCreateVertexArrays(1, &rendering_environment->vao);
    glCreateBuffers(1, &rendering_environment->vbo);

    glNamedBufferStorage(
        rendering_environment->vbo,
        200000 * 6 * 4 * sizeof(GLfloat),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->vao,
        0, // Binding index
        rendering_environment->vbo,
        0, // Offset
        4 * sizeof(GLfloat) // Stride
    );

    // Position
    glEnableVertexArrayAttrib(rendering_environment->vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->vao, 0, 2,
        GL_FLOAT, GL_FALSE, 0);

    glVertexArrayAttribBinding(rendering_environment->vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        2 * sizeof(GLfloat));

    glVertexArrayAttribBinding(rendering_environment->vao, 1, 0);

    return bbSuccess;
}

bbFlag test_render_func(
    bbDrawBuffer_element* draw_buffer_element,
    bb_rendering_cl* rendering_cl) {


    bbDrawFunction_cl* draw_cl = rendering_cl->draw_cl;
    bbRenderingBuffers *rendering_buffers = rendering_cl->rendering_buffers;
    bbRenderingEnvironment *rendering_environment = rendering_cl->rendering_environment;

    float vertices[] = {
        // Position   // UV
        draw_buffer_element->x0, draw_buffer_element->y0, draw_buffer_element->u0, draw_buffer_element->v0,
        draw_buffer_element->x1, draw_buffer_element->y0, draw_buffer_element->u1, draw_buffer_element->v0,
        draw_buffer_element->x0, draw_buffer_element->y1, draw_buffer_element->u0, draw_buffer_element->v1,
        draw_buffer_element->x1, draw_buffer_element->y0, draw_buffer_element->u1, draw_buffer_element->v0,
        draw_buffer_element->x0, draw_buffer_element->y1, draw_buffer_element->u0, draw_buffer_element->v1,
        draw_buffer_element->x1, draw_buffer_element->y1, draw_buffer_element->u1, draw_buffer_element->v1
    };
    bbVertexBuffer_element batch_element;

    memcpy(&batch_element,vertices,sizeof(bbVertexBuffer_element));
    bbArray_push(&rendering_buffers->vertex_buffer_array, batch_element);

    bbAssert(rendering_buffers->vertex_buffer_array.length < 200000);





    return bbSuccess;
}