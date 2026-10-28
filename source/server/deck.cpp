#include <algorithm>
#include <deck.h>
Deck::Deck()
{
	for (int i = 0; i<14; i++) {
		cards[i] = Card(Card::KNIGHT);
	}
	for (int i = 0; i<5; i++) {
		cards[i+13] = Card(Card::VICTORY_POINT);
	}
	for (int i = 0; i<2; i++) {
		cards[i+18] = Card(Card::ROAD_BUILDING);
	}
	for (int i = 0; i<2; i++) {
		cards[i+20] = Card(Card::YEAR_OF_PLENTY);
	}
	for (int i = 0; i<2; i++) {
		cards[i+22] = Card(Card::MONOPOLY);
	}
	std::ranges::shuffle(cards, 0, 25);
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
