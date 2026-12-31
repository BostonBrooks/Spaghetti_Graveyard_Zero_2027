#version 450 core
in vec2 UV;
layout(binding = 0) uniform sampler2D textures;
out vec4 fragColour;
void main()
{
    fragColour = texture(textures, UV);
}