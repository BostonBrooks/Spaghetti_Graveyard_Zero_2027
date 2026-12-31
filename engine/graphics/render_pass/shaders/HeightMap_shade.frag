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
layout(location = 0) out float hillshading;

void main()
	{
    const int kernel_stride = 16;
    vec2 uv = gl_FragCoord.xy / vec2(buffer_size.xy);
    uv.y = 1.0 - uv.y;
    int square_size = pixels_per_tile * tiles_per_square;
	ivec2 pixel = ivec2(uv * float(square_size));
	ivec2 tile = pixel / pixels_per_tile;
	ivec2 remainder = pixel % pixels_per_tile;
	ivec2 kernel_remainder = remainder * kernel_stride / pixels_per_tile;
	ivec2 heightmap_coord =
	        square_coords * tiles_per_square
	        + tile
	        + height_map_padding;
	float partial_x = 0;
	for (int i = -2; i<4; i++){
		for (int j = -1; j<3; j++){
			int X = i * kernel_stride - kernel_remainder.x;
			int Y = j * kernel_stride - kernel_remainder.y;
			float height = texelFetch(
				height_map,
				heightmap_coord + ivec2(i, j),
				0
    		).r;
			partial_x += height * GD_Kernel[X+48]*L_Kernel[Y+32];
		}
	}
	float partial_y = 0;
	for (int i = -1; i<3; i++){
		for (int j = -2; j<4; j++){
			int X = i * kernel_stride - kernel_remainder.x;
			int Y = j * kernel_stride - kernel_remainder.y;
			float height = texelFetch(
				height_map,
				heightmap_coord + ivec2(i, j),
				0
        ).r;
			partial_y += height * GD_Kernel[Y+48]*L_Kernel[X+32];
		}
	}
	vec3 surface_normal;
	surface_normal.x = partial_x;
	surface_normal.y = partial_y;
	surface_normal.z = 0.05;
	surface_normal = normalize(surface_normal);

	vec3 light_incedence;
	light_incedence.x = 1.0;
	light_incedence.y = 1.0;
	light_incedence.z = 1.0;
	light_incedence = normalize(light_incedence);

	float temphillshading = dot(surface_normal, light_incedence);
	if(temphillshading < 0) temphillshading = 0;
	hillshading = temphillshading;
}