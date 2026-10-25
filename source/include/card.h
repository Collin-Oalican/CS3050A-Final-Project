//
// Created by sabian on 10/18/2026.
//

#ifndef FINAL_CARD_H
#define FINAL_CARD_H

#include "Tile.h"


class Card {
public:
    Card();
    virtual ~Card();
};

class ResourceCard : public Card {
private:
    Tile::Resource resourceType;

public:
    ResourceCard(Tile::Resource resourceType);

    Tile::Resource getResourceType() const;
};

class ActionCard : public Card {
public:
    enum Action{KNIGHT=0, ROAD_BUILDING=1, YEAR_OF_PLENTY=2, MONOPOLY=4, VICTORY_POINT=5};
private:
    Action actionType;

public:
    ActionCard(Action actionType);

    Action getActionType() const;
};


#endif //FINAL_CARD_H