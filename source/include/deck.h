#ifndef DECK_H
#define DECK_H 1
#include "../include/card.h"
#include <iostream>
class Deck
{
	public:
		Deck();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Deck &deck);
	private:
		Card cards[25];
};
#endif
