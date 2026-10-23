#version 460 core

struct VertexAttribute
{
    float pos[3];
    float uv[2];
};

layout (std430, binding = 0) readonly buffer VertexAttributes
{
    VertexAttribute[] vertices;
};

layout (location = 0) out vec2 uv;

void main()
{
    VertexAttribute vertex = vertices[gl_VertexID];

    vec3 pos = vec3(vertex.pos[0], vertex.pos[1], vertex.pos[2]);
    uv = vec2(vertex.uv[0], vertex.uv[1]);
    gl_Position = vec4(pos, 1.0);
}
