#include <board.h>
Board::Board()
{
}

std::string Board::ToString() const
{
	return "Board";
}

std::ostream & operator<<(std::ostream & _stream, const Board &board)
{
	_stream << board.ToString() << std::endl;
	return _stream;
}
