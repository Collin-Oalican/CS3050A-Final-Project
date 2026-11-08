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

	gameIsRunning = false;
	currentTurn = -1;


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
	// sync
	// turn:<id>
	// we play a move
	// sync
	// we play a move or done
	// or receive turn:<other id> which means our turn timed out
	// we wait and update with states until 
	// turn<id>
	// or
	// GAME_OVER:scores?
	char buff[1024];
	int read = playerSockets[playerId].recv(buff,1024);
	int used = 0;
	while(used<read)
	{
		if(std::memcmp("PLAYER:",&buff[used],7) == 0 && read-used >= (int)(7+sizeof(uint8_t)))
		{
			if(playerStatus[playerId] == PLAYER_CONNECTING)
			{
				uint8_t nameLength = (uint8_t)buff[7];
				if(read < (int)(7+sizeof(uint8_t)+nameLength+1))
				{
					log<<"bad message"<<std::endl;
					playerSockets[playerId].close();
					playerStatus[playerId] = PLAYER_DISCONNECTED;
					return 1;
				}
				if(read-used >= (int)(7+sizeof(uint8_t)+nameLength+1))
				{
					//send states
					int num = stateToMessage(playerId, buff);
					playerSockets[playerId].send(buff,num);
					playerStatus[playerId] = PLAYER_WAIT;
					used += (int)(7+sizeof(uint8_t)+nameLength+1);
				}

			}
			else
			{
				log<<"Bad message."<<std::endl;
				playerSockets[playerId].close();
				playerStatus[playerId] = PLAYER_DISCONNECTED;
				return 1;
			}
		}
		else if(std::memcmp("MSG:",&buff[used],4) == 0 && read-used >= (int)(4+sizeof(uint8_t)))
		{
			uint8_t msgLength = (uint8_t)buff[4];
			if(read < (int)(4+sizeof(uint8_t)+msgLength))
			{
				log<<"bad message"<<std::endl;
				return 1;
			}
			if(read-used >= (int)(4+sizeof(uint8_t)+msgLength))
			{
				//send states

				std::string output = &buff[4+sizeof(uint8_t)];
				log<< output.substr(0,msgLength)<<std::endl;
				used += (int)(4+sizeof(uint8_t)+msgLength);
			}
		}
		else if(std::memcmp("DISCON:",&buff[used],7) == 0 && read-used >= (int)(7+sizeof(uint8_t)))
		{
			uint8_t id = buff[7];
			if(id == playerId)
			{
				//disconnect
				log<<players[playerId].getPlayerName()<<" disconnected"<<std::endl;
				playerSockets[playerId].close();
				playerStatus[playerId] = PLAYER_DISCONNECTED;
			}
			used += 7+sizeof(uint8_t);
		}
		// actions will go here
		/*
		else if(std::memcmp("ACTION:",&buff[used],4) == 0 && read-used >= (int)(4+sizeof(uint8_t)))
		{
			uint8_t msgLength = (uint8_t)buff[4];
			if(read < (int)(4+sizeof(uint8_t)+msgLength))
			{
				log<<"bad message"<<std::endl;
				return 1;
			}
			if(read-used >= (int)(4+sizeof(uint8_t)+msgLength))
			{
				//send states

				std::string output = &buff[4+sizeof(uint8_t)];
				log<< output.substr(0,msgLength)<<std::endl;
				used += (int)(4+sizeof(uint8_t)+msgLength);
			}
		}
		*/
		else if(std::memcmp("TURN_DONE:",&buff[used],10) == 0 && read-used >= (int)(10+sizeof(uint8_t)))
		{
			uint8_t id = buff[10];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN)
			{
				//some other status flags will probably need to be updated
				log<<players[playerId].getPlayerName()<<" done with turn"<<std::endl;
				playerStatus[playerId] = PLAYER_WAIT;
			}
			used += 10+sizeof(uint8_t);
		}
		else if(read == 1024)
		{
			//read more data
			
			std::cout<<"re-read socket needed"<<std::endl;
			std::memcpy(buff,&buff[used],read-used);
			read -= used;
			read += playerSockets[playerId].recv(buff,1024 - read);
			used = 0;
		}
		else
		{
			std::cout<<"Nonsense recieved from "<<players[playerId].getPlayerName()<<" disconnecting"<<std::endl;
			playerSockets[playerId].close();
			return 1;
		}
	}
	return 0;

}

int Server::checkSocket(int j)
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
	return 0;
}

int Server::checkAdmin()
{
	char buff[1025];
	if(adminSocket == NULL || !adminSocket->Connected())
	{
		log << "no admin socket connection" << std::endl;
		Stop();
		return 1;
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
	return 0;
}
int Server::MainLoop()
{
	
	log << "server main" << std::endl;
	isRunning = true;
	
    int i = 0;

	log<< "admin con:"<< adminSocket->Connected() <<std::endl;
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		for(int j = 0; j<4; j++)
		{
			checkSocket(j);
		}
		if(gameIsRunning)
		{
			if(currentTurn == -1)
			{
				//do production
				currentTurn = 0;
			}
			//add timer condition
			if(playerStatus[currentTurn] != PLAYER_TURN)
			{
				//move on
				currentTurn +=1;
				if(currentTurn >= MAX_PLAYERS)
				{
					//check if game is done
					for(int j = 0; j < MAX_PLAYERS; j++)
					{
						if(players[j].getVictoryPoints() >= 10)
						{
							gameIsRunning = false;
						}
					}
					//TODO:tally final points
					//send scores
					std::string msg = "GAME_OVER:    ";
					msg[10] = (uint8_t)players[0].getVictoryPoints();
					msg[11] = (uint8_t)players[1].getVictoryPoints();
					msg[12] = (uint8_t)players[2].getVictoryPoints();
					msg[13] = (uint8_t)players[3].getVictoryPoints();
					for(int j = 0; j < MAX_PLAYERS; j++)
					{
						playerSockets[j].send(msg);
					}
					currentTurn=-1;
				}
			}
		}

		checkAdmin();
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
