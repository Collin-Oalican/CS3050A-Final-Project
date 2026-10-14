#include <deck.h>
Deck::Deck()
{
}

std::string Deck::ToString() const
{
	return "Deck";
}

std::ostream & operator<<(std::ostream & _stream, const Deck &deck)
{
	_stream << deck.ToString() << std::endl;
	return _stream;
}
