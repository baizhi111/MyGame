#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "cocos2d.h"

#include "controllers/GameController.h"
#include "models/GameModel.h"

class GameView;

class HelloWorld : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init();

    CREATE_FUNC(HelloWorld);

private:
    GameModel _gameModel;
    GameController _gameController;
    GameView* _gameView = nullptr;
};

#endif // __HELLOWORLD_SCENE_H__
