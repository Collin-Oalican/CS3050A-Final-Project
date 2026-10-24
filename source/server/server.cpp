#include "deck.cpp"
#include <server.h>
Server::Server()
{
	adminSocket = NULL;
	adminSocket = new Socket();
	serverSocket = Socket();
	log.open("server.log",std::ios::out | std::ios::trunc);


}

Server::~Server()
{
	log << "Server Destructor" << std::endl;
	log.close();
	delete adminSocket;
	/*
	delete serverSocket;

	for( Socket client : playerSockets)
	{
		delete client;
	}
	*/
}

#ifdef linux
void Server::setAdminSocket(int sock)
#endif
#ifdef _WIN32 
void Server::setAdminSocket(SOCKET sock)
#endif
//void Server::setAdminSocket(Socket *sock)
{
	//adminSocket = sock;
	adminSocket->setFD(sock);
}

int Server::init(const char* port)
{
		log << "testing"<<std::endl;
	if (serverSocket.socket() == -1)
	{
		#ifdef _WIN32
		log << "Socket creation failed: "<<WSAGetLastError()<<std::endl;
		#endif
		#ifdef linux 
		log << "Socket creation failed: "<<strerror(errno)<<std::endl;
		#endif

		return SOCK_FAIL;
	}
	if (serverSocket.listen(4, port) != 0)
	{
		#ifdef _WIN32
		log << "Socket listen failed: "<<WSAGetLastError()<<std::endl;
		#endif
		#ifdef linux 
		log << "Socket listen failed: "<<errno<<std::endl;
		#endif

		return LISTEN_FAIL;
	}
	log << "listening"<<std::endl;
	//adminSocket->socket(ip, port
	// unix socket



	return 0;
}

int Server::MainLoop()
{
	
	log << "server main" << std::endl;
	isRunning = true;
	
    int i = 0;

	log<< "admin con:"<< adminSocket->Connected() <<std::endl;
	char buff[1025];
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		for(int j = 0; j<4; j++)
		{
			if (playerSockets[j].Connected())
			{	
				std::cout<<"play"<< i<<std::endl;
				int revent = 0;
				if (playerSockets[j].poll(POLLRDNORM | POLLRDHUP, &revent))
				{
					if (revent == POLLRDNORM)
					{
						int read = playerSockets[j].recv(buff,1024);
						//printf(logFile,"C%d:%d %s\n",i,read,buff);
						log << "C"<<j<<":"<<read<<" "<<buff<<std::endl;
					}
					else if ((revent & (POLLRDHUP|POLLHUP)) != 0)
					{
						playerSockets[j].close();
						log <<j<< " disconnected"<<std::endl;
					}
				}
			}
			else
			{
				int revent = 0;
				if(serverSocket.poll(POLLRDNORM, &revent) && revent == POLLRDNORM)
				{
					serverSocket.accept(&playerSockets[j]);
					//do sync
					log <<i<< " connected"<<std::endl;
				}

			}
		}

		if(adminSocket == NULL || !adminSocket->Connected())
		{
			log << "no admin socket connection" << std::endl;
			Stop();
			break;
		}
		int revent = 0;

		std::cout<<"admin"<<std::endl;
		std::cout<<adminSocket<<std::endl;
		std::cout<<adminSocket->Connected()<<std::endl;
		int pollRes = adminSocket->poll(POLLRDNORM | POLLRDHUP, &revent);
		if(pollRes == -1)
		{
			Stop();
		}
		if(pollRes == 1)
		{
			if (revent == POLLRDNORM)
			{
				adminSocket->recv(buff,1024);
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
