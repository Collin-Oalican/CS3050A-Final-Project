#ifndef PANE_H
#define PANE_H

#include "widget.h"

class Pane : public Widget, public WidgetCreate<Pane>
{
    friend class WidgetCreate<Pane>;
public:
    using WidgetCreate<Pane>::Create;

    virtual ~Pane() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    // virtual void Update(float dt) override;

    virtual bool IsInside(const glm::ivec2& pos) const override;

    virtual void SetColor(const glm::vec4& color);

protected:
    glm::vec4 bgColor;
    float cornerRounding;

    Pane(const CreateInfo& info);
};

#endif // PANE_H
