#include "deck.cpp"
#include <server.h>
Server::Server()
{
	serverSocket = Socket();

}

Server::~Server()
{
	std::cout << "Server Destructor" << std::endl;
	/*
	delete serverSocket;

	for( Socket client : playerSockets)
	{
		delete client;
	}
	*/
}
int Server::init(int ip, int port)
{
	if (serverSocket.socket(ip, port) == -1)
	{
		std::cout << "socket creation fail" << std::endl;
		return SOCK_FAIL;
	}
	if (serverSocket.bind() != 0)
	{
		std::cout << "bind fail" << std::endl;
		return BIND_FAIL;
	}
	if (serverSocket.listen(5) != 0)
	{
		std::cout << "listen fail" << std::endl;
		return LISTEN_FAIL;
	}



	return 0;
}

int Server::MainLoop()
{
	
	std::cout << "server main" << std::endl;
	isRunning = true;

	std::string msg = "test\n\0";
	for(int i = 0; i<2; i++)
	{
		std::cout << "waiting for connection " << i << std::endl;
		serverSocket.accept(&playerSockets[i]);
		playerSockets[i].send(&msg[0], sizeof(6));
	}

	int i=0;
	char buff[1025];
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
		for(int i = 0; i<2; i++)
		{
			printf("con%d:%x\n",i,playerSockets[i].Connected());
			if (playerSockets[i].Connected())
			{	
				int revent = playerSockets[i].poll(POLLRDNORM | POLLRDHUP);
				if (revent == POLLRDNORM)
				{
					int read = playerSockets[i].recv(buff,1024);
					printf("C%d:%d %s\n",i,read,buff);
				}
				else if ((revent & (POLLRDHUP|POLLHUP)) != 0)
				{
					playerSockets[i].close();
				}
			}
		}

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
