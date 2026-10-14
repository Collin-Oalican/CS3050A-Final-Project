#include <gui.h>

Gui::Gui()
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
