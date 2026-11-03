#ifndef PLAYER_STATE_H
#define PLAYER_STATE_H 1
#include <iostream>
#include <array>
#include <cstdint>
#include <cstring>

enum class ResourceType
{
	WOOD,
	BRICK,
	SHEEP,
	WHEAT,
	ORE
};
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
	uint8_t nameLen;
	char playerName[256]; //up to 255
}__attribute__((packed));

class PlayerState
{
	private:
		int playerId;
		std::string playerName;
		// resources owned by player
		std::array<int, 5> resources = {0, 0 , 0, 0, 0};
		// number of pieces
		int remainingRoads = 15;
		int remainingSettlements = 5;
		int remainingCities = 4;
		// tracks players placement
		int victoryPoints = 0;
	public:
		PlayerState();
		PlayerState(int playerId);
		
		// getters
		int getPlayerId() const;
		std::string getPlayerName() const;
		int getResource(ResourceType type) const;
		int getRemainingRoads() const;
		int getRemainingSettlements() const;
		int getRemainingCities() const;
		int getVictoryPoints() const;
		struct PlayerStateData getPacket() const;

		// setters
		std::string setPlayerName(std::string name);
		int setData(struct PlayerStateData data);

		// functions for managing resources
		void addResource(ResourceType type, int amount);
		void removeResource(ResourceType type, int amount);
		// functions for building
		void useRoad();
		void useSettlement();
		void useCity();
		void returnSettlement();
		// function for gaining points
		void addVictoryPoints(int points);

};
#endif
