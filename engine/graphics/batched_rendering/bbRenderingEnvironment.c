#include "bbRenderingBuffers.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include  "engine/graphics/render_pass/bbShader.h"
/* Shaders are going to another place
static const char *widget_vertex_source =
    "#version 450 core\n"
    "layout(location = 0) in vec2 position;\n"
    "layout(location = 1) in vec2 texCoord;\n"
    "layout(location = 2) in uint vertexLayer;\n"
    "layout(location = 3) in uint vertexBinding;\n"
    "flat out uint layer;\n"
    "flat out uint binding;\n"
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
    "    layer = vertexLayer;\n"
    "    binding  = vertexBinding;\n"
    "}\n";

static const char *widget_fragment_source =
        "#version 450 core\n"
        "in vec2 UV;\n"
        "layout(binding = 0) uniform sampler2DArray textures0;\n"
        "layout(binding = 1) uniform sampler2DArray textures1;\n"
        "layout(binding = 2) uniform sampler2DArray textures2;\n"
        "layout(binding = 3) uniform sampler2DArray textures3;\n"
        "flat in uint layer;\n"
        "flat in uint binding;\n"
        "out vec4 fragColour;\n"
        "void main()\n"
        "{\n"
        "    vec3 coords = vec3(UV, float(layer));\n"
        "    if (binding == 0u)\n"
        "        fragColour = texture(textures0, coords);\n"
        "    else if (binding == 1u)\n"
        "        fragColour = texture(textures1, coords);\n"
        "    else if (binding == 2u)\n"
        "        fragColour = texture(textures2, coords);\n"
        "    else if (binding == 3u)\n"
        "        fragColour = texture(textures3, coords);\n"
        "    else\n"
        "        fragColour = vec4(0.0, 1.0, 1.0, 1.0);\n"
        "}\n";

static const char *world_vertex_source =
    "#version 450 core\n"
    "layout(location = 0) in vec2 position;\n"
    "layout(location = 1) in vec2 texCoord;\n"
    "layout(location = 2) in uint vertexLayer;\n"
    "layout(location = 3) in uint vertexBinding;\n"
    "flat out uint layer;\n"
    "flat out uint binding;\n"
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
    "    layer = vertexLayer;\n"
    "    binding  = vertexBinding;\n"
    "}\n";

static const char *world_fragment_source =
        "#version 450 core\n"
        "in vec2 UV;\n"
        "layout(binding = 0) uniform sampler2DArray textures0;\n"
        "layout(binding = 1) uniform sampler2DArray textures1;\n"
        "layout(binding = 2) uniform sampler2DArray textures2;\n"
        "layout(binding = 3) uniform sampler2DArray textures3;\n"
        "flat in uint layer;\n"
        "flat in uint binding;\n"
        "out vec4 fragColour;\n"
        "void main()\n"
        "{\n"
        "    vec3 coords = vec3(UV, float(layer));\n"
        "    if (binding == 0u)\n"
        "        fragColour = texture(textures0, coords);\n"
        "    else if (binding == 1u)\n"
        "        fragColour = texture(textures1, coords);\n"
        "    else if (binding == 2u)\n"
        "        fragColour = texture(textures2, coords);\n"
        "    else if (binding == 3u)\n"
        "        fragColour = texture(textures3, coords);\n"
        "    else\n"
        "        fragColour = vec4(0.0, 1.0, 1.0, 1.0);\n"
        "}\n";


static const char *pixelbuffer_vertex_source =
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

static const char *pixelbuffer_fragment_source =
        "#version 450 core\n"
        "in vec2 UV;\n"
        "layout(binding = 0) uniform sampler2D textures;\n"
        "out vec4 fragColour;\n"
        "void main()\n"
        "{\n"
        "    fragColour = texture(textures, UV);\n"
        "}\n";

*/

