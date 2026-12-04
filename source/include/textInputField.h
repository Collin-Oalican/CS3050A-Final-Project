#ifndef TEXT_INPUT_FIELD_H
#define TEXT_INPUT_FIELD_H

#include "textBox.h"

#include <SDL3/SDL.h>

#include <cstddef>
#include <functional>
#include <string>
#include <string_view>

class TextInputField : public TextBox, public WidgetCreate<TextInputField>
{
    friend class WidgetCreate<TextInputField>;
public:
    using WidgetCreate<TextInputField>::Create;

    using SubmitFunction = std::function<void(TextInputField&)>;
    using BlurFunction = std::function<void()>;

    virtual ~TextInputField();

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    virtual void Render(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer) override;
    virtual void Update(float dt) override;
    virtual void OnViewportChanged() override;

    virtual void SetText(const std::string& newText) override;
    virtual void SetFontSize(int newSize) override;

    const std::string& GetText() const;
    void SetMaxLength(size_t maxBytes);
    void SetPlaceholder(const std::string& text);
    void SetPlaceholderColor(const glm::vec4& color);
    void SetOnSubmit(const SubmitFunction& fn);
    void SetOnBlur(const BlurFunction& fn);

protected:
    TextInputField(const CreateInfo& info, const std::string& startingText = "");

private:
    size_t maxLength = 128;
    int cursor = 0;
    float blinkTimer = 0.0f;
    bool caretVisible = true;

    TTF_Text* placeholderText = nullptr;
    std::string placeholderString;
    glm::vec4 placeholderColor { 0.55f, 0.55f, 0.55f, 1.0f };

    SubmitFunction onSubmit;
    BlurFunction onBlur;

    void ConfigureText(TTF_Text* textObject, float newSize);
    bool HandleKeyDown(const SDL_KeyboardEvent& key);
    void PlaceCursorAt(const glm::ivec2& screenPos);
    void InsertText(std::string_view input);
    void DeleteCharacterAtCursor();
    void RefreshText();
    void MoveCursorLeft();
    void MoveCursorRight();
    void ResetBlink();
    int CaretLocalX() const;
    void DrawCaret(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer);
};

#endif // TEXT_INPUT_FIELD_H
