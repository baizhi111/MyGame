#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "models/CardModel.h"

#include <unordered_map>
#include <vector>

struct InitialCardSpawn
{
    CardSuitType suit = CardSuitType::CST_CLUBS;
    CardFaceType face = CardFaceType::CFT_ACE;
    CardZone zone = CardZone::Playfield;
    cocos2d::Vec2 position;
};

struct GameModel
{
    std::unordered_map<int, CardModel> cards;
    std::vector<InitialCardSpawn> initialSpawns;
    int trayTopCardId = -1;
    int nextCardId = 1;
    cocos2d::Vec2 trayTopPos;
    std::vector<cocos2d::Vec2> handSlotPositions;
};

#endif
