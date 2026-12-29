#include "engine/graphics/compositor/R32F_multiply_RGBA8.h"

#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbFlag.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
static const char *renderer_fragmentSource =
    "#version 450 core\n"
    "layout(binding = 0) uniform sampler2D scalar_texture;\n"
    "layout(binding = 1) uniform sampler2D colour_texture;\n"
    "uniform float scale;\n"
    "uniform float offset;\n"
    "in vec2 UV;\n"
    "out vec4 fragColor;\n"
    "void main()\n"
    "{\n"
    "    float scalar = texture(scalar_texture, UV).r;\n"
    "    vec4 colour = texture(colour_texture, UV);\n"

    "    scalar = scale * scalar + offset;\n"
    "    fragColor = vec4(colour.rgb*scalar, colour.a);\n"
    "}\n";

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
static GLuint pixel_buffer_program;

static GLuint createProgram(void) {

    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, renderer_vertexSource);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, renderer_fragmentSource);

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




bbFlag bbCompositor_R32F_multiply_RGBA8_init(
    bbCompositor_R32F_multiply_RGBA8 *compositor,
    float scale, float offset){

    GLuint program = createProgram();

    compositor->shader_program = program;
    compositor->scale_location =
        glGetUniformLocation(program, "scale");
    compositor->offset_location =
        glGetUniformLocation(program, "offset");

    glProgramUniform1f(program,compositor->scale_location,scale);
    glProgramUniform1f(program,compositor->offset_location,offset);

    const GLfloat vertices[] = {
        // Position     // UV
        0.0f, 0.0f,     0.0f, 1.0f,
        0.0f, 1.0f,     0.0f, 0.0f,
        1.0f, 0.0f,     1.0f, 1.0f,

        1.0f, 0.0f,     1.0f, 1.0f,
        0.0f, 1.0f,     0.0f, 0.0f,
        1.0f, 1.0f,     1.0f, 0.0f
    };

    glCreateVertexArrays(1, &compositor->vao);
    glCreateBuffers(1, &compositor->vbo);

    glNamedBufferStorage(
        compositor->vbo,
        sizeof(vertices),
        vertices,
        0
    );

    glVertexArrayVertexBuffer(
        compositor->vao,
        0,
        compositor->vbo,
        0,
        4 * sizeof(GLfloat)
    );

    // Position
    glEnableVertexArrayAttrib(compositor->vao, 0);
    glVertexArrayAttribFormat(
        compositor->vao, 0, 2, GL_FLOAT, GL_FALSE, 0
    );
    glVertexArrayAttribBinding(compositor->vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(compositor->vao, 1);
    glVertexArrayAttribFormat(
        compositor->vao, 1, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(GLfloat)
    );
    glVertexArrayAttribBinding(compositor->vao, 1, 0);

    return bbSuccess;
}

bbFlag bbCompose_R32F_multiply_RGBA8(
    bbCompositor_R32F_multiply_RGBA8 *compositor,
    bbPixelBuffer* in_r32f,
    bbPixelBuffer* in_rgba,
    bbPixelBuffer* out_buffer) {

    bbAssert(in_r32f->internal_format == GL_R32F &&
        in_rgba->internal_format == GL_RGBA8 &&
        out_buffer->internal_format == GL_RGBA8);

    glUseProgram(compositor->shader_program);

    // Bind texture and framebuffer
    glBindTextureUnit(0, in_r32f->shared_texture);
    glBindTextureUnit(1, in_rgba->shared_texture);
    glBindFramebuffer(GL_FRAMEBUFFER, out_buffer->shared_fbo);
    glViewport(0, 0, out_buffer->width, out_buffer->height);

    // Configure rendering state
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_CULL_FACE);

    // Bind geometry and draw
    glBindVertexArray(compositor->vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    return bbSuccess;
}