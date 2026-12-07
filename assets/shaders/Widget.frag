#version 460 core

// uber shader from hell

#define WIDGET_TYPE_QUAD 0
#define WIDGET_TYPE_HEX 1
#define WIDGET_TYPE_TEXT 2
#define WIDGET_TYPE_HEX_GRID 3

#define BIOME_FOREST 0
#define BIOME_PASTURE 0
#define BIOME_FIELD 0
#define BIOME_HILL 0
#define BIOME_MOUNTAIN 0
#define BIOME_DESERT 5

const vec4 BIOME_COLORS[] = vec4[](
    vec4(0.0, 144.0 / 255.0, 56.0 / 255.0, 1.0),
    vec4(150.0 / 255.0, 196.0 / 255.0, 101.0 / 255.0, 1.0),
    vec4(241.0 / 255.0, 214.0 / 255.0, 103.0 / 255.0, 1.0),
    vec4(215.0 / 255.0, 126.0 / 255.0, 58.0 / 255.0, 1.0),
    vec4(143.0 / 255.0, 148.0 / 255.0, 140.0 / 255.0, 1.0),
    vec4(238.0 / 255.0, 218.0 / 255.0, 151.0 / 255.0, 1.0)
);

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
    float innerRadius = sqrt(3.0) * 0.25; // maps hex to a quad
    float d = sdHexagon(vec2(uv - 0.5), innerRadius);

    float w = 0.5 * fwidth(d);
    float fillMask = 1.0 - smoothstep(-w, w, d);

    vec4 color = BIOME_COLORS[instance.hexBiome];

    return vec4(color.rgb, color.a * fillMask);
}

vec2 HexCorner(vec2 center, int corner, float width, float radius)
{
    const vec2 offsets[6] = vec2[6](
        vec2(0.0, -2.0), vec2(1.0, -1.0), vec2(1.0, 1.0),
        vec2(0.0, 2.0), vec2(-1.0, 1.0), vec2(-1.0, -1.0)
    );
    return center + vec2(offsets[corner].x * width * 0.5, offsets[corner].y * radius * 0.5);
}

vec4 drawHexGrid(vec2 uv, Instance instance)
{
    const float margin = 8.0;
    const float borderHalfWidth = 1.5;
    const float edgeTrim = 0.02;

    vec2 quadSize = vec2(instance.size);
    vec2 boardSize = quadSize - vec2(2.0 * margin);
    float side = boardSize.y * 0.25;
    float radius = side * 0.5;
    float width = sqrt(3.0) * radius;

    vec2 p = uv * quadSize - (vec2(margin) + boardSize * 0.5);

    const int rowLengths[5] = int[5](3, 4, 5, 4, 3);
    const int rowStartQ[5] = int[5](0, -1, -2, -2, -2);
    const float apothem = width * 0.5;

    float nearestBoundary = 1.0e9;
    float nearestSigned = 1.0e9;
    vec2 nearestCenter = vec2(0.0);
    for (int row = 0; row < 5; ++row)
    {
        float axialR = float(row - 2);
        for (int col = 0; col < rowLengths[row]; ++col)
        {
            float axialQ = float(rowStartQ[row] + col);
            vec2 tileCenter = vec2(width * (axialQ + 0.5 * axialR), 1.5 * radius * axialR);
            float tileDistance = sdHexagon(p - tileCenter, apothem);

            if (abs(tileDistance) < nearestBoundary)
            {
                nearestBoundary = abs(tileDistance);
                nearestSigned = tileDistance;
                nearestCenter = tileCenter;
            }
        }
    }

    bool alongEdge = false;
    if (nearestSigned > 0.0)
    {
        for (int corner = 0; corner < 6; ++corner)
        {
            vec2 a = HexCorner(nearestCenter, corner, width, radius);
            vec2 ab = HexCorner(nearestCenter, (corner + 1) % 6, width, radius) - a;
            float t = dot(p - a, ab) / max(dot(ab, ab), 0.0001);
            if (t >= -edgeTrim && t <= 1.0 + edgeTrim)
            {
                alongEdge = true;
                break;
            }
        }
    }

    float w = 0.5 * fwidth(nearestBoundary);
    float borderMask = 0.0;
    if (nearestSigned <= 0.0 || alongEdge)
        borderMask = 1.0 - smoothstep(borderHalfWidth - w, borderHalfWidth + w, nearestBoundary);

    return vec4(instance.color.rgb, instance.color.a * borderMask);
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
        case WIDGET_TYPE_HEX_GRID:
        {
            fragColor = drawHexGrid(uv, curInstance);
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
