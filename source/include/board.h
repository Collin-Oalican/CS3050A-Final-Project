#ifndef BOARD_H
#define BOARD_H 1
#include <iostream>
class Board
{
	public:
		Board();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Board &board);
};
#endif
