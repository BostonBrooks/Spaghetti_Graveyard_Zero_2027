#version 450 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec4 UVs;
layout(location = 2) in uint vertexLayer;
layout(location = 3) in uint vertexBinding;
flat out uint layer;
flat out uint binding;
out vec2 texCoords;
flat out float depth;
uniform vec2 buffer_size;
uniform float scale;
uniform vec3 camera_sub_square;
uniform ivec2 delta_square;

const vec2 corners[6] = vec2[6](
    vec2(0.0, 0.0),
    vec2(1.0, 0.0),
    vec2(0.0, 1.0),
    vec2(1.0, 0.0),
    vec2(0.0, 1.0),
    vec2(1.0, 1.0)
);

void main()
{
    gl_Position = vec4(
         position.x * 2.0 - 1.0,
         1.0 - position.y * 2.0,
         0.0,
         1.0
    );

    vec2 corner = corners[gl_VertexID];

    texCoords = mix(UVs.xy, UVs.zw, corner);

    layer = vertexLayer;
    binding = vertexBinding;

    const vec2 sprite_size = vec2(320.0, 400.0);
    const vec2 sprite_origin = vec2(160.0, 370.0);
    vec3 relative_position = position - camera_sub_square;
    const float POINTS_PER_SQUARE = 4096.0;
    relative_position.xy += vec2(delta_square) * POINTS_PER_SQUARE;
    vec2 screenPoints = vec2(
        relative_position.x + relative_position.y,
        0.5 * (relative_position.x - relative_position.y) - relative_position.z
    );
    vec2 offset = corner * sprite_size - sprite_origin;
    vec2 pixels = scale * (screenPoints / 8.0 + offset);
    vec2 ndc = 2.0 * pixels / buffer_size;
    ndc.y = -ndc.y;
    gl_Position = vec4(ndc, 0.0, 1.0);
    depth = relative_position.y - relative_position.x;

};
