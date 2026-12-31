
#include "engine/graphics/render_pass/bbPass_fog.h"
#include "engine/graphics/render_pass/bbRenderPass.h"
#include <stdlib.h>
#include <string.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbFlag.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/render_pass/bbShader.h"

bbFlag bbPass_fog_init(
    bbPass_fog_struct *compositor,
    float fog_start,
    float fog_density,
    const GLfloat fog_colour[4]) {


    GLuint vertex = bbShader_compileFromFile(
        GL_VERTEX_SHADER,
        "render_pass/FullScreen.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "render_pass/bbPass_fog.frag");
    GLuint program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    compositor->shader_program = program;
    compositor->fog_start_location =
        glGetUniformLocation(program, "fog_start");
    compositor->fog_start = fog_start;
    glProgramUniform1f(
        program,
        compositor->fog_start_location,
        fog_start);


    compositor->fog_end_location =
        glGetUniformLocation(program, "fog_density");
    compositor->fog_density = fog_density;
    glProgramUniform1f(
        program,
        compositor->fog_end_location,
        fog_density);

    compositor->fog_colour_location =
    glGetUniformLocation(program, "fog_colour");

    memcpy(compositor->fog_colour,
        fog_colour,4*sizeof(GLfloat));

    glProgramUniform4fv(
        program,
        compositor->fog_colour_location,
        1,
        fog_colour);

    return bbSuccess;
}

bbFlag bbPass_fog(
    bbRenderPass* render_pass,
    bbPixelBuffer* in_r32f,
    bbPixelBuffer* in_rgba,
    bbPixelBuffer* out_buffer) {


    bbPass_fog_struct *compositor =
        &render_pass->fog;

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