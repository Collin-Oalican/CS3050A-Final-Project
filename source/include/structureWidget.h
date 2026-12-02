#ifndef STRUCTURE_WIDGET_H
#define STRUCTURE_WIDGET_H

#include "pane.h"
#include "vertex.h"

#include <array>

class StructureWidget : public Pane, public WidgetCreate<StructureWidget>
{
    friend class WidgetCreate<StructureWidget>;
public:
    using WidgetCreate<StructureWidget>::Create;

    virtual ~StructureWidget() = default;

    // virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    // virtual void Update(float dt) override;

    virtual bool IsInside(const glm::ivec2& pos) const override;

    // virtual void SetColor(const glm::vec4& color);
    
    // TODO: centralized team colors somewhere else than here?

    static constexpr std::array teamColors = std::to_array<glm::vec4>({
        { 1.0, 1.0, 1.0, 1.0 },
        { 1.0, 0.0, 0.0, 1.0 },
        { 0.0, 1.0, 0.0, 1.0 },
        { 0.0, 0.0, 1.0, 1.0 },
        { 1.0, 0.0, 1.0, 1.0 },
    });

    int ownerId = -1;
    BuildingType type = BuildingType::NONE;

protected:
    StructureWidget(const CreateInfo& info, int ownerId, BuildingType buildingType);
};

#endif // STRUCTURE_WIDGET_H
