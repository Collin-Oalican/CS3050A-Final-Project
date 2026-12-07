#include <playerState.h>
#include <algorithm>
#include <stdexcept>

PlayerState::PlayerState()
{
}
namespace {
	// checks that an action matches a dev card
	void validateCardType(Card::Action actionType)
	{
		switch(actionType)
		{
			case Card::Action::KNIGHT:
			case Card::Action::ROAD_BUILDING:
			case Card::Action::YEAR_OF_PLENTY:
			case Card::Action::MONOPOLY:
			case Card::Action::VICTORY_POINT:
				return;
		}
		throw std::invalid_argument("Invalid card type");
	}
}

// converts resource type into its position in resources array
std::size_t PlayerState::resourceIndex(Tile::Resource type)
{
	switch(type)
	{
		case Tile::Resource::LUMBER:
			return 0;
		case Tile::Resource::WOOL:
			return 1;
		case Tile::Resource::GRAIN:
			return 2;
		case Tile::Resource::BRICK:
			return 3;
		case Tile::Resource::ORE:
			return 4;
		
	}
	throw std::invalid_argument("Invalid resource type");
}

// construct player with unique id 
PlayerState::PlayerState(int playerId)
{
	this->playerId = playerId;
	if (playerId < 0)
	{
		throw std::invalid_argument("Player ID can't be a negative number");
	}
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
	packet.knightCount = (uint8_t)getDevCardCount(Card::Action::KNIGHT);
	packet.roadBuildingCount = (uint8_t)getDevCardCount(Card::Action::ROAD_BUILDING);
	packet.yearOfPlentyCount = (uint8_t)getDevCardCount(Card::Action::YEAR_OF_PLENTY);
	packet.monopolyCount = (uint8_t)getDevCardCount(Card::Action::MONOPOLY);
	packet.victoryCardCount = (uint8_t)getDevCardCount(Card::Action::VICTORY_POINT);
	return packet;
}
int PlayerState::getResource(Tile::Resource type) const
{
	return this->resources[resourceIndex(type)];
}
// adds all resource card types together 
// doesnt include dev cards
int PlayerState::getTotalResources() const
{
	int total = 0;
	for (int resource : this->resources)
	{
		total += resource;
	}
	return total;
}
// functions for unused building pieces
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
	playerId = (int)packet.playerId;
	playerName = packet.playerName;

	resources.at(static_cast<int>(ResourceType::WOOD)) = (int)packet.wood;
	resources.at(static_cast<int>(ResourceType::BRICK)) = (int)packet.brick;
	resources.at(static_cast<int>(ResourceType::WHEAT)) = (int)packet.wheat;
	resources.at(static_cast<int>(ResourceType::SHEEP)) = (int)packet.sheep;
	resources.at(static_cast<int>(ResourceType::ORE)) = (int)packet.ore;
	remainingRoads = (int)packet.remainingRoads;
	remainingSettlements = (int)packet.remainingSettlements;
	remainingCities = (int)packet.remainingCities;
	victoryPoints = (int)packet.victoryPoints;

	// the packet only carries counts, so rebuild the client-side hand from them
	ownedDevCards.clear();
	const Card::Action cardTypes[] = {
		Card::Action::KNIGHT,
		Card::Action::ROAD_BUILDING,
		Card::Action::YEAR_OF_PLENTY,
		Card::Action::MONOPOLY,
		Card::Action::VICTORY_POINT
	};
	const uint8_t cardCounts[] = {
		packet.knightCount,
		packet.roadBuildingCount,
		packet.yearOfPlentyCount,
		packet.monopolyCount,
		packet.victoryCardCount
	};
	for (size_t i = 0; i < 5; ++i)
	{
		for (uint8_t j = 0; j < cardCounts[i]; ++j)
		{
			ownedDevCards.push_back({Card(cardTypes[i]), false});
		}
	}
	return 0;
}
std::string PlayerState::setPlayerName(std::string name)
{
	this->playerName = name;
	return this->playerName;
}
int PlayerState::getKnightsPlayed() const
{
	return this->knightsPlayed;
}

