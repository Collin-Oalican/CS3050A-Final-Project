#ifndef TURNMANAGER_H
#define TURNMANAGER_H

// enum class for turn phases
enum class Phase
{
    SETUP,
    ROLL,
    ACTIONS,
    ROBBER,
    GAME_OVER
};

class TurnManager {
    private:
        int currentPlayer;
        int playerCount;
        Phase turnPhase;
        Phase phaseAfterRobber = Phase::ACTIONS;
    public:
        TurnManager(int playerCount);
        // getters
        int getCurrentPlayer() const;
        Phase getTurnPhase() const;
        // turn conditions
        bool isPlayerTurn(int playerId) const;
        bool canRollDice() const;
        bool canBuild() const;
        // turn management
        void nextTurn();
        void finishRoll();
        // robber functions
        void startRobberPhase();
        void finishRobberPhase();
        // game over functions 
        bool isGameOver() const;
        void endGame();

};

#endif 