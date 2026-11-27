#include "textBox.h"

#include "SDL3_ttf/SDL_ttf.h"
#include "renderer.h"

#include <glad/glad.h>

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
    TTF_GetTextSize(text, &size.x, &size.y);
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
    return TTF_CreateText(renderer->textEngine, renderer->GetFont(24), value.c_str(), value.size());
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
    TTF_SetTextFont(text, renderer->GetFont(newSize));
    const int screenSizeX = 640; // TODO: ui scaling and stuff
    TTF_SetTextWrapWidth(text, screenSizeX);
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
