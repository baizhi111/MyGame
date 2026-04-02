#include "controllers/GameController.h"

#include "services/CardMatchService.h"
#include "views/CardView.h"
#include "views/GameView.h"

USING_NS_CC;

namespace
{
const float kMoveDuration = 0.22f;
}

GameController::GameController()
{
}

void GameController::bind(GameModel* model, GameView* view)
{
    _model = model;
    _view = view;
}

void GameController::setupInitialScene()
{
    if (_model == nullptr || _view == nullptr)
    {
        return;
    }

    const float cardScale = 0.78f;
    _model->cards.clear();
    _model->trayTopCardId = -1;
    _model->nextCardId = 1;

    for (const auto& spawn : _model->initialSpawns)
    {
        const int cardId = createCard(spawn.suit,
                                      spawn.face,
                                      spawn.zone,
                                      spawn.position,
                                      zoneToZOrder(spawn.zone),
                                      cardScale);
        if (spawn.zone == CardZone::Tray)
        {
            _model->trayTopCardId = cardId;
        }
    }
}

int GameController::createCard(CardSuitType suit,
                               CardFaceType face,
                               CardZone zone,
                               const Vec2& position,
                               int zOrder,
                               float scale)
{
    const int id = _model->nextCardId++;

    CardModel card;
    card.id = id;
    card.suit = suit;
    card.face = face;
    card.zone = zone;
    card.homePos = position;
    _model->cards[id] = card;

    Node* node = CardView::create(suit, face);
    _view->addCardNode(id, node, position, zOrder, scale);
    return id;
}

int GameController::zoneToZOrder(CardZone zone) const
{
    switch (zone)
    {
    case CardZone::Tray:
        return 20;
    case CardZone::Playfield:
        return 12;
    case CardZone::Hand:
    default:
        return 10;
    }
}

void GameController::onCardClicked(int cardId)
{
    if (_isAnimating || _model == nullptr || _view == nullptr)
    {
        return;
    }

    auto it = _model->cards.find(cardId);
    if (it == _model->cards.end())
    {
        return;
    }

    CardModel& card = it->second;
    if (card.zone == CardZone::Tray)
    {
        return;
    }

    auto topIt = _model->cards.find(_model->trayTopCardId);
    if (topIt == _model->cards.end())
    {
        return;
    }

    const CardFaceType topFace = topIt->second.face;
    if (card.zone == CardZone::Playfield && !CardMatchService::canMatchByPlusMinusOne(card.face, topFace))
    {
        _view->setStatusText("Playfield card must be +/-1 to tray top");
        return;
    }

    moveCardToTrayTop(cardId);
}

void GameController::moveCardToTrayTop(int cardId)
{
    auto movedIt = _model->cards.find(cardId);
    auto topIt = _model->cards.find(_model->trayTopCardId);
    if (movedIt == _model->cards.end() || topIt == _model->cards.end())
    {
        return;
    }

    CardModel& moved = movedIt->second;
    CardModel& previousTop = topIt->second;

    UndoModel undo;
    undo.movedCardId = moved.id;
    undo.fromZone = moved.zone;
    undo.fromPos = moved.homePos;
    undo.previousTrayTopId = previousTop.id;
    _undoManager.push(undo);

    previousTop.zone = undo.fromZone;
    previousTop.homePos = undo.fromPos;
    _view->setCardZOrder(previousTop.id, zoneToZOrder(previousTop.zone));
    _view->moveCard(previousTop.id, previousTop.homePos, kMoveDuration, nullptr);

    moved.zone = CardZone::Tray;
    moved.homePos = _model->trayTopPos;
    _view->setCardZOrder(moved.id, zoneToZOrder(moved.zone));

    _isAnimating = true;
    _view->moveCard(moved.id, _model->trayTopPos, kMoveDuration, [this, cardId]()
    {
        _model->trayTopCardId = cardId;
        _isAnimating = false;
        _view->setStatusText("Move success. Continue or Undo.");
    });
}

void GameController::onUndoClicked()
{
    if (_isAnimating || _model == nullptr || _view == nullptr)
    {
        return;
    }

    UndoModel undo;
    if (!_undoManager.pop(undo))
    {
        _view->setStatusText("No undo record.");
        return;
    }

    auto movedIt = _model->cards.find(undo.movedCardId);
    auto prevTopIt = _model->cards.find(undo.previousTrayTopId);
    if (movedIt == _model->cards.end() || prevTopIt == _model->cards.end())
    {
        return;
    }

    CardModel& moved = movedIt->second;
    CardModel& previousTop = prevTopIt->second;

    _isAnimating = true;

    moved.zone = undo.fromZone;
    moved.homePos = undo.fromPos;
    _view->setCardZOrder(moved.id, zoneToZOrder(moved.zone));

    previousTop.zone = CardZone::Tray;
    previousTop.homePos = _model->trayTopPos;
    _view->setCardZOrder(previousTop.id, zoneToZOrder(previousTop.zone));

    _view->moveCard(moved.id, moved.homePos, kMoveDuration, nullptr);
    _view->moveCard(previousTop.id, _model->trayTopPos, kMoveDuration, [this, previousTopId = previousTop.id]()
    {
        _model->trayTopCardId = previousTopId;
        _isAnimating = false;
        _view->setStatusText("Undo success.");
    });
}
