#version 460 core
out vec4 fragColor;
in vec2 texCoords;
in float depth;
layout(binding = 0) uniform sampler2D ground_texture;
void main() {
    fragColor = texture(ground_texture, texCoords);
}