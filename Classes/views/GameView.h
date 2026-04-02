#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"

#include <functional>
#include <string>
#include <unordered_map>

class GameView : public cocos2d::Node
{
public:
    static GameView* create(const cocos2d::Size& visibleSize, const cocos2d::Vec2& origin);

    bool initView(const cocos2d::Size& visibleSize, const cocos2d::Vec2& origin);

    void setOnCardClick(const std::function<void(int)>& callback);
    void setOnUndoClick(const std::function<void()>& callback);

    void addCardNode(int cardId, cocos2d::Node* cardNode, const cocos2d::Vec2& pos, int zOrder, float scale);
    void moveCard(int cardId, const cocos2d::Vec2& to, float duration, const std::function<void()>& onDone);
    void setCardZOrder(int cardId, int zOrder);
    cocos2d::Node* getCardNode(int cardId) const;

    void setStatusText(const std::string& text);

private:
    void bindCardTouch(int cardId, cocos2d::Node* cardNode);
    void toggleDebugBounds();
    void refreshDebugBounds();

    std::function<void(int)> _onCardClick;
    std::function<void()> _onUndoClick;

    cocos2d::Label* _statusLabel = nullptr;
    std::unordered_map<int, cocos2d::Node*> _cardNodes;
    cocos2d::DrawNode* _debugBoundsLayer = nullptr;
    bool _debugBoundsEnabled = false;
};

#endif
