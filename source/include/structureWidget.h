#ifndef STRUCTURE_WIDGET_H
#define STRUCTURE_WIDGET_H

#include "pane.h"

class StructureWidget : public Pane, public WidgetCreate<StructureWidget>
{
    friend class WidgetCreate<Pane>;
public:
    using WidgetCreate<StructureWidget>::Create;

    virtual ~StructureWidget() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    virtual void Update(float dt) override;

    virtual bool IsInside(const glm::ivec2& pos) const override;

    virtual void SetColor(const glm::vec4& color);

protected:
    glm::vec4 bgColor;
    float cornerRounding;

    StructureWidget(const CreateInfo& info);
};

#endif // STRUCTURE_WIDGET_H
