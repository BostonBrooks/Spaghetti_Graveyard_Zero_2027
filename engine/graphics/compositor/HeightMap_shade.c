#include "engine/graphics/compositor/HeightMap_shade.h"
#include <stdlib.h>
#include "engine/common/bbDiagnostics.h"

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

static const char *vertex_source =
    "#version 450 core\n"
    "void main()\n"
    "{\n"
    "    vec2 positions[3] = vec2[3](\n"
    "        vec2(-1.0, -1.0),\n"
    "        vec2( 3.0, -1.0),\n"
    "        vec2(-1.0,  3.0)\n"
    "    );\n"
    "    gl_Position = vec4(positions[gl_VertexID], 0.0, 1.0);\n"
    "}\n";

//in init glCreateVertexArrays(1, &compositor->vao);

// //in compose
// glBindVertexArray(compositor->vao);
// glDrawArrays(GL_TRIANGLES, 0, 3);

static const char *heightShader =
	"#version 450 core\n"
	"uniform int points_per_pixel;\n"
	"uniform int pixels_per_tile;\n"
	"uniform int tiles_per_square;\n"
	"uniform int height_map_padding;\n"
    "uniform ivec2 buffer_size;\n"
	"\n"
	"uniform float L_Kernel[65];\n"
	"uniform float GD_Kernel[97];\n"
	"uniform ivec2 square_coords;\n"
	"layout(binding = 0) uniform sampler2D height_map;\n"
	"layout(location = 0) out float hillshading;\n"
	"\n"
	"void main()\n"
	"{\n"
    //"vec2 uv = gl_FragCoord.yx / vec2(buffer_size.yx);\n"

    "vec2 uv = gl_FragCoord.xy / vec2(buffer_size.xy);\n"
    "uv.y = 1.0 - uv.y;\n"
    "int square_size = pixels_per_tile * tiles_per_square;\n"
	"ivec2 pixel = ivec2(uv * float(square_size));\n"
	"ivec2 tile = pixel / pixels_per_tile;\n"
	"ivec2 remainder = pixel % pixels_per_tile;\n"
	"ivec2 heightmap_coord =\n"
	"        square_coords * tiles_per_square\n"
	"        + tile\n"
	"        + height_map_padding;\n"
	"float partial_x = 0;\n"
	"for (int i = -2; i<4; i++){\n"
	"	for (int j = -1; j<3; j++){\n"
	"		int X = i * pixels_per_tile - remainder.x;\n"
	"		int Y = j * pixels_per_tile - remainder.y;\n"
	"		float height = texelFetch(\n"
	"			height_map,\n"
	"			heightmap_coord + ivec2(i, j),\n"
	"			0\n"
    "		).r;\n"
	"		partial_x += height * GD_Kernel[X+48]*L_Kernel[Y+32];\n"
	"	}\n"
	"}\n"
	"float partial_y = 0;\n"
	"for (int i = -1; i<3; i++){\n"
	"	for (int j = -2; j<4; j++){\n"
	"		int X = i * pixels_per_tile - remainder.x;\n"
	"		int Y = j * pixels_per_tile - remainder.y;\n"
	"		float height = texelFetch(\n"
	"			height_map,\n"
	"			heightmap_coord + ivec2(i, j),\n"
	"			0\n"
    "    ).r;\n"
	"		partial_y += height * GD_Kernel[Y+48]*L_Kernel[X+32];\n"
	"	}\n"
	"}\n"
	"vec3 surface_normal;\n"
	"surface_normal.x = partial_x;\n"
	"surface_normal.y = partial_y;\n"
	"surface_normal.z = 0.05;\n"
	"surface_normal = normalize(surface_normal);\n"
	"\n"
	"vec3 light_incedence;\n"
	"light_incedence.x = 1.0;\n"
	"light_incedence.y = 1.0;\n"
	"light_incedence.z = 1.0;\n"
	"light_incedence = normalize(light_incedence);\n"

	"float temphillshading = dot(surface_normal, light_incedence);\n"
	"if(temphillshading < 0) temphillshading = 0;\n"
	"hillshading = temphillshading;\n"
	"}";

/*

	"float elevation = 0.0;\n"
	"for (int i = -1; i < 3; i++) {\n"
	"	for (int j = -1; j < 3; j++) {\n"
	"		int X = i * pixels_per_tile - remainder.x;\n"
	"		int Y = j * pixels_per_tile - remainder.y;\n"
	"		float height = texelFetch(\n"
	"			height_map,\n"
	"			heightmap_coord + ivec2(i, j),\n"
	"			0\n"
	"		).r;\n"
	"		elevation += height\n"
	"				   * L_Kernel[X + 32]\n"
	"				   * L_Kernel[Y + 32];\n"
	"	}\n"
	"}\n"
	"hillshading = elevation;\n"
	"}\n";
*/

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
		GL_FRAGMENT_SHADER, heightShader);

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




bbFlag bbCompositor_shade_init(
	bbCompositor_HeightMap_shade *compositor,
	U32 points_per_pixel,
	U32 pixels_per_tile,
	U32 tiles_per_square,
	U32 height_map_padding){

	GLuint program = createProgram();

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


bbFlag bbCompose_HeightMap_shade(
	bbCompositor_HeightMap_shade *compositor,
	bbPixelBuffer* in_buffer,
	bbPixelBuffer* out_buffer,
	I32 square_i,
	I32 square_j) {

	GLuint program = compositor->shader_program;
	glProgramUniform2i(
		program,
		compositor->square_coords_location,
		square_i,
		square_j);

	glProgramUniform2i(
		program,
		compositor->buffer_size_location,
		out_buffer->width,
		out_buffer->height
	);

	bbDebug("out buffer width = %u, height = %u\n", out_buffer->width, out_buffer->height);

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