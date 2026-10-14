#ifndef CARD_H
#define CARD_H 1
#include <iostream>
class Card 
{
	public:
		Card();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Card &card);
};
#endif
