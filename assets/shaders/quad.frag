#version 460 core

layout (location = 0) in vec2 uv;

layout (location = 0) out vec4 fragColor;

void main()
{
    vec3 color = vec3(uv, 1.0);

    fragColor = vec4(color, 1.0);
}
