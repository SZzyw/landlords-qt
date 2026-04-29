#include "seatstate.h"

SeatState::SeatState()
    : passed(false)
    , bidAction(SeatState::None)
    , scoreDelta(0)
{
}

void SeatState::clearRoundAction()
{
    playedCards.clear();
    passed = false;
}
