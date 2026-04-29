#include "gameroundstarter.h"

#include "player.h"

GameRoundStarter::GameRoundStarter(GameControll *game, GameSession *session)
    : game(game)
    , session(session)
{
}

void GameRoundStarter::start()
{
    session->resetForNewGame();
    game->resetCardData();
    resetRoles();
    dealCards();
}

void GameRoundStarter::resetRoles()
{
    game->getRobotLeft()->setRole(Player::Farmer);
    game->getRobotRight()->setRole(Player::Farmer);
    game->getUserPlayer()->setRole(Player::Farmer);
}

void GameRoundStarter::dealCards()
{
    Player *players[] = {
        game->getUserPlayer(),
        game->getRobotLeft(),
        game->getRobotRight(),
    };

    for (int round = 0; round < 17; ++round) {
        for (Player *player : players) {
            player->storeDispatchCard(game->tackOneCard());
        }
    }

    session->setBottomCards(game->getSurplusCards());
}
