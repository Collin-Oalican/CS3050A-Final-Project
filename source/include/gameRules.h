#ifndef GAMERULES_H
#define GAMERULES_H
#include "board.h"
#include "playerState.h"
#include "turnManager.h"
// game rules implementation
class GameRules {
    public:
    // checks if player has available resources to build
    static bool canAffordRoad(const PlayerState& player);
    static bool canAffordSettlement(const PlayerState& player);
    static bool canAffordCity(const PlayerState& player);
    // checks if player has available pieces to build with
    static bool hasRoads(const PlayerState& player);
    static bool hasSettlements(const PlayerState& player);
    static bool hasCities(const PlayerState& player);
    // checks turn conditions
    static bool isValidTurn(const TurnManager& turns, int playerId);
    // checks with the board to see if a player can place a building
    static bool canPlaceStartingSettlement(const Board& board, const PlayerState& player, int row, int col);
    static bool canPlaceStartingRoad(const Board& board, const PlayerState& player, int row, int col, const Vertex* lastPlacedSettlement);
    static bool canPlaceSettlement(const Board& board, const PlayerState& player, int row, int col);
    static bool canUpgradeToCity(const Board& board, const PlayerState& player, int row, int col);
    static bool canPlaceRoad(const Board& board, const PlayerState& player, int row, int col);
};

#endif // GAMERULES_H