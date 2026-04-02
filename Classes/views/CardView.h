#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "models/CardModel.h"
#include "cocos2d.h"

class CardView
{
public:
    static cocos2d::Node* create(CardSuitType suit, CardFaceType face);
};

#endif
