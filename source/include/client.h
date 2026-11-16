#ifndef CLIENT_H
#define CLIENT_H 1

#include "../include/board.h"
#include "../include/gui.h"
#include "../include/playerState.h"
#include "../include/renderer.h"
#include "../include/server.h"
#include "../include/socket.h"

#include "widget.h"

#include <SDL3/SDL.h>

#include <iostream>
#include <list>
#include <thread>
#include <chrono>
#include <mutex>
#ifdef linux
#include <arpa/inet.h>
#endif
#include <memory>

class Client
{
	public:
		Client();
		~Client(); // needs a destructor to close sockets and deallocate memory

		int ConnectToServer(const char* ip, const char* port);
		int init();
		int init(int _hostPort);
		int handleInput();
		int HandleMessage();
		int MainLoop();
		int Stop();
		void Render(uint64_t& t0, uint64_t& perfFreq);
		std::string ToString() const;
		
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client);

	private:
		int SpawnServer();
		PlayerState playerState = PlayerState(0);
		Board board; // local copy
		Socket server;
		bool isMyTurn;
		bool isRunning;
		bool localServer;
		int hostPort;
		std::thread* serverThread;
		std::thread inputThread;
		std::mutex inputMut;
		std::string input;
		Socket* localSocket;
		Socket* clientSocket;
		//Server* serverObj; 

        SDL_Window* window = nullptr;

		std::unique_ptr<Renderer> renderer;

		// Ok this is not good, right now all the widget and gui stuff needs to be declared AFTER renderer
		// due to them needing the text engine and stuff to be valid for their destructors, probably need
		// a better solution later

        enum class CurrentScene
        {
            MAIN_MENU,
            IN_GAME
        };
        std::shared_ptr<Widget> sceneMainMenu;
        std::shared_ptr<Widget> sceneInGame;
		std::unique_ptr<Gui> gui;

        void PrepareScenes();

		int doKnight(int tileIndex, int targetPlayerId);
		int doYearOfPlenty(Tile::Resource resource1, Tile::Resource resource2);
		int doRoadBuilding(Edge& edge1, Edge& edge2);
		int doMonopoly(Tile::Resource resource);

		int buildRoad(Edge& edge);
		int buildSettlement( Vertex& vertex);
		int buildCity(Vertex& vertex);
		int buildDevelopmentCard();
		int doProductionPhase();
		int passTurn();
};

#endif
