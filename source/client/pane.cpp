#include "pane.h"

Pane::Pane(const Widget::CreateInfo& info, const glm::vec3& bgColor, float cornerRounding)
    : Widget(info), bgColor(bgColor), cornerRounding(cornerRounding)
{
}

Widget::RenderInstanceParams Pane::RenderParams()
{
    RenderInstanceParams params{
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = glm::vec4(this->bgColor, 1.0f),
        .cornerRounding = this->cornerRounding
    };
    return params;
}

bool Pane::HandleEvent(const SDL_Event &event)
{
    (void)event;
    return false;
}

void Pane::Update(float dt)
{
    (void)dt;
}
