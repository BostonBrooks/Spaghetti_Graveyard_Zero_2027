#version 450 core

in vec2 UV;

layout(binding = 0) uniform sampler2DArray textures;

uniform int layer;

out vec4 fragColour;

void main()
{
    fragColour = texture(textures, vec3(UV, float(layer)));
}