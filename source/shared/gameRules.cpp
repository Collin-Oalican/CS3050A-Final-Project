#include "gameRules.h"

// road costs a wood and a brick
bool GameRules::canAffordRoad(const PlayerState& player) {
    return player.getResource(ResourceType::WOOD) >= 1 && player.getResource(ResourceType::BRICK) >= 1;
}

// settlement costs a wood, a brick, a sheep, and a wheat
bool GameRules::canAffordSettlement(const PlayerState& player) {
    return player.getResource(ResourceType::WOOD) >= 1 && player.getResource(ResourceType::BRICK) >= 1 && player.getResource(ResourceType::SHEEP) >= 1 && player.getResource(ResourceType::WHEAT) >= 1;
}

// city costs two wheat and three ore
bool GameRules::canAffordCity(const PlayerState& player) {
    return player.getResource(ResourceType::WHEAT) >= 2 && player.getResource(ResourceType::ORE) >= 3;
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

// implelemnt logic for placing settlements
bool GameRules::canPlaceSettlement(const Board& board, const PlayerState& player, int row, int col) {
    // implementation for checking if a settlement can be placed at the given position
}

// implelemnt logic for upgrading to cities
bool GameRules::canUpgradeToCity(const Board& board, const PlayerState& player, int row, int col) {
    // implementation for checking if a city can be upgraded at the given position
}

// implelemnt logic for placing roads
bool GameRules::canPlaceRoad(const Board& board, const PlayerState& player, int row, int col) {
    // implementation for checking if a road can be placed at the given position
}
