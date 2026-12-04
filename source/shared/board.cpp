#include <board.h>

#include <stdexcept>

Board::Board() {
    InitializeTiles();
    InitializeVertices();
    InitializeEdges();
    // use setter to assign robber tile
    setRobberTile(9);
}

void Board::InitializeTiles()
{
    const Tile::Biome biomes[] = {
        Tile::FOREST, Tile::PASTURE, Tile::FOREST,
        Tile::HILL, Tile::FIELD, Tile::PASTURE, Tile::MOUNTAIN,
        Tile::FOREST, Tile::MOUNTAIN, Tile::DESERT,
        Tile::HILL, Tile::FIELD,
        Tile::PASTURE, Tile::FIELD, Tile::MOUNTAIN, Tile::FOREST,
        Tile::HILL, Tile::PASTURE, Tile::FIELD
    };

    const int numbers[] = {
        5, 2, 6,
        3, 8, 10, 9,
        11, 4, -1, 12, 4,
        10, 6, 3, 8,
        4, 5, 9
    };
    // start with empty vector allocate room for the 19 tiles
    tiles.clear();
    tiles.reserve(19);

    for (int i = 0; i < 19; ++i) {
        tiles.emplace_back(numbers[i], biomes[i], i);
    }
}

void Board::InitializeVertices()
{
    // clear existing rows before vertices are created
    vertices.clear();
    vertices.resize(6);

    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < vertexRowLengths[row]; ++col) {
            vertices[row].emplace_back(std::make_unique<Vertex>(row, col));
        }
    }
}

void Board::InitializeEdges()
{
    edges.clear();
    edges.resize(11);

    for (int vertexRow = 0; vertexRow < 6; ++vertexRow) {
        const int edgeRow = vertexRow * 2;
        const int length = static_cast<int>(vertices[vertexRow].size());

        for (int col = 0; col < length - 1; ++col) {
            edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow, col + 1), edgeRow, col);
        }
    }
    //fixed edge initialization 
    for (int vertexRow = 0; vertexRow < 5; ++vertexRow) {
        const int edgeRow = vertexRow * 2 + 1;
        const int upperLength = static_cast<int>(vertices[vertexRow].size());
        // when it widens, upper columns 0,2,4 connec to lower columns 1,3,4
        if (vertexRow < 2) {
            for (int col = 0; col < upperLength; col += 2)
            {
                edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow + 1, col + 1), edgeRow, col);
            }
        }
        // connect matching even columns in the middle 
        else if (vertexRow == 2) {
            for (int col = 0; col < upperLength; col += 2)
            {
                edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow + 1, col), edgeRow, col);
            }
        }
        //when it narrows, upper columns 1,3,5 connect to lower 0,2,4
        else {
            for (int col = 1; col < upperLength; col +=2) {
                edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow + 1, col - 1), edgeRow, col);
            }
        }
    }
}

Vertex* Board::getVertex(int row, int col) const
{
    if (row < 0 || row >= static_cast<int>(vertices.size()))
        return nullptr;

    if (col < 0 || col >= static_cast<int>(vertices[row].size()))
        return nullptr;

    return vertices[row][col].get();
}

Edge* Board::getEdge(int row, int col) {
    if (row < 0 || row >= static_cast<int>(edges.size())) {
        return nullptr;
    }
    for (Edge& edge : edges[row]) {
        if (edge.getRow() == row && edge.getColumn() == col) {
            return &edge;
        }
    }
    return nullptr;
}

Tile* Board::getTile(int index)
{
    if (index < 0 || index >= static_cast<int>(tiles.size())) {
        return nullptr;
    }
    return &tiles[index];
}

Edge* Board::findEdge(const Vertex* vertex1, const Vertex* vertex2)
{
    if (vertex1 == nullptr || vertex2 == nullptr) {
        return nullptr;
    }

    for (auto& row : edges) {
        for (Edge& edge : row) {
            const bool forward = edge.getVertex1() == vertex1 && edge.getVertex2() == vertex2;
            const bool backward = edge.getVertex1() == vertex2 && edge.getVertex2() == vertex1;
            if (forward || backward) {
                return &edge;
            }
        }
    }
    return nullptr;
}

