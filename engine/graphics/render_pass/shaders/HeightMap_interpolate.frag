#version 450 core
uniform int points_per_pixel;
uniform int pixels_per_tile;
uniform int tiles_per_square;
uniform int height_map_padding;
uniform ivec2 buffer_size;

uniform float L_Kernel[65];
uniform float GD_Kernel[97];
uniform ivec2 square_coords;
layout(binding = 0) uniform sampler2D height_map;
layout(location = 0) out float hill_height;

void main()\n"
{
    //vec2 uv = gl_FragCoord.yx / vec2(buffer_size.yx);
    vec2 uv = gl_FragCoord.xy / vec2(buffer_size.xy);
    uv.y = 1.0 - uv.y;
    int square_size = pixels_per_tile * tiles_per_square;
	ivec2 pixel = ivec2(uv * float(square_size));
	ivec2 tile = pixel / pixels_per_tile;
	ivec2 remainder = pixel % pixels_per_tile;
	    ivec2 heightmap_coord =
	        square_coords * tiles_per_square
	        + tile
	        + height_map_padding;
	float elevation = 0.0;
	for (int i = -1; i < 3; i++) {
		for (int j = -1; j < 3; j++) {
			int X = i * pixels_per_tile - remainder.x;
			int Y = j * pixels_per_tile - remainder.y;
			float height = texelFetch(
				height_map,
				heightmap_coord + ivec2(i, j),
				0
			).r;
			elevation += height
					   * L_Kernel[X + 32]
    				   * L_Kernel[Y + 32];
		}
	}
	hill_height = elevation;
}