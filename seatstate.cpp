#include "seatstate.h"

SeatState::SeatState()
    : m_passed(false)
    , m_bidAction(SeatState::None)
    , m_scoreDelta(0)
{
}

void SeatState::clearRoundAction()
{
    m_playedCards.clear();
    m_passed = false;
}

const Cards &SeatState::playedCards() const
{
    return m_playedCards;
}

void SeatState::setPlayedCards(const Cards &cards)
{
    m_playedCards = cards;
    m_passed = false;
}

bool SeatState::hasPassed() const
{
    return m_passed;
}

void SeatState::markPassed()
{
    m_playedCards.clear();
    m_passed = true;
}

SeatState::BidAction SeatState::bidAction() const
{
    return m_bidAction;
}

void SeatState::setBidAction(SeatState::BidAction action)
{
    m_bidAction = action;
}

void SeatState::clearBidAction()
{
    m_bidAction = SeatState::None;
}

int SeatState::scoreDelta() const
{
    return m_scoreDelta;
}

void SeatState::setScoreDelta(int delta)
{
    m_scoreDelta = delta;
}

void SeatState::clearScoreDelta()
{
    m_scoreDelta = 0;
}
