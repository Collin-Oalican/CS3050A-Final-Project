#ifndef WIDGET_H
#define WIDGET_H

#include <SDL3/SDL.h>

#include <memory>
#include <vector>

class Widget
{
public:
    Widget() = default;
    virtual ~Widget() = default;

    // returns true if the event was handled, false if not
    virtual bool HandleEvent(const SDL_Event& event) = 0;
    virtual void Update(float dt) = 0;

    std::weak_ptr<Widget> parent;
    std::vector<std::shared_ptr<Widget>> children;

protected:
    bool hovered = false;
    bool focused = false;
    bool visible = true;
};

#endif // WIDGET_H
