#version 450 core
in vec2 texCoords;
layout(binding = 0) uniform sampler2DArray textures0;
layout(binding = 1) uniform sampler2DArray textures1;
layout(binding = 2) uniform sampler2DArray textures2;
layout(binding = 3) uniform sampler2DArray textures3;
layout(binding = 4) uniform sampler2D terrain_depth;
flat in float depth;
flat in uint layer;
flat in uint binding;
out vec4 fragColour;
void main()
{
    float ground_depth = texelFetch(
        terrain_depth,
        ivec2(gl_FragCoord.xy),
        0
    ).r;

    if (depth > ground_depth)
        discard;

    vec3 coords = vec3(texCoords, float(layer));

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
