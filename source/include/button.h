#ifndef BUTTON_H
#define BUTTON_H

#include "widget.h"

#include <functional>

class Button : public Widget
{
public:
    using PressFunction = std::function<void()>;

    Button(PressFunction fn);
    virtual ~Button() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual void Update(float dt) override;

    virtual void Press();

protected:
    PressFunction pressFunction;
};

#endif // BUTTON_H
