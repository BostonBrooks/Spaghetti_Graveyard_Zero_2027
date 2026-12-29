#version 450 core
layout(binding = 0) uniform sampler2D scalar_texture;
uniform float minimum;
uniform float maximum;
in vec2 UV;
out vec4 fragColor;
void main()
{
    float value = texture(scalar_texture, UV).r;
    float grey = clamp(
        (value - minimum) / (maximum - minimum),
        0.0, 1.0);
    fragColor = vec4(vec3(grey), 1.0);
}