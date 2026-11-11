#version 460 core

#define WIDGET_TYPE_QUAD 0
#define WIDGET_TYPE_HEX 1

struct VertexAttribute
{
    float pos[3];
    float uv[2];
};

struct Instance
{
    ivec2 position;
    ivec2 size;
    vec4 color;
    float cornerRounding;
    const uint widgetType;
};

layout (std430, binding = 0) readonly buffer VertexAttributes
{
    VertexAttribute[] vertices;
};

layout (std430, binding = 1) readonly buffer InstanceData
{
    Instance[] instanceData;
};

layout (location = 0) uniform mat4 projection;

layout (location = 0) out vec2 uv;
layout (location = 1) flat out uint instanceId;

void main()
{
    VertexAttribute vertex = vertices[gl_VertexID];

    instanceId = gl_BaseInstance + gl_InstanceID;
    Instance curInstance = instanceData[instanceId];

    vec3 pos = vec3(vertex.pos[0], vertex.pos[1], vertex.pos[2]);
    pos = vec3(pos.xy + vec2(0.5), pos.z); // the unit quad is centered but we want [0,1]
    uv = vec2(vertex.uv[0], vertex.uv[1]);

    vec2 pixelPos = (pos.xy * vec2(curInstance.size)) + vec2(curInstance.position);

    gl_Position = projection * vec4(pixelPos, pos.z, 1.0);
}
