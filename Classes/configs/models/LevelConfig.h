#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include "models/CardModel.h"

#include <vector>

struct LevelCardConfig
{
    CardFaceType face = CardFaceType::CFT_ACE;
    CardSuitType suit = CardSuitType::CST_CLUBS;
    cocos2d::Vec2 position;
};

struct LevelConfig
{
    std::vector<LevelCardConfig> playfield;
    std::vector<LevelCardConfig> stack;
};

#endif

