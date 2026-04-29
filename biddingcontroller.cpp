#include "biddingcontroller.h"

#include "gameflowhost.h"
#include "gamesession.h"
#include "gamecontroll.h"
#include "player.h"

#include <QRandomGenerator>

namespace {

template <typename RobotScheduler>
void resumeTurn(GameFlowHost *host, GameControll *game, Player *player, RobotScheduler scheduleRobotTurn)
{
    host->syncUi();
    host->startTurnTimer(player);

    if (player != nullptr && player != game->getUserPlayer()) {
        scheduleRobotTurn();
    }
}

} // namespace

BiddingController::BiddingController(GameControll *game, GameSession *session, GameFlowHost *host)
    : game(game)
    , session(session)
    , host(host)
{
}

bool BiddingController::handleBid(Player *player, int bet)
{
    if (!session->gameActive()
        || !session->biddingActive()
        || session->waitingForGameStart()
        || player != session->bidPlayer()) {
        return false;
    }

    if (bet > 0 && bet <= session->highestBid()) {
        return false;
    }

    host->stopTurnTimer();

    if (bet > 0) {
        SeatState::BidAction action = session->highestBid() == 0
            ? SeatState::CallLord
            : SeatState::RobLord;
        session->setHighestBid(bet);
        session->setHighestBidder(player);
        session->setBaseScore(bet);
        session->setBidPassCount(0);
        session->setDisplayedBidScore(bet);
        session->setBidAction(player, action);
    } else {
        session->incrementBidPassCount();
        session->setBidAction(player, SeatState::NoRob);
    }

    host->syncUi();

    if (bet == 3) {
        prepareStartPlaying(session->highestBidder());
        return true;
    }

    if (session->highestBidder() != nullptr && session->bidPassCount() >= 2) {
        prepareStartPlaying(session->highestBidder());
        return true;
    }

    if (session->highestBidder() == nullptr && session->bidPassCount() >= 3) {
        session->setHighestBidder(chooseRobotLord());
        session->setHighestBid(1);
        session->setBaseScore(1);
        session->setDisplayedBidScore(1);
        prepareStartPlaying(session->highestBidder());
        return true;
    }

    advanceBidTurn();
    return true;
}

void BiddingController::runRobotBid()
{
    if (!session->gameActive()
        || !session->biddingActive()
        || session->waitingForGameStart()
        || session->bidPlayer() == nullptr
        || session->bidPlayer() == game->getUserPlayer()) {
        return;
    }

    handleBid(session->bidPlayer(), chooseRobotBid(session->bidPlayer()));
}

void BiddingController::beginPlayingAfterBid(Player *lord)
{
    if (!lord || !session->gameActive() || !session->waitingForGameStart()) {
        return;
    }

    session->setBiddingActive(false);
    session->setWaitingForGameStart(false);
    assignLord(lord);
    session->setCurrentPlayer(lord);
    session->clearPendingPlayer();
    session->clearPendingCards();
    session->clearBidActions();
    resumeTurn(host, game, session->currentPlayer(), [this]() {
        host->scheduleRobotPlayTurn();
    });
}

void BiddingController::advanceBidTurn()
{
    if (!session->bidPlayer()) {
        return;
    }

    session->setBidPlayer(game->nextPlayer(session->bidPlayer()));
    session->clearBidAction(session->bidPlayer());
    resumeTurn(host, game, session->bidPlayer(), [this]() {
        host->scheduleRobotBidTurn();
    });
}

int BiddingController::chooseRobotBid(Player *player) const
{
    int minBid = session->highestBid() + 1;
    if (minBid > 3) {
        return 0;
    }

    int strength = 0;
    Cards cards = player->getCards();
    for (const Card &card : cards.SortCard(Cards::Asc)) {
        if (card.getPoint() >= Card::Card_A) {
            strength += static_cast<int>(card.getPoint()) - static_cast<int>(Card::Card_A) + 2;
        }
    }
    for (int point = Card::Card_3; point <= Card::Card_2; ++point) {
        if (cards.PointCount(static_cast<Card::CardPoint>(point)) == 4) {
            strength += 4;
        }
    }
    if (cards.PointCount(Card::Card_SJ) == 1 && cards.PointCount(Card::Card_BJ) == 1) {
        strength += 6;
    }

    int roll = QRandomGenerator::global()->bounded(100);
    if (strength + roll / 10 < 8 + session->highestBid() * 2) {
        return 0;
    }

    if (minBid == 3 || roll > 76) {
        return 3;
    }
    return minBid;
}

void BiddingController::prepareStartPlaying(Player *lord)
{
    if (!lord) {
        return;
    }

    session->setWaitingForGameStart(true);
    session->setBidPlayer(nullptr);
    host->syncUi();
    host->schedulePlayStart(lord);
}

void BiddingController::assignLord(Player *lord)
{
    for (Player *player : game->players()) {
        player->setRole(Player::Farmer);
    }
    lord->setRole(Player::Lord);
    Cards bottomCards = session->bottomCards();
    lord->storeDispatchCard(bottomCards);
}

Player *BiddingController::chooseRobotLord() const
{
    auto evaluate = [](Player *player) {
        int score = 0;
        Cards cards = player->getCards();
        for (const Card &card : cards.SortCard(Cards::Asc)) {
            if (card.getPoint() >= Card::Card_A) {
                score += static_cast<int>(card.getPoint());
            }
        }
        return score;
    };

    return evaluate(game->getRobotLeft()) >= evaluate(game->getRobotRight())
        ? static_cast<Player *>(game->getRobotLeft())
        : static_cast<Player *>(game->getRobotRight());
}
