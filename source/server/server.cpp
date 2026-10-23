#include "deck.cpp"
#include <server.h>
Server::Server()
{
	adminSocket = NULL;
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
void Server::setAdminSocket(Socket *sock)
{
	adminSocket = sock;
}

int Server::init(const char* port)
{
	#ifdef _WIN32
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(iResult != 0)
	{
		log << "WSAStartup failed: "<<iResult<<std::endl;
		return STARTUP_FAIL;
	}
	#endif
	log << "testing"<<std::endl;
	if (serverSocket.socket() == -1)
	{
		#ifdef _WIN32
		log << "Socket creation failed: "<<WSAGetLastError()<<std::endl;
		#endif
		#ifdef linux 
		log << "Socket creation failed: "<<errno<<std::endl;
		#endif

		return SOCK_FAIL;
	}
	if (serverSocket.bind() != 0)
	{
		#ifdef _WIN32
		log << "Socket bind failed: "<<WSAGetLastError()<<std::endl;
		#endif
		#ifdef linux 
		log << "Socket bind failed: "<<errno<<std::endl;
		#endif

		return BIND_FAIL;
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
	

	//log<< "admin con:"<< adminSocket->Connected() <<std::endl;
	int i=0;
	char buff[1025];
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		for(int i = 0; i<4; i++)
		{
			if (playerSockets[i].Connected())
			{	
			//	log << i<<std::endl;
				int revent = 0;
				if (playerSockets[i].poll(POLLRDNORM | POLLRDHUP, &revent))
				{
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
			}
			else
			{
				int revent = 0;
				if(serverSocket.poll(POLLRDNORM, &revent) && revent == POLLRDNORM)
				{
					serverSocket.accept(&playerSockets[i]);
					log <<i<< " connected"<<std::endl;
				}

			}
		}

		/*
		int revent = 0;

		log << "admin"<<std::endl;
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
		*/




		if(++i>=100){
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
