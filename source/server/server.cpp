#include "deck.cpp"
#include <server.h>
Server::Server()
{
	adminSocket = Socket();
	serverSocket = Socket();
	log.open("server.log",std::ios::out | std::ios::trunc);

}

Server::~Server()
{
	log << "Server Destructor" << std::endl;
	log.close();
	/*
	delete serverSocket;

	for( Socket client : playerSockets)
	{
		delete client;
	}
	*/
}
void Server::setAdminSocket(int _fd)
{
	adminSocket.setFD(_fd);
}

int Server::init(int ip, int port)
{
	if (serverSocket.socket(ip, port) == -1)
	{
		return SOCK_FAIL;
	}
	if (serverSocket.bind() != 0)
	{
		return BIND_FAIL;
	}
	if (serverSocket.listen(4) != 0)
	{
		return LISTEN_FAIL;
	}
	//adminSocket.socket(ip, port
	// unix socket



	return 0;
}

int Server::MainLoop()
{
	
	log << "server main" << std::endl;
	isRunning = true;
	

	log<< adminSocket<< adminSocket.Connected() <<std::endl;
	int i=0;
	char buff[1025];
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		for(int i = 0; i<2; i++)
		{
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
			else
			{
				int revent = serverSocket.poll(POLLRDNORM);
				if(revent == POLLRDNORM)
				{
					serverSocket.accept(&playerSockets[i]);
				}

			}

			
			int revent = adminSocket.poll(POLLRDNORM | POLLRDHUP);
			if (revent == POLLRDNORM)
			{
				adminSocket.recv(buff,1024);
				log<< "recv: "<<buff << std::endl;
				if(std::string(buff).compare("QUIT\n") == 0)
				{
					log << "quiting" <<std::endl;
					Stop();	
				}
			}
			else if ((revent & (POLLRDHUP|POLLHUP)) != 0)
			{
				Stop();
			}
			


		}

		if(++i>=10000){
			Stop();
		}
	}

	return 0;
}

int Server::Stop()
{
	log << "server stop" << std::endl;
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
