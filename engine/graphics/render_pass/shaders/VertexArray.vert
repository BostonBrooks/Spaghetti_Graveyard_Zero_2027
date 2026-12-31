
#version 460 core
layout(location = 0) in vec3 position;
out vec2 texCoords;
out float depth;
uniform vec2 buffer_size;
uniform float scale;
uniform vec3 camera_sub_square;
uniform ivec2 delta_square;
void main() {
vec3 relative_position = position - camera_sub_square;
const float POINTS_PER_SQUARE = 4096.0;
relative_position.xy += vec2(delta_square) * POINTS_PER_SQUARE;
vec2 screenPoints = vec2(
    relative_position.x + relative_position.y,
    0.5 * (relative_position.x - relative_position.y) - relative_position.z
);
vec2 pixels = scale * screenPoints / 8.0;
vec2 ndc = 2.0 * pixels / buffer_size;
ndc.y = -ndc.y;
gl_Position = vec4(ndc, 0.0, 1.0);
//Textures were being rotated 90 degrees before being printed
//texCoords = position.xy / POINTS_PER_SQUARE;
texCoords = position.yx / POINTS_PER_SQUARE;
texCoords.y = 1.0 - texCoords.y;
depth = relative_position.y - relative_position.x;
}