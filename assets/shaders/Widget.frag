#version 460 core

#define WIDGET_TYPE_QUAD 0
#define WIDGET_TYPE_HEX 1

struct Instance
{
    ivec2 position;
    ivec2 size;
    vec4 color;
    float cornerRounding;
    const uint widgetType;
};

layout (std430, binding = 1) readonly buffer InstanceData
{
    Instance[] instanceData;
};

layout (location = 0) in vec2 uv;
layout (location = 1) flat in uint instanceId;

layout (location = 0) out vec4 fragColor;

// https://www.shadertoy.com/view/4llXD7
float sdRoundedBox( in vec2 p, in vec2 b, in vec4 r )
{
    r.xy = (p.x>0.0)?r.xy : r.zw;
    r.x  = (p.y>0.0)?r.x  : r.y;
    vec2 q = abs(p)-b+r.x;
    return min(max(q.x,q.y),0.0) + length(max(q,0.0)) - r.x;
}

vec4 drawQuad(vec2 uv, Instance instance)
{
    float d = sdRoundedBox(vec2(uv - 0.5), vec2(0.5), vec4(instance.cornerRounding));

    // anti aliasing for sdf edges
    float w = fwidth(d);
    float a = 1.0 - smoothstep(-w, w, d);

    // don't forget to mix in the alpha if the instance requires it,
    // unused right now
    return vec4(instance.color.rgb, a);
}

void main()
{
    Instance curInstance = instanceData[instanceId];

    switch (curInstance.widgetType)
    {
        case WIDGET_TYPE_QUAD:
        {
            fragColor = drawQuad(uv, curInstance);
            break;
        }
        case WIDGET_TYPE_HEX:
        {
            break;
        }
        default:
        {
            fragColor = vec4(0.0, 0.0, 0.0, 1.0);
            break;
        }
    }

}
