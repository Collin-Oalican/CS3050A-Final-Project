#ifndef CLIENT_H
#define CLIENT_H 1

#include "../include/socket.h"
#include "../include/board.h"
#include "../include/gui.h"
#include "../include/playerState.h"
#include "../include/renderer.h"
#include "../include/server.h"

#include "textInputField.h"
#include "widget.h"

#include <SDL3/SDL.h>

#include <array>
#include <iostream>
#include <list>
#include <thread>
#include <chrono>
#include <mutex>
#ifdef linux
#include <arpa/inet.h>
#endif
#include <memory>

class HexBoard;

namespace UiColors 
{
    inline const glm::vec4 mainMenuBgColor = { 170.0 / 255.0, 32.0 / 255.0, 35.0 / 255.0, 1.0 };
    inline const glm::vec4 mainMenuButtonColor = { 107.0 / 255.0, 109.0 / 255.0, 118.0 / 255.0, 1.0 };
    inline const glm::vec4 mainMenuBannerColor = { 253.0 / 255.0, 226.0 / 255.0, 108.0 / 255.0, 1.0 };

    inline const glm::vec4 inGameBgColor = { 29.0 / 255.0, 112.0 / 255.0, 162.0 / 255.0, 1.0 };
    inline const glm::vec4 boardTileColor = { 0.78f, 0.72f, 0.58f, 1.0f };
}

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
        void HandleEvent(const SDL_Event& event);
		int MainLoop();
		int Stop();
		void Render(uint64_t& t0, uint64_t& perfFreq);
		std::string ToString() const;
		int getRequiredDiscardCount() const { 
			return requiredDiscardCount; 
		}
		bool canMoveRobber() const {
			return robberPlayerId == playerState.getPlayerId();
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client);

	private:
		int SpawnServer(int port);
		PlayerState playerState = PlayerState(0);
		glm::vec3 playerColors[4] = {{1,0,0},{0,1,0},{0,0,1},{1,0,1}};
		Board board; // local copy
		Socket server;
		bool isMyTurn;
		int turnNum;
		bool isRunning;
		bool localServer;
		int hostPort;
		std::string ip;
		std::thread* serverThread;
		std::thread inputThread;
		std::mutex inputMut;
		std::string input;
		Socket* localSocket;
		Socket* clientSocket;
		int requiredDiscardCount = 0;
		int robberPlayerId = -1;

		bool setupSettlement;
		bool setupRoad;
		//Server* serverObj; 
		enum UIModeEnum{
			NORMAL,
			PLACE_ROAD,
			ROAD_CARD,
			PLACE_CITY,
			PLACE_SETTLEMENT,
			MONOPOLY,
			DO_INVENTION,
			DO_KNIGHT
		};
		UIModeEnum UIMode;
		Edge* queuedRoad;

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
        std::shared_ptr<HexBoard> boardWidget;
        std::shared_ptr<Widget> moveMenu;
        std::shared_ptr<Widget> cardMenu;
        std::shared_ptr<Widget> chatMenu;
        std::shared_ptr<Widget> playerMenu;
        std::shared_ptr<TextInputField> playerNameField;
        std::shared_ptr<TextInputField> connectionIPField;
        std::shared_ptr<TextInputField> portField;
		std::unique_ptr<Gui> gui;

        // client side display values
        std::array<TextBox*, 4> playerVictoryPoints{};

        void refreshCardMenu();
		void refreshBoardDisplay();

        void PrepareScenes();
		void PrepareMoveMenu();
		void PreparePlayerMenu();
		void PrepareCardMenu();
		void PrepareChatMenu();

		int doKnight(int tileIndex, int targetPlayerId);
		int discardResources(const std::array<int, 5>& resources);
		int moveRobber(int tileIndex, int targetPlayerId);
		int doYearOfPlenty(Tile::Resource resource1, Tile::Resource resource2);
		int doRoadBuilding(Edge& edge1, Edge& edge2);
		int doMonopoly(Tile::Resource resource);
		int doVictoryCard();
		void resourceSelect(Tile::Resource r);
		Tile::Resource invention_r1;
		int knight_target;
		int knight_index;
		


		int buildSetupRoad(const Edge& edge);
		int buildSetupSettlement(const Vertex& vertex);

		int buildRoad(const Edge& edge);
		int buildSettlement(const Vertex& vertex);
		int buildCity(const Vertex& vertex);
		int buildDevelopmentCard();
		int doProductionPhase();
		int passTurn();
		int startGame(); // only works for local
};

#endif
