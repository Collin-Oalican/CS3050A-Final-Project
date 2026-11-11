#include "gui.h"
#include "renderer.h"

#include <SDL3/SDL_events.h>

#include <memory>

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
        switch (event.type)
        {
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
            {
				fw->HandleEvent(event);
                break;
            }
        }
}

void Gui::Render()
{
    std::vector<Widget::RenderInstanceParams> renderParams;

    TraverseTopDown([&](Widget* widget) {
        renderParams.emplace_back(widget->RenderParams());
        return false;
    });

    widgetInstanceBuffer.Upload(renderParams.data(), sizeof(Widget::RenderInstanceParams) * renderParams.size(), 0);

    RenderPipeline pipeline;
    pipeline.SetColorBlending(true, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    pipeline.SetProgram("Widget");

    RenderPass pass;
    pass.BindPipeline(&pipeline);
    pass.PushConstant(0, renderer.Projection());
    pass.BindStorageBuffer(1, &widgetInstanceBuffer);
    pass.BindVertexBuffer(&renderer.UnitQuad());
    pass.Draw(6, renderParams.size(), 0, 0);

    renderer.Submit(pass);
}

void Gui::Update([[maybe_unused]] float dt)
{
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
