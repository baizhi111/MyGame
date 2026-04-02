#ifndef __CARD_MATCH_SERVICE_H__
#define __CARD_MATCH_SERVICE_H__

#include "models/CardModel.h"

class CardMatchService
{
public:
    static bool canMatchByPlusMinusOne(CardFaceType fromFace, CardFaceType trayTopFace)
    {
        const int d = static_cast<int>(fromFace) - static_cast<int>(trayTopFace);
        return d == 1 || d == -1;
    }
};

#endif
