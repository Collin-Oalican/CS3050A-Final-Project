#ifndef GUI_H
#define GUI_H 1

#include "renderer.h"
#include "widget.h"

#include <iostream>
#include <memory>

class Gui
{
public:
    Gui(Renderer& renderer, std::shared_ptr<Widget> root);
    ~Gui();

    void HandleEvent(const SDL_Event& event);
    void Render();
    void Update(float dt);

    std::string ToString() const;
    friend std::ostream & operator<<(std::ostream & _stream, const Gui &gui);

private:
    Renderer& renderer;
    std::shared_ptr<Widget> root;

    std::shared_ptr<Widget> hoveredWidget;
    std::shared_ptr<Widget> focusedWidget;

    // allocate video memory for a lot of widgets up front
    RenderBuffer widgetInstanceBuffer = RenderBuffer(sizeof(Widget::RenderInstanceParams) * 1000);
};

#endif
