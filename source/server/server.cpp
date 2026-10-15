#include "deck.cpp"
#include <server.h>
Server::Server()
{
}

Server::~Server()
{
	std::cout << "Server Destructor" << std::endl;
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
