#include "gui.h"

#include "renderer.h"
#include "textBox.h"

#include <SDL3/SDL_events.h>

#include <memory>
#include <ranges>

Gui::Gui(Renderer& renderer, std::shared_ptr<Widget> root)
    : renderer(renderer), root(root)
{
}

Gui::~Gui() {}

void Gui::HandleEvent(const SDL_Event& event)
{
    switch (event.type)
    {
        case SDL_EVENT_MOUSE_MOTION:
        {
			Widget* lastHovered = hoveredWidget.lock().get();
            bool foundAnything = false;
            TraverseBottomUp([&](Widget* widget) {
                const auto motion = event.motion;
                auto screenCoordinates = ScreenToPixel(motion.x, motion.y);

                if (widget->IsInside(screenCoordinates))
                {
                    foundAnything = true;
                    widget->HoverEntered();
                    widget->hovered = true;
                    hoveredWidget = widget->weak_from_this();
                    return true;
                }

                return false;
            });

            if (!foundAnything)
                hoveredWidget.reset();

            if (lastHovered && lastHovered != hoveredWidget.lock().get())
            {
                lastHovered->hovered = false;
                lastHovered->HoverExited();
            }

            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
			Widget* lastFocused = focusedWidget.lock().get();
            bool foundAnything = false;
            TraverseBottomUp([&](Widget* widget) {
				const auto button = event.button;
				auto screenCoordinates = ScreenToPixel(button.x, button.y);

                if (widget->IsInside(screenCoordinates))
                {
                    foundAnything = true;
                    widget->FocusedGained();
                    widget->focused = true;
                    focusedWidget = widget->weak_from_this();
                    return true;
                }
                return false;
			});

			if (!foundAnything)
				focusedWidget.reset();

			if (lastFocused && lastFocused != focusedWidget.lock().get())
			{
				lastFocused->focused = false;
                lastFocused->FocusLost();
			}

            break;
        }
    }

    // handle hover events here (idk what this would be yet)
    if (auto hw = hoveredWidget.lock())
    {
        // switch (event.type)
        // {

        // }
        // hw->HandleEvent(event);
    }

    // handle focused events here (clicking, keyboard input, etc)
    if (auto fw = focusedWidget.lock())
    {
        switch (event.type)
        {
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_TEXT_INPUT:
            {
				fw->HandleEvent(event);
                break;
            }
			case SDL_EVENT_TEXT_INPUT:
            {
				fw->HandleEvent(event);
                break;
            }
			case SDL_EVENT_TEXT_EDITING:
            {
				fw->HandleEvent(event);
                break;
            }
			case SDL_EVENT_KEY_DOWN:
            {
				fw->HandleEvent(event);
                break;
            }
        }
    }
}

void Gui::ClearFocusedWidget()
{
    if (auto fw = focusedWidget.lock())
    {
        fw->focused = false;
        fw->FocusLost();
    }

    focusedWidget.reset();
}

void Gui::Render()
{
    std::vector<Widget::RenderInstanceParams> renderParams;
    // these need to be rendered in a second pass due to requiring a different draw call type
    std::vector<TextBox*> textWidgets; 

    TraverseTopDown([&](Widget* widget) {
        if (auto params = widget->RenderParams(); params.widgetType == Widget::Type::TEXT)
            textWidgets.emplace_back(static_cast<TextBox*>(widget)); // static cast is fine because we checked if it's text already
        else
            renderParams.emplace_back(params);
        return false;
    });

    widgetInstanceBuffer.WaitFence();
    widgetInstanceBuffer.Upload(renderParams.data(), sizeof(Widget::RenderInstanceParams) * renderParams.size(), 0);

    auto pipeline = RenderPipeline()
        .SetColorBlending(true, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)
        .SetProgram("Widget");

    auto pass = RenderPass()
        .BindPipeline(&pipeline)
        .PushConstant(0, renderer.Projection())
        .BindStorageBuffer(1, &widgetInstanceBuffer)
        .BindVertexBuffer(&renderer.UnitQuad())
        .Draw(6, renderParams.size(), 0, 0);

    renderer.Submit(pass);
    widgetInstanceBuffer.SetFence();

    for (auto* widget : textWidgets)
    {
        widget->Render(&pipeline, widgetInstanceBuffer);
    }
}

void Gui::Update(float dt)
{
    TraverseTopDown([dt](Widget* widget) {
        widget->Update(dt);
        return false;
    });
}

std::string Gui::ToString() const
{
	return "Gui";
}

glm::ivec2 Gui::ScreenToPixel(float x, float y) const
{
    return { x, y };
}

std::ostream & operator<<(std::ostream & _stream, const Gui &gui)
{
	_stream << gui.ToString() << std::endl;
	return _stream;
}
