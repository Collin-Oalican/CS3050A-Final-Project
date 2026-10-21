#ifndef EDGE_H
#define EDGE_H 1
#include <iostream>
#include "vertex.h"

class Edge
{
    private:
        // represents the two vertices that the edge connects
        Vertex* vertex1;
        Vertex* vertex2;
        bool ownerId = -1;
    public:
        // constructs edge with the two vertices it connects and no owner
        Edge(Vertex* vertex1, Vertex* vertex2);
        // getters
        Vertex* getVertex1() const;
        Vertex* getVertex2() const;
        int getOwnerId() const;
        // checks if a player has a road
        bool isOccupied() const;
        // places road if the edge is unoccupied and the playerId is valid
        void placeRoad(int playerId);
};

#endif