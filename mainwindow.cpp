#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "buttongroup.h"

#include <QCloseEvent>
#include <QIcon>
#include <QPainter>
#include <QPushButton>
#include <QRandomGenerator>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , game(new GameControll(this))
    , roundStarter(game, &session)
    , buttonPanelDecider()
    , scoreRepository(QStringLiteral("score.txt"))
    , turnTimer(new TurnTimerController(this))
    , musicController(new MusicController(this))
    , specialAnimationRefreshTimer(new QTimer(this))
    , specialAnimationFinishTimer(new QTimer(this))
{
    ui->setupUi(this);

    bkImage.load(":/images/background-1.png");

    setWindowTitle(QStringLiteral("欢乐斗地主"));
    setWindowIcon(QIcon(":/images/logo.ico"));
    setFixedSize(bkImage.size());
    ui->centralwidget->setAttribute(Qt::WA_TranslucentBackground);
    ui->verticalLayout->removeWidget(ui->btnGroup);
    ui->btnGroup->setParent(ui->centralwidget);
    ui->btnGroup->setFixedSize(400, 70);
    ui->centralwidget->setStyleSheet("background: transparent;");
    ui->btnGroup->setStyleSheet("background: transparent;");

    session.setPlayers(game->getRobotLeft(), game->getRobotRight(), game->getUserPlayer());
    biddingController = std::make_unique<BiddingController>(game, &session, this);
    playController = std::make_unique<PlayController>(game, &session, this);

    renderer = std::make_unique<GameSceneRenderer>(
        GameSceneWidgets{
            ui->centralwidget,
            ui->btnGroup,
            ui->leftAvatarLabel,
            ui->rightAvatarLabel,
            ui->userAvatarLabel,
        },
        game);

    applyStoredScores();
    connect(ui->btnGroup, &ButtonGroup::startGame, this, &MainWindow::startNewGame);
    connect(ui->btnGroup, &ButtonGroup::betPoint, this, &MainWindow::handleBetPoint);
    connect(ui->btnGroup, &ButtonGroup::playHand, this, &MainWindow::playSelectedCards);
    connect(ui->btnGroup, &ButtonGroup::pass, this, &MainWindow::passCurrentTurn);
    connect(renderer->continueButton(), &QPushButton::clicked, this, &MainWindow::startNewGame);
    connect(turnTimer, &TurnTimerController::updated, this, &MainWindow::refreshUi);
    connect(turnTimer, &TurnTimerController::timedOut, this, &MainWindow::handleTurnTimeout);
    connect(specialAnimationRefreshTimer, &QTimer::timeout, this, &MainWindow::refreshUi);
    connect(specialAnimationFinishTimer, &QTimer::timeout, this, &MainWindow::handleSpecialAnimationFinished);
    specialAnimationRefreshTimer->setInterval(50);
    specialAnimationFinishTimer->setSingleShot(true);

    syncUi();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *ev)
{
    (void)ev;
    QPainter painter(this);
    painter.drawPixmap(rect(), bkImage);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    persistScores();
    QMainWindow::closeEvent(event);
}

void MainWindow::syncUi()
{
    updateSpecialAnimationTimer();
    updateButtons();
    musicController->sync(session);
    refreshUi();
}

void MainWindow::startTurnTimer(Player *player)
{
    if (!session.gameActive()
        || player == nullptr
        || session.waitingForNextRound()
        || session.waitingForGameStart()
        || session.specialAnimationActive()
        || session.showingGameResult()) {
        stopTurnTimer();
        return;
    }

    turnTimer->start(player);
}

void MainWindow::stopTurnTimer()
{
    turnTimer->stop();
}

void MainWindow::scheduleRobotBidTurn()
{
    scheduleRandomized(1000, 3001, [this]() {
        biddingController->runRobotBid();
    });
}

void MainWindow::scheduleRobotPlayTurn()
{
    scheduleRandomized(5000, 10001, [this]() {
        playController->runRobotTurn();
    });
}

void MainWindow::schedulePlayStart(Player *lord)
{
    scheduleDelayed(1000, [this, lord]() {
        biddingController->beginPlayingAfterBid(lord);
    });
}

void MainWindow::scheduleRoundResume()
{
    scheduleDelayed(1000, [this]() {
        playController->finishRoundPause();
    });
}

void MainWindow::scheduleGameFinish()
{
    scheduleDelayed(1000, [this]() {
        playController->finishGamePause();
    });
}

void MainWindow::scheduleSpecialAnimationFinish()
{
    if (!session.specialAnimationActive()) {
        return;
    }

    specialAnimationFinishTimer->start(session.specialAnimationDurationMs());
}

void MainWindow::refreshUi()
{
    renderer->render(session, *turnTimer);
}

void MainWindow::scheduleDelayed(int delayMs, const std::function<void()> &task)
{
    QTimer::singleShot(delayMs, this, [task]() {
        task();
    });
}

void MainWindow::scheduleRandomized(int minDelayMs,
                                    int maxDelayMsExclusive,
                                    const std::function<void()> &task)
{
    scheduleDelayed(QRandomGenerator::global()->bounded(minDelayMs, maxDelayMsExclusive), task);
}

void MainWindow::updateSpecialAnimationTimer()
{
    if (session.specialAnimationActive()) {
        if (!specialAnimationRefreshTimer->isActive()) {
            specialAnimationRefreshTimer->start();
        }
        return;
    }

    specialAnimationRefreshTimer->stop();
    specialAnimationFinishTimer->stop();
}

void MainWindow::updateButtons()
{
    ui->btnGroup->setVisible(buttonPanelDecider.isVisible(session));
    ui->btnGroup->selectPanel(buttonPanelDecider.resolvePanel(session, *game));
}

void MainWindow::applyStoredScores()
{
    ScoreSnapshot scores = scoreRepository.load();
    if (!scores.valid) {
        return;
    }

    const auto players = game->players();
    const int values[] = {scores.userScore, scores.leftScore, scores.rightScore};
    for (int i = 0; i < 3; ++i) {
        players[i]->setScore(values[i]);
    }
}

void MainWindow::persistScores() const
{
    const auto players = game->players();
    scoreRepository.save(ScoreSnapshot{
        players[0]->getScore(),
        players[1]->getScore(),
        players[2]->getScore(),
        true,
    });
}

void MainWindow::startNewGame()
{
    stopTurnTimer();
    specialAnimationRefreshTimer->stop();
    specialAnimationFinishTimer->stop();
    roundStarter.start();
    syncUi();
    startTurnTimer(session.bidPlayer());
}

void MainWindow::handleBetPoint(int bet)
{
    biddingController->handleBid(game->getUserPlayer(), bet);
}

void MainWindow::playSelectedCards()
{
    playController->playSelectedCards(renderer->selectedCards());
}

void MainWindow::passCurrentTurn()
{
    playController->passCurrentTurn();
}

void MainWindow::handleTurnTimeout(Player *player)
{
    if (!session.gameActive() || player == nullptr) {
        return;
    }

    if (session.biddingActive()) {
        biddingController->handleBid(player, 0);
        return;
    }

    playController->handleTurnTimeout(player);
}

void MainWindow::handleSpecialAnimationFinished()
{
    playController->finishSpecialAnimation();
}
