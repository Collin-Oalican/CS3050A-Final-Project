class Board
{
	public:
		Board()
		{
		}
		
		std::string ToString() const
		{
			return "Board";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Board &board)
		{
			_stream << board.ToString() << std::endl;
			return _stream;
		}
};
