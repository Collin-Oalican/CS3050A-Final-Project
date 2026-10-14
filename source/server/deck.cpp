#include "../shared/card.cpp"
class Deck
{
	public:
		Deck()
		{
		}
		
		std::string ToString() const
		{
			return "Deck";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Deck &deck)
		{
			_stream << deck.ToString() << std::endl;
			return _stream;
		}
	private:
		Card cards[52];
};
