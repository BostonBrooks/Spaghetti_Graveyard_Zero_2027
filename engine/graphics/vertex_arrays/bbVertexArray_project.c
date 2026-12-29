#include "engine/graphics/vertex_arrays/bbVertexArray_project.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/render_pass/bbShader.h"



bbFlag bbVertexArray_depth_init(
bbVertexArray_projection *projection) {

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

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);

    return bbSuccess;

}

bbFlag bbVertexArray_projection_init(
    bbVertexArray_projection *projection) {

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