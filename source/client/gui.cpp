#include "gui.h"
#include "renderer.h"

#include <SDL3/SDL_events.h>

#include <memory>
#include <stack>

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
            // auto i = event.motion;
            break;
        }
        
    }
    // focusedWidget->HandleEvent(event);
    // hoveredWidget->HandleEvent(event);
    // root->HandleEvent(event);
}

void Gui::Render()
{
    std::vector<Widget::RenderInstanceParams> renderParams;

    std::stack<Widget*> traversalStack;

    traversalStack.push(root.get());

    while (!traversalStack.empty())
    {
        Widget* curr = traversalStack.top();
        traversalStack.pop();

        renderParams.emplace_back(curr->RenderParams());

        for (auto it = curr->children.rbegin(); it != curr->children.rend(); ++it)
        {
            traversalStack.push(it->get());
        }
    }

    widgetInstanceBuffer.Upload(renderParams.data(), sizeof(Widget::RenderInstanceParams) * renderParams.size(), 0);

    RenderPipeline pipeline;
    pipeline.SetProgram("quad");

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

std::ostream & operator<<(std::ostream & _stream, const Gui &gui)
{
	_stream << gui.ToString() << std::endl;
	return _stream;
}
