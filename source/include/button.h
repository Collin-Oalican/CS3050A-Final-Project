#ifndef BUTTON_H
#define BUTTON_H

#include "widget.h"

#include <functional>

class Button : public Widget, public WidgetCreate<Button>
{
    friend class WidgetCreate<Button>;
public:
    using PressFunction = std::function<void(Button&)>;

    virtual ~Button() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    virtual void Update(float dt) override;
    virtual bool IsInside(const glm::ivec2& pos) const override;

    virtual void Press();

    void SetColor(const glm::vec4& color);

protected:
    glm::vec4 bgColor;
    float cornerRounding;

    Button(const CreateInfo& info, const PressFunction& fn);
    PressFunction pressFunction;
};

#endif // BUTTON_H
