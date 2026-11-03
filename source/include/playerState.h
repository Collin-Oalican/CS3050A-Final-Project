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
	unsigned char playerId;
	unsigned char charwood;
	unsigned char brick;
	unsigned char wheat;
	unsigned char sheep;
	unsigned char ore;
	unsigned char remainingRoads = 15;
	unsigned char remainingSettlements = 5;
	unsigned char remainingCities = 4;
	unsigned char victoryPoints = 0;
	unsigned char nameLen;
	char playerName[255]; //up to 255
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
		int setPacket(struct PlayerStateData);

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
