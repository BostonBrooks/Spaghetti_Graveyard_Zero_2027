#version 450 core
layout(binding = 0) uniform sampler2D scalar_texture;
layout(binding = 1) uniform sampler2D colour_texture;
uniform float fog_start;
uniform float fog_density;
uniform vec4 fog_colour;
in vec2 UV;
out vec4 fragColor;
void main()
{
    float depth = texture(scalar_texture, UV).r;
    vec4 scene_colour = texture(colour_texture, UV);
    float fog_depth = max(0.0, depth - fog_start);
    float scaled_depth = fog_depth * fog_density;
    float opacity = 1.0 - exp(-scaled_depth * scaled_depth);
    fragColor = mix(scene_colour, fog_colour, opacity);
}
