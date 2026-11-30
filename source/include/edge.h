#ifndef EDGE_H
#define EDGE_H 1
#include <iostream>
#include "vertex.h"


#pragma pack(push, 1)
struct EdgeData
{
	//edge doesn't change its vertexes so we don't need to send it
	uint8_t ownerId;
};
#pragma pack(pop)

class Edge
{
    private:
        // represents the two vertices that the edge connects
        Vertex* vertex1;
        Vertex* vertex2;
		int column = -1;
		int row = -1;
        int ownerId = -1;
    public:
        // constructs edge with the two vertices it connects and no owner
        Edge(Vertex* vertex1, Vertex* vertex2, int row = -1, int column = -1);
        // getters
        Vertex* getVertex1() const;
        Vertex* getVertex2() const;
        int getRow() const;
        int getColumn() const;
        int getOwnerId() const;
        // checks if a player has a road
        bool isOccupied() const;
        struct EdgeData toStruct() const;
        // places road if the edge is unoccupied and the playerId is valid
        void placeRoad(int playerId);
        int fromStruct(struct EdgeData);
};

#endif
