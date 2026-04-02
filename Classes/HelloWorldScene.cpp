#include "HelloWorldScene.h"

#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"
#include "utils/GameLayout.h"
#include "views/GameView.h"

USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

bool HelloWorld::init()
{
    if (!Scene::init())
    {
        return false;
    }

    const auto visibleSize = Director::getInstance()->getVisibleSize();
    const auto origin = Director::getInstance()->getVisibleOrigin();

    _gameView = GameView::create(visibleSize, origin);
    addChild(_gameView);

    const Vec2 trayTopPos(origin.x + visibleSize.width * 0.5f, origin.y + 360.0f);
    const std::vector<Vec2> handSlotPositions = {
        Vec2(origin.x + 170.0f, origin.y + 220.0f),
        Vec2(origin.x + 360.0f, origin.y + 220.0f)
    };

    LevelConfig levelConfig;
    const bool loaded = LevelConfigLoader::load("configs/level_1.json", levelConfig);
    if (!loaded)
    {
        _gameView->setStatusText("Failed to load level config");
        return true;
    }

    GameModelFromLevelGenerator::generate(levelConfig, trayTopPos, handSlotPositions, _gameModel);

    _gameController.bind(&_gameModel, _gameView);

    _gameView->setOnCardClick([this](int cardId)
    {
        _gameController.onCardClicked(cardId);
    });

    _gameView->setOnUndoClick([this]()
    {
        _gameController.onUndoClicked();
    });

    _gameController.setupInitialScene();
    return true;
}
