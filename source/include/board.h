#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "Tile.h"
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

	void setRobberTile(int tileIndex);
	int getRobberTile() const;


	std::string ToString() const;

	const std::vector<Tile>& getTiles() const;
	const std::vector<std::vector<std::unique_ptr<Vertex>>>&
		getVertices() const;
	const std::vector<std::vector<Edge>>& getEdges() const;

	Vertex* GetVertex(int row, int col) const;

	friend std::ostream& operator<<(
		std::ostream& stream,
		const Board& board
	);
};

#endif