// enumerate knightd played
void PlayerState::increaseKnightsPlayed()
{
	knightsPlayed++;
}
// add resources after checking the type, amount, and limit
void PlayerState::addResource(Tile::Resource type, int amount)
{
	const std::size_t index = resourceIndex(type);
	if (amount < 0)
	{
		throw std::invalid_argument("Amount of resources to add must be non-negative");
	}
	this->resources[index] += amount;
}

// removes a resource, stops count from becoming negative
void PlayerState::removeResource(Tile::Resource type, int amount)
{
	const std::size_t index = resourceIndex(type);
	if (amount < 0)
	{
		throw std::invalid_argument("Amount of resources to remove must be non-negative");
	}
	if (amount > this->resources[index])
	{
		throw std::invalid_argument("Not enough resources to remove");
	}
	this->resources[index] -= amount;
}

// functions for using building pieces
void PlayerState::useRoad()
{
	if (remainingRoads <= 0)
	{
		throw std::invalid_argument("No remaining roads to use");
	}
	--this->remainingRoads;
}
void PlayerState::useSettlement()
{
	if (remainingSettlements <= 0)
	{
		throw std::invalid_argument("No remaining settlements to use");
	}
	--this->remainingSettlements;
}
void PlayerState::useCity()
{
	if (remainingCities <= 0)
	{
		throw std::invalid_argument("No remaining cities to use");
	}
	--this->remainingCities;
}

// used for when a settlement is upgraded to a city
// gives back settlement piece
void PlayerState::returnSettlement()
{
	if (remainingSettlements >= 5)
	{
		throw std::invalid_argument("Cannot return more settlements than the initial amount");
	}
	++this->remainingSettlements;
}
// increase victory points
void PlayerState::addVictoryPoints(int points)
{
	if (points < 0)
	{
		throw std::invalid_argument("Points to add must be non-negative");
	}
	this->victoryPoints += points;
}

// give player a dev card
void PlayerState::addDevCard(const Card& card)
{
	// initialize dev card with the card itself and if made this turn
	// cards crafted can't be used the same turn
	validateCardType(card.getActionType());
	ownedDevCards.push_back({card, true});
	if (card.getActionType() == Card::Action::VICTORY_POINT)
	{
		addVictoryPoints(1);
	}
}

// adds up owned cards of a specific type
int PlayerState::getDevCardCount(Card::Action actionType) const
{
	validateCardType(actionType);
	return static_cast<int>(std::count_if(ownedDevCards.begin(), ownedDevCards.end(),
		[actionType](const OwnedDevCard& ownedCard) {
			return ownedCard.card.getActionType() == actionType;
		}));
}

// checks card ownership and same turn card restrictions
// only one can be played per turn
bool PlayerState::canPlayDevCard(Card::Action actionType) const
{
	validateCardType(actionType);
	// vp cards auto counted when crafted
	if (actionType == Card::Action::VICTORY_POINT || playedDevCard)
	{
		return false;
	}
	//returns true if one card is the requested type and not recieved same turn
	return std::any_of(ownedDevCards.begin(), ownedDevCards.end(),
		[actionType](const OwnedDevCard& ownedCard) {
			return ownedCard.card.getActionType() == actionType && !ownedCard.craftedThisTurn;
		});
}

// uses a eligible dev card
// doesn't perform cards affect, so call must validate that before using
bool PlayerState::playDevCard(Card::Action actionType)
{
	if (!canPlayDevCard(actionType))
	{
		return false;
	}
	// locates first eligible card
	const auto found = std::find_if(ownedDevCards.begin(), ownedDevCards.end(),
		[actionType](const OwnedDevCard& ownedCard) {
			return ownedCard.card.getActionType() == actionType && !ownedCard.craftedThisTurn;
		});

	ownedDevCards.erase(found);
	// can't play another dev card this turn
	playedDevCard = true;
	return true;
}

// allows player to play dev cards crafted in previous turns
void PlayerState::startTurn()
{
	playedDevCard = false;
	for (OwnedDevCard& ownedCard : ownedDevCards)
	{
		ownedCard.craftedThisTurn = false;
	}
}
