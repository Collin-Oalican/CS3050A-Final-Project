#include <playerState.h>

PlayerState::PlayerState(int playerId)
{
	this->playerId = playerId;
}

// getters
int PlayerState::getPlayerId() const
{
	return this->playerId;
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



