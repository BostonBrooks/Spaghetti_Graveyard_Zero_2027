#include "engine/graphics/render_pass/HeightMap_shade.h"
#include <stdlib.h>
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/render_pass/bbShader.h"
#include "engine/graphics/render_pass/bbRenderPass.h"
static const float L_Kernel[65] = {0.000000, -0.001032, -0.004303, -0.009948,
                            -0.017905, -0.027892, -0.039389, -0.051644, -0.063684, -0.074349, -0.082335,
                            -0.086260, -0.084725, -0.076399, -0.060095, -0.034851, 0.000000, 0.044764,
                            0.099341, 0.163195, 0.235347, 0.314384, 0.398503, 0.485562, 0.573159, 0.658729,
                            0.739643, 0.813323, 0.877354, 0.929589, 0.968246, 0.991992, 1.000000, 0.991992,
                            0.968246, 0.929589, 0.877354, 0.813323, 0.739643, 0.658729, 0.573159, 0.485562,
                            0.398503, 0.314384, 0.235347, 0.163195, 0.099341, 0.044764, 0.000000, -0.034851,
                            -0.060095, -0.076399, -0.084725, -0.086260, -0.082335, -0.074349, -0.063684,
                            -0.051644, -0.039389, -0.027892, -0.017905, -0.009948, -0.004303, -0.001032,
                            0.000000};

static const float I_Kernel[65] = {0.000000, 0.000000, 0.000000, 0.000000,
                            0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000,
                            0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000,
                            0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000,
                            0.000000, 0.000000, 0.000000, 0.000000, 0.000000,
                            0.0, 1.000000, 1.000000,
                            1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000,
                            1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 0.000000, 0.000000,
                            0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000,
                            0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000, 0.000000,
                            0.000000};

static const float GD_Kernel[97] = {-0.000370, -0.000525, -0.000739, -0.001032,
                             -0.001429, -0.001962, -0.002670, -0.003605, -0.004826, -0.006407, -0.008433,
                             -0.011006, -0.014242, -0.018272, -0.023241, -0.029305, -0.036631, -0.045388,
                             -0.055742, -0.067850, -0.081849, -0.097841, -0.115890, -0.135997, -0.158099,
                             -0.182045, -0.207594, -0.234401, -0.262014, -0.289875, -0.317321, -0.343598,
                             -0.367879, -0.389285, -0.406913, -0.419876, -0.427337, -0.428549, -0.422896,
                             -0.409929, -0.389400, -0.361286, -0.325806, -0.283425, -0.234853, -0.181023,
                             -0.123062, -0.062256, 0.000000, 0.062256, 0.123062, 0.181023, 0.234853, 0.283425,
                             0.325806, 0.361286, 0.389400, 0.409929, 0.422896, 0.428549, 0.427337, 0.419876,
                             0.406913, 0.389285, 0.367879, 0.343598, 0.317321, 0.289875, 0.262014, 0.234401,
                             0.207594, 0.182045, 0.158099, 0.135997, 0.115890, 0.097841, 0.081849, 0.067850,
                             0.055742, 0.045388, 0.036631, 0.029305, 0.023241, 0.018272, 0.014242, 0.011006,
                             0.008433, 0.006407, 0.004826, 0.003605, 0.002670, 0.001962, 0.001429, 0.001032,
                             0.000739, 0.000525, 0.000000};




bbFlag bbPass_HeightMap_shade_init(
	bbPass_HeightMap_shade_struct *compositor,
	U32 points_per_pixel,
	U32 pixels_per_tile,
	U32 tiles_per_square,
	U32 height_map_padding){

	GLuint vertex = bbShader_compileFromFile(
		GL_VERTEX_SHADER,
		"render_pass/FullScreen.vert");
	GLuint fragment = bbShader_compileFromFile(
		GL_FRAGMENT_SHADER,
		"render_pass/HeightMap_shade.frag");
	GLuint program = bbShader_linkProgram(vertex, fragment);
	glDeleteShader(vertex);
	glDeleteShader(fragment);

	glCreateVertexArrays(1, &compositor->vao);
	compositor->shader_program = program;

	compositor->points_per_pixel_location =
		glGetUniformLocation(program, "points_per_pixel");

	glProgramUniform1i(
		program,
		compositor->points_per_pixel_location,
		points_per_pixel);

	compositor->pixels_per_tile_location =
		glGetUniformLocation(program, "pixels_per_tile");

	glProgramUniform1i(
		program,
		compositor->pixels_per_tile_location,
		pixels_per_tile);

	compositor->tiles_per_square_location =
		glGetUniformLocation(program, "tiles_per_square");

	glProgramUniform1i(
		program,
		compositor->tiles_per_square_location,
		tiles_per_square);

	compositor->height_map_padding_location =
		glGetUniformLocation(program, "height_map_padding");

	glProgramUniform1i(
		program,
		compositor->height_map_padding_location,
		height_map_padding);

	compositor->L_Kernel_location =
		glGetUniformLocation(program, "L_Kernel");

	glProgramUniform1fv(
		compositor->shader_program,
		compositor->L_Kernel_location,
		65,
		L_Kernel
	);



	compositor->GD_Kernel_location =
		glGetUniformLocation(program, "GD_Kernel");

	glProgramUniform1fv(
	    compositor->shader_program,
	    compositor->GD_Kernel_location,
	    97,
	    GD_Kernel
    );

	compositor->square_coords_location =
		glGetUniformLocation(program, "square_coords");

	glProgramUniform2i(program,compositor->square_coords_location, 0, 0);


	compositor->buffer_size_location =
		glGetUniformLocation(program, "buffer_size");

	return bbSuccess;
};


bbFlag bbPass_shadeHeightMap(
	bbRenderPass *render_pass,
	bbPixelBuffer* in_buffer,
	bbPixelBuffer* out_buffer,
	I32 square_i,
	I32 square_j) {


	bbPass_HeightMap_shade_struct* compositor =
		&render_pass->height_map_shade;

	//bbDebug("square_i = %u, square_j = %u, location = %d\n",
	//square_i, square_j, compositor->square_coords_location);


	GLuint program = compositor->shader_program;

	//hack: swapping i and j fixed a bug
	glProgramUniform2i(
		program,
		compositor->square_coords_location,
		square_j,
		square_i);

	glProgramUniform2i(
		program,
		compositor->buffer_size_location,
		out_buffer->width,
		out_buffer->height
	);

	//bbDebug("out buffer width = %u, height = %u\n", out_buffer->width, out_buffer->height);

	glUseProgram(program);

	// Bind texture and framebuffer
	glBindTextureUnit(0, in_buffer->shared_texture);
	glViewport(0, 0, out_buffer->width, out_buffer->height);
	glBindFramebuffer(GL_FRAMEBUFFER, out_buffer->shared_fbo);


	glBindVertexArray(compositor->vao);

	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_CULL_FACE);

	glDrawArrays(GL_TRIANGLES, 0, 3);

	glFinish();

	return bbSuccess;
}