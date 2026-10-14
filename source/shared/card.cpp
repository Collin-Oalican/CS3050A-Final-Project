#include <card.h>
Card:: Card()
{
}

std::string Card:: ToString() const
{
	return "Card";
}

std::ostream & operator<<(std::ostream & _stream, const Card &card)
{
	_stream << card.ToString() << std::endl;
	return _stream;
}
