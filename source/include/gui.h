#ifndef GUI_H
#define GUI_H 1

#include "renderer.h"
#include "widget.h"

#include <concepts>
#include <iostream>
#include <memory>
#include <ranges>
#include <stack>

class Gui
{
public:
    Gui(Renderer& renderer, std::shared_ptr<Widget> root);
    ~Gui();

    void HandleEvent(const SDL_Event& event);
    void SetRoot(const std::shared_ptr<Widget>& newRoot);
    void Render();
    void Update(float dt);

    void ClearFocusedWidget();

    std::string ToString() const;
    friend std::ostream & operator<<(std::ostream & _stream, const Gui &gui);

    std::shared_ptr<Widget> root;

private:
    Renderer& renderer;

    std::weak_ptr<Widget> hoveredWidget;
    std::weak_ptr<Widget> focusedWidget;

    // allocate video memory for a lot of widgets up front
    RenderBuffer widgetInstanceBuffer = RenderBuffer(sizeof(Widget::RenderInstanceParams) * 1000);

    // traverses the widget tree from the top down and calls `func`
    // with each widget. `func` should return true if iteration is finished,
    // otherwise return false to continue
    template <std::invocable<Widget*> TraverseWidgetsFunc>
    void TraverseTopDown(TraverseWidgetsFunc func) requires std::same_as<std::invoke_result_t<TraverseWidgetsFunc, Widget*>, bool>
    {
        std::stack<Widget*> traversalStack;

        traversalStack.push(root.get());

        while (!traversalStack.empty())
        {
            Widget* curr = traversalStack.top();
            traversalStack.pop();

            if (func(curr))
                return;

            for (auto it = curr->children.rbegin(); it != curr->children.rend(); ++it)
            {
                traversalStack.push(it->get());
            }
        }
    }

    // traverses the widget tree from the bottom up and calls `func`
    // with each widget. `func` should return true if iteration is finished,
    // otherwise return false to continue
    template <std::invocable<Widget*> TraverseWidgetsFunc>
    void TraverseBottomUp(TraverseWidgetsFunc func) requires std::same_as<std::invoke_result_t<TraverseWidgetsFunc, Widget*>, bool>
    {
        std::stack<Widget*> traversalStack;
        std::stack<Widget*> processingStack;

        traversalStack.push(root.get());

        while (!traversalStack.empty())
        {
            Widget* curr = traversalStack.top();
            traversalStack.pop();

            processingStack.push(curr);

            for (const auto& child : curr->children | std::views::reverse)
            {
                traversalStack.push(child.get());
            }
        }

        while (!processingStack.empty())
        {
            auto* widget = processingStack.top();
            processingStack.pop();
            if (func(widget))
                return;
        }
    }

    // Converts [0, 1] screen coords to "virtual" ui coordinates (everything was hardcoded 640x480 LOL so we just have scale for that)
    glm::ivec2 ScreenToVirtual(float x, float y) const;
};

#endif
