#include "engine/graphics/render_pass/ProjectVertexArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/render_pass/bbShader.h"
#include "engine/graphics/render_pass/bbRenderPass.h"
#include "engine/graphics/vertex_arrays/bbVertexArray.h"

bbFlag bbPass_projectVertexArray_init(
    bbPass_projectVertexArray_struct *projection) {

    GLuint vertex = bbShader_compileFromFile(
        GL_VERTEX_SHADER,
        "render_pass/VertexArray.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "render_pass/VertexArray_project.frag");
    GLuint shader_program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);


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


bbFlag bbPass_projectVertexArray_setParams(
    bbRenderPass* render_pass,
    bbPass_projectVertexArray_params *params){

    bbPass_projectVertexArray_struct* projection =
         &render_pass->project_vertex_array;

    projection->params = *params;


    GLuint shader_program = projection->shader_program;


    glProgramUniform1f(shader_program, projection->viewport_scale_id, params->scale);
    glProgramUniform3f(shader_program, projection->camera_sub_square_id,
        params->camera_sub_square.i, params->camera_sub_square.j, params->camera_sub_square.k);

    glProgramUniform2i(shader_program, projection->delta_square_id,
        params->delta_square_i,params->delta_square_j);

    return bbSuccess;
}


bbFlag bbPass_projectVertexArray_setDeltaSquare(
    bbRenderPass* render_pass,
    I32 delta_square_i,
    I32 delta_square_j) {

    bbPass_projectVertexArray_struct* projection =
         &render_pass->project_vertex_array;

    projection->params.delta_square_i = delta_square_i;
    projection->params.delta_square_j = delta_square_j;

    GLuint shader_program = projection->shader_program;

    glProgramUniform2i(shader_program, projection->delta_square_id,
    delta_square_i,delta_square_j);

    return bbSuccess;
}


bbFlag bbPass_projectVertexArray(
    bbRenderPass* render_pass,
    bbVertexArray* vertex_array,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer) {

    bbPass_projectVertexArray_struct* projection =
         &render_pass->project_vertex_array;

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