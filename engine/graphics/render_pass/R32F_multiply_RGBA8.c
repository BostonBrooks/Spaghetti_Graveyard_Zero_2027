
#include "R32F_multiply_RGBA8.h"
#include "engine/graphics/render_pass/bbRenderPass.h"
#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbFlag.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/render_pass/bbShader.h"


bbFlag bbPass_R32F_multiply_RGBA8_init(
    bbPass_R32F_multiply_RGBA8_struct *compositor,
    float scale, float offset){


    GLuint vertex = bbShader_compileFromFile(
        GL_VERTEX_SHADER,
        "render_pass/FullScreen.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "render_pass/R32F_multiply_RGBA8.frag");
    GLuint program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    compositor->shader_program = program;
    compositor->scale_location =
        glGetUniformLocation(program, "scale");
    compositor->scale = scale;
    compositor->offset_location =
        glGetUniformLocation(program, "offset");
    compositor->offset = offset;
    glProgramUniform1f(program,compositor->scale_location,scale);
    glProgramUniform1f(program,compositor->offset_location,offset);
    //
    // const GLfloat vertices[] = {
    //     // Position     // UV
    //     0.0f, 0.0f,     0.0f, 1.0f,
    //     0.0f, 1.0f,     0.0f, 0.0f,
    //     1.0f, 0.0f,     1.0f, 1.0f,
    //
    //     1.0f, 0.0f,     1.0f, 1.0f,
    //     0.0f, 1.0f,     0.0f, 0.0f,
    //     1.0f, 1.0f,     1.0f, 0.0f
    // };
    //
    // glCreateVertexArrays(1, &compositor->vao);
    // glCreateBuffers(1, &compositor->vbo);
    //
    // glNamedBufferStorage(
    //     compositor->vbo,
    //     sizeof(vertices),
    //     vertices,
    //     0
    // );
    //
    // glVertexArrayVertexBuffer(
    //     compositor->vao,
    //     0,
    //     compositor->vbo,
    //     0,
    //     4 * sizeof(GLfloat)
    // );
    //
    // // Position
    // glEnableVertexArrayAttrib(compositor->vao, 0);
    // glVertexArrayAttribFormat(
    //     compositor->vao, 0, 2, GL_FLOAT, GL_FALSE, 0
    // );
    // glVertexArrayAttribBinding(compositor->vao, 0, 0);
    //
    // // Texture coordinates
    // glEnableVertexArrayAttrib(compositor->vao, 1);
    // glVertexArrayAttribFormat(
    //     compositor->vao, 1, 2, GL_FLOAT, GL_FALSE,
    //     2 * sizeof(GLfloat)
    // );
    // glVertexArrayAttribBinding(compositor->vao, 1, 0);

    return bbSuccess;
}

bbFlag bbPass_R32F_multiply_RGBA8(
    bbRenderPass* render_pass,
    bbPixelBuffer* in_r32f,
    bbPixelBuffer* in_rgba,
    bbPixelBuffer* out_buffer) {


    bbPass_R32F_multiply_RGBA8_struct *compositor =
        &render_pass->r32f_multiply_rgba8;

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
    glDrawArrays(GL_TRIANGLES, 0, 3);

    return bbSuccess;
}