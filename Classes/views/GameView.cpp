#include "views/GameView.h"

#include "utils/GameLayout.h"

#include <new>

USING_NS_CC;

GameView* GameView::create(const Size& visibleSize, const Vec2& origin)
{
    auto* ret = new (std::nothrow) GameView();
    if (ret && ret->init() && ret->initView(visibleSize, origin))
    {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool GameView::initView(const Size& visibleSize, const Vec2& origin)
{
    auto bg = LayerColor::create(Color4B(20, 78, 46, 255));
    addChild(bg, 0);

    _debugBoundsLayer = DrawNode::create();
    addChild(_debugBoundsLayer, 99);

    auto title = Label::createWithTTF("Tap-to-match + Undo Demo", "fonts/arial.ttf", 34);
    title->setPosition(Vec2(origin.x + visibleSize.width * 0.5f, origin.y + visibleSize.height - 46.0f));
    addChild(title, 3);

    _statusLabel = Label::createWithTTF("Rule: playfield card must be +/-1", "fonts/arial.ttf", 28);
    _statusLabel->setPosition(Vec2(origin.x + visibleSize.width * 0.5f, origin.y + visibleSize.height - 92.0f));
    _statusLabel->setColor(Color3B(255, 238, 160));
    addChild(_statusLabel, 3);

    const float stackBottom = origin.y;
    const float stackTop = stackBottom + GameLayout::kStackAreaHeight;
    const float playfieldBottom = stackTop;
    const float playfieldTop = playfieldBottom + GameLayout::kPlayfieldAreaHeight;

    auto playfieldMask = DrawNode::create();
    Vec2 playfieldRect[4] = {
        Vec2(origin.x, playfieldBottom),
        Vec2(origin.x + visibleSize.width, playfieldBottom),
        Vec2(origin.x + visibleSize.width, playfieldTop),
        Vec2(origin.x, playfieldTop)
    };
    playfieldMask->drawSolidPoly(playfieldRect, 4, Color4F(0.0f, 0.0f, 0.0f, 0.12f));
    addChild(playfieldMask, 1);

    auto stackMask = DrawNode::create();
    Vec2 stackRect[4] = {
        Vec2(origin.x, stackBottom),
        Vec2(origin.x + visibleSize.width, stackBottom),
        Vec2(origin.x + visibleSize.width, stackTop),
        Vec2(origin.x, stackTop)
    };
    stackMask->drawSolidPoly(stackRect, 4, Color4F(0.0f, 0.0f, 0.0f, 0.05f));
    addChild(stackMask, 1);

    auto trayLabel = Label::createWithTTF("Tray Top", "fonts/arial.ttf", 26);
    trayLabel->setPosition(Vec2(origin.x + visibleSize.width * 0.5f, origin.y + 500.0f));
    addChild(trayLabel, 3);

    auto handLabel = Label::createWithTTF("Hand", "fonts/arial.ttf", 26);
    handLabel->setPosition(Vec2(origin.x + 170.0f, origin.y + 300.0f));
    addChild(handLabel, 3);

    auto undoItem = MenuItemLabel::create(
        Label::createWithTTF("Undo", "fonts/arial.ttf", 36),
        [this](Ref*)
        {
            if (_onUndoClick)
            {
                _onUndoClick();
            }
        });
    undoItem->setColor(Color3B(255, 219, 111));
    undoItem->setPosition(Vec2(origin.x + visibleSize.width - 140.0f, origin.y + 110.0f));

    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 4);

    auto keyListener = EventListenerKeyboard::create();
    keyListener->onKeyReleased = [this](EventKeyboard::KeyCode code, Event*)
    {
        if (code == EventKeyboard::KeyCode::KEY_B)
        {
            toggleDebugBounds();
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyListener, this);

    return true;
}

void GameView::setOnCardClick(const std::function<void(int)>& callback)
{
    _onCardClick = callback;
}

void GameView::setOnUndoClick(const std::function<void()>& callback)
{
    _onUndoClick = callback;
}

void GameView::addCardNode(int cardId, Node* cardNode, const Vec2& pos, int zOrder, float scale)
{
    cardNode->setPosition(pos);
    cardNode->setScale(scale);
    addChild(cardNode, zOrder);

    _cardNodes[cardId] = cardNode;
    bindCardTouch(cardId, cardNode);
    refreshDebugBounds();
}

void GameView::moveCard(int cardId, const Vec2& to, float duration, const std::function<void()>& onDone)
{
    auto it = _cardNodes.find(cardId);
    if (it == _cardNodes.end())
    {
        if (onDone)
        {
            onDone();
        }
        return;
    }

    auto sequence = Sequence::create(
        MoveTo::create(duration, to),
        CallFunc::create([this, onDone]()
        {
            refreshDebugBounds();
            if (onDone)
            {
                onDone();
            }
        }),
        nullptr);

    it->second->runAction(sequence);
}

void GameView::setCardZOrder(int cardId, int zOrder)
{
    auto it = _cardNodes.find(cardId);
    if (it != _cardNodes.end())
    {
        it->second->setLocalZOrder(zOrder);
        refreshDebugBounds();
    }
}

Node* GameView::getCardNode(int cardId) const
{
    auto it = _cardNodes.find(cardId);
    if (it == _cardNodes.end())
    {
        return nullptr;
    }
    return it->second;
}

void GameView::setStatusText(const std::string& text)
{
    if (_statusLabel)
    {
        _statusLabel->setString(text);
    }
}

void GameView::toggleDebugBounds()
{
    _debugBoundsEnabled = !_debugBoundsEnabled;
    setStatusText(_debugBoundsEnabled ? "Debug bounds ON (press B to hide)" : "Debug bounds OFF");
    refreshDebugBounds();
}

void GameView::refreshDebugBounds()
{
    if (_debugBoundsLayer == nullptr)
    {
        return;
    }

    _debugBoundsLayer->clear();
    if (!_debugBoundsEnabled)
    {
        return;
    }

    for (const auto& pair : _cardNodes)
    {
        const Rect rect = pair.second->getBoundingBox();
        Vec2 pts[4] = {
            Vec2(rect.getMinX(), rect.getMinY()),
            Vec2(rect.getMaxX(), rect.getMinY()),
            Vec2(rect.getMaxX(), rect.getMaxY()),
            Vec2(rect.getMinX(), rect.getMaxY())
        };
        _debugBoundsLayer->drawPoly(pts, 4, true, Color4F(1.0f, 0.15f, 0.15f, 1.0f));
    }
}

void GameView::bindCardTouch(int cardId, Node* cardNode)
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [cardNode](Touch* touch, Event*)
    {
        Rect rect = cardNode->getBoundingBox();
        return rect.containsPoint(touch->getLocation());
    };

    listener->onTouchEnded = [this, cardId](Touch*, Event*)
    {
        if (_onCardClick)
        {
            _onCardClick(cardId);
        }
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardNode);
}
