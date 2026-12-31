#version 450 core
layout(location = 0) in vec2 position;
layout(location = 1) in vec2 texCoord;
layout(location = 2) in uint vertexLayer;
layout(location = 3) in uint vertexBinding;
flat out uint layer;
flat out uint binding;
out vec2 UV;
void main()
{
     gl_Position = vec4(
          position.x * 2.0 - 1.0,
          1.0 - position.y * 2.0,
          0.0,
          1.0
     );
    UV = texCoord;
    layer = vertexLayer;
    binding  = vertexBinding;
};
