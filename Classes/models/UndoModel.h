#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__

#include "models/CardModel.h"

struct UndoModel
{
    int movedCardId = -1;
    CardZone fromZone = CardZone::Playfield;
    cocos2d::Vec2 fromPos;
    int previousTrayTopId = -1;
};

#endif

