//
// Created by sabian on 10/18/2026.
//

#include <card.h>

Card::Card(Action actionType)
    : actionType(actionType) {
}

Card::Action Card::getActionType() const {
    return actionType;
}
