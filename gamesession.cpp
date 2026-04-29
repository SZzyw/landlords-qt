#include "gamesession.h"

#include "player.h"

#include <QtAssert>

void GameSession::setPlayers(Player *left, Player *right, Player *user)
{
    leftPlayer = left;
    rightPlayer = right;
    userPlayer = user;
    clearRoundActions();
    clearBidActions();
    clearScoreDeltas();
}

void GameSession::resetForNewGame()
{
    clearBottomCards();
    clearPendingCards();
    clearCurrentPlayer();
    clearPendingPlayer();
    setBaseScore(1);
    setGameActive(true);
    setBiddingActive(true);
    setWaitingForGameStart(false);
    setWaitingForNextRound(false);
    setBidPlayer(userPlayer);
    setHighestBidder(nullptr);
    setHighestBid(0);
    setBidPassCount(0);
    setDisplayedBidScore(0);
    setShowingGameResult(false);
    clearGameResultImage();
    clearRoundActions();
    clearBidActions();
    clearScoreDeltas();
}

SeatState::PlayerSeat GameSession::seatOf(Player *player) const
{
    if (player == leftPlayer) {
        return SeatState::Left;
    }
    if (player == rightPlayer) {
        return SeatState::Right;
    }
    if (player == userPlayer) {
        return SeatState::User;
    }
    return SeatState::Unknown;
}

Cards GameSession::playedCardsFor(Player *player) const
{
    return seatState(player).playedCards;
}

bool GameSession::hasPassed(Player *player) const
{
    return seatState(player).passed;
}

void GameSession::clearRoundActions()
{
    leftSeat.clearRoundAction();
    rightSeat.clearRoundAction();
    userSeat.clearRoundAction();
}

void GameSession::clearPlayerAction(Player *player)
{
    seatState(player).clearRoundAction();
}

void GameSession::setPlayerPlayedCards(Player *player, const Cards &cards)
{
    SeatState &state = seatState(player);
    state.playedCards = cards;
    state.passed = false;
}

void GameSession::setPlayerPassed(Player *player)
{
    SeatState &state = seatState(player);
    state.playedCards.clear();
    state.passed = true;
}

SeatState::BidAction GameSession::bidActionFor(Player *player) const
{
    return seatState(player).bidAction;
}

void GameSession::clearBidActions()
{
    leftSeat.bidAction = SeatState::None;
    rightSeat.bidAction = SeatState::None;
    userSeat.bidAction = SeatState::None;
    setDisplayedBidScore(0);
}

void GameSession::clearBidAction(Player *player)
{
    seatState(player).bidAction = SeatState::None;
}

void GameSession::setBidAction(Player *player, SeatState::BidAction action)
{
    seatState(player).bidAction = action;
}

int GameSession::scoreDeltaFor(Player *player) const
{
    return seatState(player).scoreDelta;
}

void GameSession::clearScoreDeltas()
{
    leftSeat.scoreDelta = 0;
    rightSeat.scoreDelta = 0;
    userSeat.scoreDelta = 0;
}

void GameSession::setScoreDelta(Player *player, int delta)
{
    seatState(player).scoreDelta = delta;
}

bool GameSession::isHudVisible() const
{
    return gameActive() || showingGameResult();
}

const Cards &GameSession::bottomCards() const
{
    return m_bottomCards;
}

void GameSession::setBottomCards(const Cards &cards)
{
    m_bottomCards = cards;
}

void GameSession::clearBottomCards()
{
    m_bottomCards.clear();
}

const Cards &GameSession::pendingCards() const
{
    return m_pendingCards;
}

void GameSession::setPendingCards(const Cards &cards)
{
    m_pendingCards = cards;
}

void GameSession::clearPendingCards()
{
    m_pendingCards.clear();
}

Player *GameSession::currentPlayer() const
{
    return m_currentPlayer;
}

void GameSession::setCurrentPlayer(Player *player)
{
    m_currentPlayer = player;
}

void GameSession::clearCurrentPlayer()
{
    m_currentPlayer = nullptr;
}

Player *GameSession::pendingPlayer() const
{
    return m_pendingPlayer;
}

void GameSession::setPendingPlayer(Player *player)
{
    m_pendingPlayer = player;
}

void GameSession::clearPendingPlayer()
{
    m_pendingPlayer = nullptr;
}

int GameSession::baseScore() const
{
    return m_baseScore;
}

void GameSession::setBaseScore(int score)
{
    m_baseScore = score;
}

bool GameSession::gameActive() const
{
    return m_gameActive;
}

void GameSession::setGameActive(bool active)
{
    m_gameActive = active;
}

bool GameSession::biddingActive() const
{
    return m_biddingActive;
}

void GameSession::setBiddingActive(bool active)
{
    m_biddingActive = active;
}

bool GameSession::waitingForGameStart() const
{
    return m_waitingForGameStart;
}

void GameSession::setWaitingForGameStart(bool waiting)
{
    m_waitingForGameStart = waiting;
}

bool GameSession::waitingForNextRound() const
{
    return m_waitingForNextRound;
}

void GameSession::setWaitingForNextRound(bool waiting)
{
    m_waitingForNextRound = waiting;
}

Player *GameSession::bidPlayer() const
{
    return m_bidPlayer;
}

void GameSession::setBidPlayer(Player *player)
{
    m_bidPlayer = player;
}

Player *GameSession::highestBidder() const
{
    return m_highestBidder;
}

void GameSession::setHighestBidder(Player *player)
{
    m_highestBidder = player;
}

int GameSession::highestBid() const
{
    return m_highestBid;
}

void GameSession::setHighestBid(int bid)
{
    m_highestBid = bid;
}

int GameSession::bidPassCount() const
{
    return m_bidPassCount;
}

void GameSession::setBidPassCount(int count)
{
    m_bidPassCount = count;
}

void GameSession::incrementBidPassCount()
{
    ++m_bidPassCount;
}

int GameSession::displayedBidScore() const
{
    return m_displayedBidScore;
}

void GameSession::setDisplayedBidScore(int score)
{
    m_displayedBidScore = score;
}

bool GameSession::showingGameResult() const
{
    return m_showingGameResult;
}

void GameSession::setShowingGameResult(bool showing)
{
    m_showingGameResult = showing;
}

const QString &GameSession::gameResultImage() const
{
    return m_gameResultImage;
}

void GameSession::setGameResultImage(const QString &imagePath)
{
    m_gameResultImage = imagePath;
}

void GameSession::clearGameResultImage()
{
    m_gameResultImage.clear();
}

SeatState &GameSession::seatState(Player *player)
{
    switch (seatOf(player)) {
    case SeatState::Left:
        return leftSeat;
    case SeatState::Right:
        return rightSeat;
    case SeatState::User:
        return userSeat;
    case SeatState::Unknown:
        Q_ASSERT(false);
        return userSeat;
    }
    Q_ASSERT(false);
    return userSeat;
}

const SeatState &GameSession::seatState(Player *player) const
{
    switch (seatOf(player)) {
    case SeatState::Left:
        return leftSeat;
    case SeatState::Right:
        return rightSeat;
    case SeatState::User:
        return userSeat;
    case SeatState::Unknown:
        Q_ASSERT(false);
        return userSeat;
    }
    Q_ASSERT(false);
    return userSeat;
}
