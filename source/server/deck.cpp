#include <deck.h>
#include <algorithm>
#include <random>
#include <stdexcept>

Deck::Deck()
{
	cards.reserve(25);

	for (int i = 0; i<14; i++) {
		cards.emplace_back(Card::KNIGHT);
	}
	for (int i = 0; i<5; i++) {
		cards.emplace_back(Card::VICTORY_POINT);
	}
	for (int i = 0; i<2; i++) {
		cards.emplace_back(Card::ROAD_BUILDING);
		cards.emplace_back(Card::YEAR_OF_PLENTY);
		cards.emplace_back(Card::MONOPOLY);
	}
	std::mt19937 generator(std::random_device{}());
	std::shuffle(cards.begin(), cards.end(), generator);

}

bool Deck::isEmpty() const
{
	return cards.empty();
}

std::size_t Deck::getRemainingCards() const
{
	return cards.size();
}

Card Deck::drawCard()
{
	if (isEmpty())
	{
		throw std::out_of_range("Deck is empty");
	}
	Card drawnCard = cards.back();
	cards.pop_back();
	return drawnCard;
}
std::string Deck::toString() const
{
	return "Deck " + std::to_string(cards.size()) + " cards remaining";
}

std::ostream & operator<<(std::ostream & stream, const Deck &deck)
{
	stream << deck.toString() << std::endl;
	return stream;
}
