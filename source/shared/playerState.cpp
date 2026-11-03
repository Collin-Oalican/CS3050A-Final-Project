#include <playerState.h>

PlayerState::PlayerState()
{
}
PlayerState::PlayerState(int playerId)
{
	this->playerId = playerId;
}

// getters
std::string PlayerState::getPlayerName() const
{
	return this->playerName;
}
int PlayerState::getPlayerId() const
{
	return this->playerId;
}


struct PlayerStateData PlayerState::getPacket() const
{
	struct PlayerStateData packet;
	std::memset(&packet,0,sizeof(struct PlayerStateData));
	packet.playerId = (uint8_t)playerId;
	packet.nameLen = (uint8_t)std::min(255,(int)playerName.size());
	std::memcpy(&packet.playerName,playerName.c_str(),packet.nameLen);
	packet.playerName[packet.nameLen] = 0;
	packet.wood =resources.at(static_cast<int>(ResourceType::WOOD));
	packet.brick =resources.at(static_cast<int>(ResourceType::BRICK));
	packet.sheep =resources.at(static_cast<int>(ResourceType::SHEEP));
	packet.wheat =resources.at(static_cast<int>(ResourceType::WHEAT));
	packet.ore =resources.at(static_cast<int>(ResourceType::ORE));
	packet.remainingRoads = remainingRoads;
	packet.remainingSettlements = remainingSettlements;
	packet.remainingCities = remainingCities;
	packet.victoryPoints = victoryPoints;
	return packet;
}
int PlayerState::getResource(ResourceType type) const
{
	return this->resources[static_cast<int>(type)];
}

int PlayerState::getRemainingRoads() const
{
	return this->remainingRoads;
}

int PlayerState::getRemainingSettlements() const
{
	return this->remainingSettlements;
}

int PlayerState::getRemainingCities() const
{
	return this->remainingCities;
}

int PlayerState::getVictoryPoints() const
{
	return this->victoryPoints;
}

int PlayerState::setData(struct PlayerStateData packet)
{
	playerId = packet.playerId;
	playerName = packet.playerName;

	resources.at(static_cast<int>(ResourceType::WOOD)) = packet.wood;
	resources.at(static_cast<int>(ResourceType::BRICK)) = packet.brick;
	resources.at(static_cast<int>(ResourceType::WHEAT)) = packet.wheat;
	resources.at(static_cast<int>(ResourceType::SHEEP)) = packet.sheep;
	resources.at(static_cast<int>(ResourceType::ORE)) = packet.ore;
	remainingRoads = packet.remainingRoads;
	remainingSettlements = packet.remainingSettlements;
	remainingCities = packet.remainingCities;
	victoryPoints = packet.victoryPoints;
	return 0;
}
std::string PlayerState::setPlayerName(std::string name)
{
	this->playerName = name;
	return this->playerName;
}
void PlayerState::addResource(ResourceType type, int amount)
{
	this->resources[static_cast<int>(type)] += amount;
}	

void PlayerState::removeResource(ResourceType type, int amount)
{
	this->resources[static_cast<int>(type)] -= amount;
}

void PlayerState::useRoad()
{
	this->remainingRoads--;
}

void PlayerState::useSettlement()
{
	this->remainingSettlements--;
}

void PlayerState::useCity()
{
	this->remainingCities--;
}

void PlayerState::returnSettlement()
{
	this->remainingSettlements++;
}

void PlayerState::addVictoryPoints(int points)
{
	this->victoryPoints += points;
}



