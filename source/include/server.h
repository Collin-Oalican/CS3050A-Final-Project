#ifndef SERVER_H
#define SERVER_H 1

#define STARTUP_FAIL 16
#define SOCK_FAIL 2
#define BIND_FAIL 4
#define LISTEN_FAIL 8
#include <board.h>
#include <playerState.h>
#include <socket.h>
#include <card.h>
#include <deck.h>
#include <robber.h>
#include <gameRules.h>
#include <iostream>
#include <list>
#include <fstream>
#include <random>
#include <vector>
#include <chrono>
#include <thread>
#include <map>
#include <algorithm>
#define NOMINMAX
#define PLAYER_DISCONNECTED 0
#define PLAYER_CONNECTING 1
#define PLAYER_WAIT 2

#define PLAYER_TURN 3
#define PLAYER_DISCONNECTING 4
#define MAX_PLAYERS 4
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

		int startGame();

		bool doKnight(PlayerState& player, int tileIndex, int targetPlayerId);
		bool doYearOfPlenty(PlayerState& player, Tile::Resource resource1, Tile::Resource resource2);
		bool doRoadBuilding(PlayerState& player, Edge& edge1, Edge& edge2);
		bool doMonopoly(PlayerState& player, Tile::Resource resource);
		bool doVictoryCard(PlayerState& player);

		int doTrade();

		bool buildRoad(Edge& edge, PlayerState& player);
		bool buildSettlement(Vertex& vertex, PlayerState& player);
		bool buildCity(Vertex& vertex, PlayerState& player);
		bool buildDevelopmentCard(PlayerState& player);

		bool buildSetupRoad(Edge& edge, PlayerState& player);
		bool buildSetupSettlement(Vertex& vertex, PlayerState& player);

		bool computeLongestRoad();

		bool doProductionPhase();
		int passTurn();
	private:
		Board board;
		Deck deck;
		std::vector<PlayerState> players;
		Socket serverSocket;
		Socket playerSockets[MAX_PLAYERS];
		int playerStatus[MAX_PLAYERS];
		Socket *adminSocket;
		bool isRunning;
		bool gameIsRunning;
		int currentTurn;
		std::fstream log;
		std::FILE* logFile;
		int checkSocket(int num);
		int checkAdmin();
		Robber robber;
		int longestRoadHolder;
		int largestArmyHolder = -1;
		int firstPlayerId = -1;
		bool setupPhase = false;
		std::vector<int> setupOrder;
		int setupIndex = 0;
		Vertex* lastSetupSettlement = nullptr;
		bool robberPending = false;
		bool discardPending[MAX_PLAYERS];

		void distributeInitialResources(PlayerState& player, const Vertex* settlement);
		int rollDice();
		int determineFirstPlayer();
		void nextSetupTurn();
		bool isSecondSetupRound() const;
		bool buildSetupSettlement(int playerId, int row, int col);
		bool buildSetupRoad(int playerId, int row, int col);
		void computeLargestArmy();
		bool moveRobber(PlayerState& player, int tileIndex, int targetPlayerId);
		bool allPlayersDiscarded() const;
		bool handleDiscard(int playerId, const Robber::ResourceCounts& resources);
		bool handleRobber(int playerId, int tileIndex, int targetPlayerId);
};

#endif
