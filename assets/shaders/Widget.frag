#version 460 core

#extension GL_ARB_bindless_texture : require

#define WIDGET_TYPE_QUAD 0
#define WIDGET_TYPE_HEX 1
#define WIDGET_TYPE_TEXT 2

struct Instance
{
    ivec2 position;
    ivec2 size;
    vec4 color;
    float cornerRounding;
    uint widgetType;
    sampler2D textureHandle;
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
    float a = smoothstep(-w, w, d);

    return vec4(instance.color.rgb, instance.color.a - a);
}

vec4 drawText(vec2 uv, Instance instance)
{
    vec4 texColor = texture2D(instance.textureHandle, uv);
    vec4 textColor = vec4(1.0);
    return texColor;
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
        case WIDGET_TYPE_TEXT:
        {
            fragColor = drawText(uv, curInstance);
            break;
        }
        default:
        {
            fragColor = vec4(0.0, 0.0, 0.0, 1.0);
            break;
        }
    }

}
