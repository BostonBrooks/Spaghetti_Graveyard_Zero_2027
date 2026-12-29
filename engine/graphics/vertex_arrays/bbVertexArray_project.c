#include "engine/graphics/vertex_arrays/bbVertexArray_project.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"



static const char vertex_source[] =
"#version 460 core\n"
"layout(location = 0) in vec3 position;\n"
"out vec2 texCoords;\n"
"out float depth;\n"
"uniform vec2 buffer_size;\n"
"uniform float scale;\n"
"uniform vec3 camera_sub_square;\n"
"uniform ivec2 delta_square;\n"
"void main() {\n"
"vec3 relative_position = position - camera_sub_square;\n"
"const float POINTS_PER_SQUARE = 4096.0;\n"
"relative_position.xy += vec2(delta_square) * POINTS_PER_SQUARE;\n"
"vec2 screenPoints = vec2(\n"
"    relative_position.x + relative_position.y,\n"
"    0.5 * (relative_position.x - relative_position.y) - relative_position.z\n"
");\n"
"vec2 pixels = scale * screenPoints / 8.0;\n"
"vec2 ndc = 2.0 * pixels / buffer_size;\n"
"ndc.y = -ndc.y;\n"
"gl_Position = vec4(ndc, 0.0, 1.0);\n"
//Textures were being rotated 90 degrees before being printed
//"texCoords = position.xy / POINTS_PER_SQUARE;\n"
"texCoords = position.yx / POINTS_PER_SQUARE;\n"
"texCoords.y = 1.0 - texCoords.y;\n"
"depth = relative_position.y - relative_position.x;\n"
"}\n";

static const char fragment_source[] =
"#version 460 core\n"
"out vec4 fragColor;\n"
"in vec2 texCoords;\n"
"in float depth;\n"
"layout(binding = 0) uniform sampler2D ground_texture;\n"
//"layout(location = 1) out float fragDepth;\n"
"void main() {\n"
"    fragColor = texture(ground_texture, texCoords);\n"
//"    float grey = 0.5 + depth / 8192.0;\n"
//"    fragColor = vec4( grey,  grey,  grey, 1.0);\n"
//"    fragColor = vec4(fragColor.xyz * grey, 1.0);\n"
//"    fragDepth = depth;\n"
"}\n";


static const char fragment_depth_source[] =
    "#version 460 core\n"
    "layout(location = 0) out float fragDepth;\n"
    "in float depth;\n"
    "void main() {\n"
    "    fragDepth = depth;\n"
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
        GL_VERTEX_SHADER, vertex_source);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragment_source);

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


static GLuint depth_buffer_program;

static GLuint createDepthProgram(void) {
    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, vertex_source);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragment_depth_source);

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

bbFlag bbVertexArray_depth_init(
bbVertexArray_projection *projection) {

    GLuint shader_program = createDepthProgram();
    projection->shader_program = shader_program;

    projection->buffer_size_id =
        glGetUniformLocation(shader_program, "buffer_size");
    projection->viewport_scale_id =
        glGetUniformLocation(shader_program, "scale");
    projection->camera_sub_square_id =
        glGetUniformLocation(shader_program, "camera_sub_square");
    projection->delta_square_id =
        glGetUniformLocation(shader_program, "delta_square");

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);

    return bbSuccess;

}

bbFlag bbVertexArray_projection_init(
    bbVertexArray_projection *projection) {

    GLuint shader_program = createProgram();
    projection->shader_program = shader_program;

    projection->buffer_size_id =
        glGetUniformLocation(shader_program, "buffer_size");
    projection->viewport_scale_id =
        glGetUniformLocation(shader_program, "scale");
    projection->camera_sub_square_id =
        glGetUniformLocation(shader_program, "camera_sub_square");
    projection->delta_square_id =
        glGetUniformLocation(shader_program, "delta_square");

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);

    return bbSuccess;
}


bbFlag bbVertexArray_projection_setParams(
    bbVertexArray_projection *projection,
    bbVertexArray_project_params *params) {
    projection->params = *params;


    GLuint shader_program = projection->shader_program;


    glProgramUniform1f(shader_program, projection->viewport_scale_id, params->scale);
    glProgramUniform3f(shader_program, projection->camera_sub_square_id,
        params->camera_sub_square.i, params->camera_sub_square.j, params->camera_sub_square.k);

    glProgramUniform2i(shader_program, projection->delta_square_id,
        params->delta_square_i,params->delta_square_j);

    return bbSuccess;
}


bbFlag bbVertexArray_projection_setDeltaSquare(
    bbVertexArray_projection *projection,
    I32 delta_square_i,
    I32 delta_square_j) {
    projection->params.delta_square_i = delta_square_i;
    projection->params.delta_square_j = delta_square_j;

    GLuint shader_program = projection->shader_program;

    glProgramUniform2i(shader_program, projection->delta_square_id,
    delta_square_i,delta_square_j);

    return bbSuccess;
}


bbFlag bbVertexArray_project(
    bbVertexArray_projection* projection,
    bbVertexArray* vertex_array,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer) {

    GLuint shader_program = projection->shader_program;

    glUseProgram(shader_program);

    glProgramUniform2f(shader_program, projection->buffer_size_id, out_buffer->width , out_buffer->height);
    glViewport(0, 0, out_buffer->width, out_buffer->height);



    glBindVertexArray(vertex_array->vao);
    glBindFramebuffer(GL_FRAMEBUFFER, out_buffer->shared_fbo);
    glBindTextureUnit(0, in_buffer->shared_texture);
    glDrawArrays(GL_TRIANGLES, 0, vertex_array->vertex_count);

    return bbSuccess;
}