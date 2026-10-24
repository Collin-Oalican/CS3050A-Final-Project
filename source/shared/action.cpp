#include "action.h"

Action::Action(ActionType actionType, int playerId, int row, int col) {
    this->type = actionType;
    this->playerId = playerId;
    this->row = row;
    this->col = col;
}

ActionType Action::getType() const {
    return this->type;
}

int Action::getPlayerId() const {
    return this->playerId;
}

int Action::getRow() const {
    return this->row;
}

int Action::getCol() const {
    return this->col;
}