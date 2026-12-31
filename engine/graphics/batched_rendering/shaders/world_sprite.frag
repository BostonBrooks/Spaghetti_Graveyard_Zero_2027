#version 450 core
in vec2 UV;
layout(binding = 0) uniform sampler2DArray textures0;
layout(binding = 1) uniform sampler2DArray textures1;
layout(binding = 2) uniform sampler2DArray textures2;
layout(binding = 3) uniform sampler2DArray textures3;
flat in uint layer;
flat in uint binding;
out vec4 fragColour;
void main()
{
    vec3 coords = vec3(UV, float(layer));
    if (binding == 0u)
        fragColour = texture(textures0, coords);
    else if (binding == 1u)
        fragColour = texture(textures1, coords);
    else if (binding == 2u)
        fragColour = texture(textures2, coords);
    else if (binding == 3u)
        fragColour = texture(textures3, coords);
    else
        fragColour = vec4(0.0, 1.0, 1.0, 1.0);
};
