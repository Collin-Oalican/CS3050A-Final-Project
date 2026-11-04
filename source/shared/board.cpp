#include <board.h>

#include <stdexcept>

Board::Board()
{
    InitializeTiles();
    InitializeVertices();
    InitializeEdges();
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

    for (int i = 0; i < 19; ++i) {
        tiles.emplace_back(numbers[i], biomes[i]);
    }
}

void Board::InitializeVertices()
{
    const int rowLengths[] = {7, 9, 11, 11, 9, 7};

    vertices.resize(6);

    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < rowLengths[row]; ++col) {
            vertices[row].push_back(
                std::make_unique<Vertex>(row, col)
            );
        }
    }
}

Vertex* Board::GetVertex(int row, int col) const
{
    if (row < 0 || row >= static_cast<int>(vertices.size()))
        return nullptr;

    if (col < 0 || col >= static_cast<int>(vertices[row].size()))
        return nullptr;

    return vertices[row][col].get();
}

void Board::InitializeEdges()
{
    edges.resize(11);

    // even rows (zigzag horizontal eges)
    for (int vertexRow = 0; vertexRow < 6; ++vertexRow) {
        int edgeRow = vertexRow * 2;

        for (int col = 0;
             col + 1 < static_cast<int>(vertices[vertexRow].size());
             ++col) {
            edges[edgeRow].emplace_back(
                GetVertex(vertexRow, col),
                GetVertex(vertexRow, col + 1)
            );
        }
    }

    // odd rows (vertical edges)
    for (int vertexRow = 0; vertexRow < 5; ++vertexRow) {
        int edgeRow = vertexRow * 2 + 1;

        int upperLength =
            static_cast<int>(vertices[vertexRow].size());
        int lowerLength =
            static_cast<int>(vertices[vertexRow + 1].size());

        for (int col = 0; col < upperLength; ++col) {
            int lowerCol = col;

            if (lowerCol >= 0 && lowerCol < lowerLength) {
                edges[edgeRow].emplace_back(
                    GetVertex(vertexRow, col),
                    GetVertex(vertexRow + 1, lowerCol)
                );
            }

            lowerCol = col + 1;

            if (lowerCol >= 0 && lowerCol < lowerLength) {
                edges[edgeRow].emplace_back(
                    GetVertex(vertexRow, col),
                    GetVertex(vertexRow + 1, lowerCol)
                );
            }
        }
    }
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