/*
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

static GLuint program;
*/
GLuint createWidgetProgram(void) {
    // GLuint vertex = compileShader(
    //     GL_VERTEX_SHADER, widget_vertex_source);
    //
    // GLuint fragment = compileShader(
    //     GL_FRAGMENT_SHADER, widget_fragment_source);
    //
    // program = glCreateProgram();
    //
    // glAttachShader(program, vertex);
    // glAttachShader(program, fragment);
    //
    // glLinkProgram(program);
    //
    // GLint success;
    // glGetProgramiv(program, GL_LINK_STATUS, &success);
    //
    // if (!success) {
    //     char log[4096];
    //
    //     glGetProgramInfoLog(program, sizeof(log), NULL, log);
    //
    //     bbDebug( "Program linking failed:\n%s\n", log);
    //     exit(EXIT_FAILURE);
    // }
    //
    // glDeleteShader(vertex);
    // glDeleteShader(fragment);


    GLuint vertex = bbShader_compileFromFile(
    GL_VERTEX_SHADER,
    "batched_rendering/widget_sprite.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "batched_rendering/widget_sprite.frag");
    GLuint program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}


GLuint createWorldProgram(void) {
    // GLuint vertex = compileShader(
    //     GL_VERTEX_SHADER, world_vertex_source);
    //
    // GLuint fragment = compileShader(
    //     GL_FRAGMENT_SHADER, world_fragment_source);
    //
    // program = glCreateProgram();
    //
    // glAttachShader(program, vertex);
    // glAttachShader(program, fragment);
    //
    // glLinkProgram(program);
    //
    // GLint success;
    // glGetProgramiv(program, GL_LINK_STATUS, &success);
    //
    // if (!success) {
    //     char log[4096];
    //
    //     glGetProgramInfoLog(program, sizeof(log), NULL, log);
    //
    //     bbDebug( "Program linking failed:\n%s\n", log);
    //     exit(EXIT_FAILURE);
    // }
    //
    // glDeleteShader(vertex);
    // glDeleteShader(fragment);

    GLuint vertex = bbShader_compileFromFile(
    GL_VERTEX_SHADER,
    "batched_rendering/world_sprite.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "batched_rendering/world_sprite.frag");
    GLuint program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

static GLuint pixel_buffer_program;

GLuint createPixelBufferProgram(void) {
    GLuint vertex = bbShader_compileFromFile(
        GL_VERTEX_SHADER, "batched_rendering/pixel_buffer.vert");

    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER, "batched_rendering/pixel_buffer.frag");

    pixel_buffer_program = glCreateProgram();

    glAttachShader(pixel_buffer_program, vertex);
    glAttachShader(pixel_buffer_program, fragment);

    glLinkProgram(pixel_buffer_program);

    GLint success;
    glGetProgramiv(pixel_buffer_program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetProgramInfoLog(pixel_buffer_program, sizeof(log), NULL, log);

        bbDebug( "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return pixel_buffer_program;
}


bbFlag bbRenderingEnvironment_init(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment) {

    sfContext_setActive(graphics_app->default_context, sfTrue);
    rendering_environment->pixel_buffer_program = createPixelBufferProgram();

    glCreateVertexArrays(1, &rendering_environment->pixelbuffer_vao);
    glCreateBuffers(1, &rendering_environment->pixelbuffer_vbo);


    glNamedBufferStorage(
        rendering_environment->pixelbuffer_vbo,
        24 * sizeof(GLfloat),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->pixelbuffer_vao,
        0, // Binding index
        rendering_environment->pixelbuffer_vbo,
        0, // Offset
        4 * sizeof(GLfloat) // Stride
    );

    // Position
    glEnableVertexArrayAttrib(rendering_environment->pixelbuffer_vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->pixelbuffer_vao, 0, 2,
        GL_FLOAT, GL_FALSE, 0);

    glVertexArrayAttribBinding(rendering_environment->pixelbuffer_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->pixelbuffer_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->pixelbuffer_vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        2 * sizeof(GLfloat));

    glVertexArrayAttribBinding(rendering_environment->pixelbuffer_vao, 1, 0);



    rendering_environment->widget_program = createWidgetProgram();
    //rendering_environment->layer_location = glGetUniformLocation(rendering_environment->widget_program, "layer");

    glCreateVertexArrays(1, &rendering_environment->widget_vao);
    glCreateBuffers(1, &rendering_environment->widget_vbo);


    ///May want to allocate this dynamically
    glNamedBufferStorage(
        rendering_environment->widget_vbo,
        200000 * sizeof(bbWidgetSpriteVertexBuffer_element),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->widget_vao,
        0, // Binding index
        rendering_environment->widget_vbo,
        0, // Offset
        sizeof(bbWidgetSpriteVertex) // Stride
    );



    // Position
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->widget_vao, 0, 2,
        GL_FLOAT, GL_FALSE, offsetof(bbWidgetSpriteVertex, x));

    glVertexArrayAttribBinding(rendering_environment->widget_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->widget_vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        offsetof(bbWidgetSpriteVertex, u));

    glVertexArrayAttribBinding(rendering_environment->widget_vao, 1, 0);


    // Layer
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 2);

    glVertexArrayAttribIFormat(
        rendering_environment->widget_vao,
        2, 1, GL_UNSIGNED_INT,
        offsetof(bbWidgetSpriteVertex, layer));

    glVertexArrayAttribBinding(
        rendering_environment->widget_vao, 2, 0);


    // Binding
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 3);

    glVertexArrayAttribIFormat(
        rendering_environment->widget_vao,
        3, 1, GL_UNSIGNED_INT,
        offsetof(bbWidgetSpriteVertex, binding));

    glVertexArrayAttribBinding(
        rendering_environment->widget_vao, 3, 0);


/////////////////////////////world rendering program ////////////////////////////////


    rendering_environment->world_program = createWorldProgram();
    //rendering_environment->layer_location = glGetUniformLocation(rendering_environment->widget_program, "layer");

    glCreateVertexArrays(1, &rendering_environment->world_vao);
    glCreateBuffers(1, &rendering_environment->world_vbo);


    ///May want to allocate this dynamically
    glNamedBufferStorage(
        rendering_environment->world_vbo,
        200000 * sizeof(bbWorldSpriteVertexBuffer_element),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->world_vao,
        0, // Binding index
        rendering_environment->world_vbo,
        0, // Offset
        sizeof(bbWorldSpriteVertex) // Stride
    );



    // Position
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->world_vao, 0, 2,
        GL_FLOAT, GL_FALSE, offsetof(bbWorldSpriteVertex, x));

    glVertexArrayAttribBinding(rendering_environment->world_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->world_vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        offsetof(bbWorldSpriteVertex, u));

    glVertexArrayAttribBinding(rendering_environment->world_vao, 1, 0);


    // Layer
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 2);

    glVertexArrayAttribIFormat(
        rendering_environment->world_vao,
        2, 1, GL_UNSIGNED_INT,
        offsetof(bbWorldSpriteVertex, layer));

    glVertexArrayAttribBinding(
        rendering_environment->world_vao, 2, 0);


    // Binding
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 3);

    glVertexArrayAttribIFormat(
        rendering_environment->world_vao,
        3, 1, GL_UNSIGNED_INT,
        offsetof(bbWorldSpriteVertex, binding));

    glVertexArrayAttribBinding(
        rendering_environment->world_vao, 3, 0);

    return bbSuccess;
}
