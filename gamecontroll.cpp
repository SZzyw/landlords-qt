#include "gamecontroll.h"

#include <QRandomGenerator>

GameControll::GameControll(QObject *parent)
    : QObject(parent)
    , robotLeft(nullptr)
    , robotRight(nullptr)
    , userPlayer(nullptr)
{
    initializePlayers();
}

void GameControll::initializePlayers()
{
    robotLeft = new Robot(this);
    robotRight = new Robot(this);
    userPlayer = new UserPlayer(this);

    robotLeft->setSex(static_cast<Player::Sex>(QRandomGenerator::global()->bounded(2)));
    robotRight->setSex(static_cast<Player::Sex>(QRandomGenerator::global()->bounded(2)));
    userPlayer->setSex(static_cast<Player::Sex>(QRandomGenerator::global()->bounded(2)));

    userPlayer->setPrevPlayer(robotLeft);
    userPlayer->setNextPlayer(robotRight);
    robotLeft->setPrevPlayer(robotRight);
    robotLeft->setNextPlayer(userPlayer);
    robotRight->setPrevPlayer(userPlayer);
    robotRight->setNextPlayer(robotLeft);
}

Robot *GameControll::getRobotLeft() const
{
    return robotLeft;
}

Robot *GameControll::getRobotRight() const
{
    return robotRight;
}

UserPlayer *GameControll::getUserPlayer() const
{
    return userPlayer;
}

void GameControll::initAllCards()
{
    allCards.clear();
    for (int i = Card::Card_Begin + 1; i < Card::Card_SJ; ++i) {
        for (int j = Card::CardSuit_Begin + 1; j < Card::CardSuit_End; ++j) {
            Card card(static_cast<Card::CardPoint>(i), static_cast<Card::CardSuit>(j));
            allCards.add(card);
        }
    }
    allCards.add(Card(Card::Card_SJ, Card::CardSuit_End));
    allCards.add(Card(Card::Card_BJ, Card::CardSuit_End));
}

Card GameControll::tackOneCard()
{
    return allCards.TakeRandCard();
}

Cards GameControll::getSurplusCards()
{
    return allCards;
}

void GameControll::resetCardData()
{
    initAllCards();
    robotLeft->clear();
    robotRight->clear();
    userPlayer->clear();
}
