#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "managers/UndoManager.h"
#include "models/GameModel.h"

class GameView;

class GameController
{
public:
    GameController();

    void bind(GameModel* model, GameView* view);
    void setupInitialScene();

    void onCardClicked(int cardId);
    void onUndoClicked();

private:
    int createCard(CardSuitType suit,
                   CardFaceType face,
                   CardZone zone,
                   const cocos2d::Vec2& position,
                   int zOrder,
                   float scale);
    int zoneToZOrder(CardZone zone) const;
    void moveCardToTrayTop(int cardId);

    GameModel* _model = nullptr;
    GameView* _view = nullptr;
    UndoManager _undoManager;
    bool _isAnimating = false;
};

#endif
