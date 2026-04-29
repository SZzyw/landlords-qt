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
    updateButtons();
    refreshUi();
}

void MainWindow::startTurnTimer(Player *player)
{
    if (!session.gameActive()
        || player == nullptr
        || session.waitingForNextRound()
        || session.waitingForGameStart()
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
    int delay = QRandomGenerator::global()->bounded(1000, 3001);
    QTimer::singleShot(delay, this, [this]() {
        biddingController->runRobotBid();
    });
}

void MainWindow::scheduleRobotPlayTurn()
{
    int delay = QRandomGenerator::global()->bounded(5000, 10001);
    QTimer::singleShot(delay, this, [this]() {
        playController->runRobotTurn();
    });
}

void MainWindow::schedulePlayStart(Player *lord)
{
    QTimer::singleShot(1000, this, [this, lord]() {
        biddingController->beginPlayingAfterBid(lord);
    });
}

void MainWindow::scheduleRoundResume()
{
    QTimer::singleShot(1000, this, [this]() {
        playController->finishRoundPause();
    });
}

void MainWindow::scheduleGameFinish()
{
    QTimer::singleShot(1000, this, [this]() {
        playController->finishGamePause();
    });
}

void MainWindow::refreshUi()
{
    renderer->render(session, *turnTimer);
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

    game->getUserPlayer()->setScore(scores.userScore);
    game->getRobotLeft()->setScore(scores.leftScore);
    game->getRobotRight()->setScore(scores.rightScore);
}

void MainWindow::persistScores() const
{
    scoreRepository.save(ScoreSnapshot{
        game->getUserPlayer()->getScore(),
        game->getRobotLeft()->getScore(),
        game->getRobotRight()->getScore(),
        true,
    });
}

void MainWindow::startNewGame()
{
    stopTurnTimer();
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