void Board::GetTileRowCol(int tileIndex, int& row, int& col)
{
    row = 0;
    col = tileIndex;

    while (row < 4 && col >= tileRowLengths[row]) {
        col -= tileRowLengths[row];
        ++row;
    }
}

void Board::GetTileAxial(int tileIndex, int& q, int& r)
{
    int row = 0;
    int col = 0;
    GetTileRowCol(tileIndex, row, col);

    q = tileRowStartQ[row] + col;
    r = row - 2;
}

int Board::setData(struct BoardData data)
{
	for(int i = 0; i< tiles.size(); ++i)
	{
		tiles.at(i).fromStruct(data.tiles[i]);
	}
	int index = 0;
	for(int i = 0; i< vertices.size(); ++i)
	{
		for(int j = 0; j< vertices.at(i).size(); ++j)
		{

			vertices.at(i).at(j)->fromStruct(data.verts[index]);
			index++;
		}
	}
	index = 0;
	for(int i = 0; i<edges.size(); ++i)
	{
		for(int j = 0; j<edges.at(i).size(); ++j)
		{
			edges.at(i).at(j).fromStruct(data.edges[index]);
			index++;
		}
	}

	return 0;
}
struct BoardData Board::getData()
{
	
	struct BoardData data;
	struct VertexData test;
	for(int i = 0; i< tiles.size(); ++i)
	{
		data.tiles[i] = tiles.at(i).toStruct();
	}
	int index = 0;
	for(int i = 0; i< vertices.size(); ++i)
	{
		for(int j = 0; j< vertices.at(i).size(); ++j)
		{

			data.verts[index] = vertices.at(i).at(j)->toStruct();
			index++;
		}
	}
	index = 0;
	for(int i = 0; i<edges.size(); ++i)
	{
		for(int j = 0; j<edges.at(i).size(); ++j)
		{
			data.edges[index] = edges.at(i).at(j).toStruct();
			index++;
		}
	}

	return data;
}
const std::vector<Tile>& Board::getTiles() const
{
    return tiles;
}

const std::vector<std::vector<std::unique_ptr<Vertex>>>&
Board::getVertices() const
{
    return vertices;
}

const std::vector<std::vector<Edge>>& Board::getEdges() const
{
    return edges;
}

std::string Board::ToString() const
{
    return "board";
}

std::ostream& operator<<(std::ostream& stream, const Board& board)
{
    stream << board.ToString() << '\n';
    return stream;
}

void Board::setRobberTile(int tileIndex) {
    if (tileIndex < 0 || tileIndex >= static_cast<int>(tiles.size())) {
        throw std::out_of_range("Invalid robber tile");
    }
    // clear previous robber position
    for (Tile& tile : tiles) {
        tile.setHasRobber(false);
    }
    robberTile = tileIndex;
    // set robber at specified tile
    tiles[tileIndex].setHasRobber(true);
}

int Board::getRobberTile() const{
    return robberTile;
}
// get vertices around a tile for resource production and robber
std::array<Vertex*, 6> Board::getTileVertices(int tileIndex) const {
    if (tileIndex < 0 || tileIndex >= static_cast<int>(tiles.size())) {
        throw std::out_of_range("Invalid tile id");
    }
    //match initialize tiles func
    int tileRow = 0;
    int tileColumn = 0;
    GetTileRowCol(tileIndex, tileRow, tileColumn);
    // each tile has thre vertices in upper and lower vertex row, 
    // offsets for top and bottom of the board
    const int upperStart = 2 * tileColumn + (tileRow > 2 ? 1 : 0);
    const int lowerStart = 2 * tileColumn + (tileRow < 2 ? 1 : 0);
    //returns corners in order
    return {{
        getVertex(tileRow, upperStart),
        getVertex(tileRow, upperStart + 1),
        getVertex(tileRow, upperStart + 2),
        getVertex(tileRow + 1, lowerStart + 2),
        getVertex(tileRow + 1, lowerStart + 1),
        getVertex(tileRow + 1, lowerStart)
    }};
}
