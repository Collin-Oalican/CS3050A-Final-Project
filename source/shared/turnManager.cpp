#include "turnManager.h"
#include <stdexcept>

TurnManager::TurnManager(int playerCount) {
    this->playerCount = playerCount;
    this->currentPlayer = 0;
    this->turnPhase = Phase::ROLL;
    if (playerCount < 2 || playerCount > 4) {
        throw std::invalid_argument("Invalid number of players. Must be between 2 and 4.");
    }
}

int TurnManager::getCurrentPlayer() const {
    return currentPlayer;
}

Phase TurnManager::getTurnPhase() const {
    return turnPhase;
}
// checks which player's turn it is
bool TurnManager::isPlayerTurn(int playerId) const {
    return turnPhase != Phase::GAME_OVER && currentPlayer == playerId;
}
// checks if the current player can roll the dice
bool TurnManager::canRollDice() const {
    return turnPhase == Phase::ROLL;
}
// checks if the current player can build
bool TurnManager::canBuild() const {
    return turnPhase == Phase::ACTIONS;
}
// transitions to the next player's turn
void TurnManager::nextTurn() {
    if (turnPhase != Phase::ACTIONS) {
        return;
    }
    currentPlayer = (currentPlayer + 1) % playerCount;
    turnPhase = Phase::ROLL;
}
// transitions from roll to turn phase
void TurnManager::finishRoll() {
    if (turnPhase == Phase::ROLL) {
        turnPhase = Phase::ACTIONS;
    }
}

void TurnManager::startRobberPhase() {
    if (turnPhase != Phase::ROLL && turnPhase != Phase::ACTIONS) {
        return;
    }
    phaseAfterRobber = turnPhase;
    turnPhase = Phase::ROBBER;
}

void TurnManager::finishRobberPhase() {
    if (turnPhase == Phase::ROBBER) {
        turnPhase = phaseAfterRobber;
    }
}

bool TurnManager::isGameOver() const {
    return turnPhase == Phase::GAME_OVER;
}

void TurnManager::endGame() {
    turnPhase = Phase::GAME_OVER;
}