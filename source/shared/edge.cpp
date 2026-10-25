#include "Edge.h"

Edge::Edge(Vertex* vertex1, Vertex* vertex2)
{
    this->vertex1 = vertex1;
    this->vertex2 = vertex2;
}

Vertex* Edge::getVertex1() const
{
    return this->vertex1;
}

Vertex* Edge::getVertex2() const
{
    return this->vertex2;
}

int Edge::getOwnerId() const
{
    return this->ownerId;
}

bool Edge::isOccupied() const
{
    return ownerId != -1;
}

void Edge::placeRoad(int playerId)
{
    if (!isOccupied() && playerId >= 0) {
        ownerId = playerId;
    }
}
