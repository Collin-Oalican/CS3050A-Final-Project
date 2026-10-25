#ifndef SERVER_H
#define SERVER_H 1
#include "../include/board.h"
#include "../include/playerState.h"
#include "../include/socket.h"
#include "../include/card.h"
#include "../include/deck.h"
#include <iostream>
#include <list>
class Server
{
	public:
		Server();

		std::string ToString() const;

		friend std::ostream &operator<<(std::ostream & _stream, const Server &server);
	
	private:
		Board board;
		Deck deck;
		std::list<PlayerState> players;
		Socket playerSockets[4];
};

#endif
