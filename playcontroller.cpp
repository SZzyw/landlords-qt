#include "playcontroller.h"

#include "gameflowhost.h"
#include "gamesession.h"
#include "gamecontroll.h"
#include "handlogic.h"
#include "player.h"

namespace {

constexpr int BombAnimationDurationMs = 720;
constexpr int PlaneAnimationDurationMs = 900;

}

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
        || session->specialAnimationActive()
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
        || session->specialAnimationActive()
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
        || session->specialAnimationActive()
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
    resumeCurrentTurn();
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

void PlayController::finishSpecialAnimation()
{
    if (!session->gameActive() || !session->specialAnimationActive()) {
        return;
    }

    Player *lastPlayer = session->pendingPlayer();
    const bool playerWon = lastPlayer != nullptr && lastPlayer->getCards().isEmpty();
    session->clearSpecialAnimation();

    if (playerWon) {
        finishGame(lastPlayer);
        return;
    }

    resumeCurrentTurn();
}

void PlayController::handleTurnTimeout(Player *player)
{
    if (!session->gameActive()
        || session->biddingActive()
        || session->specialAnimationActive()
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

    const bool playerWon = player->getCards().isEmpty();
    const GameSession::SpecialAnimationType animationType = specialAnimationFor(cards);

    if (playerWon) {
        session->setWaitingForNextRound(true);
    } else {
        advanceToNextPlayer();
    }

    if (animationType != GameSession::NoSpecialAnimation) {
        const int durationMs = animationType == GameSession::BombAnimation
            ? BombAnimationDurationMs
            : PlaneAnimationDurationMs;
        session->startSpecialAnimation(animationType, durationMs);
        host->syncUi();
        host->scheduleSpecialAnimationFinish();
        return;
    }

    if (playerWon) {
        host->syncUi();
        host->scheduleGameFinish();
        return;
    }

    resumeCurrentTurn();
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

    resumeCurrentTurn();
}

void PlayController::advanceToNextPlayer()
{
    if (!session->currentPlayer()) {
        return;
    }

    session->setCurrentPlayer(game->nextPlayer(session->currentPlayer()));
    session->clearPlayerAction(session->currentPlayer());
}

void PlayController::resumeCurrentTurn()
{
    host->syncUi();
    host->startTurnTimer(session->currentPlayer());

    if (session->gameActive()
        && session->currentPlayer() != nullptr
        && session->currentPlayer() != game->getUserPlayer()) {
        host->scheduleRobotPlayTurn();
    }
}

void PlayController::finishGame(Player *winner)
{
    host->stopTurnTimer();
    session->setGameActive(false);
    session->setBiddingActive(false);
    session->setWaitingForGameStart(false);
    session->setWaitingForNextRound(false);
    session->clearSpecialAnimation();
    session->clearCurrentPlayer();
    session->setPendingPlayer(winner);

    bool lordWin = winner->getRole() == Player::Lord;
    for (Player *player : game->players()) {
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
    session->setGameResultOutcome(userWon ? GameSession::UserWon : GameSession::UserLost);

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

GameSession::SpecialAnimationType PlayController::specialAnimationFor(const Cards &cards) const
{
    const HandInfo handInfo = HandLogic::analyze(cards);
    if (handInfo.type == HandInfo::Bomb || handInfo.type == HandInfo::JokerBomb) {
        return GameSession::BombAnimation;
    }
    if (handInfo.type == HandInfo::Plane) {
        return GameSession::PlaneAnimation;
    }
    return GameSession::NoSpecialAnimation;
}
