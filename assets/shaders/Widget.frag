#version 460 core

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
};

layout (std430, binding = 1) readonly buffer InstanceData
{
    Instance[] instanceData;
};

layout (binding = 0) uniform sampler2D tex;

layout (location = 0) in vec2 uv;
layout (location = 1) flat in uint instanceId;

layout (location = 0) out vec4 fragColor;

// SDF Functions:
// https://iquilezles.org/articles/distfunctions2d/

// https://www.shadertoy.com/view/4llXD7
float sdRoundedBox( in vec2 p, in vec2 b, in vec4 r )
{
    r.xy = (p.x>0.0)?r.xy : r.zw;
    r.x  = (p.y>0.0)?r.x  : r.y;
    vec2 q = abs(p)-b+r.x;
    return min(max(q.x,q.y),0.0) + length(max(q,0.0)) - r.x;
}

float sdHexagon( in vec2 p, in float r )
{
    const vec3 k = vec3(-0.866025404,0.5,0.577350269);
    p = abs(p.yx); // p.xy swapped around to make a pointy top hexagon instead of flat top
    p -= 2.0*min(dot(k.xy,p),0.0)*k.xy;
    p -= vec2(clamp(p.x, -k.z*r, k.z*r), r);
    return length(p)*sign(p.y);
}

vec4 drawQuad(vec2 uv, Instance instance)
{
    vec2 boxSize = vec2(instance.size);
    vec2 p = (uv - 0.5) * boxSize;
    float radius = min(instance.cornerRounding, 0.5) * min(boxSize.x, boxSize.y);
    float d = sdRoundedBox(p, boxSize * 0.5, vec4(radius));

    // anti aliasing for sdf edges
    float w = 0.5 * fwidth(d);
    float a = smoothstep(-w, w, d);

    return vec4(instance.color.rgb, instance.color.a - a);
}

vec4 drawHex(vec2 uv, Instance instance)
{
    float outerRadius = 0.5; // just half of the unit quad
    float innerRadius = sqrt(3.0) * outerRadius / 2.0; // maps hex to a quad
    float d = sdHexagon(vec2(uv - 0.5), innerRadius);

    // TODO: make these instance data or something
    vec4 borderColor = vec4(vec3(0.0), 1.0);
    float borderWidth = 0.04;

    float w = 0.5 * fwidth(d);
    float fillMask = 1.0 - smoothstep(-w, w, d);
    float borderMask = 1.0 - smoothstep(-w, w, d + borderWidth);

    vec4 col = mix(borderColor, instance.color, borderMask);
    col.a *= fillMask;

    return col;
}

vec4 drawText(vec2 uv, Instance instance)
{
    vec4 texColor = texture(tex, uv);
    return vec4(instance.color.rgb, texColor.a);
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
            fragColor = drawHex(uv, curInstance);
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
