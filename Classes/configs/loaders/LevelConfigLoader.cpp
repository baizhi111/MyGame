#include "configs/loaders/LevelConfigLoader.h"

#include "base/CCData.h"
#include "base/CCDirector.h"
#include "platform/CCFileUtils.h"

#include "json/document.h"

USING_NS_CC;

namespace
{
bool isValidFace(int value)
{
    return value >= static_cast<int>(CardFaceType::CFT_ACE) && value < static_cast<int>(CardFaceType::CFT_NUM_CARD_FACE_TYPES);
}

bool isValidSuit(int value)
{
    return value >= static_cast<int>(CardSuitType::CST_CLUBS) && value < static_cast<int>(CardSuitType::CST_NUM_CARD_SUIT_TYPES);
}

bool parseCard(const rapidjson::Value& cardNode, LevelCardConfig& outCard)
{
    if (!cardNode.IsObject() || !cardNode.HasMember("CardFace") || !cardNode.HasMember("CardSuit") || !cardNode.HasMember("Position"))
    {
        return false;
    }

    const auto& posNode = cardNode["Position"];
    if (!posNode.IsObject() || !posNode.HasMember("x") || !posNode.HasMember("y"))
    {
        return false;
    }

    const int face = cardNode["CardFace"].GetInt();
    const int suit = cardNode["CardSuit"].GetInt();
    if (!isValidFace(face) || !isValidSuit(suit))
    {
        return false;
    }

    outCard.face = static_cast<CardFaceType>(face);
    outCard.suit = static_cast<CardSuitType>(suit);
    outCard.position = Vec2(posNode["x"].GetFloat(), posNode["y"].GetFloat());
    return true;
}
}

bool LevelConfigLoader::load(const std::string& filePath, LevelConfig& outConfig)
{
    outConfig.playfield.clear();
    outConfig.stack.clear();

    const std::string content = FileUtils::getInstance()->getStringFromFile(filePath);
    if (content.empty())
    {
        return false;
    }

    rapidjson::Document doc;
    doc.Parse(content.c_str());
    if (doc.HasParseError() || !doc.IsObject())
    {
        return false;
    }

    if (!doc.HasMember("Playfield") || !doc["Playfield"].IsArray() || !doc.HasMember("Stack") || !doc["Stack"].IsArray())
    {
        return false;
    }

    for (const auto& node : doc["Playfield"].GetArray())
    {
        LevelCardConfig card;
        if (!parseCard(node, card))
        {
            return false;
        }
        outConfig.playfield.push_back(card);
    }

    for (const auto& node : doc["Stack"].GetArray())
    {
        LevelCardConfig card;
        if (!parseCard(node, card))
        {
            return false;
        }
        outConfig.stack.push_back(card);
    }

    return !outConfig.stack.empty();
}

