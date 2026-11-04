#include "deck.cpp"
#include <server.h>
Server::Server()
{
	adminSocket = NULL;
	adminSocket = new Socket();
	serverSocket = Socket();
	for(int i = 0; i<4; i++){
		players[i] = PlayerState(i);
	}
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

int Server::ConnectPlayer(int playerId)
{
	log<<"connecting:"<<playerId<<std::endl;
	serverSocket.accept(&playerSockets[playerId]);

	playerSockets[playerId].send("ACCEPTED\n");
	playerStatus[playerId] = PLAYER_CONNECTING;
	return 0;
}

int Server::BoardStateToMessage(char* packet)
{
	//send as raw data
	std::memcpy(packet,"BOARD_STATE:",12);
	struct BoardData data = board.getData();
	std::memcpy(&packet[12],&data,sizeof(data));
	packet[12+sizeof(data)] = '\0';

	return 13+sizeof(data);
}
int Server::PlayerStateToMessage(int playerId, char* packet)
{
	//send as raw data
	std::memcpy(packet,"PLAYER_STATE:",13);
	struct PlayerStateData playDat = players[playerId].getPacket();
	std::memcpy(&packet[13],&playDat,sizeof(playDat));
	packet[13+sizeof(playDat)] = '\0';


	return 14+sizeof(playDat);
}

int Server::stateToMessage(int playerId, char* packet)
{
	//send as raw data
	std::memset(packet,0,1024);
	int num = PlayerStateToMessage(playerId, packet);
	num += BoardStateToMessage(&packet[num]);

	return num;
}

int Server::HandleMessage(int playerId)
{
	char buff[1024];
	memset(buff,0,1024);
	int read = playerSockets[playerId].recv(buff,1024);
	std::string input = buff;
	if((int)input.size()!=read)
	{
		log<<"Buffer read Error!"<<std::endl;
		playerSockets[playerId].close();
		playerStatus[playerId] = PLAYER_DISCONNECTED;
		return 1;
	}
	//log << "C"<<playerId<<":"<<read<<" '"<<input<<"'"<<std::endl;

	int num;
	switch (playerStatus[playerId]){
		case PLAYER_DISCONNECTED:
			//shouldn't happen
			log <<"message from disconnected player"<<std::endl;
			playerSockets[playerId].close();
			return 1;
			break;
		case PLAYER_CONNECTING:
			log<<"Connected:'"<<(input.substr(7,input.size()-8))<<"'"<<std::endl;
			if(input.substr(0,7).compare("PLAYER:") == 0)
			{
				players[playerId].setPlayerName(input.substr(7,input.size()-8));
			}
			else
			{
				log<<"Bad message."<<std::endl;
				playerSockets[playerId].close();
				playerStatus[playerId] = PLAYER_DISCONNECTED;
				return 1;
			}
			//send states
			num = stateToMessage(playerId, buff);
			playerSockets[playerId].send(buff,num);
			playerStatus[playerId] = PLAYER_WAIT;
			break;
		case PLAYER_TURN:
		case PLAYER_WAIT:
			//log << "P"<<playerId<<": "<<buff<<std::endl;
			// DISCON:<id>\n
			if(input.substr(0,4).compare("MSG:") == 0)
			{
				log <<""<<players[playerId].getPlayerName()<<":"<<(read-4)<<" \""<<input.substr(4,read-4)<<"\""<<std::endl;
			}
			if(input.substr(0,7).compare("DISCON:") == 0)
			{
				log<< std::stoi(input.substr(7,input.find('\n')))<<std::endl;
				//disconnect
				playerSockets[playerId].close();
				playerStatus[playerId] = PLAYER_DISCONNECTED;
			}
			break;
		case PLAYER_DISCONNECTING:
			log <<"DCN:"<< buff <<std::endl;
			break;
	}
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
				int revent = 0;
				if (playerSockets[j].poll(POLLRDNORM | POLLRDHUP, &revent))
				{
					if (revent == POLLRDNORM)
					{
						HandleMessage(j);
					}
					else if ((revent & (POLLRDHUP|POLLHUP)) != 0)
					{
						playerSockets[j].close();
						playerStatus[j] = PLAYER_DISCONNECTED;
						log <<j<< " disconnected"<<std::endl;
					}
					else
					{
						log<<"revent:"<<revent<<std::endl;
						log<<"POLLHUP:"<<POLLHUP<<std::endl;
					}
				}
			}
			else
			{
				int revent = 0;
				if(serverSocket.poll(POLLRDNORM, &revent))
				{
					//log <<j<< ":"<<playerSockets[j].Connected()<<std::endl;
					if( revent == POLLRDNORM)
					{
						ConnectPlayer(j);
					}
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

		int pollRes = adminSocket->poll(POLLRDNORM, &revent);
		if(pollRes == -1)
		{
			Stop();
		}
		if(pollRes == 1)
		{
			if (revent == POLLRDNORM)
			{
				std::memset(buff,0,1025);
				int ret = adminSocket->recv(buff,1024);
				log<< "recv:"<<ret<<" "<<buff << std::endl;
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
