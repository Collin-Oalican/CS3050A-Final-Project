#include "hexBoard.h"

#include "structureWidget.h"
#include "textBox.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>

namespace
{
constexpr float sqrt3Over2 = 0.866025403784f;
constexpr int gridMargin = 8;
constexpr float vertexTolerance = 8.0f;
constexpr float edgeTolerance = 4.0f;

const glm::vec4 gridColor = { 0.0f, 0.0f, 0.0f, 1.0f };

constexpr int cornerOffsets[][2] = { { 0, -2 }, { 1, -1 }, { 1, 1 }, { 0, 2 }, { -1, 1 }, { -1, -1 } };

float PointSegmentDistance(const glm::vec2& point, const glm::vec2& a, const glm::vec2& b)
{
    const glm::vec2 ab = b - a;
    const float lengthSquared = glm::dot(ab, ab);
    if (lengthSquared <= 0.0f)
        return glm::distance(point, a);

    const float t = glm::clamp(glm::dot(point - a, ab) / lengthSquared, 0.0f, 1.0f);
    return glm::distance(point, a + ab * t);
}

HexEdgeId MakeEdgeId(const HexVertexId& a, const HexVertexId& b)
{
    if (a.x < b.x || (a.x == b.x && a.y <= b.y))
        return { a, b };
    return { b, a };
}
}

Widget::RenderInstanceParams HexGridWidget::RenderParams()
{
    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = size,
        .color = bgColor,
        .cornerRounding = 0.0f,
        .widgetType = Type::HEX_GRID,
        .rotation = glm::mat4(1.0)
    };
    return params;
}

bool HexGridWidget::IsInside(const glm::ivec2& pos) const
{
    (void)pos;
    return false;
}

HexGridWidget::HexGridWidget(const CreateInfo& info)
    : Pane(info)
{
}

void HexBoard::AddChild(const std::shared_ptr<Widget>& child)
{
    Widget::AddChild(child);
    // at this point lets just use rtti lol
    if (auto structure = std::dynamic_pointer_cast<StructureWidget>(child))
        structures.emplace_back(structure);
}

void HexBoard::ClearStructures()
{
    for (const auto& structure : structures)
        RemoveChild(structure);

    structures.clear();
}

glm::ivec2 HexBoard::BoardSize(int hexSize)
{
    const float side = static_cast<float>(hexSize);
    const float width = 4.0f * sqrt3Over2 * side + side;
    return { static_cast<int>(std::lround(width)), 4 * hexSize };
}

void HexBoard::PostCreate()
{
    size = BoardSize(hexSize);
}

void HexBoard::PopulateTiles()
{
    if (board == nullptr || !tiles.empty())
        return;

    const auto& boardTiles = board->getTiles();
    const float side = static_cast<float>(hexSize);
    const float boardCenterX = static_cast<float>(size.x) * 0.5f;
    const float boardCenterY = static_cast<float>(size.y) * 0.5f;

    for (size_t tileIndex = 0; tileIndex < boardTiles.size(); ++tileIndex)
    {
        int axialQ = 0;
        int axialR = 0;
        Board::GetTileAxial(static_cast<int>(tileIndex), axialQ, axialR);

        const glm::vec2 center = TileCenter(axialQ, axialR);

        Widget::CreateInfo tileInfo {
            .name = "hex-tile-" + std::to_string(tileIndex),
            .anchor = Widget::LayoutOrigin::TOP_LEFT,
            .pivot = Widget::LayoutOrigin::TOP_LEFT,
            .position{
                static_cast<int>(std::lround(boardCenterX + center.x - side * 0.5f)),
                static_cast<int>(std::lround(boardCenterY + center.y - side * 0.5f))
            },
            .size{ hexSize, hexSize },
            .bgColor = tileColor,
            .cornerRounding = 0.0f
        };

        const Tile& thisTile = boardTiles.at(tileIndex);

        auto tile = HexWidget::Create(tileInfo, thisTile);
        AddChild(tile);
        tiles.push_back(tile);
        tileCoords.push_back({ axialQ, axialR });

        Widget::CreateInfo tileNumberInfo {
            .name = "hex-tile-number" + std::to_string(tileIndex),
            .anchor = Widget::LayoutOrigin::CENTER,
            .pivot = Widget::LayoutOrigin::CENTER,
            .position{ 0, 0 },
            .size{ 0, 0 },
            .bgColor = glm::vec4(1.0),
            .cornerRounding = 0.0f,
        };

        auto tileNumber = TextBox::Create(tileNumberInfo);
        tileNumber->SetFontSize(18);
        tileNumbers.push_back(tileNumber);

        tile->AddChild(tileNumber);
    }

    RefreshTileNumbers();

    Widget::CreateInfo gridInfo {
        .name = "hex-grid-overlay",
        .anchor = Widget::LayoutOrigin::TOP_LEFT,
        .pivot = Widget::LayoutOrigin::TOP_LEFT,
        .position{ -gridMargin, -gridMargin },
        .size{ size.x + 2 * gridMargin, size.y + 2 * gridMargin },
        .bgColor = gridColor,
        .cornerRounding = 0.0f
    };
    grid = HexGridWidget::Create(gridInfo);
    AddChild(grid);
}

