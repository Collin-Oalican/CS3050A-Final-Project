#ifndef PLAYER_STATE_H
#define PLAYER_STATE_H 1
#include <iostream>
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>
#include <card.h>
#include <tile.h>

enum class ResourceType
{
	WOOD,
	BRICK,
	SHEEP,
	WHEAT,
	ORE
};

#pragma pack(push, 1)
struct PlayerStateData
{
	uint8_t playerId;
	uint8_t wood;
	uint8_t brick;
	uint8_t wheat;
	uint8_t sheep;
	uint8_t ore;
	uint8_t remainingRoads = 15;
	uint8_t remainingSettlements = 5;
	uint8_t remainingCities = 4;
	uint8_t victoryPoints = 0;
	uint8_t knightCount = 0;
	uint8_t roadBuildingCount = 0;
	uint8_t yearOfPlentyCount = 0;
	uint8_t monopolyCount = 0;
	uint8_t victoryCardCount = 0;
	uint8_t nameLen;
	char playerName[256]; //up to 255
};
#pragma pack(pop)

class PlayerState
{
	private:
		struct OwnedDevCard
		{
			Card card;
			// checks if card was crafted this turn to check if it can be used
			bool craftedThisTurn;
		};
		int playerId;
		std::string playerName;
		// resources owned by player
		std::array<int, 5> resources = {100, 100, 100, 100, 100}; // TODO: lots of resources for testing, revert this later! - Collin O
		// number of pieces
		int remainingRoads = 15;
		int remainingSettlements = 5;
		int remainingCities = 4;
		// tracks players placement
		int victoryPoints = 0;
		// tracks amount of knight cards played for biggest army
		int knightsPlayed = 0;
		// creates dev card hand
		std::vector<OwnedDevCard> ownedDevCards;
		// checks if dev card was played this turn
		bool playedDevCard = false;
		static std::size_t resourceIndex(Tile::Resource type);
	public:
		PlayerState();
		PlayerState(int playerId);
		
		// getters
		int getPlayerId() const;
		std::string getPlayerName() const;
		int getResource(Tile::Resource type) const;
		int getTotalResources() const;
		int getRemainingRoads() const;
		int getRemainingSettlements() const;
		int getRemainingCities() const;
		int getVictoryPoints() const;
		struct PlayerStateData getPacket() const;

		// setters
		std::string setPlayerName(std::string name);
		int setData(struct PlayerStateData data);
		int getKnightsPlayed() const;

		// function for adding a played knight
		void increaseKnightsPlayed();
		// functions for managing resources
		void addResource(Tile::Resource type, int amount);
		void removeResource(Tile::Resource type, int amount);
		// functions for building
		void useRoad();
		void useSettlement();
		void useCity();
		void returnSettlement();
		// function for gaining points
		void addVictoryPoints(int points);
		// dev card functions
		void addDevCard(const Card& card);
		int getDevCardCount(Card::Action actionType) const;
		bool canPlayDevCard(Card::Action actionType) const;
		bool playDevCard(Card::Action actionType);
		// called at start of player turn
		void startTurn();


};
#endif
