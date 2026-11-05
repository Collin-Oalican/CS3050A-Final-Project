#ifndef DECK_H
#define DECK_H 1
#include "../include/card.h"
#include <iostream>
#include <string>
#include <ostream>
#include <cstddef>
#include <string>
#include <vector>
#include "card.h"

class Deck
{
	private:
		std::vector<Card> cards;
	public:
		Deck();
		
		bool isEmpty() const;
		std::size_t getRemainingCards() const;
		Card drawCard();
		std::string toString() const;
		friend std::ostream& operator<<(std::ostream& os, const Deck& deck);
};

#endif
