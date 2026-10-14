#include "../shared/board.cpp"
#include "deck.cpp"
#include "../shared/playerState.cpp"
#include "../shared/socket.cpp"
//#include <iostream>

class Server
{
	public:
		Board board;
		Deck deck;
		PlayerState players[4];
		Socket playerSockets[4];
		Server()
		{
		}

		std::string ToString() const
		{
			return "Server";
		}

		friend std::ostream &operator<<(std::ostream & _stream, const Server &server)
		{
			_stream << server.ToString() << std::endl;
			return _stream;
		}
		
	
};

