#include <board.h>

#include <algorithm>
#include <random>
#include <stdexcept>

Board::Board() {
    InitializeVertices();
    InitializeEdges();
    InitializeTiles();
}

void Board::InitializeTiles()
{
    /*** 
    const Tile::Biome biomes[] = {
        Tile::FOREST, Tile::PASTURE, Tile::FOREST,
        Tile::HILL, Tile::FIELD, Tile::PASTURE, Tile::MOUNTAIN,
        Tile::FOREST, Tile::MOUNTAIN, Tile::DESERT,
        Tile::HILL, Tile::FIELD,
        Tile::PASTURE, Tile::FIELD, Tile::MOUNTAIN, Tile::FOREST,
        Tile::HILL, Tile::PASTURE, Tile::FIELD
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
    */
   // 4 forest, pastures, and fields, 3 hills and mountains, and 1 desert
    std::vector<Tile::Biome> biomes = {
        Tile::FOREST, Tile::FOREST, Tile::FOREST, Tile::FOREST,
        Tile::PASTURE, Tile::PASTURE, Tile::PASTURE, Tile::PASTURE,
        Tile::FIELD, Tile::FIELD, Tile::FIELD, Tile::FIELD,

        Tile::HILL, Tile::HILL, Tile::HILL,
        Tile::MOUNTAIN, Tile::MOUNTAIN, Tile::MOUNTAIN,

        Tile::DESERT
    };
    // number tokens
    std::vector<int> numberTokens = {
        2, 3, 3, 4, 4, 5, 5, 6, 6, 8, 8, 9, 9, 10, 10, 11, 11, 12
    };

    // random num gen
    std::mt19937 generator(std::random_device{}());
    // randomizes the positions of the biomes
    std::shuffle(biomes.begin(), biomes.end(), generator);
    // start with empty vector allocate room for the 19 tiles
    tiles.clear();
    tiles.reserve(19);

    int desertIndex = -1;

    // create randomized biome tiles 
    for (int i = 0; i < 19; i++) {
        tiles.emplace_back(-1, biomes[i], i);

        if (biomes[i] == Tile::DESERT) {
            desertIndex = i;
        }
    }

    // shuffles number tokens until the placeemnt is valid
    do {
        std::shuffle(numberTokens.begin(), numberTokens.end(), generator);
        int numberTokenIndex=0;
        // gives each tile a number token except desert
        for (Tile& tile : tiles) {
            if (tile.getBiome() == Tile::DESERT) {
                tile.setNumber(-1); 
            } else {
                tile.setNumber(numberTokens[numberTokenIndex]);
                numberTokenIndex++;
            }
        }
    // checks numbers are placed in valid spots 
    } while (!validNumberPlacement());
    // place robber on desert tile (index of -1)
    setRobberTile(desertIndex);
}

void Board::InitializeVertices()
{
    const int rowLengths[] = {7, 9, 11, 11, 9, 7};
    // clear existing rows before vertices are created
    vertices.clear();
    vertices.resize(6);

    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < rowLengths[row]; ++col) {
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
            edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow, col + 1));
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
                edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow + 1, col + 1));
            }
        }
        // connect matching even columns in the middle 
        else if (vertexRow == 2) {
            for (int col = 0; col < upperLength; col += 2)
            {
                edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow + 1, col));
            }
        }
        //when it narrows, upper columns 1,3,5 connect to lower 0,2,4
        else {
            for (int col = 1; col < upperLength; col +=2) {
                edges[edgeRow].emplace_back(getVertex(vertexRow, col), getVertex(vertexRow + 1, col - 1));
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
    if (col < 0 || col >= static_cast<int>(edges[row].size())) {
        return nullptr;
    }
    return &edges[row][col];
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
    const int tileRowLengths[] = {3, 4, 5, 4, 3};
    int tileRow = 0;
    int tileColumn = tileIndex;
    // convert tile index into tile row and col
    while (tileColumn >= tileRowLengths[tileRow]) {
        tileColumn -= tileRowLengths[tileRow];
        ++tileRow;
    }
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

// checks if two tiles share two vertices, which means they are adjacent
bool Board::areTilesAdjacent(int tile1, int tile2) const {
    // error prevention 
    if (tile1 == tile2) {
        return false;
    }
    // uses gTV function to get all 6 of each tiles vertices
    std::array<Vertex*, 6> vertices1 = getTileVertices(tile1);
    std::array<Vertex*, 6> vertices2 = getTileVertices(tile2);
    // iterates through vertices to see if any are shared
    int sharedVertices = 0;
    for (Vertex* v1 : vertices1) {
        for (Vertex* v2 : vertices2) {
            if (v1 != nullptr && v1 == v2) {
                sharedVertices++;
            }
        }
    }
    return sharedVertices == 2;
}

// checks that 6s and 8s (most rolled nums) arent placed on adjacent tiles
bool Board::validNumberPlacement() const {
    for (int i = 0; i < tiles.size(); i++) {
        int number1 = tiles[i].getNumber();

        if (number1 != 6 && number1 != 8) {
            continue;
        }
        for (int j = i + 1; j < tiles.size(); j++) {
            int number2 = tiles[j].getNumber();
            
            if (number2 == 6 || number2 == 8) {
                if (areTilesAdjacent(i, j)) {
                    return false;
                }
            }
        }
    }
    
    return true;
}