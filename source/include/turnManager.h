#ifndef TURNMANAGER_H
#define TURNMANAGER_H

// enum class for turn phases
enum class Phase
{
    ROLL,
    ACTIONS
};

class TurnManager {
    private:
        int currentPlayer;
        int playerCount;
        Phase turnPhase;
    public:
        TurnManager(int playerCount);
        // getters
        int getCurrentPlayer() const;
        Phase getTurnPhase() const;
        Phase getTurnPhase() const;
        // turn conditions
        bool isPlayerTurn(int playerId) const;
        bool canRollDice() const;
        bool canBuild() const;
        // turn management
        void nextTurn();
        void finishRoll();

};

#endif 