#version 450 core
layout(binding = 0) uniform sampler2D scalar_texture;
layout(binding = 1) uniform sampler2D colour_texture;
uniform float scale;
uniform float offset;
in vec2 UV;
out vec4 fragColor;
void main()
{
    float scalar = texture(scalar_texture, UV).r;
    vec4 colour = texture(colour_texture, UV);
    scalar = scale * scalar + offset;
    fragColor = vec4(colour.rgb*scalar, colour.a);
}
