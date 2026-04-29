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
    for (Player *player : game->players()) {
        player->setRole(Player::Farmer);
    }
}

void GameRoundStarter::dealCards()
{
    for (int round = 0; round < 17; ++round) {
        for (Player *player : game->players()) {
            player->storeDispatchCard(game->tackOneCard());
        }
    }

    session->setBottomCards(game->getSurplusCards());
}
