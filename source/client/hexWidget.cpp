#include "hexWidget.h"

Widget::RenderInstanceParams HexWidget::RenderParams()
{ 
    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = bgColor,
        .cornerRounding = this->cornerRounding,
        .widgetType = Type::HEX
    };
    return params;
}

bool HexWidget::IsInside(const glm::ivec2& pos) const
{
    (void)pos;
    return false;
}

HexWidget::HexWidget(const CreateInfo& info)
    : Button(info, nullptr)
{
}
