#include "vertex.h" 

Vertex::Vertex(int row, int node)
{
    this->row = row;
    this->node = node;
}

int Vertex::getRow() const
{
    return this->row;
}

int Vertex::getNode() const
{
    return this->node;
}

int Vertex::getOwnerId() const
{
    return this->ownerId;
}

BuildingType Vertex::getBuildingType() const
{
    return this->building;
}

bool Vertex::isOccupied() const
{
    return building != BuildingType::NONE;
}

void Vertex::placeSettlement(int playerId)
{
    if (isOccupied() && playerId >= 0) {
        ownerId = playerId;
        building = BuildingType::SETTLEMENT;
    }
}

void Vertex::upgradeToCity()
{
    if (building == BuildingType::SETTLEMENT) {
        building = BuildingType::CITY;
    }
}