#include "button.h"

#include <SDL3/SDL_events.h>

bool Button::HandleEvent(const SDL_Event& event)
{ 
    bool handled = false;
    switch (event.type)
    {
        // TODO: pass down which mouse button was pressed
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            auto button = event.button;
            if (IsInside({ button.x, button.y }))
            {
                Press();
                handled = true;
            }
        }
    }

    if (handled)
        return true;

    if (auto p = parent.lock())
        return p->HandleEvent(event);

    return false;
}

Widget::RenderInstanceParams Button::RenderParams()
{ 
    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = bgColor,
        .cornerRounding = this->cornerRounding,
        .widgetType = Type::QUAD
    };
    return params;
}

void Button::Update(float dt)
{
    (void)dt;
}

bool Button::IsInside(const glm::ivec2& pos) const
{
    auto absPos = GetAbsolutePosition();
    return (pos.x >= absPos.x && pos.x <= absPos.x + size.x) &&
           (pos.y >= absPos.y && pos.y <= absPos.y + size.y);
}

void Button::Press()
{
    pressFunction(*this);
}

void Button::SetColor(const glm::vec4& color)
{
    bgColor = color;
}

Button::Button(const CreateInfo& info, const PressFunction& fn)
    : Widget(info), bgColor(info.bgColor), cornerRounding(info.cornerRounding), pressFunction(fn)
{
}