void HexBoard::RefreshTileNumbers()
{
    if (!board)
        return;

    const auto& boardTiles = board->getTiles();
    for (size_t tileIndex = 0; tileIndex < tileNumbers.size() && tileIndex < boardTiles.size(); tileIndex++)
    {
        const int number = boardTiles[tileIndex].getNumber();
        const std::string text = number == -1 ? "" : std::to_string(number);
        tileNumbers[tileIndex]->SetText(text);
    }
}

glm::vec2 HexBoard::TileCenter(int q, int r) const
{
    const float size_ = static_cast<float>(hexSize);
    return {
        sqrt3Over2 * size_ * 0.5f * static_cast<float>(2 * q + r),
        size_ * 0.75f * static_cast<float>(r)
    };
}

HexVertexId HexBoard::TileCorner(int q, int r, int corner) const
{
    return { 2 * q + r + cornerOffsets[corner][0], 3 * r + cornerOffsets[corner][1] };
}

glm::vec2 HexBoard::VertexPosition(const HexVertexId& id) const
{
    const float size_ = static_cast<float>(hexSize);
    return {
        sqrt3Over2 * size_ * 0.5f * static_cast<float>(id.x),
        size_ * 0.25f * static_cast<float>(id.y)
    };
}

glm::vec2 HexBoard::BoardCenter() const
{
    return glm::vec2(GetAbsolutePosition()) + glm::vec2(size) * 0.5f;
}

glm::vec2 HexBoard::AbsoluteVertexPosition(const HexVertexId& id) const
{
    return BoardCenter() + VertexPosition(id);
}

HexVertexId HexBoard::ToHexVertexId(int row, int col)
{
    if (row < 0 || row >= 6)
        return {};

    const int length = Board::vertexRowLengths[row];
    const int x = col - (length - 1) / 2;
    const int yBase = 3 * (row - 2) - 2;

    return { x, ((x - yBase) % 2 == 0) ? yBase : yBase + 1 };
}

bool HexBoard::FromHexVertexId(const HexVertexId& id, int& row, int& col)
{
    if ((id.x - id.y) % 2 != 0)
        return false;

    const int candidateRow = (id.y + 8) / 3;
    if (candidateRow < 0 || candidateRow >= 6)
        return false;

    const int candidateCol = id.x + (Board::vertexRowLengths[candidateRow] - 1) / 2;
    if (candidateCol < 0 || candidateCol >= Board::vertexRowLengths[candidateRow])
        return false;

    if (ToHexVertexId(candidateRow, candidateCol) != id)
        return false;

    row = candidateRow;
    col = candidateCol;
    return true;
}

HexEdgeId HexBoard::ToHexEdgeId(const Edge& edge)
{
    const Vertex* vertex1 = edge.getVertex1();
    const Vertex* vertex2 = edge.getVertex2();
    if (vertex1 == nullptr || vertex2 == nullptr)
        return {};

    const HexVertexId a = ToHexVertexId(vertex1->getRow(), vertex1->getColumn());
    const HexVertexId b = ToHexVertexId(vertex2->getRow(), vertex2->getColumn());
    return MakeEdgeId(a, b);
}

bool HexBoard::FromHexEdgeId(const HexEdgeId& id, int& row1, int& col1, int& row2, int& col2)
{
    return FromHexVertexId(id.a, row1, col1) && FromHexVertexId(id.b, row2, col2);
}

Vertex* HexBoard::GetVertexObject(const HexVertexId& id) const
{
    if (board == nullptr)
        return nullptr;

    int row = 0;
    int col = 0;
    if (!FromHexVertexId(id, row, col))
        return nullptr;

    return board->getVertex(row, col);
}

