#ifndef HEX_BOARD_H
#define HEX_BOARD_H

#include "board.h"
#include "hexWidget.h"
#include "pane.h"
#include "structureWidget.h"
#include "textBox.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

enum class HexHitKind : uint32_t
{
    None = 0,
    Tile = 1,
    Edge = 2,
    Vertex = 3
};

struct HexVertexId
{
    int x = 0;
    int y = 0;

    friend bool operator==(const HexVertexId&, const HexVertexId&) = default;
};

struct HexEdgeId
{
    HexVertexId a{};
    HexVertexId b{};

    friend bool operator==(const HexEdgeId&, const HexEdgeId&) = default;
};

struct HexBoardHit
{
    HexHitKind kind = HexHitKind::None;
    int tileIndex = -1;
    HexVertexId vertex{};
    HexEdgeId edge{};

    Tile* tile = nullptr;
    Vertex* vertexObject = nullptr;
    Edge* edgeObject = nullptr;
};

class HexGridWidget : public Pane, public WidgetCreate<HexGridWidget>
{
    friend class WidgetCreate<HexGridWidget>;
public:
    using WidgetCreate<HexGridWidget>::Create;

    virtual ~HexGridWidget() = default;

    virtual RenderInstanceParams RenderParams() override;
    virtual bool IsInside(const glm::ivec2& pos) const override;

protected:
    HexGridWidget(const CreateInfo& info);
};

class HexBoard : public Pane, public WidgetCreate<HexBoard>
{
    friend class WidgetCreate<HexBoard>;
public:
    using WidgetCreate<HexBoard>::Create;
    using PressCallback = std::function<void(HexBoard&, const HexBoardHit&)>;

    virtual ~HexBoard() = default;

    virtual void AddChild(const std::shared_ptr<Widget>& child) override;
    void ClearStructures();
    void PopulateTiles();
    void RefreshTileNumbers();

    static glm::ivec2 BoardSize(int hexSize);

    // board vertex row/column to axial
    static HexVertexId ToHexVertexId(int row, int col);
    static bool FromHexVertexId(const HexVertexId& id, int& row, int& col);
    static HexEdgeId ToHexEdgeId(const Edge& edge);
    static bool FromHexEdgeId(const HexEdgeId& id, int& row1, int& col1, int& row2, int& col2);
    glm::vec2 VertexPosition(const HexVertexId& id) const;
    glm::vec2 BoardCenter() const;
    glm::vec2 AbsoluteVertexPosition(const HexVertexId& id) const;

    void SetBoard(Board* newBoard);
    void SetPressCallback(const PressCallback& cb);

    virtual void PostCreate() override;
    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual bool IsInside(const glm::ivec2& pos) const override;

    HexBoardHit HitTest(const glm::ivec2& pixel) const;

    std::vector<std::shared_ptr<HexWidget>> tiles;

    std::vector<std::shared_ptr<StructureWidget>> structures;

protected:
    HexBoard(const CreateInfo& info, Board* initialBoard, int hexSize, const glm::vec4& tileColor);

private:
    HexVertexId TileCorner(int q, int r, int corner) const;
    glm::vec2 TileCenter(int q, int r) const;
    Vertex* GetVertexObject(const HexVertexId& id) const;
    Edge* GetEdgeObject(const HexEdgeId& id) const;

    Board* board = nullptr;
    PressCallback pressCb;
    int hexSize;
    glm::vec4 tileColor;
    std::vector<glm::ivec2> tileCoords;
    std::vector<std::shared_ptr<TextBox>> tileNumbers;
    std::shared_ptr<HexGridWidget> grid;
};

#endif // HEX_BOARD_H
