#version 460 core
layout(location = 0) out float fragDepth;
in float depth;
void main() {
    fragDepth = depth;
}