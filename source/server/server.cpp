#include <server.h>

#include "gameRules.h"

Server::Server()
{
	longestRoadHolder = -1;
	largestArmyHolder = -1;
	deck = Deck();
	adminSocket = NULL;
	adminSocket = new Socket();
	serverSocket = Socket();
	log.open("server.log",std::ios::out | std::ios::trunc);
	players = std::vector<PlayerState>();
	for(int i = 0; i<4; i++){
		players.push_back(PlayerState(i));
		log << "player:"<<players.at(i).getPlayerId()<<std::endl;

	}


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
	
	int vps[4];
	vps[0] = players[0].getVictoryPoints();
	vps[1] = players[1].getVictoryPoints();
	vps[2] = players[2].getVictoryPoints();
	vps[3] = players[3].getVictoryPoints();
	struct BoardData data = board.getData(vps);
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
	// fails silently for now
	// we wait and update with states until with possible
	// turn<id>
	// or
	// GAME_OVER:scores?
	char buff[1024];
	int read = playerSockets[playerId].recv(buff,1024);
	int used = 0;
	while(used<read)
	{
		bool sync = false;
		if(std::memcmp("PLAYER:",&buff[used],7) == 0 && read-used >= (int)(7+sizeof(uint8_t)))
		{
			if(playerStatus[playerId] == PLAYER_CONNECTING)
			{
				uint8_t nameLength = (uint8_t)buff[used+7];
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
					sync = true;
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
			uint8_t msgLength = (uint8_t)buff[used+4];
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
			uint8_t id = buff[used+7];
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
		// TODO: invention card
		// TODO: vp 
		// added discard and robber for robber implementation
		else if (read - used >= 14 &&
    		std::memcmp("DISCARD:", &buff[used], 8) == 0)
		{
    		uint8_t id = buff[used + 8];

    		if (id == playerId && robberPending &&
        		discardPending[playerId])
    		{
        		Robber::ResourceCounts resources{};
        		for (int j = 0; j < 5; j++) {
            		resources[j] = (uint8_t)buff[used + 9 + j];
        		}

        		if (handleDiscard(playerId, resources)) {
            		log << "Discard successful" << std::endl;
            		sync = true;
        		}
        		else {
            		log << "Discard failed" << std::endl;
            		std::string msg = "DISCARD: ";
            		msg[8] = (uint8_t)robber.getDiscardCount(players[playerId]);
            		playerSockets[playerId].send(msg);
        		}
    		}
			used += 14;
		}
		else if (read - used >= 10 &&
    		std::memcmp("ROBBER:", &buff[used], 7) == 0)
		{
    		uint8_t id = buff[used + 7];
    		int tileIndex = (uint8_t)buff[used + 8];
    		int targetPlayerId = (uint8_t)buff[used + 9];
    		if (targetPlayerId == 255) {
        		targetPlayerId = -1;
    		}
    		if (id == playerId && robberPending &&
        		playerId == currentTurn && allPlayersDiscarded())
    		{
        	if (handleRobber(playerId, tileIndex, targetPlayerId)) {
            	log << "Robber successful" << std::endl;
            	sync = true;
        	}
        	else {
            	log << "Robber failed" << std::endl;

            	std::string msg = "ROBBER: ";
            	msg[7] = (uint8_t)currentTurn;
            	playerSockets[playerId].send(msg);
        	}
    	}

    	used += 10;
	}
		else if(std::memcmp("VICTORY_CARD:",&buff[used],13) == 0 && read-used >= (int)(13+sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+13];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" played vp card"<<std::endl;
				
				int ret = doVictoryCard(players[playerId]);
				if(ret!=0)
				{
					//send fail message if the move doesn't work
					log<<"Failed: Victory card: "<<std::endl;
					
				}
				//send sync
				sync = true;
			}
			used += 13+sizeof(uint8_t);
		}
		// TODO: trade
		else if(std::memcmp("PLAY_KNIGHT:",&buff[used],12) == 0 && read-used >= (int)(12+3*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+12];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" played knight"<<std::endl;
				uint8_t tileIndex = buff[used+13];
				const auto encodedTarget = static_cast<uint8_t>(buff[used + 14]);
				const int targetPlayerId = encodedTarget == 255 ? -1 : encodedTarget;
				
				bool ret = doKnight(players[playerId], tileIndex, targetPlayerId);
				if(!ret)
				{
					//send fail message if the move doesn't work
					log<<"Failed: PlayKight: "<<tileIndex<<", "<< targetPlayerId <<std::endl;
					
				}
				//send sync
				sync = true;
			}
			used += 12+3*sizeof(uint8_t);
		}
		else if(std::memcmp("YEAR_OF_PLENTY:",&buff[used],15) == 0 && read-used >= (int)(15+3*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+15];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" year of plenty"<<std::endl;
				uint8_t resource1 = buff[used+16];
				uint8_t resource2 = buff[used+17];
				
				bool ret = doYearOfPlenty(players[playerId], (Tile::Resource)resource1, (Tile::Resource)resource2);
				if(!ret)
				{
					//send fail message if the move doesn't work
					log<<"Failed: year of plenty: "<<resource1<<", "<< resource2 <<std::endl;
					
				}
				//send sync
				sync = true;
			}
			used += 15+3*sizeof(uint8_t);
		}
		else if(std::memcmp("MONOPOLY:",&buff[used],9) == 0 && read-used >= (int)(9+2*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+9];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" monopoly"<<std::endl;
				uint8_t resource = buff[used+10];
				
				bool ret = doMonopoly(players[playerId], (Tile::Resource)resource);
				if(!ret)
				{
					//send fail message if the move doesn't work
					log<<"Failed: monopoly: "<<resource <<std::endl;
					
				}
				//send sync
				sync = true;
			}
			used += 9+2*sizeof(uint8_t);
		}
		else if(std::memcmp("DO_BUILD_ROAD:",&buff[used],14) == 0 && read-used >= (int)(14+5*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+14];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" build road"<<std::endl;
				uint8_t row1 = buff[used+15];
				uint8_t col1 = buff[used+16];
				uint8_t row2 = buff[used+17];
				uint8_t col2 = buff[used+18];
				
				bool ret = doRoadBuilding(players[playerId], *board.getEdge(row1,col1), *board.getEdge(row2,col2));
				if(!ret)
				{
					//send fail message if the move doesn't work
					log<<"Failed: do build road: "<<row1<<", "<< col1 <<", "<<row2<<", "<< col2 <<std::endl;
				}
				//send sync
				sync = true;
			}
			used += 14+5*sizeof(uint8_t);
		}
		else if(std::memcmp("BUILD_ROAD:",&buff[used],11) == 0 && read-used >= (int)(11+3*sizeof(uint8_t)))
		{
			log<<"build road"<<std::endl;
			uint8_t id = buff[used+11];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)			// TODO: PLAYER_TURN
			{
				log<<players[playerId].getPlayerName()<<" build road"<<std::endl;
				uint8_t row = buff[used+12];
				uint8_t col = buff[used+13];
				
				bool ret = buildRoad(*board.getEdge(row,col),players[playerId]);
				if(!ret)
				{
					//send fail message if the move doesn't work
					log<<"Failed: build road: "<<row<<", "<< col <<std::endl;
				}
				//send sync
				sync = true;
			}
			used += 11+3*sizeof(uint8_t);
		}
		else if(std::memcmp("BUILD_SETUP_ROAD:",&buff[used],17) == 0 && read-used >= (int)(17+3*sizeof(uint8_t)))
		{
			log<<"build road"<<std::endl;
			uint8_t id = buff[used+17];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && setupPhase)
			{
				log<<players[playerId].getPlayerName()<<" build road"<<std::endl;
				uint8_t row = buff[used+18];
				uint8_t col = buff[used+19];
				
				bool ret = buildSetupRoad(*board.getEdge(row,col),players[playerId]);
				if(!ret)
				{
					//re-prompt
					char msg[12];
					std::memcpy(msg,"SETUP_ROAD: ",12);
					msg[11] = (uint8_t)currentTurn;
					for(int i = 0; i<4;i++)
					{
						if(playerSockets[i].Connected())
						{
							playerSockets[i].send(msg,sizeof(msg));
						}
					}
					//send fail message if the move doesn't work
					log<<"Failed: build road: "<<row<<", "<< col <<std::endl;
				}
				else{
					nextSetupTurn();
					playerStatus[playerId] = PLAYER_WAIT;
					//send sync
					sync = true;
				}
			}
			used += 17+3*sizeof(uint8_t);
		}
		else if(std::memcmp("BUILD_CITY:",&buff[used],11) == 0 && read-used >= (int)(11+3*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+11];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" built city"<<std::endl;
				uint8_t row = buff[used+12];
				uint8_t col = buff[used+13];
				
				bool ret = buildCity(*board.getVertex(row,col), players[playerId]);
				if(!ret)
				{
					//send fail message if the move doesn't work
					//playerSockets[playerId].send("FAIL:BUILD_SETTLEMENT");
					log<<"Failed: BUILD_CITY: "<<(int)row<<", "<<(int)col<<std::endl;
					
				}
				//send sync
				sync = true;
			}
			used += 11+3*sizeof(uint8_t);
		}
		else if(std::memcmp("BUILD_SETTLEMENT:",&buff[used],17) == 0 && read-used >= (int)(17+3*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+17];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending) // TODO: PLAYER_TURN
			{
				log<<players[playerId].getPlayerName()<<" built settlement"<<std::endl;
				uint8_t row = buff[used+18];
				uint8_t col = buff[used+19];
				
				bool ret = buildSettlement(*board.getVertex(row,col), players[playerId]);
				if(!ret)
				{
					//send fail message if the move doesn't work
					//playerSockets[playerId].send("FAIL:BUILD_SETTLEMENT");
					log<<"Failed: BUILD_SETTLEMENT: "<<row<<", "<<col<<std::endl;
					
				}
				//send sync
				sync = true;
			}
			used += 17+3*sizeof(uint8_t);
		}
		else if(std::memcmp("BUILD_DEVEL_CARD:",&buff[used],17) == 0 && read-used >= (int)(17+sizeof(uint8_t)))
		{
			uint8_t id = buff[used+17];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
			{
				log<<players[playerId].getPlayerName()<<" building development card"<<std::endl;
				bool ret = buildDevelopmentCard(players[playerId]);
				if(!ret)
				{
					log<<"Failed: BUILD_DEVEL_CARD"<<std::endl;
				}
				sync = true;
			}
			used += 17+sizeof(uint8_t);
		}
		else if(std::memcmp("BUILD_SETUP_SETTLEMENT:",&buff[used],23) == 0 && read-used >= (int)(23+3*sizeof(uint8_t)))
		{
			
			uint8_t id = buff[used+23];
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && setupPhase) // TODO: PLAYER_TURN
			{
				log<<players[playerId].getPlayerName()<<" built setup settlement"<<std::endl;
				uint8_t row = buff[used+24];
				uint8_t col = buff[used+25];
				
				bool ret = buildSetupSettlement(*board.getVertex(row,col), players[playerId]);
				if(!ret)
				{

					char msg[18];
					std::memcpy(msg,"SETUP_SETTLEMENT: ",18);
					msg[17] = (uint8_t)currentTurn;
					for(int i = 0; i<4;i++)
					{
						if(playerSockets[i].Connected())
						{
							playerSockets[i].send(msg,sizeof(msg));
						}
					}
					//send fail message if the move doesn't work
					//playerSockets[playerId].send("FAIL:BUILD_SETTLEMENT");
					log<<"Failed: BUILD_SETTLEMENT: "<<row<<", "<<col<<std::endl;
					
				}
				else{
					log<<"setup settlement built:"<<(int)id<<std::endl;
					nextSetupTurn();
					playerStatus[playerId] = PLAYER_WAIT;
					//send sync
					sync = true;
				}
			}
			used += 23+3*sizeof(uint8_t);
		}
		else if(std::memcmp("TURN_DONE:",&buff[used],10) == 0 && read-used >= (int)(10+sizeof(uint8_t)))
		{
			uint8_t id = buff[used+10];
			std::cout<<"turn done"<<std::endl;
			if(id == playerId && playerStatus[playerId] == PLAYER_TURN && !robberPending)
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

		if(sync)
		{
			// send to all
			for(int i = 0; i<4;i++)
			{
				if(playerSockets[i].Connected())
				{
					int num = stateToMessage(i, buff);
					playerSockets[i].send(buff,num);
				}
			}
		}
	}
	return 0;

}

