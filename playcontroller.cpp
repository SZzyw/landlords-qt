#include "playcontroller.h"

#include "gameflowhost.h"
#include "gamesession.h"
#include "gamecontroll.h"
#include "handlogic.h"
#include "player.h"

PlayController::PlayController(GameControll *game, GameSession *session, GameFlowHost *host)
    : game(game)
    , session(session)
    , host(host)
{
}

bool PlayController::playSelectedCards(const Cards &cards)
{
    if (!session->gameActive()
        || session->waitingForNextRound()
        || session->currentPlayer() != game->getUserPlayer()) {
        return false;
    }

    if (cards.isEmpty() || !canCurrentPlayerPlay(cards)) {
        return false;
    }

    playCards(game->getUserPlayer(), cards);
    return true;
}

bool PlayController::passCurrentTurn()
{
    if (!session->gameActive()
        || session->waitingForNextRound()
        || session->currentPlayer() != game->getUserPlayer()) {
        return false;
    }
    if (session->pendingCards().isEmpty()
        || session->pendingPlayer() == nullptr
        || session->pendingPlayer() == session->currentPlayer()) {
        return false;
    }

    passPlayer(game->getUserPlayer());
    return true;
}

void PlayController::runRobotTurn()
{
    if (!session->gameActive()
        || session->waitingForNextRound()
        || session->currentPlayer() == nullptr
        || session->currentPlayer() == game->getUserPlayer()) {
        return;
    }

    if (session->pendingPlayer() == session->currentPlayer()) {
        session->clearPendingCards();
        session->clearPendingPlayer();
        session->clearRoundActions();
    }

    Cards cards = HandLogic::chooseRobotCards(session->currentPlayer()->getCards(),
                                              session->pendingCards(),
                                              session->currentPlayer(),
                                              session->pendingPlayer());
    if (!cards.isEmpty() && canCurrentPlayerPlay(cards)) {
        playCards(session->currentPlayer(), cards);
    } else {
        passPlayer(session->currentPlayer());
    }
}

void PlayController::finishRoundPause()
{
    if (!session->gameActive() || !session->waitingForNextRound()) {
        return;
    }

    session->setWaitingForNextRound(false);
    session->clearRoundActions();
    host->syncUi();
    host->startTurnTimer(session->currentPlayer());

    if (session->currentPlayer() != game->getUserPlayer()) {
        host->scheduleRobotPlayTurn();
    }
}

void PlayController::finishGamePause()
{
    if (!session->gameActive()
        || !session->waitingForNextRound()
        || session->pendingPlayer() == nullptr) {
        return;
    }

    finishGame(session->pendingPlayer());
}

void PlayController::handleTurnTimeout(Player *player)
{
    if (!session->gameActive()
        || session->biddingActive()
        || player == nullptr
        || session->currentPlayer() != player) {
        return;
    }

    passPlayer(player);
}

void PlayController::playCards(Player *player, const Cards &cards)
{
    host->stopTurnTimer();
    player->PlayHand(cards);
    session->setPendingCards(cards);
    session->setPendingPlayer(player);
    session->setPlayerPlayedCards(player, cards);

    if (player->getCards().isEmpty()) {
        session->setWaitingForNextRound(true);
        host->syncUi();
        host->scheduleGameFinish();
        return;
    }

    advanceToNextPlayer();
    host->syncUi();
    host->startTurnTimer(session->currentPlayer());

    if (session->currentPlayer() != game->getUserPlayer()) {
        host->scheduleRobotPlayTurn();
    }
}

void PlayController::passPlayer(Player *player)
{
    host->stopTurnTimer();
    session->setPlayerPassed(player);
    advanceToNextPlayer();

    if (session->currentPlayer() == session->pendingPlayer()) {
        session->clearPendingCards();
        session->clearPendingPlayer();
        session->setWaitingForNextRound(true);
        host->syncUi();
        host->scheduleRoundResume();
        return;
    }

    host->syncUi();
    host->startTurnTimer(session->currentPlayer());

    if (session->gameActive() && session->currentPlayer() != game->getUserPlayer()) {
        host->scheduleRobotPlayTurn();
    }
}

void PlayController::advanceToNextPlayer()
{
    if (!session->currentPlayer()) {
        return;
    }

    session->setCurrentPlayer(game->nextPlayer(session->currentPlayer()));
    session->clearPlayerAction(session->currentPlayer());
}

void PlayController::finishGame(Player *winner)
{
    host->stopTurnTimer();
    session->setGameActive(false);
    session->setBiddingActive(false);
    session->setWaitingForGameStart(false);
    session->setWaitingForNextRound(false);
    session->clearCurrentPlayer();
    session->setPendingPlayer(winner);

    bool lordWin = winner->getRole() == Player::Lord;
    Player *players[] = {game->getUserPlayer(), game->getRobotLeft(), game->getRobotRight()};
    for (Player *player : players) {
        int delta = 0;
        if (player->getRole() == Player::Lord) {
            delta = lordWin ? session->baseScore() * 2 : -session->baseScore() * 2;
        } else {
            delta = lordWin ? -session->baseScore() : session->baseScore();
        }
        player->setScore(player->getScore() + delta);
        session->setScoreDelta(player, delta);
    }

    bool userIsLord = game->getUserPlayer()->getRole() == Player::Lord;
    bool userWon = userIsLord == lordWin;
    if (userIsLord) {
        session->setGameResultImage(userWon ? ":/images/lord_win.png" : ":/images/lord_fail.png");
    } else {
        session->setGameResultImage(userWon ? ":/images/farmer_win.png" : ":/images/farmer_fail.png");
    }

    session->setShowingGameResult(true);
    session->clearBottomCards();
    session->clearPendingCards();
    session->clearRoundActions();
    session->clearBidActions();
    host->syncUi();
}

bool PlayController::canCurrentPlayerPlay(const Cards &cards) const
{
    if (!HandLogic::analyze(cards).isValid()) {
        return false;
    }
    if (session->pendingCards().isEmpty()
        || session->pendingPlayer() == nullptr
        || session->pendingPlayer() == session->currentPlayer()) {
        return true;
    }
    return HandLogic::canBeat(cards, session->pendingCards());
}
