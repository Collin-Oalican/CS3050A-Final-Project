#include <edge.h>

Edge::Edge(Vertex* vertex1, Vertex* vertex2, int row, int column)
{
    this->vertex1 = vertex1;
    this->vertex2 = vertex2;
	this->row = row;
	this->column = column;
}

Vertex* Edge::getVertex1() const
{
    return this->vertex1;
}

Vertex* Edge::getVertex2() const
{
    return this->vertex2;
}

int Edge::getColumn() const
{
    return this->column;
}

int Edge::getRow() const
{
    return this->row;
}

int Edge::getOwnerId() const
{
    return this->ownerId;
}

bool Edge::isOccupied() const
{
    return ownerId != -1;
}

struct EdgeData Edge::toStruct() const
{
	struct EdgeData data;
	data.ownerId = (uint8_t)ownerId;
	return data;
}
void Edge::placeRoad(int playerId)
{
    if (!isOccupied() && playerId >= 0) {
        ownerId = playerId;
    }
}


int Edge::fromStruct(struct EdgeData data)
{
	ownerId = data.ownerId == 0xff? -1: data.ownerId;
	return 0;
}
