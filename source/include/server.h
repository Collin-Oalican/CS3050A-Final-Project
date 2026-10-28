#ifndef SERVER_H
#define SERVER_H 1

#define STARTUP_FAIL 16
#define SOCK_FAIL 2
#define BIND_FAIL 4
#define LISTEN_FAIL 8
#include "../include/board.h"
#include "../include/playerState.h"
#include "../include/socket.h"
#include "../include/card.h"
#include "../include/deck.h"
#include <iostream>
#include <list>
#include <fstream>

#include <chrono>
#include <thread>
class Server
{
	public:
		Server();
		~Server();

		//void setAdminSocket(Socket *adminSock);
		#ifdef linux
		void setAdminSocket(int adminSock);
		#endif
		#ifdef _WIN32
		void setAdminSocket(SOCKET adminSock);
		#endif
		int init(const char* port);
		int MainLoop();
		int Stop();
		std::string ToString() const;

		friend std::ostream &operator<<(std::ostream & _stream, const Server &server);

		int constructBoard();

		int doKnight();
		int doYearOfPlenty();
		int doRoadBuilding();
		int doMonopoly();

		int doTrade();

		int buildRoad();
		bool buildSettlement();
		int buildCity();
		int buildDevelopmentCard();

		int doProductionPhase();
		int passTurn();
	private:
		Board board;
		Deck deck;
		std::list<PlayerState> players;
		Socket serverSocket;
		Socket playerSockets[4];
		Socket *adminSocket;
		bool isRunning;
		std::fstream log;
		std::FILE* logFile;
};

#endif
