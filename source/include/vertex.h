#ifndef VERTEX_H
#define VERTEX_H 1
#include <iostream>
#include <vector>
#include "edge.h"

// enum for the type of building on a vertex
enum class BuildingType
{
    NONE,
    SETTLEMENT,
    CITY
};

// represents a vertex on the board between three tiles, where a player 
// can place a settlement or upgrade to a city
class Vertex
{
    private:
        // position
        int row;
        int column;
        // -1 means unoccupied by a player 
        int ownerId = -1;
        BuildingType building = BuildingType::NONE;
    
    public: 
    // constructs a vertex at a given position with no owner or building
    Vertex(int row, int column);
    // checks if a player has a building
    bool isOccupied() const;
    // places a settlement for a player if the vertex is empty
    void placeSettlement(int playerId);
    // upgrades a settlement to a city 
    void upgradeToCity();
    // getters
    int getRow() const;
    int getColumn() const;
    int getOwnerId() const;
    BuildingType getBuildingType() const;
};

#endif