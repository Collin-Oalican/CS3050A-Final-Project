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

struct VertexData Vertex::toStruct() const
{
	struct VertexData data;
	data.row = (uint8_t)row;
	data.column = (uint8_t)column;
	data.ownerId = (uint8_t)ownerId;
	data.type = (uint8_t)building;
	return data;
}
int Vertex::fromStruct(struct VertexData data)
{
	row = (int)data.row;
	column = (int)data.column;
	//remap 255 to -1 without mapping all negatives of 8bit
	ownerId = data.ownerId == 0xff? -1: data.ownerId;
	building = (BuildingType)data.type;

	return 0;
}
