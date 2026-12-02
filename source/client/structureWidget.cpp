#include "structureWidget.h"
#include "vertex.h"

StructureWidget::StructureWidget(const CreateInfo& info, int ownerId, BuildingType buildingType)
    : Pane(info), ownerId(ownerId), type(buildingType)
{
}

Widget::RenderInstanceParams StructureWidget::RenderParams()
{
    RenderInstanceParams params;
    using enum BuildingType;
    switch (type)
    {
        case NONE:
            throw std::runtime_error("This shouldn't happen");
            break;
        case SETTLEMENT:
        {
            params = {
                .position = GetAbsolutePosition(),
                .size = this->size,
                .color = teamColors.at(ownerId != -1 ? ownerId : 0),
                .cornerRounding = this->cornerRounding,
                .widgetType = Type::QUAD
            };
            break;
        }
        case CITY:
        case ROAD:
        {
            throw std::runtime_error("not implemented");
            break;
        }
    }
    return params;
}

bool StructureWidget::IsInside(const glm::ivec2& pos) const
{
    (void)pos;
    return false;
}