int Server::checkSocket(int j)
{
	if (playerSockets[j].Connected())
	{
		int revent = 0;
		if (playerSockets[j].poll(POLLRDNORM, &revent))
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
			else if(std::string(buff).compare("START\n") == 0)
			{
				log << "Starting Game" <<std::endl;
				startGame();
				// sync
				for(int i = 0; i<4;i++)
				{
					if(playerSockets[i].Connected())
					{
						int num = stateToMessage(i, buff);
						playerSockets[i].send(buff,num);
					}
				}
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
	bool discardPromptSent = false;
	bool robberPromptSent = false;

	log<< "admin con:"<< adminSocket->Connected() <<std::endl;
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		for(int j = 0; j<4; j++)
		{
			checkSocket(j);
		}
		if(gameIsRunning)
		{
			if(setupPhase){
				//do setup
				//each places a settlement
				if(playerStatus[currentTurn] == PLAYER_WAIT)
				{
					if(setupIndex<(setupOrder.size()/2)){
						log<<"settlement:"<<currentTurn<<std::endl;
						char buff[18];
						std::memcpy(buff,"SETUP_SETTLEMENT: ",18);
						buff[17] = (uint8_t)currentTurn;
						for(int i = 0; i<4;i++)
						{
							if(playerSockets[i].Connected())
							{
								playerSockets[i].send(buff,sizeof(buff));
							}
						}
					}
					else{
						log<<"road:"<<currentTurn<<std::endl;
						char buff[12];
						std::memcpy(buff,"SETUP_ROAD: ",12);
						buff[11] = (uint8_t)currentTurn;
						for(int i = 0; i< MAX_PLAYERS;i++)
						{
							if(playerSockets[i].Connected())
							{
								playerSockets[i].send(buff,12);
							}
						}
					}
					playerStatus[currentTurn] = PLAYER_TURN;
				}
			}
			else
			{
				if(currentTurn==-1)
				{
					//do production
					doProductionPhase();
					std::cout <<"production phase"<<std::endl;
					currentTurn = 0;
					std::string msg = "TURN: ";
					msg[5] = (uint8_t)currentTurn;
					playerStatus[currentTurn] = PLAYER_TURN;
					players[currentTurn].startTurn();
					for(int j = 0; j < MAX_PLAYERS; j++)
					{
						if(playerSockets[j].Connected() && !robberPending){
							playerSockets[j].send(msg);
						}
					}
					std::cout<<"turn:"<<currentTurn<<std::endl;
				}
				if(robberPending) {
					if(!discardPromptSent) {
						for(int j = 0; j < MAX_PLAYERS; j++) {
							if(discardPending[j] && playerSockets[j].Connected()) {
								std::string msg = "DISCARD: ";
								msg[8] = (uint8_t) robber.getDiscardCount(players[j]);
								playerSockets[j].send(msg);
							}
						}
						discardPromptSent = true;
					}
					if(allPlayersDiscarded() && !robberPromptSent) {
						std::string msg = "ROBBER: ";
						msg[7] = (uint8_t)currentTurn;
						for(int j = 0; j < MAX_PLAYERS; j++) {
							if(playerSockets[j].Connected()) {
								playerSockets[j].send(msg);
							}
						}
						robberPromptSent = true;
					}
				}
				else {
					if(robberPromptSent) {
						std::string msg = "TURN: ";
						msg[5] = (uint8_t)currentTurn;
						for(int j = 0; j < MAX_PLAYERS; j++) {
							if(playerSockets[j].Connected()) {
								playerSockets[j].send(msg);
							}
						}
					}
					discardPromptSent = false;
					robberPromptSent = false;
				}
				//TODO: add timer condition
				if(!robberPending && playerStatus[currentTurn] != PLAYER_TURN)
				{
					//move on
					//skip disconnected players
					currentTurn +=1;
					while(!playerSockets[currentTurn].Connected()){

						currentTurn +=1;
						if(currentTurn >= MAX_PLAYERS)
						{
							int scores[MAX_PLAYERS];
							//check if game is done
							for(int j = 0; j < MAX_PLAYERS; j++)
							{
								scores[j] = players[j].getVictoryPoints();
								// longest road gives 2 bonus points
								if (j == longestRoadHolder) {
									scores[j] += 2;
								}
								// largest army gives 2 bonus points
								if (j == largestArmyHolder) {
									scores[j] += 2;
								}
								// check if the game is done
								if (scores[j] >= 10) {
									gameIsRunning = false;
								}
							}
							if(gameIsRunning == false){
								gameIsRunning = false;
								std::string msg = "GAME_OVER:    ";
								msg[10] = (uint8_t)scores[0];
								msg[11] = (uint8_t)scores[1];
								msg[12] = (uint8_t)scores[2];
								msg[13] = (uint8_t)scores[3];
								for(int j = 0; j < MAX_PLAYERS; j++)
								{
									if(playerSockets[j].Connected()) {
										playerSockets[j].send(msg);
								}
							}
							currentTurn=-1;	
						}
					}

					if(currentTurn!=-1)
					{
						std::string msg = "TURN: ";
						msg[5] = (uint8_t)currentTurn;
						playerStatus[currentTurn] = PLAYER_TURN;
						players[currentTurn].startTurn();
						for(int j = 0; j < MAX_PLAYERS; j++)
						{
							playerSockets[j].send(msg);
						}
					}
				}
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

bool Server::doKnight(PlayerState& player, int tileIndex, int targetPlayerId)
{
    if (!player.canPlayDevCard(Card::Action::KNIGHT)) {
        return false;
    }
    if (!moveRobber(player, tileIndex, targetPlayerId)) {
        return false;
    }

    player.playDevCard(Card::Action::KNIGHT);
    player.increaseKnightsPlayed();
    computeLargestArmy();
    return true;
}

bool Server::doYearOfPlenty(PlayerState& player, Tile::Resource resource1, Tile::Resource resource2) {
	if (!player.playDevCard(Card::Action::YEAR_OF_PLENTY)){
		return false;
	}
	player.addResource(resource1, 1);
	player.addResource(resource2, 1);
	return true;
}

bool Server::doRoadBuilding(PlayerState& player, Edge& edge1, Edge& edge2) {
	if (!player.playDevCard(Card::Action::ROAD_BUILDING)){
		return false;
	}
	if (player.getRemainingRoads() <= 0) {
		return false; // out of road pieces
	}
	if (edge1.isOccupied()) {
		return false; // edge unavailable
	}

	if (player.getRemainingRoads() == 1) {
		player.useRoad();
		edge1.placeRoad(player.getPlayerId());
		return true; // out of road pieces but one still gets placed
	}
	if (edge2.isOccupied()) {
		return false; // edge unavailable
	}
	player.useRoad();
	player.useRoad();
	edge1.placeRoad(player.getPlayerId());
	edge2.placeRoad(player.getPlayerId());
	computeLongestRoad();

	return true;
}


bool Server::doMonopoly(PlayerState& player, Tile::Resource resource) {
	if (!player.playDevCard(Card::Action::MONOPOLY)){
		return false;
	}
	for (PlayerState& target : players) {
		if (player.getPlayerId() != target.getPlayerId()) {
			int amount = target.getResource(resource);
			target.removeResource(resource, amount);
			player.addResource(resource, amount);
		}
	}
	return true;
}


bool Server::doVictoryCard(PlayerState& player){
	if (!player.playDevCard(Card::Action::VICTORY_POINT)){
		return false;
	}
	player.addVictoryPoints(1);
	return true;
}

int doTrade();
bool Server::buildSetupRoad(Edge& edge, PlayerState& player) {
	if (player.getRemainingRoads() <= 0)
		return false; // out of road pieces
	if (edge.isOccupied()) {
		return false; // vertex unavailable
	}
	//TODO: check that its adjacent to the settlement
	player.useRoad();
	edge.placeRoad(player.getPlayerId());
	computeLongestRoad();

	return true;
}
bool Server::buildRoad(Edge& edge, PlayerState& player) {
	if (player.getRemainingRoads() <= 0)
		return false; // out of road pieces
	if (edge.isOccupied()) {
		return false; // vertex unavailable
	}
	if ((player.getResource(Tile::Resource::LUMBER) == 0) ||
		(player.getResource(Tile::Resource::BRICK) == 0)) {
		return false; // can't afford it
    }

    if (!GameRules::canPlaceRoad(board, player, edge.getRow(), edge.getColumn()))
    {
        return false;
    }

	player.removeResource(Tile::Resource::LUMBER, 1);
	player.removeResource(Tile::Resource::BRICK, 1);

	player.useRoad();
	edge.placeRoad(player.getPlayerId());
	computeLongestRoad();

	return true;
}


bool Server::buildSetupSettlement(Vertex& vertex, PlayerState& player) {
	if (player.getRemainingSettlements() <= 0)
		return false; // out of settlement pieces
	if (vertex.isOccupied()) {
		return false; // vertex unavailable
	}

	//TODO: check adjacency


	player.useSettlement();
	vertex.placeSettlement(player.getPlayerId());

	player.addVictoryPoints(1);
	computeLongestRoad();
	return true;

}
bool Server::buildSettlement(Vertex& vertex, PlayerState& player) {
	if (player.getRemainingSettlements() <= 0)
		return false; // out of settlement pieces
	if (vertex.isOccupied()) {
		return false; // vertex unavailable
	}
	if ((player.getResource(Tile::Resource::LUMBER) == 0) ||
		(player.getResource(Tile::Resource::BRICK) == 0) ||
		(player.getResource(Tile::Resource::WOOL) == 0) ||
		(player.getResource(Tile::Resource::GRAIN) == 0)) {
		return false; // can't afford it
	}

	if (!GameRules::canPlaceSettlement(board, player, vertex.getRow(), vertex.getColumn()))
	{
		return false;
	}

	player.removeResource(Tile::Resource::LUMBER, 1);
	player.removeResource(Tile::Resource::BRICK, 1);
	player.removeResource(Tile::Resource::WOOL, 1);
	player.removeResource(Tile::Resource::GRAIN, 1);

	player.useSettlement();
	vertex.placeSettlement(player.getPlayerId());

	player.addVictoryPoints(1);
	computeLongestRoad();
	return true;

}

bool Server::buildCity(Vertex& vertex, PlayerState& player) {
	if (player.getRemainingCities() <= 0)
		return false; // out of city pieces
	if (vertex.getOwnerId() != player.getPlayerId() ||
		(vertex.getBuildingType()!= BuildingType::SETTLEMENT)) {
		return false; // vertex unavailable
	}
	if ((player.getResource(Tile::Resource::ORE) < 3) ||
		(player.getResource(Tile::Resource::GRAIN) < 2)) {
		return false; // can't afford it
		}

	player.removeResource(Tile::Resource::ORE, 3);
	player.removeResource(Tile::Resource::GRAIN, 2);

	player.returnSettlement();
	player.useCity();
	vertex.upgradeToCity();

	player.addVictoryPoints(1);
	return true;
}

bool Server::buildDevelopmentCard(PlayerState& player) {
	if (deck.isEmpty()) {
		return false; // no cards left in the deck
	}
	if ((player.getResource(Tile::Resource::ORE) < 1) ||
		(player.getResource(Tile::Resource::WOOL) < 1) ||
		(player.getResource(Tile::Resource::GRAIN) < 1)) {
		return false; // can't afford it
		}

	player.removeResource(Tile::Resource::ORE, 1);
	player.removeResource(Tile::Resource::GRAIN, 1	);
	player.removeResource(Tile::Resource::WOOL, 1	);

	Card drawnCard = deck.drawCard();
	player.addDevCard(drawnCard);


	return true;
}


int dfsRoadLength(const Vertex* current, int playerId, int length,
	const std::vector<const Edge*>& roads, std::vector<bool>& used) {
	if (length > 0 && current->getOwnerId() != -1 && current->getOwnerId() != playerId) {
		return length; // stopped by a building owned by another player
	}

	int bestLength = length;

	for (std::size_t i = 0; i < roads.size(); ++i) {
		const Edge* road = roads[i];

		if (used[i] || road->getOwnerId() != playerId) {
			continue; // skip if road is used or not owned by coorrect player
		}

		const Vertex* next = nullptr;

		if (road->getVertex1() == current) {
			next = road->getVertex2();
		}
		else if (road->getVertex2() == current) {
			next = road->getVertex1();
		}
		else {
			continue;
		}
		used[i] = true;
		int candidate = (dfsRoadLength(next, playerId, length + 1, roads, used));
		bestLength = (((bestLength) > candidate) ? (bestLength) : candidate);
		used[i] = false; // backtrack
	}
	return bestLength;
}

	bool Server::computeLongestRoad() {
		int longest = -1;
		std::map<int, int> longestPerPlayer;

		const auto& boardVertices = board.getVertices();
		const auto& boardEdges = board.getEdges();

		std::vector<const Edge*> roads;
		for (const auto& row : boardEdges) {
			for (const Edge& edge : row) {
				roads.push_back(&edge);
			}
		}
		std::vector<const Vertex*> vertices;
		for (const auto& row : boardVertices) {
			for (const auto& vertex : row) {
				vertices.push_back(vertex.get());
			}
		}


		for (PlayerState player: players) {
			int playerLongest = 0;

			for (const Vertex* vertex: vertices) 
			{
				std::vector<bool> usedRoads(roads.size(), false);

				int candidate = (dfsRoadLength(vertex, player.getPlayerId(), 0, roads, usedRoads));
				playerLongest = (((playerLongest) > candidate) ? (playerLongest) : candidate);
			}
			longestPerPlayer[player.getPlayerId()] = playerLongest;
			longest = (((longest) > (playerLongest)) ? (longest) : (playerLongest));
		}

		std::vector<int> longestPlayers;
		for (const auto& [playerId, length] : longestPerPlayer) 
		{
			if (length == longest) {
				longestPlayers.push_back(playerId);
			}
		}

		const int previousHolder = longestRoadHolder;
		int newHolder = -1;

		if (longest >= 5 && longestPlayers.size() == 1) {
			newHolder = longestPlayers.front();
		} else if (longest >= 5 && std::find(longestPlayers.begin(), longestPlayers.end(), previousHolder)
			!= longestPlayers.end()) {
			newHolder = previousHolder;
		}

		longestRoadHolder = newHolder;
		return true;

		/*
		 *for every occupied edge, do a dfs from there for whoever owns it.
		 *
		 *highest # becomes longestRoadHolder if len>=5
		 *if longestRoadHolder is -1 and there is a tie for 2 different people, longestRoadHolder stays -1.
		 */
	}

bool Server::doProductionPhase() {
	robberPending = false;
	for (int j = 0; j < MAX_PLAYERS; j++) {
		discardPending[j] = robber.getDiscardCount(players[j]) > 0;
	}
	int rollSum = rollDice();
	std::cout << rollSum << std::endl;
	if (rollSum == 7) {
		robberPending = true;
		for (int j = 0; j < MAX_PLAYERS; j++) {
			discardPending[j] = playerSockets[j].Connected() && robber.getDiscardCount(players[j]) > 0;
		}
		return true;
	}
	for (const Tile& tile: board.getTiles()) {
		if (tile.getNumber() == rollSum && !tile.getHasRobber()) {
			for (Vertex* v : board.getTileVertices(tile.getIndex())) {

				if (v == nullptr) {
					continue;
				}
				if (v->getBuildingType() == BuildingType::SETTLEMENT){
					players[v->getOwnerId()].addResource(tile.getResource(), 1);
				} else if (v->getBuildingType() == BuildingType::CITY){
					players[v->getOwnerId()].addResource(tile.getResource(), 2);
				}
			}
		}
	}
	return true;
}
int passTurn();

void Server::distributeInitialResources(PlayerState& player, const Vertex* settlement) {
	if (settlement == nullptr) {
		return;
	}
	if (settlement->getOwnerId() != player.getPlayerId()) {
		return;
	}
	
	for (const Tile& tile : board.getTiles()) {
		// desert tile doesnt produce a resource
		if (tile.getBiome() == Tile::Biome::DESERT) {
			continue;
		}
		// get tile vertices
		std::array<Vertex*, 6> vertices = board.getTileVertices(tile.getIndex());
		for (const Vertex* vertex : vertices) {
			// check if settlement touches this tile
			if (vertex == settlement) {
				player.addResource(tile.getResource(), 1);
				break;
			}
		}
	}
}

int Server::rollDice() {
	static std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count());
	std::uniform_int_distribution<int> dice(1, 6);

	int rollOne = dice(generator);
	int rollTwo = dice(generator);
	return rollOne + rollTwo;
}

int Server::determineFirstPlayer() {
	std::vector<int> eligiblePlayers;
	// all players are eligible to go first
	for (const PlayerState& player : players) {
		if(playerSockets[player.getPlayerId()].Connected()){
		eligiblePlayers.push_back(player.getPlayerId());
		}
	}
	// each player rolls a dice, highest roll goes first
	while (eligiblePlayers.size() > 1) {
		int highestRoll = 0;
		std::vector<int> highestPlayers;
		for (int playerId : eligiblePlayers) {
			int roll = rollDice();
			// highest roll
			if (roll > highestRoll) {
				highestRoll = roll;
				highestPlayers.clear();
				highestPlayers.push_back(playerId);
			// tie for highest
			} else if (roll == highestRoll) {
				highestPlayers.push_back(playerId);
			}
		}
		// players with highest roll are still eligible
		eligiblePlayers = highestPlayers;
	}
	return eligiblePlayers.front();
}

int Server::startGame() {
	board = Board();

	setupPhase = true;
	gameIsRunning = true;
	setupIndex = 0;
	setupOrder.clear();
	firstPlayerId = determineFirstPlayer();
	// first round of setup (clockwise from first player)
	for (int i = 0; i < MAX_PLAYERS; i++) {
		// modulo to wrap around the player IDs
		int playerId = (firstPlayerId + i) % MAX_PLAYERS;
		// only count connected players
		if(playerSockets[i].Connected()){
			setupOrder.push_back(playerId);
		}
	}
	// second round (reverse order)
	for (int64_t i = setupOrder.size() - 1; i >= 0; i--) {
		setupOrder.push_back(setupOrder[i]);
	}
	currentTurn = setupOrder[0];
	playerStatus[currentTurn] = PLAYER_WAIT;
	return 0;
}

void Server::nextSetupTurn() {
	if (!setupPhase) {
		return;
	}
	setupIndex++;
	// checks if setup pase is over
	if (setupIndex >= setupOrder.size()) {
		setupPhase = false;
		currentTurn = firstPlayerId;
		log<<"setup done"<<std::endl;
	} else {
		currentTurn = setupOrder.at(setupIndex);
		log<<"turn"<<currentTurn<<std::endl;
		playerStatus[currentTurn] = PLAYER_WAIT;
	}
}

bool Server::isSecondSetupRound() const {
	return setupPhase && setupIndex >= MAX_PLAYERS;
}

bool Server::buildSetupSettlement(int playerId, int row, int col) {
	// checks its in setup phase and the right players turn
	if (!setupPhase || currentTurn != playerId) {
		return false;
	}
	// makes sure theyve not placed a settlement yet
	if (lastSetupSettlement != nullptr) {
		return false;
	}
	// uses game rules to validate placement
	PlayerState& player = players[playerId];
	if (!GameRules::canPlaceStartingSettlement(board, player, row, col)) {
		return false;
	}
	// places settlement as well as updates player and vps
	Vertex* vertex = board.getVertex(row, col);
	vertex->placeSettlement(playerId);
	player.useSettlement();
	player.addVictoryPoints(1);
	// use for road setup
	lastSetupSettlement = vertex;
	// gives resources to player if its the second settlement they placed
	if (isSecondSetupRound()) {
		distributeInitialResources(player, vertex);
	}
	return true;
}

bool Server::buildSetupRoad(int playerId, int row, int col) {
	// checks its in setup phase and the right players turn
	if (!setupPhase || currentTurn != playerId) {
		return false;
	}
	// checks theyve placed a settlement first
	if (lastSetupSettlement == nullptr) {
		return false;
	}
	// uses game rules to validate placement
	PlayerState& player = players[playerId];
	if (!GameRules::canPlaceStartingRoad(board, player, row, col, lastSetupSettlement)) {
		return false;
	}
	// places road as well as updates player 
	Edge* edge = board.getEdge(row, col);
	edge->placeRoad(playerId);
	player.useRoad();
	// resets for next player turn
	lastSetupSettlement = nullptr; 
	nextSetupTurn();
	return true;
}

void Server::computeLargestArmy() {
	int mostKnights = 2;
	if (largestArmyHolder != -1) {
		mostKnights = players[largestArmyHolder].getKnightsPlayed();
	}
	for(int j = 0; j < MAX_PLAYERS; j++) {
		if(players[j].getKnightsPlayed() > mostKnights) {
			mostKnights = players[j].getKnightsPlayed();
			largestArmyHolder = j;
		}
	}
}

bool Server::moveRobber(PlayerState& player, int tileIndex, int targetPlayerId) {
	if (!robber.canPlaceRobber(board, tileIndex)) {
		return false;
	}
	std::vector<int> adjacentPlayers = robber.getAdjacentPlayers(board, players, player.getPlayerId(), tileIndex);
	if (!adjacentPlayers.empty()) {
		bool validTarget = false;

		for (int id : adjacentPlayers) {
			if (id == targetPlayerId) {
				validTarget = true;
				break;
			}
		}
		if (!validTarget) {
			return false;
		}
	}
	if(!robber.placeRobber(board, tileIndex)) {
		return false;
	}
	if(adjacentPlayers.empty()) {
		return true; 
	}
	return robber.stealResource(player, players[targetPlayerId]);
}

bool Server::allPlayersDiscarded() const {
	for (int j = 0; j < MAX_PLAYERS; j++) {
		if (discardPending[j]) {
			return false;
		}
	}
	return true;
}

bool Server::handleDiscard(int playerId, const Robber::ResourceCounts& resources) {
	if (!gameIsRunning || setupPhase || !robberPending) {
		return false;
	}
	if (playerId < 0 || playerId >= MAX_PLAYERS) {
		return false;
	}
	if (!discardPending[playerId]) {
		return false;
	}
	if (!robber.discardResources(players[playerId], resources)) {
		return false;
	}
	discardPending[playerId] = false;
	return true;
}

bool Server::handleRobber(int playerId, int tileIndex, int targetPlayerId) {
	if (!gameIsRunning || setupPhase || !robberPending) {
		return false;
	}
	if (playerId != currentTurn) {
		return false;
	}
	if (!allPlayersDiscarded()) {
		return false;
	}
	if (!moveRobber(players[playerId], tileIndex, targetPlayerId)) {
		return false;
	}
	robberPending = false;
	return true;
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
