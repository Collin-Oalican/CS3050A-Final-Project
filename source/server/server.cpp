#include "deck.cpp"
#include <server.h>
Server::Server()
{
	serverSocket = Socket();
	if (serverSocket.socket(0x0100007f, 12874) == -1)
	{
		std::cout << "socket creation fail" << std::endl;
	}
	if (serverSocket.bind() != 0)
	{
		std::cout << "bind fail" << std::endl;
	}
	if (serverSocket.listen(5) != 0)
	{
		std::cout << "listen fail" << std::endl;
	}

	char* msg = "test\n"
	for( Socket client : playerSockets)
	{
		serverSocket.accept(client);
		client.send(msg, sizeof(msg));
	}
}

Server::~Server()
{
	std::cout << "Server Destructor" << std::endl;
	delete serverSocket;

	for( Socket client : playerSockets)
	{
		delete client;
	}
}

int Server::MainLoop()
{
	
	std::cout << "server main" << std::endl;
	isRunning = true;
	int i=0;
	while(isRunning){
		std::cout << i << std::endl;
		std::this_thread::sleep_for(std::chrono::milliseconds(100));

		if(++i>=100){
			Stop();
		}
	}
	return 0;
}

int Server::Stop()
{
	std::cout << "server stop" << std::endl;
	isRunning = false;
	return isRunning;
}
std::string Server::ToString() const
{
	return "Server";
}

std::ostream &operator<<(std::ostream & _stream, const Server &server)
{
	_stream << server.ToString() << std::endl;
	return _stream;
}
