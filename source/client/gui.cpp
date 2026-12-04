#include "gui.h"

#include "renderer.h"
#include "textBox.h"

#include <glm/gtc/matrix_transform.hpp>
#include <SDL3/SDL_events.h>

#include <cmath>
#include <memory>

Gui::Gui(Renderer& renderer, std::shared_ptr<Widget> root)
    : root(root), renderer(renderer)
{
    SetRoot(root);
}

Gui::~Gui() {}

void Gui::SetRoot(const std::shared_ptr<Widget>& newRoot)
{
    if (auto hw = hoveredWidget.lock())
    {
        hw->hovered = false;
        hw->HoverExited();
    }

    hoveredWidget.reset();
    ClearFocusedWidget();

    root = newRoot;
    if (root)
    {
        root->SetSize(renderer.VirtualSize());
        TraverseTopDown([](Widget* widget) { widget->OnViewportChanged(); return false; });
    }
}

void Gui::HandleEvent(const SDL_Event& event)
{
    SDL_Event forwarded = event;

    switch (event.type)
    {
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        {
            renderer.UpdateViewport();
            if (root)
                root->SetSize(renderer.VirtualSize());
            TraverseTopDown([](Widget* widget) { widget->OnViewportChanged(); return false; });
            break;
        }
        case SDL_EVENT_MOUSE_MOTION:
        {
            const auto virtualPos = renderer.WindowToVirtual(event.motion.x, event.motion.y);
            forwarded.motion.x = virtualPos.x;
            forwarded.motion.y = virtualPos.y;

			Widget* lastHovered = hoveredWidget.lock().get();
            bool foundAnything = false;
            const auto motion = event.motion;
            const auto screenCoordinates = ScreenToVirtual(motion.x, motion.y);

            TraverseBottomUp([&](Widget* widget) {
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
            const auto virtualPos = renderer.WindowToVirtual(event.button.x, event.button.y);
            forwarded.button.x = virtualPos.x;
            forwarded.button.y = virtualPos.y;

            std::shared_ptr<Widget> newFocused;
            TraverseBottomUp([&](Widget* widget) {
				const auto button = event.button;
				auto screenCoordinates = ScreenToVirtual(button.x, button.y);

                if (widget->IsInside(screenCoordinates))
                {
                    newFocused = widget->weak_from_this().lock();
                    return true;
                }
                return false;
			});

            auto lastFocused = focusedWidget.lock();
            if (lastFocused && lastFocused != newFocused)
            {
                focusedWidget.reset();
                lastFocused->focused = false;
                lastFocused->FocusLost();
            }

            if (newFocused)
            {
                newFocused->FocusedGained();
                newFocused->focused = true;
                focusedWidget = newFocused;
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
				fw->HandleEvent(forwarded);
                break;
            }
			case SDL_EVENT_TEXT_EDITING:
            {
				fw->HandleEvent(forwarded);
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

    auto rotMat = glm::rotate(glm::mat4(1.0), glm::radians(45.0f), glm::vec3(0.0, 0.0, -1.0));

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

glm::ivec2 Gui::ScreenToVirtual(float x, float y) const
{
    const glm::vec2 virtualPos = renderer.WindowToVirtual(x, y);
    return {
        static_cast<int>(std::lround(virtualPos.x)),
        static_cast<int>(std::lround(virtualPos.y))
    };
}

std::ostream & operator<<(std::ostream & _stream, const Gui &gui)
{
	_stream << gui.ToString() << std::endl;
	return _stream;
}
