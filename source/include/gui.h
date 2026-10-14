#ifndef GUI_H
#define GUI_H 1
#include <iostream>
class Gui
{
	public:
		Gui();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Gui &gui);
};
#endif
