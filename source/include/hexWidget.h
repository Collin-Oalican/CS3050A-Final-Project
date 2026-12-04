#ifndef HEX_WIDGET_H
#define HEX_WIDGET_H

#include "button.h"
#include "widget.h"

class HexWidget : public Button, public WidgetCreate<HexWidget>
{
    friend class WidgetCreate<HexWidget>;
public:
    using WidgetCreate<HexWidget>::Create;

    virtual ~HexWidget() = default;
    
    virtual RenderInstanceParams RenderParams() override;

    virtual bool IsInside(const glm::ivec2& pos) const override;

protected:
    HexWidget(const CreateInfo& info);
};

#endif // HEX_WIDGET_H

