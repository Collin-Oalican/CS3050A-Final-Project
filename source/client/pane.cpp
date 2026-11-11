#include "pane.h"

#include <print>

bool Pane::HandleEvent(const SDL_Event &event)
{
    (void)event;
    return false;
}

Widget::RenderInstanceParams Pane::RenderParams()
{
    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = glm::vec4(this->bgColor, 1.0f),
        .cornerRounding = this->cornerRounding,
        .widgetType = Type::QUAD
    };
    return params;
}

void Pane::Update(float dt)
{
    (void)dt;
}

bool Pane::IsInside(const glm::ivec2& pos) const
{
    auto absPos = GetAbsolutePosition();
    return (pos.x >= absPos.x && pos.x <= absPos.x + size.x) &&
           (pos.y >= absPos.y && pos.y <= absPos.y + size.y);
}

void Pane::SetColor(const glm::vec3& color)
{
    bgColor = color;
}

Pane::Pane(const CreateInfo& info)
    : Widget(info), bgColor(info.bgColor), cornerRounding(info.cornerRounding)
{
}

