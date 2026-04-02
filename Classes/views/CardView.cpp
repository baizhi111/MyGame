#include "views/CardView.h"

#include <string>

USING_NS_CC;

namespace
{
std::string faceToText(CardFaceType face)
{
    switch (face)
    {
    case CardFaceType::CFT_ACE:
        return "A";
    case CardFaceType::CFT_JACK:
        return "J";
    case CardFaceType::CFT_QUEEN:
        return "Q";
    case CardFaceType::CFT_KING:
        return "K";
    default:
        return StringUtils::format("%d", static_cast<int>(face) + 1);
    }
}

bool isBlackSuit(CardSuitType suit)
{
    return suit == CardSuitType::CST_CLUBS || suit == CardSuitType::CST_SPADES;
}

std::string faceToSmallTexture(CardFaceType face, bool black)
{
    const char* color = black ? "black" : "red";
    return StringUtils::format("res/number/small_%s_%s.png", color, faceToText(face).c_str());
}

std::string suitToTexture(CardSuitType suit)
{
    static const char* kSuitFiles[] = {
        "res/suits/club.png",
        "res/suits/diamond.png",
        "res/suits/heart.png",
        "res/suits/spade.png"
    };
    return kSuitFiles[static_cast<int>(suit)];
}
}

Node* CardView::create(CardSuitType suit, CardFaceType face)
{
    auto base = Sprite::create("res/card_general.png");
    if (base == nullptr)
    {
        return Node::create();
    }

    const bool black = isBlackSuit(suit);
    const Size size = base->getContentSize();

    auto centerSuit = Sprite::create(suitToTexture(suit));
    if (centerSuit != nullptr)
    {
        centerSuit->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f + 12.0f));
        centerSuit->setScale(0.88f);
        base->addChild(centerSuit, 2);
    }

    auto topLeftFace = Sprite::create(faceToSmallTexture(face, black));
    if (topLeftFace != nullptr)
    {
        topLeftFace->setAnchorPoint(Vec2(0.0f, 1.0f));
        topLeftFace->setPosition(Vec2(12.0f, size.height - 12.0f));
        base->addChild(topLeftFace, 2);
    }

    auto topLeftSuit = Sprite::create(suitToTexture(suit));
    if (topLeftSuit != nullptr)
    {
        topLeftSuit->setAnchorPoint(Vec2(0.0f, 1.0f));
        topLeftSuit->setPosition(Vec2(18.0f, size.height - 40.0f));
        topLeftSuit->setScale(0.33f);
        base->addChild(topLeftSuit, 2);
    }

    auto bottomRightFace = Sprite::create(faceToSmallTexture(face, black));
    if (bottomRightFace != nullptr)
    {
        bottomRightFace->setAnchorPoint(Vec2(1.0f, 0.0f));
        bottomRightFace->setPosition(Vec2(size.width - 12.0f, 12.0f));
        base->addChild(bottomRightFace, 2);
    }

    auto bottomRightSuit = Sprite::create(suitToTexture(suit));
    if (bottomRightSuit != nullptr)
    {
        bottomRightSuit->setAnchorPoint(Vec2(1.0f, 0.0f));
        bottomRightSuit->setPosition(Vec2(size.width - 18.0f, 40.0f));
        bottomRightSuit->setScale(0.33f);
        base->addChild(bottomRightSuit, 2);
    }

    return base;
}
