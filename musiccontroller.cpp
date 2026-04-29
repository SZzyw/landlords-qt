#include "musiccontroller.h"

#include "gamesession.h"

#include <QMediaPlayer>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioOutput>
#else
#include <QMediaContent>
#endif

MusicController::MusicController(QObject *parent)
    : QObject(parent)
    , player(new QMediaPlayer(this))
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    , audioOutput(new QAudioOutput(this))
#endif
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    audioOutput->setVolume(0.5f);
    player->setAudioOutput(audioOutput);
#else
    player->setVolume(50);
#endif

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    connect(player,
            &QMediaPlayer::mediaStatusChanged,
            this,
            &MusicController::handleMediaStatusChanged);
#endif
}

void MusicController::sync(const GameSession &session)
{
    Cue targetCue = WelcomeLoop;
    if (session.showingGameResult()) {
        switch (session.gameResultOutcome()) {
        case GameSession::UserWon:
            targetCue = WinOnce;
            break;
        case GameSession::UserLost:
            targetCue = LoseOnce;
            break;
        case GameSession::NoOutcome:
            targetCue = None;
            break;
        }
    } else if (session.gameActive()) {
        targetCue = NormalLoop;
    }

    if (targetCue == currentCue) {
        return;
    }

    if (targetCue == None) {
        stop();
        return;
    }

    playCue(targetCue);
}

void MusicController::playCue(Cue cue)
{
    currentCue = cue;
    const bool shouldLoop = cueShouldLoop(cue);
    const QUrl source = cueUrl(cue);

    player->stop();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    player->setLoops(shouldLoop ? QMediaPlayer::Infinite : QMediaPlayer::Once);
    player->setSource(source);
#else
    loopCurrentCue = shouldLoop;
    player->setMedia(QMediaContent(source));
#endif
    player->play();
}

QUrl MusicController::cueUrl(Cue cue) const
{
    switch (cue) {
    case WelcomeLoop:
        return QUrl(QStringLiteral("qrc:/music/MusicEx_Welcome.mp3"));
    case NormalLoop:
        return QUrl(QStringLiteral("qrc:/music/MusicEx_Normal.mp3"));
    case WinOnce:
        return QUrl(QStringLiteral("qrc:/music/MusicEx_Win.mp3"));
    case LoseOnce:
        return QUrl(QStringLiteral("qrc:/music/MusicEx_Lose.mp3"));
    case None:
        break;
    }

    return {};
}

bool MusicController::cueShouldLoop(Cue cue) const
{
    return cue == WelcomeLoop || cue == NormalLoop;
}

void MusicController::stop()
{
    currentCue = None;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    player->setLoops(QMediaPlayer::Once);
#else
    loopCurrentCue = false;
#endif
    player->stop();
}

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
void MusicController::handleMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (!loopCurrentCue || status != QMediaPlayer::EndOfMedia) {
        return;
    }

    player->setPosition(0);
    player->play();
}
#endif
