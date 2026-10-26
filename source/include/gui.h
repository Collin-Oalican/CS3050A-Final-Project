#include <memory>
#ifndef GUI_H
#define GUI_H 1

#include "widget.h"

#include <iostream>

class Gui
{
public:
    Gui(std::shared_ptr<Widget> root);
    ~Gui();

    void HandleEvent(const SDL_Event& event);
    void Update(float dt);

    std::string ToString() const;
    friend std::ostream & operator<<(std::ostream & _stream, const Gui &gui);

private:
    std::shared_ptr<Widget> root;

    std::shared_ptr<Widget> hoveredWidget;
    std::shared_ptr<Widget> focusedWidget;
};

#endif
