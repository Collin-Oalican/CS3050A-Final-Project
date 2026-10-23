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

		int ConnectToServer(const char* ip, const char* port);
		int init();
		int init(int _hostPort);
		int MainLoop();
		int Stop();

		std::string ToString() const;
		
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client);

	private:
		int SpawnServer();
		PlayerState playerState;
		Board board; // local copy
		Gui gui;
		Socket server;
		bool isRunning;
		bool localServer;
		int hostPort;
		std::thread* serverThread;
		Socket* localSocket;
		Socket* clientSocket;
		//Server* serverObj; 
};

#endif
