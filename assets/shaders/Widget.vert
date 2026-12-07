#version 460 core

#define WIDGET_TYPE_QUAD 0
#define WIDGET_TYPE_HEX 1
#define WIDGET_TYPE_TEXT 2
#define WIDGET_TYPE_HEX_GRID 3

struct VertexAttribute
{
    float pos[3];
    float uv[2];
};

struct TextVertexAttribute
{
    float pos[2];
    float uv[2];
};

struct Instance
{
    ivec2 position;
    ivec2 size;
    vec4 color;
    float cornerRounding;
    uint widgetType;
    mat4 rotation;
    uint hexNumber;
    uint hexBiome;
};

layout (std430, binding = 0) readonly buffer VertexAttributes
{
    VertexAttribute[] vertices;
};

layout (std430, binding = 1) readonly buffer InstanceData
{
    Instance[] instanceData;
};

layout (std430, binding = 2) readonly buffer TextVertexAttributes
{
    TextVertexAttribute[] textVertices;
};

layout (location = 0) uniform mat4 projection;
layout (location = 1) uniform float textScale;

layout (location = 0) out vec2 uv;
layout (location = 1) flat out uint instanceId;

void main()
{
    instanceId = gl_BaseInstance + gl_InstanceID;
    Instance curInstance = instanceData[instanceId];

    if (curInstance.widgetType == WIDGET_TYPE_TEXT)
    {
        TextVertexAttribute vertex = textVertices[gl_VertexID];
        vec2 pos = vec2(vertex.pos[0], vertex.pos[1]);

        uv = vec2(vertex.uv[0], vertex.uv[1]);

        vec2 pixelPos = vec2(pos.x, -pos.y) / textScale + vec2(curInstance.position);
        gl_Position = projection * vec4(pixelPos, 0.0, 1.0);
    }
    else
    {
        VertexAttribute vertex = vertices[gl_VertexID];
        uv = vec2(vertex.uv[0], vertex.uv[1]);

        vec3 pos = vec3(vertex.pos[0], vertex.pos[1], vertex.pos[2]);

        vec2 scaledPos = pos.xy * 2.0 * vec2(curInstance.size);
        vec2 rotatedPos = (curInstance.rotation * vec4(scaledPos, 0.0, 1.0)).xy;

        vec2 pixelPos = (rotatedPos + vec2(curInstance.size)) * 0.5 + vec2(curInstance.position);

        gl_Position = projection * vec4(pixelPos, pos.z, 1.0);
    }
}
