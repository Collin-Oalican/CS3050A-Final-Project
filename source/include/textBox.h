#ifndef TEXT_BOX_H
#define TEXT_BOX_H

#include "pane.h"
#include "renderer.h"
#include "widget.h"

#include <SDL3_ttf/SDL_ttf.h>

class TextBox : public Pane, public WidgetCreate<TextBox>
{
    friend class WidgetCreate<TextBox>;
public:
    using WidgetCreate<TextBox>::Create;

    virtual ~TextBox();

    // virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    void Render(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer);
    // virtual void Update(float dt) override;

    // virtual bool IsInside(const glm::ivec2& pos) const override;

    // virtual void SetColor(const glm::vec3& color) override;
    
    virtual void SetText(const std::string& newText);
    virtual void SetFontSize(float newSize);

protected:
    friend class Renderer;
    static inline Renderer* renderer = nullptr; // renderer should exist at this point lol

    // idk how much memory these need but this should be enough
    RenderBuffer vbo = RenderBuffer(1000000);
    RenderBuffer ebo = RenderBuffer(1000000);

    TTF_Text* text;
    std::string textString;
    float fontSize = 24;

    TextBox(const CreateInfo& info);
};

#endif // TEXT_BOX_H
