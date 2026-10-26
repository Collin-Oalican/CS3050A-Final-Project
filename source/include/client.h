#ifndef CLIENT_H
#define CLIENT_H 1

#include "../include/board.h"
#include "../include/gui.h"
#include "../include/playerState.h"
#include "../include/renderer.h"
#include "../include/server.h"
#include "../include/socket.h"

#include <SDL3/SDL.h>

#include <iostream>
#include <memory>

class Client
{
	public:
		Client();
        ~Client();

        // main loop goes here
        void Run();

		std::string ToString() const;
		
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client);

	private:
        bool running = true;
        SDL_Window* window = nullptr;
		PlayerState playerState;
		Board board; // local copy
		std::unique_ptr<Gui> gui;
		Socket serverConnection;
        std::unique_ptr<Renderer> renderer;
		//Server server; // only if we need to run the server
};

#endif
