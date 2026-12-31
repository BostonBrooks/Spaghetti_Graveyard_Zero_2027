#version 450 core
layout(location = 0) in vec2 position;
layout(location = 1) in vec2 texCoord;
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
};