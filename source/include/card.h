//
// Created by sabian on 10/18/2026.
//

#ifndef FINAL_CARD_H
#define FINAL_CARD_H

#include "tile.h"


class Card {
public:
    enum Action{KNIGHT=0, ROAD_BUILDING=1, YEAR_OF_PLENTY=2, MONOPOLY=4, VICTORY_POINT=5};
    Card(Action actionType);
    Action getActionType() const;
private:
    Action actionType;
};


#endif //FINAL_CARD_H
