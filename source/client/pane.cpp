#include "pane.h"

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
        .cornerRounding = this->cornerRounding
    };
    return params;
}

void Pane::Update(float dt)
{
    (void)dt;
}

Pane::Pane(const CreateInfo& info)
    : Widget(info), bgColor(info.bgColor), cornerRounding(info.cornerRounding)
{
}

