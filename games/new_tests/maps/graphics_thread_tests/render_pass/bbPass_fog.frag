#version 450 core
layout(binding = 0) uniform sampler2D scalar_texture;
layout(binding = 1) uniform sampler2D colour_texture;
uniform float fog_start;
uniform float fog_end;
uniform vec4 fog_colour;
in vec2 UV;
out vec4 fragColor;
void main()
{
    float depth = texture(scalar_texture, UV).r;
    vec4 scene_colour = texture(colour_texture, UV);
    float opacity = smoothstep(fog_start, fog_end, depth);
    fragColor = mix(scene_colour, fog_colour, opacity);
}
