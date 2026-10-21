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
		log << "Socket creation failed: "<<errno<<std::endl;
		return SOCK_FAIL;
	}
	if (serverSocket.bind() != 0)
	{
		log << "Socket bind failed: "<<errno<<std::endl;
		return BIND_FAIL;
	}
	if (serverSocket.listen(4) != 0)
	{
		log << "Socket listen failed: "<<errno<<std::endl;
		return LISTEN_FAIL;
	}
	log << "listening"<<std::endl;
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
		for(int i = 0; i<4; i++)
		{
			if (playerSockets[i].Connected())
			{	
				int revent = playerSockets[i].poll(POLLRDNORM | POLLRDHUP);
				if (revent == POLLRDNORM)
				{
					int read = playerSockets[i].recv(buff,1024);
					//printf(logFile,"C%d:%d %s\n",i,read,buff);
					log << "C"<<i<<":"<<read<<" "<<buff<<std::endl;
				}
				else if ((revent & (POLLRDHUP|POLLHUP)) != 0)
				{
					playerSockets[i].close();
					log <<i<< " disconnected"<<std::endl;
				}
			}
			else
			{
				int revent = serverSocket.poll(POLLRDNORM);
				if(revent == POLLRDNORM)
				{
					serverSocket.accept(&playerSockets[i]);
					log <<i<< " connected"<<std::endl;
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
