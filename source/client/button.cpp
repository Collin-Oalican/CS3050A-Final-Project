#include "button.h"

bool Button::HandleEvent(const SDL_Event& event)
{ 
    (void)event;
    return false;
}

Widget:: RenderInstanceParams Button::RenderParams()
{ 
    return {};
}

void Button::Update(float dt)
{
    (void)dt;
}

void Button::Press()
{
}

Button::Button(const CreateInfo& info, PressFunction fn)
    : Widget(info), pressFunction(fn)
{
}
