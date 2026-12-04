#include "textInputField.h"

#include "renderer.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <algorithm>
#include <cmath>

constexpr int padding = 4;
constexpr float caretBlinkSeconds = 0.5f;

const glm::vec4 caretColor { 1.0f, 1.0f, 1.0f, 1.0f };

// remove stuff that might mess up the rendering
std::string SanitizeSingleLine(std::string_view input, size_t maxBytes)
{
    std::string result;
    result.reserve(std::min(input.size(), maxBytes));

    for (char c : input)
    {
        if (c == '\n' || c == '\r' || c == '\0')
            continue;

        if (result.size() == maxBytes)
            break;

        result.push_back(c);
    }

    return result;
}

void TextInputField::ConfigureText(TTF_Text* textObject, float newSize)
{
    const float scale = renderer->PixelScale();
    TTF_SetTextFont(textObject, renderer->GetFont(newSize * scale));
    TTF_SetTextWrapWidth(textObject, 0);
    TTF_SetTextWrapWhitespaceVisible(textObject, true);
}

void TextInputField::OnViewportChanged()
{
    ConfigureText(text, fontSize);
    ConfigureText(placeholderText, fontSize);
}

TextInputField::TextInputField(const CreateInfo& info, const std::string& startingText)
    : TextBox(info)
{
    const Callback baseFocusGained = focusGainedCb;
    const Callback baseFocusLost = focusLostCb;

    focusGainedCb = [this, baseFocusGained](Widget& widget) {
        if (baseFocusGained)
            baseFocusGained(widget);

        ResetBlink();

        if (renderer && renderer->window)
            SDL_StartTextInput(renderer->window);
    };

    focusLostCb = [this, baseFocusLost](Widget& widget) {
        if (baseFocusLost)
            baseFocusLost(widget);

        caretVisible = false;

        if (renderer && renderer->window)
            SDL_StopTextInput(renderer->window);
    };

    placeholderText = CreateTextObject("");
    ConfigureText(text, fontSize);
    ConfigureText(placeholderText, fontSize);

    SetText(startingText);
}

TextInputField::~TextInputField()
{
    if (focused && renderer && renderer->window)
        SDL_StopTextInput(renderer->window);

    TTF_DestroyText(placeholderText);
}

bool TextInputField::HandleEvent(const SDL_Event& event)
{
    switch (event.type)
    {
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            const auto& button = event.button;
            if (button.button == SDL_BUTTON_LEFT && IsInside({ button.x, button.y }))
            {
                PlaceCursorAt({ button.x, button.y });
                return true;
            }
            break;
        }
        case SDL_EVENT_KEY_DOWN:
            return HandleKeyDown(event.key);
        case SDL_EVENT_TEXT_INPUT:
            InsertText(event.text.text);
            return true;
        default:
            break;
    }

    return Pane::HandleEvent(event);
}

bool TextInputField::HandleKeyDown(const SDL_KeyboardEvent& key)
{
    switch (key.key)
    {
        case SDLK_LEFT:
            MoveCursorLeft();
            return true;
        case SDLK_RIGHT:
            MoveCursorRight();
            return true;
        case SDLK_BACKSPACE:
            if (cursor > 0)
            {
                MoveCursorLeft();
                DeleteCharacterAtCursor();
            }
            return true;
        case SDLK_DELETE:
            DeleteCharacterAtCursor();
            return true;
        case SDLK_RETURN:
            if (onSubmit)
                onSubmit(*this);
            return true;
        case SDLK_ESCAPE:
            if (onBlur)
                onBlur();
            return true;
        default:
            return false;
    }
}

void TextInputField::PlaceCursorAt(const glm::ivec2& screenPos)
{
    const glm::vec2 localVirtual =
        glm::vec2(screenPos - GetAbsolutePosition() - glm::ivec2 { padding, padding });
    const glm::ivec2 local = glm::ivec2(localVirtual * renderer->PixelScale());
    TTF_SubString substring;

    if (!TTF_GetTextSubStringForPoint(text, local.x, local.y, &substring))
        return;

    int offset = substring.offset;
    if (substring.length > 0 && local.x > substring.rect.x + (substring.rect.w / 2))
        offset += substring.length;

    cursor = std::clamp(offset, 0, static_cast<int>(textString.size()));
    ResetBlink();
}

void TextInputField::InsertText(std::string_view input)
{
    const size_t available = maxLength - std::min(maxLength, textString.size());
    const std::string sanitized = SanitizeSingleLine(input, available);

    if (sanitized.empty())
        return;

    textString.insert(static_cast<size_t>(cursor), sanitized);
    cursor += static_cast<int>(sanitized.size());

    RefreshText();
}

void TextInputField::DeleteCharacterAtCursor()
{
    if (cursor >= static_cast<int>(textString.size()))
        return;

    int length = 1;
    TTF_SubString substring;
    if (TTF_GetTextSubString(text, cursor, &substring) && substring.length > 0)
        length = substring.length;

    length = std::min(length, static_cast<int>(textString.size()) - cursor);
    textString.erase(static_cast<size_t>(cursor), static_cast<size_t>(length));

    RefreshText();
}

