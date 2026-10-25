#include "vertex.h" 

Vertex::Vertex(int row, int column)
{
    this->row = row;
    this->column = column;
}

int Vertex::getRow() const
{
    return this->row;
}

int Vertex::getColumn() const
{
    return this->column;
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
    if (!isOccupied() && playerId >= 0) {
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