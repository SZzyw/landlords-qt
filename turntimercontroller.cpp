#include "turntimercontroller.h"

#include <QTimer>

TurnTimerController::TurnTimerController(QObject *parent)
    : QObject(parent)
    , timer(new QTimer(this))
    , currentPlayer(nullptr)
    , remainingSeconds(0)
    , active(false)
{
    timer->setInterval(1000);
    connect(timer, &QTimer::timeout, this, &TurnTimerController::handleTick);
}

void TurnTimerController::start(Player *player, int seconds)
{
    currentPlayer = player;
    remainingSeconds = seconds;
    active = player != nullptr && seconds > 0;
    if (active) {
        timer->start();
    } else {
        timer->stop();
    }
    emit updated();
}

void TurnTimerController::stop()
{
    timer->stop();
    currentPlayer = nullptr;
    remainingSeconds = 0;
    active = false;
}

bool TurnTimerController::isActive() const
{
    return active;
}

Player *TurnTimerController::player() const
{
    return currentPlayer;
}

int TurnTimerController::secondsLeft() const
{
    return remainingSeconds;
}

void TurnTimerController::handleTick()
{
    if (!active) {
        return;
    }

    --remainingSeconds;
    if (remainingSeconds <= 0) {
        Player *player = currentPlayer;
        stop();
        emit timedOut(player);
        return;
    }

    emit updated();
}
