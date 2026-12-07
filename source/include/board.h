#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <array>
#include <algorithm>
#include <random> 

#include "tile.h"
#include "vertex.h"
#include "edge.h"

#pragma pack(push, 1)
struct BoardData{
	//19 tile tuples
	struct TileData tiles[19];
	//vert
	//7,9,11,11,9,7 = 54
	struct VertexData verts[54];
	//edges
	struct EdgeData edges[131];
	uint8_t vps[4];
};
#pragma pack(pop)

class Board
{
public:
	static constexpr int tileRowLengths[5] = { 3, 4, 5, 4, 3 };
	static constexpr int tileRowStartQ[5] = { 0, -1, -2, -2, -2 };
	static constexpr int vertexRowLengths[6] = { 7, 9, 11, 11, 9, 7 };

private:
	std::vector<Tile> tiles;
	std::vector<std::vector<std::unique_ptr<Vertex>>> vertices;
	std::vector<std::vector<Edge>> edges;
	std::array<int,4> victoryPoints;

	int robberTile;

	void InitializeTiles();
	void InitializeVertices();
	void InitializeEdges();
	
	// use for resource distribution
	bool areTilesAdjacent(int tile1, int tile2) const;
	bool validNumberPlacement() const;

public:
	Board();

	std::string ToString() const;

	const std::vector<Tile>& getTiles() const;
	const std::vector<std::vector<std::unique_ptr<Vertex>>>&
		getVertices() const;
	const std::vector<std::vector<Edge>>& getEdges() const;

	int setData(struct BoardData data);
	struct BoardData getData(int vps[4]);
	std::array<int,4> getVictoryPoints();

	Vertex* getVertex(int row, int col) const;
	Edge* getEdge(int row, int col);
	Tile* getTile(int index);
	Edge* findEdge(const Vertex* vertex1, const Vertex* vertex2);

	static void GetTileRowCol(int tileIndex, int& row, int& col);
	static void GetTileAxial(int tileIndex, int& q, int& r);

	friend std::ostream& operator<<(
		std::ostream& stream,
		const Board& board
	);

	void setRobberTile(int tileIndex);
	int getRobberTile() const;

	std::array<Vertex*, 6> getTileVertices(int tileIndex) const;
};

#endif
