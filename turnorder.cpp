#include "turnorder.h"

#include <QtAssert>

TurnOrder::TurnOrder()
    : leftPlayer(nullptr)
    , rightPlayer(nullptr)
    , userPlayer(nullptr)
{
}

void TurnOrder::configure(Player *left, Player *right, Player *user)
{
    leftPlayer = left;
    rightPlayer = right;
    userPlayer = user;
}

Player *TurnOrder::nextPlayer(Player *player) const
{
    if (player == userPlayer) {
        return rightPlayer;
    }
    if (player == rightPlayer) {
        return leftPlayer;
    }
    if (player == leftPlayer) {
        return userPlayer;
    }

    Q_ASSERT(false);
    return userPlayer;
}

Player *TurnOrder::previousPlayer(Player *player) const
{
    if (player == userPlayer) {
        return leftPlayer;
    }
    if (player == leftPlayer) {
        return rightPlayer;
    }
    if (player == rightPlayer) {
        return userPlayer;
    }

    Q_ASSERT(false);
    return userPlayer;
}