void TextInputField::RefreshText()
{
    cursor = std::clamp(cursor, 0, static_cast<int>(textString.size()));
    TTF_SetTextString(text, textString.c_str(), textString.size());
    ResetBlink();
}

void TextInputField::MoveCursorLeft()
{
    if (cursor <= 0)
        return;

    TTF_SubString substring;
    if (TTF_GetTextSubString(text, cursor - 1, &substring))
        cursor = substring.offset;
    else
        --cursor;

    ResetBlink();
}

void TextInputField::MoveCursorRight()
{
    const int end = static_cast<int>(textString.size());
    if (cursor >= end)
        return;

    TTF_SubString substring;
    if (TTF_GetTextSubString(text, cursor, &substring))
    {
        TTF_SubString next;
        if (TTF_GetNextTextSubString(text, &substring, &next))
            cursor = next.offset;
        else
            cursor = end;
    }
    else
    {
        ++cursor;
    }

    ResetBlink();
}

void TextInputField::ResetBlink()
{
    blinkTimer = 0.0f;
    caretVisible = true;
}

Widget::RenderInstanceParams TextInputField::RenderParams()
{
    RenderInstanceParams params {
        .position = GetAbsolutePosition() + glm::ivec2 { padding, padding },
        .size = size,
        .color = bgColor,
        .cornerRounding = cornerRounding,
        .widgetType = Type::TEXT
    };
    return params;
}

void TextInputField::Render(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer)
{
    if (textString.empty() && !focused && !placeholderString.empty())
    {
        RenderInstanceParams params = RenderParams();
        params.color = placeholderColor;
        RenderText(placeholderText, pipeline, instanceBuffer, params);
    }
    else
    {
        TextBox::Render(pipeline, instanceBuffer);
    }

    if (focused && caretVisible)
        DrawCaret(pipeline, instanceBuffer);
}

void TextInputField::DrawCaret(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer)
{
    const float scale = renderer->PixelScale();
    const int fontHeight = TTF_GetFontHeight(renderer->GetFont(fontSize * scale));
    const int maxHeight = std::max(1, static_cast<int>(std::lround(static_cast<float>(size.y - (2 * padding)) * scale)));
    const int height = std::max(1, static_cast<int>(std::lround(static_cast<float>(std::min(fontHeight, maxHeight)) / scale)));

    RenderInstanceParams params {
        .position = GetAbsolutePosition() + glm::ivec2 { CaretLocalX(), padding },
        .size = { 2, height },
        .color = caretColor,
        .cornerRounding = 0.0f,
        .widgetType = Type::QUAD
    };

    instanceBuffer.WaitFence();
    instanceBuffer.Upload(&params, sizeof(params), 0);

    auto pass = RenderPass()
        .BindPipeline(pipeline)
        .PushConstant(0, renderer->Projection())
        .BindStorageBuffer(1, &instanceBuffer)
        .BindVertexBuffer(&renderer->UnitQuad())
        .Draw(6, 1, 0, 0);

    renderer->Submit(pass);
    instanceBuffer.SetFence();
}

int TextInputField::CaretLocalX() const
{
    TTF_SubString substring;
    if (!TTF_GetTextSubString(text, cursor, &substring))
        return padding;

    int x = substring.rect.x;

    if (cursor >= static_cast<int>(textString.size()))
        x += substring.rect.w;

    return static_cast<int>(std::lround(static_cast<float>(x + padding) / renderer->PixelScale()));
}

void TextInputField::Update(float dt)
{
    if (!focused)
    {
        caretVisible = false;
        return;
    }

    blinkTimer += dt;
    if (blinkTimer >= caretBlinkSeconds)
    {
        blinkTimer = 0.0f;
        caretVisible = !caretVisible;
    }

    return Widget::Update(dt);
}

void TextInputField::SetText(const std::string& newText)
{
    textString = SanitizeSingleLine(newText, maxLength);
    cursor = static_cast<int>(textString.size());
    RefreshText();
}

void TextInputField::SetFontSize(int newSize)
{
    fontSize = static_cast<float>(newSize);
    ConfigureText(text, fontSize);
    ConfigureText(placeholderText, fontSize);
}

void TextInputField::SetMaxLength(size_t maxBytes)
{
    maxLength = maxBytes;

    if (textString.size() > maxLength)
    {
        textString = SanitizeSingleLine(textString, maxLength);
        cursor = static_cast<int>(textString.size());
        RefreshText();
    }
}

void TextInputField::SetPlaceholder(const std::string& value)
{
    placeholderString = value;
    TTF_SetTextString(placeholderText, placeholderString.c_str(), placeholderString.size());
}

void TextInputField::SetPlaceholderColor(const glm::vec4& color)
{
    placeholderColor = color;
}

void TextInputField::SetOnSubmit(const SubmitFunction& fn)
{
    onSubmit = fn;
}

void TextInputField::SetOnBlur(const BlurFunction& fn)
{
    onBlur = fn;
}

const std::string& TextInputField::GetText() const
{
    return textString;
}
