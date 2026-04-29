#include "buttonpaneldecider.h"

ButtonPanelDecider::ButtonPanelDecider()
{
}

ButtonGroup::Panel ButtonPanelDecider::resolvePanel(const GameSession &session, const GameControll &game) const
{
    if (!session.gameActive()) {
        return session.showingGameResult() ? ButtonGroup::Empty : ButtonGroup::Start;
    }

    if (session.waitingForNextRound() || session.waitingForGameStart() || session.specialAnimationActive()) {
        return ButtonGroup::Empty;
    }

    if (session.biddingActive()) {
        return session.bidPlayer() == game.getUserPlayer() ? ButtonGroup::CallLord : ButtonGroup::Empty;
    }

    if (session.currentPlayer() == nullptr) {
        return ButtonGroup::CallLord;
    }

    if (session.currentPlayer() != game.getUserPlayer()) {
        return ButtonGroup::Empty;
    }

    if (session.pendingCards().isEmpty()
        || session.pendingPlayer() == nullptr
        || session.pendingPlayer() == session.currentPlayer()) {
        return ButtonGroup::PlayCard;
    }

    return ButtonGroup::PassOrPlay;
}

bool ButtonPanelDecider::isVisible(const GameSession &session) const
{
    if (session.gameActive()) {
        return true;
    }

    return !session.showingGameResult();
}
