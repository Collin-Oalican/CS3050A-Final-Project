#include "structureWidget.h"
#include "vertex.h"

#include <glm/gtc/matrix_transform.hpp>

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
                .widgetType = Type::QUAD,
                .rotation = glm::mat4(1.0)
            };
            break;
        }
        case CITY:
        {
            params = {
                .position = GetAbsolutePosition(),
                .size = this->size,
                .color = teamColors.at(ownerId != -1 ? ownerId : 0),
                .cornerRounding = this->cornerRounding,
                .widgetType = Type::QUAD,
                .rotation = glm::rotate(glm::mat4(1.0), glm::radians(45.0f), glm::vec3(0.0, 0.0, -1.0))
            };
            break;
        }
        case ROAD:
        {
            params = {
                .position = GetAbsolutePosition(),
                .size = this->size,
                .color = teamColors.at(ownerId != -1 ? ownerId : 0),
                .cornerRounding = this->cornerRounding,
                .widgetType = Type::QUAD,
                .rotation = glm::rotate(glm::mat4(1.0), this->rotation, glm::vec3(0.0, 0.0, -1.0))
            };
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
