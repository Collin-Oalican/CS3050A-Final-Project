#include "pane.h"

#include <glm/gtc/matrix_transform.hpp>

bool Pane::HandleEvent(const SDL_Event &event)
{
    if (auto p = parent.lock())
        return p->HandleEvent(event);

    return false;
}

Widget::RenderInstanceParams Pane::RenderParams()
{
    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = this->bgColor,
        .cornerRounding = this->cornerRounding,
        .widgetType = Type::QUAD,
        .rotation = glm::mat4(1.0)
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

void Pane::SetColor(const glm::vec4& color)
{
    bgColor = color;
}

Pane::Pane(const CreateInfo& info)
    : Widget(info), bgColor(info.bgColor), cornerRounding(info.cornerRounding)
{
}

