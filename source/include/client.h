#ifndef CLIENT_H
#define CLIENT_H 1
#include "../include/gui.h"
#include "../include/server.h"
#include "../include/board.h"
#include "../include/playerState.h"
#include "../include/socket.h"
#include <iostream>
#include <list>
class Client
{
	public:
		Client();

		std::string ToString() const;
		
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client);

	private:
		PlayerState playerState = PlayerState(0);
		Board board; // local copy
		Gui gui;
		Socket serverConnection;
		//Server server; // only if we need to run the server
};

#endif
