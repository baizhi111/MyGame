#ifndef __GAME_MODEL_FROM_LEVEL_GENERATOR_H__
#define __GAME_MODEL_FROM_LEVEL_GENERATOR_H__

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

#include <vector>

class GameModelFromLevelGenerator
{
public:
    static void generate(const LevelConfig& levelConfig,
                         const cocos2d::Vec2& trayTopPos,
                         const std::vector<cocos2d::Vec2>& handSlotPositions,
                         GameModel& outModel)
    {
        outModel.cards.clear();
        outModel.initialSpawns.clear();
        outModel.trayTopCardId = -1;
        outModel.nextCardId = 1;
        outModel.trayTopPos = trayTopPos;
        outModel.handSlotPositions = handSlotPositions;

        for (const auto& card : levelConfig.playfield)
        {
            InitialCardSpawn spawn;
            spawn.face = card.face;
            spawn.suit = card.suit;
            spawn.zone = CardZone::Playfield;
            spawn.position = card.position;
            outModel.initialSpawns.push_back(spawn);
        }

        for (size_t i = 0; i < levelConfig.stack.size(); ++i)
        {
            InitialCardSpawn spawn;
            spawn.face = levelConfig.stack[i].face;
            spawn.suit = levelConfig.stack[i].suit;

            if (i == 0)
            {
                spawn.zone = CardZone::Tray;
                spawn.position = trayTopPos;
            }
            else
            {
                spawn.zone = CardZone::Hand;
                const size_t handIndex = i - 1;
                if (handIndex < handSlotPositions.size())
                {
                    spawn.position = handSlotPositions[handIndex];
                }
                else
                {
                    spawn.position = trayTopPos;
                }
            }

            outModel.initialSpawns.push_back(spawn);
        }
    }
};

#endif

