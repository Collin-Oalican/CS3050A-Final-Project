#ifndef PANE_H
#define PANE_H

#include "widget.h"

class Pane : public Widget, public WidgetCreate<Pane>
{
    friend class WidgetCreate<Pane>;
public:
    virtual ~Pane() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    virtual void Update(float dt) override;

protected:
    glm::vec3 bgColor;
    float cornerRounding;

    Pane(const Widget::CreateInfo& info, const glm::vec3& bgColor, float cornerRounding = 0.0f);
};

#endif // PANE_H
