#include <SDL3/SDL_events.h>
#include <gui.h>
#include <memory>

Gui::Gui(std::shared_ptr<Widget> root)
    : root(root)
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
        focusedWidget->HandleEvent(event);
        hoveredWidget->HandleEvent(event);
        
    }
    root->HandleEvent(event);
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
