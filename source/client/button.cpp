#include "button.h"

#include <SDL3/SDL_events.h>

bool Button::HandleEvent(const SDL_Event& event)
{ 
    bool handled = false;
    switch (event.type)
    {
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            auto button = event.button; // TODO: maybe we want other mouse buttons?
            if (button.button == SDL_BUTTON_LEFT && IsInside({ button.x, button.y }))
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
    Pane::Update(dt);
}

void Button::Press()
{
    if (pressFunction)
        pressFunction(*this);
}

Button::Button(const CreateInfo& info, const PressFunction& fn)
    : Pane(info), pressFunction(fn)
{
}
