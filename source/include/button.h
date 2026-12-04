#ifndef BUTTON_H
#define BUTTON_H

#include "pane.h"
#include "widget.h"

#include <functional>

class Button : public Pane, public WidgetCreate<Button>
{
    friend class WidgetCreate<Button>;
public:
    using WidgetCreate<Button>::Create;

    using PressFunction = std::function<void(Button&)>;

    virtual ~Button() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    virtual void Update(float dt) override;

    virtual void Press();

protected:
    Button(const CreateInfo& info, const PressFunction& fn);
    PressFunction pressFunction = nullptr;
};

#endif // BUTTON_H
