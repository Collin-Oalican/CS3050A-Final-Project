#ifndef ACTION_H
#define ACTION_H

// enum class for all possible actions
enum class ActionType
{
    ROLL_DICE,
    BUILD_ROAD,
    BUILD_SETTLEMENT,
    BUILD_CITY,
    END_TURN
};

// class representing a player action in the game
class Action {
    private: 
        ActionType type;
        int playerId;
        int row;
        int col;
    public:
        Action(ActionType actionType, int playerId, int row = -1, int col = -1);
        // getters
        ActionType getType() const;
        int getPlayerId() const;
        int getRow() const;
        int getCol() const;
};

#endif // ACTION_H