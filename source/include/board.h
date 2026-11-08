#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <array>

#include "tile.h"
#include "vertex.h"
#include "edge.h"

class Board
{
private:
	std::vector<Tile> tiles;
	std::vector<std::vector<std::unique_ptr<Vertex>>> vertices;
	std::vector<std::vector<Edge>> edges;

	int robberTile;

	void InitializeTiles();
	void InitializeVertices();
	void InitializeEdges();

public:
	Board();

	std::string ToString() const;

	const std::vector<Tile>& getTiles() const;
	const std::vector<std::vector<std::unique_ptr<Vertex>>>&
		getVertices() const;
	const std::vector<std::vector<Edge>>& getEdges() const;

	Vertex* getVertex(int row, int col) const;
	Edge* getEdge(int row, int col);

	friend std::ostream& operator<<(
		std::ostream& stream,
		const Board& board
	);

	void setRobberTile(int tileIndex);
	int getRobberTile() const;

	std::array<Vertex*, 6> getTileVertices(int tileIndex) const;
};

#endif
