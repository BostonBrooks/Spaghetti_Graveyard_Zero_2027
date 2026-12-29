#include "engine/graphics/render_pass/ProjectVertexArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/render_pass/bbShader.h"
#include "engine/graphics/render_pass/bbRenderPass.h"
#include "engine/graphics/vertex_arrays/bbVertexArray.h"

bbFlag bbPass_projectVertexArrayDepth_init(
    bbPass_projectVertexArrayDepth_struct *projection) {

    GLuint vertex = bbShader_compileFromFile(
        GL_VERTEX_SHADER,
        "render_pass/VertexArray.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "render_pass/VertexArray_depth.frag");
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


    return bbSuccess;
}


bbFlag bbPass_projectVertexArrayDepth_setParams(
    bbRenderPass* render_pass,
    bbPass_projectVertexArrayDepth_params *params){

    bbPass_projectVertexArrayDepth_struct* projection =
         &render_pass->vertex_array_depth;

    projection->params = *params;


    GLuint shader_program = projection->shader_program;


    glProgramUniform1f(shader_program, projection->viewport_scale_id, params->scale);
    glProgramUniform3f(shader_program, projection->camera_sub_square_id,
        params->camera_sub_square.i, params->camera_sub_square.j, params->camera_sub_square.k);

    glProgramUniform2i(shader_program, projection->delta_square_id,
        params->delta_square_i,params->delta_square_j);

    return bbSuccess;
}


bbFlag bbPass_projectVertexArrayDepth_setDeltaSquare(
    bbRenderPass* render_pass,
    I32 delta_square_i,
    I32 delta_square_j) {

    bbPass_projectVertexArrayDepth_struct* projection =
         &render_pass->vertex_array_depth;

    projection->params.delta_square_i = delta_square_i;
    projection->params.delta_square_j = delta_square_j;

    GLuint shader_program = projection->shader_program;

    glProgramUniform2i(shader_program, projection->delta_square_id,
    delta_square_i,delta_square_j);

    return bbSuccess;
}


bbFlag bbPass_projectVertexArrayDepth(
    bbRenderPass* render_pass,
    bbVertexArray* vertex_array,
    bbPixelBuffer* out_buffer) {

    bbPass_projectVertexArrayDepth_struct* projection =
         &render_pass->vertex_array_depth;

    GLuint shader_program = projection->shader_program;

    glUseProgram(shader_program);

    glProgramUniform2f(shader_program, projection->buffer_size_id, out_buffer->width , out_buffer->height);
    glViewport(0, 0, out_buffer->width, out_buffer->height);



    glBindVertexArray(vertex_array->vao);
    glBindFramebuffer(GL_FRAMEBUFFER, out_buffer->shared_fbo);

    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_CULL_FACE);

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    glDrawArrays(GL_TRIANGLES, 0, vertex_array->vertex_count);

    return bbSuccess;
}