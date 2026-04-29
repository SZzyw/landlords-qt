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

    turnOrder.configure(robotLeft, robotRight, userPlayer);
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

std::array<Player *, 3> GameControll::players() const
{
    return {userPlayer, robotLeft, robotRight};
}

Card GameControll::tackOneCard()
{
    return deck.takeOneCard();
}

Cards GameControll::getSurplusCards()
{
    return deck.remainingCards();
}

void GameControll::resetCardData()
{
    deck.reset();
    robotLeft->clear();
    robotRight->clear();
    userPlayer->clear();
}

Player *GameControll::nextPlayer(Player *player) const
{
    return turnOrder.nextPlayer(player);
}

Player *GameControll::previousPlayer(Player *player) const
{
    return turnOrder.previousPlayer(player);
}
