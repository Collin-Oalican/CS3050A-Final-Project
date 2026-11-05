#include <playerState.h>
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {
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

std::size_t PlayerState::resourceIndex(ResourceType type)
{
	switch(type)
	{
		case ResourceType::WOOD:
			return 0;
		case ResourceType::BRICK:
			return 1;
		case ResourceType::SHEEP:
			return 2;
		case ResourceType::WHEAT:
			return 3;
		case ResourceType::ORE:
			return 4;
		
	}
	throw std::invalid_argument("Invalid resource type");
}
PlayerState::PlayerState(int playerId)
{
	this->playerId = playerId;
	if (playerId < 0)
	{
		throw std::invalid_argument("Player ID can't be a negative number");
	}
}

// getters
int PlayerState::getPlayerId() const
{
	return this->playerId;
}

int PlayerState::getResource(ResourceType type) const
{
	return this->resources[resourceIndex(type)];
}

int PlayerState::getTotalResources() const
{
	int total = 0;
	for (int resource : this->resources)
	{
		total += resource;
	}
	return total;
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
	const std::size_t index = resourceIndex(type);
	if (amount < 0)
	{
		throw std::invalid_argument("Amount of resources to add must be non-negative");
	}
	if (amount > std::numeric_limits<int>::max() - getTotalResources())
	{
		throw std::overflow_error("Adding this amount of resources would cause an overflow");
	}
	this->resources[index] += amount;
}

void PlayerState::removeResource(ResourceType type, int amount)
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

void PlayerState::returnSettlement()
{
	if (remainingSettlements >= 5)
	{
		throw std::invalid_argument("Cannot return more settlements than the initial amount");
	}
	++this->remainingSettlements;
}

void PlayerState::addVictoryPoints(int points)
{
	if (points < 0)
	{
		throw std::invalid_argument("Points to add must be non-negative");
	}
	if (points > std::numeric_limits<int>::max() - this->victoryPoints)
	{
		throw std::overflow_error("Adding this amount of victory points would cause an overflow");
	}
	this->victoryPoints += points;
}

void PlayerState::addDevCard(const Card& card)
{
	validateCardType(card.getActionType());
	ownedDevCards.push_back({card, true});
	if (card.getActionType() == Card::Action::VICTORY_POINT)
	{
		addVictoryPoints(1);
	}
}

int PlayerState::getDevCardCount(Card::Action actionType) const
{
	validateCardType(actionType);
	return static_cast<int>(std::count_if(ownedDevCards.begin(), ownedDevCards.end(),
		[actionType](const OwnedDevCard& ownedCard) {
			return ownedCard.card.getActionType() == actionType;
		}));
}

bool PlayerState::canPlayDevCard(Card::Action actionType) const
{
	validateCardType(actionType);
	if (actionType == Card::Action::VICTORY_POINT || playedDevCard)
	{
		return false;
	}
	return std::any_of(ownedDevCards.begin(), ownedDevCards.end(),
		[actionType](const OwnedDevCard& ownedCard) {
			return ownedCard.card.getActionType() == actionType && !ownedCard.craftedThisTurn;
		});
}

bool PlayerState::playDevCard(Card::Action actionType)
{
	if (!canPlayDevCard(actionType))
	{
		return false;
	}
	const auto found = std::find_if(ownedDevCards.begin(), ownedDevCards.end(),
		[actionType](const OwnedDevCard& ownedCard) {
			return ownedCard.card.getActionType() == actionType && !ownedCard.craftedThisTurn;
		});
	ownedDevCards.erase(found);
	playedDevCard = true;
	return true;
}

void PlayerState::startTurn()
{
	playedDevCard = false;
	for (OwnedDevCard& ownedCard : ownedDevCards)
	{
		ownedCard.craftedThisTurn = false;
	}
}