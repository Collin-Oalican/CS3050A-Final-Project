class Card 
{
	public:
		Card()
		{
		}
		
		std::string ToString() const
		{
			return "Card";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Card &card)
		{
			_stream << card.ToString() << std::endl;
			return _stream;
		}
};