Edge* HexBoard::GetEdgeObject(const HexEdgeId& id) const
{
    if (board == nullptr)
        return nullptr;

    int row1 = 0;
    int col1 = 0;
    int row2 = 0;
    int col2 = 0;
    if (!FromHexEdgeId(id, row1, col1, row2, col2))
        return nullptr;

    return board->findEdge(board->getVertex(row1, col1), board->getVertex(row2, col2));
}

HexBoardHit HexBoard::HitTest(const glm::ivec2& pixel) const
{
    const glm::vec2 point = glm::vec2(pixel) - BoardCenter();

    float bestVertexDistance = vertexTolerance;
    HexVertexId bestVertex{};
    int vertexTile = -1;

    float bestEdgeDistance = edgeTolerance;
    HexEdgeId bestEdge{};
    int edgeTile = -1;

    for (size_t tile = 0; tile < tileCoords.size(); ++tile)
    {
        const int q = tileCoords[tile].x;
        const int r = tileCoords[tile].y;

        for (int corner = 0; corner < 6; ++corner)
        {
            const HexVertexId first = TileCorner(q, r, corner);
            const HexVertexId second = TileCorner(q, r, (corner + 1) % 6);
            const glm::vec2 firstPosition = VertexPosition(first);
            const glm::vec2 secondPosition = VertexPosition(second);

            const float vertexDistance = glm::distance(point, firstPosition);
            if (vertexDistance < bestVertexDistance)
            {
                bestVertexDistance = vertexDistance;
                bestVertex = first;
                vertexTile = static_cast<int>(tile);
            }

            const float edgeDistance = PointSegmentDistance(point, firstPosition, secondPosition);
            if (edgeDistance < bestEdgeDistance)
            {
                bestEdgeDistance = edgeDistance;
                bestEdge = MakeEdgeId(first, second);
                edgeTile = static_cast<int>(tile);
            }
        }
    }

    if (vertexTile >= 0)
    {
        HexBoardHit hit;
        hit.kind = HexHitKind::Vertex;
        hit.tileIndex = vertexTile;
        hit.vertex = bestVertex;
        hit.vertexObject = GetVertexObject(bestVertex);
        return hit;
    }

    if (edgeTile >= 0)
    {
        HexBoardHit hit;
        hit.kind = HexHitKind::Edge;
        hit.tileIndex = edgeTile;
        hit.edge = bestEdge;
        hit.edgeObject = GetEdgeObject(bestEdge);
        return hit;
    }

    const float side = static_cast<float>(hexSize);
    const float halfWidth = sqrt3Over2 * side * 0.5f;
    const float halfHeight = side * 0.5f;
    for (size_t tile = 0; tile < tileCoords.size(); ++tile)
    {
        const glm::vec2 offset = glm::abs(point - TileCenter(tileCoords[tile].x, tileCoords[tile].y));
        if (offset.x <= halfWidth && offset.y <= halfHeight &&
            0.5f * offset.x + sqrt3Over2 * offset.y <= halfWidth)
        {
            HexBoardHit hit;
            hit.kind = HexHitKind::Tile;
            hit.tileIndex = static_cast<int>(tile);
            if (board)
                hit.tile = board->getTile(hit.tileIndex);
            return hit;
        }
    }

    return {};
}

bool HexBoard::HandleEvent(const SDL_Event& event)
{
    if (event.type != SDL_EVENT_MOUSE_BUTTON_DOWN)
        return Pane::HandleEvent(event);

    const SDL_MouseButtonEvent& button = event.button;
    const HexBoardHit hit = HitTest({ static_cast<int>(button.x), static_cast<int>(button.y) });

    if (hit.kind == HexHitKind::None)
        return false;

    if (pressCb)
        pressCb(*this, hit);

    return true;
}

bool HexBoard::IsInside(const glm::ivec2& pos) const
{
    return HitTest(pos).kind != HexHitKind::None;
}

void HexBoard::SetBoard(Board* newBoard)
{
    board = newBoard;
}

void HexBoard::SetPressCallback(const PressCallback& cb)
{
    pressCb = cb;
}

HexBoard::HexBoard(const CreateInfo& info, Board* initialBoard, int hexSize, const glm::vec4& tileColor)
    : Pane(info), board(initialBoard), hexSize(hexSize), tileColor(tileColor)
{
}
