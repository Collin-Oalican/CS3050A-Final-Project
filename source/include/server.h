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
#define PLAYER_DISCONNECTED 0
#define PLAYER_CONNECTING 1
#define PLAYER_WAIT 2

#define PLAYER_TURN 3
#define PLAYER_DISCONNECTING 4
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
		int ConnectPlayer(int playerId);
		int stateToMessage(int playerId, char* buff);
		int PlayerStateToMessage(int playerId, char* buff);
		int BoardStateToMessage(char* buff);
		int HandleMessage(int playerId);
		std::string ToString() const;

		friend std::ostream &operator<<(std::ostream & _stream, const Server &server);

		int constructBoard();

		int doKnight();
		int doYearOfPlenty();
		int doRoadBuilding();
		int doMonopoly();

		int doTrade();

		int buildRoad();
		int buildSettlement();
		int buildCity();
		int buildDevelopmentCard();

		int doProductionPhase();
		int passTurn();
	private:
		Board board;
		Deck deck;
		PlayerState players[4];
		Socket serverSocket;
		Socket playerSockets[4];
		int playerStatus[4];
		Socket *adminSocket;
		bool isRunning;
		std::fstream log;
		std::FILE* logFile;
};

#endif
