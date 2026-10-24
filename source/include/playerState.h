#ifndef PLAYER_STATE_H
#define PLAYER_STATE_H 1
#include <iostream>
#include <array>

enum class ResourceType
{
	WOOD,
	BRICK,
	SHEEP,
	WHEAT,
	ORE
};

class PlayerState
{
	private:
		int playerId;
		// resources owned by player
		std::array<int, 5> resources = {0, 0 , 0, 0, 0};
		// number of pieces
		int remainingRoads = 15;
		int remainingSettlements = 5;
		int remainingCities = 4;
		// tracks players placement
		int victoryPoints = 0;
	public:
		PlayerState(int playerId);
		
		// getters
		int getPlayerId() const;
		int getResource(ResourceType type) const;
		int getRemainingRoads() const;
		int getRemainingSettlements() const;
		int getRemainingCities() const;
		int getVictoryPoints() const;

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
