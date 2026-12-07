#include "gameRules.h"

// helper functions to easily check rules in other funcs
namespace {
    // checks if an vertex is an endpoint of an edge
    bool touches(const Edge& edge, const Vertex* vertex) {
        return edge.getVertex1() == vertex || edge.getVertex2() == vertex;
    }
    // returns vertex at other end of a given edge
    const Vertex* otherEndpoint(const Edge& edge, const Vertex* vertex) {
        // if vertex is endpoint 1 return the other if not return 1
        return edge.getVertex1() == vertex ? edge.getVertex2() : edge.getVertex1();
    }
    // checks that the neighboring vertices to a settlement are empty 
    bool settlementDistanceCheck(const Board& board, const Vertex* vertex) {
        // cant place it if its already occupied or not a valid position
        if (vertex == nullptr || vertex->isOccupied()) {
            return false;
        }
        // note: auto lets compiler determine type
        for (const auto& row : board.getEdges()) {
            for (const auto& edge : row) {
                //only look at other end
                if (touches(edge, vertex) && otherEndpoint(edge, vertex)->isOccupied()) {
                    return false;
                }
            }
        }
        // no neighboring builds
        return true;
    }
    // checks if player owns a road touching the vertex
    // use for settlement/road building
    bool hasConnectedRoad(const Board& board, const PlayerState& player, const Vertex* vertex) {
        for (const auto& row : board.getEdges()) {
            for (const auto& edge : row) {
                //must own the road and it must touch the vertex
                if (edge.getOwnerId() == player.getPlayerId() && touches(edge, vertex)) {
                    return true;
                }
            }
        }
        return false;
    }
    // checks if a new road can connect at this endpoint
    bool canConnectAt(const Board& board, const PlayerState& player, const Vertex* vertex, int playerId) {
        if (vertex->isOccupied()) {
            // players owns a building there and allows a connection, or
            // opponent blocks it with their building
            return vertex->getOwnerId() == playerId;
        }
        // if vertex is empty, must touch an existing road that the player owns
        return hasConnectedRoad(board, player, vertex);
    }
}

// road costs a wood and a brick
bool GameRules::canAffordRoad(const PlayerState& player) {
    return player.getResource(Tile::LUMBER) >= 1 && player.getResource(Tile::BRICK) >= 1;
}

// settlement costs a wood, a brick, a sheep, and a wheat
bool GameRules::canAffordSettlement(const PlayerState& player) {
    return player.getResource(Tile::LUMBER) >= 1 && player.getResource(Tile::BRICK) >= 1 
    && player.getResource(Tile::WOOL) >= 1 && player.getResource(Tile::GRAIN) >= 1;
}

// city costs two wheat and three ore
bool GameRules::canAffordCity(const PlayerState& player) {
    return player.getResource(Tile::GRAIN) >= 2 && player.getResource(Tile::ORE) >= 3;
}

// checks if player has available roads to build with
bool GameRules::hasRoads(const PlayerState& player) {
    return player.getRemainingRoads() > 0;
}

// checks if player has available settlements to build with
bool GameRules::hasSettlements(const PlayerState& player) {
    return player.getRemainingSettlements() > 0;
}

// checks if player has available cities to build with
bool GameRules::hasCities(const PlayerState& player) {
    return player.getRemainingCities() > 0;
}

// checks turn conditions
bool GameRules::isValidTurn(const TurnManager& turns, int playerId) {
    return turns.isPlayerTurn(playerId);
}

// NEED different setup logic for settlement placeemnt
// validates a settlement placeemnt, 
bool GameRules::canPlaceSettlement(const Board& board, const PlayerState& player, int row, int col) {
    const Vertex* vertex = board.getVertex(row, col);
    // must have a settlement piece, correct resources, valid space, and connecting road
    return hasSettlements(player) && canAffordSettlement(player) 
        && settlementDistanceCheck(board, vertex) && hasConnectedRoad(board, player, vertex);
}

// validates a settlement upgrade to a city
bool GameRules::canUpgradeToCity(const Board& board, const PlayerState& player, int row, int col) {
    const Vertex* vertex = board.getVertex(row, col);
    // must have a city piece, correct resources, valid vertex, and own the settlement
    return hasCities(player) && vertex != nullptr && vertex->getOwnerId() == player.getPlayerId() 
        && vertex->getBuildingType() == BuildingType::SETTLEMENT && canAffordCity(player);
}

// NEED diff road placeemnt logic for setup
// validates road placement
bool GameRules::canPlaceRoad(const Board& board, const PlayerState& player, int row, int col) {
    const auto& edges = board.getEdges();
    // validate row/col before accessing edges
    if (row < 0 || row >= static_cast<int>(edges.size()) || col < 0) {
        return false;
    }

    const Edge* edge = nullptr;
    for (const Edge& e : edges[row]) {
        if (e.getColumn() == col) {
            edge = &e;
            break;
        }
    }
    if (edge == nullptr) {
        return false;
    }
    // can't be occupied, missing a road piece, or not have enough resources
    if (edge->isOccupied() || !hasRoads(player) || !canAffordRoad(player)) {
        return false;
    }

    return canConnectAt(board, player, edge->getVertex1(), player.getPlayerId()) || 
           canConnectAt(board, player, edge->getVertex2(), player.getPlayerId());
}

// checks if a starting settlement can be placed during set up
bool GameRules::canPlaceStartingSettlement(const Board& board, const PlayerState& player, int row, int col) {
    const Vertex* vertex = board.getVertex(row, col);
    // checks vertex exists
    if (vertex == nullptr) {
        return false;
    }
    // checks its unoccupied and is two vertices away from anohter settlement
    if (!settlementDistanceCheck(board, vertex)) {
        return false;
    }
    return true;
}
// validation for placing a starting road during set up 
bool GameRules::canPlaceStartingRoad(const Board& board, const PlayerState& player, int row, int col, const Vertex* lastPlacedSettlement) {
    // checks last placed settlement exists
    if (lastPlacedSettlement == nullptr) {
        return false;
    }
    // checks player owns that settlement
    if (lastPlacedSettlement->getOwnerId() != player.getPlayerId()) {
        return false;
    }
    
    // gets board edges
    const std::vector<std::vector<Edge>>& edges = board.getEdges();
    // validates row and column indices
    if (row < 0 || row >= edges.size()) {
        return false;
    }
    if (col < 0 || col >= edges[row].size()) {
        return false;
    }

    const Edge& edge = edges[row][col];
    // checks the edge doesnt have a road already there
    if (edge.isOccupied()) {
        return false;
    }
    // checks the edge touches the last placed settlement
    if (!touches(edge, lastPlacedSettlement)) {
        return false;
    }
    return true;
}