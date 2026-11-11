#include <server.h>
Server::Server()
{
	deck = Deck();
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

		int pollRes = adminSocket->poll(POLLRDNORM, &revent);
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

int Server::constructBoard() {
	board = Board();
	//TODO: starter placement logic
	return 0;
}

bool doTrade(PlayerState& player, PlayerState& target,
	const std::array<int, 5> &resourcesToGive, const std::array<int, 5> &resourcesToGet ) {

	for ( int i = Tile::LUMBER; i != Tile::ORE; i++ ) {
		player.removeResource(static_cast<Tile::Resource>(i), resourcesToGet[i]);
		target.addResource(static_cast<Tile::Resource>(i), resourcesToGive[i]);
	}
	return true;
}

bool Server::doKnight(PlayerState& player, int tileIndex, int targetPlayerId) {
	if (!robber.placeRobber(board, tileIndex)) {
		return false;
	}

	std::vector<int> adjacentPlayers = robber.getAdjacentPlayers(board, players, player.getPlayerId());

	if (std::find(adjacentPlayers.begin(),
	adjacentPlayers.end(),
		targetPlayerId) == adjacentPlayers.end()) {
		return false;
	}

	auto target = std::find_if(
		players.begin(), players.end(), [targetPlayerId](const PlayerState& p) {
			return p.getPlayerId() == targetPlayerId;
		});

	if (target == players.end()) {
		return false;
	}

	player.increaseKnightsPlayed();
	return robber.stealResource(player, *target);
}

bool Server::doYearOfPlenty(PlayerState& player, Tile::Resource resource1, Tile::Resource resource2) {
	player.addResource(resource1, 1);
	player.addResource(resource2, 1);
	return true;
}

bool Server::doRoadBuilding(PlayerState& player, Edge& edge1, Edge& edge2) {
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

	return true;
}


bool Server::doMonopoly(PlayerState& player, Tile::Resource resource) {
	for (PlayerState& target : players) {
		if (player.getPlayerId() != target.getPlayerId()) {
			int amount = target.getResource(resource);
			target.removeResource(resource, amount);
			player.addResource(resource, amount);
		}
	}
	return true;
}

int doTrade();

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

	player.removeResource(Tile::Resource::LUMBER, 1);
	player.removeResource(Tile::Resource::BRICK, 1);

	player.useRoad();
	edge.placeRoad(player.getPlayerId());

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

	player.removeResource(Tile::Resource::LUMBER, 1);
	player.removeResource(Tile::Resource::BRICK, 1);
	player.removeResource(Tile::Resource::WOOL, 1);
	player.removeResource(Tile::Resource::GRAIN, 1);

	player.useSettlement();
	vertex.placeSettlement(player.getPlayerId());

	player.addVictoryPoints(1);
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
	if ((player.getResource(Tile::Resource::ORE) == 0) ||
		(player.getResource(Tile::Resource::WOOL) == 0) ||
		(player.getResource(Tile::Resource::GRAIN) == 0)) {
		return false; // can't afford it
		}

	player.removeResource(Tile::Resource::ORE, 1);
	player.removeResource(Tile::Resource::GRAIN, 1	);
	player.removeResource(Tile::Resource::WOOL, 1	);


	return true;
}

bool Server::doProductionPhase() {
	int rollOne = (rand() % 6) + 1;
	int rollTwo = (rand() % 6) + 1;
	int rollSum = rollOne+rollTwo;
	if (rollSum == 7) {
		// TODO: add robber logic here
		return true;
	}
	for (const Tile& tile: board.getTiles()) {
		if (tile.getNumber() == rollSum) {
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


std::string Server::ToString() const
{
	return "Server";
}

std::ostream &operator<<(std::ostream & _stream, const Server &server)
{
	_stream << server.ToString() << std::endl;
	return _stream;
}
