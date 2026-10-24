//
// Created by sabian on 10/18/2026.
//

#include "../include/Card.h"

Card::Card() = default;

Card::~Card() = default;

ResourceCard::ResourceCard(Tile::Resource resourceType)
    : resourceType(resourceType) {
}

Tile::Resource ResourceCard::getResourceType() const {
    return resourceType;
}

// ActionCard implementation
ActionCard::ActionCard(Action actionType)
    : actionType(actionType) {
}

ActionCard::Action ActionCard::getActionType() const {
    return actionType;
}