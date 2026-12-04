#include "textBox.h"

#include "SDL3_ttf/SDL_ttf.h"
#include "renderer.h"

#include <glad/glad.h>

#include <cmath>

TextBox::~TextBox()
{
    TTF_DestroyText(text);
}

bool TextBox::HandleEvent(const SDL_Event& event)
{ 
    if (!pressFunction)
        if (auto p = parent.lock())
            return p->HandleEvent(event);

    return Button::HandleEvent(event);
}

Widget::RenderInstanceParams TextBox::RenderParams()
{
    int textWidth = 0;
    int textHeight = 0;
    TTF_GetTextSize(text, &textWidth, &textHeight);

    const float scale = renderer->PixelScale();
    size = {
        static_cast<int>(std::lround(static_cast<float>(textWidth) / scale)),
        static_cast<int>(std::lround(static_cast<float>(textHeight) / scale))
    };

    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = bgColor,
        .cornerRounding = this->cornerRounding,
        .widgetType = Type::TEXT
    };
    return params;
}

TTF_Text* TextBox::CreateTextObject(const std::string& value) const
{
    return TTF_CreateText(renderer->textEngine, renderer->GetFont(fontSize * renderer->PixelScale()), value.c_str(), value.size());
}

void TextBox::OnViewportChanged()
{
    RefreshFont();
}

void TextBox::RefreshFont()
{
    const float scale = renderer->PixelScale();
    TTF_SetTextFont(text, renderer->GetFont(fontSize * scale));
    TTF_SetTextWrapWidth(text, static_cast<int>(std::lround(static_cast<float>(renderer->VirtualSize().x) * scale)));
}

void TextBox::Render(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer)
{
    RenderText(text, pipeline, instanceBuffer, RenderParams());
}

void TextBox::RenderText(TTF_Text* textObject, const RenderPipeline* pipeline,
                         RenderBuffer& instanceBuffer, const RenderInstanceParams& params)
{
    TTF_GLAtlasDrawSequence* sequence = TTF_GetGLTextDrawData(textObject);

    for (auto* seq = sequence; seq; seq = seq->next)
    {
        uint32_t texHandle = 0;
        if (seq->atlas_texture)
            texHandle = seq->atlas_texture;

        // TODO: Fix the synchronization LOL
        instanceBuffer.WaitFence();
        vbo.WaitFence();
        ebo.WaitFence();
        instanceBuffer.Upload(&params, sizeof(params), 0);
        vbo.Upload(seq->vertices, seq->num_vertices * sizeof(TTF_GLAtlasDrawVertex), 0);
        ebo.Upload(seq->indices, seq->num_indices * sizeof(uint16_t), 0);
        
        GLuint vao = renderer->vao;
        glVertexArrayElementBuffer(vao, ebo.handle);

        auto pass = RenderPass()
            .BindPipeline(pipeline)
            .BindTexture(0, texHandle)
            .PushConstant(0, renderer->Projection())
            .PushConstant(1, renderer->PixelScale())
            .BindStorageBuffer(1, &instanceBuffer)
            .BindStorageBuffer(2, &vbo)
            .DrawIndexed(seq->num_indices, 1, 0, 0, 0);

        renderer->Submit(pass);
        instanceBuffer.SetFence();
        vbo.SetFence();
        ebo.SetFence();
    }
}

void TextBox::SetText(const std::string& newText)
{
    TTF_SetTextString(text, newText.c_str(), newText.length());
}

void TextBox::SetFontSize(int newSize)
{
    fontSize = static_cast<float>(newSize);
    RefreshFont();
}

void TextBox::SetPressFunction(PressFunction fn)
{
    pressFunction = fn;
}

TextBox::TextBox(const CreateInfo& info, const std::string& startingText)
    : Button(info, nullptr), textString(startingText)
{
    text = CreateTextObject(textString);
}
