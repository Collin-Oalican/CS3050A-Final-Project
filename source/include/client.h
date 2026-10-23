#ifndef CLIENT_H
#define CLIENT_H 1
#include "../include/gui.h"
#include "../include/server.h"
#include "../include/board.h"
#include "../include/playerState.h"
#include "../include/socket.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#ifdef linux
#include <arpa/inet.h>
#endif

class Client
{
	public:
		Client();
		~Client(); // needs a destructor to close sockets and deallocate memory

		int Connect(const char* ip, const char* port);
		int SpawnServer();
		int MainLoop();
		int Stop();

		std::string ToString() const;
		
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client);

	private:
		PlayerState playerState;
		Board board; // local copy
		Gui gui;
		Socket server;
		bool isRunning;
		bool localServer;
		std::thread* serverThread;
		Socket* localSocket;
		Socket* clientSocket;
		//Server* serverObj; 
};

#endif
