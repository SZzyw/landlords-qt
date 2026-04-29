#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "biddingcontroller.h"
#include "buttonpaneldecider.h"
#include "gamecontroll.h"
#include "gameflowhost.h"
#include "gameroundstarter.h"
#include "gamescenerenderer.h"
#include "gamesession.h"
#include "musiccontroller.h"
#include "playcontroller.h"
#include "scorerepository.h"
#include "turntimercontroller.h"
#include "ui_mainwindow.h"

#include <QCloseEvent>
#include <QMainWindow>
#include <QPaintEvent>
#include <QPixmap>
#include <functional>
#include <memory>

class QTimer;

// 这个文件定义应用主窗口。
// 它负责装配各个模块、转发界面事件，并实现流程控制器依赖的宿主接口。
class MainWindow : public QMainWindow, public GameFlowHost
{
    Q_OBJECT

public:
    // 构造主窗口，并初始化整局游戏依赖。
    MainWindow(QWidget *parent = nullptr);

    // 释放主窗口和拥有的界面资源。
    ~MainWindow();

protected:
    // 绘制窗口背景图。
    void paintEvent(QPaintEvent *ev) override;

    // 关闭窗口时保存积分数据。
    void closeEvent(QCloseEvent *event) override;

private:
    // 同步按钮状态、音乐状态，并刷新整张桌面。
    void syncUi() override;

    // 为指定玩家启动回合倒计时。
    void startTurnTimer(Player *player) override;

    // 停止当前倒计时。
    void stopTurnTimer() override;

    // 安排机器人稍后执行一次叫分。
    void scheduleRobotBidTurn() override;

    // 安排机器人稍后执行一次出牌。
    void scheduleRobotPlayTurn() override;

    // 安排叫地主结束后进入正式出牌阶段。
    void schedulePlayStart(Player *lord) override;

    // 安排一轮结束后的停顿恢复。
    void scheduleRoundResume() override;

    // 安排最后一手牌展示后的结算切换。
    void scheduleGameFinish() override;

    // 安排特殊动画播放结束后的流程恢复。
    void scheduleSpecialAnimationFinish() override;

    // 调用渲染器重绘当前场景。
    void refreshUi();

    // 在固定延时后执行一个任务。
    void scheduleDelayed(int delayMs, const std::function<void()> &task);

    // 在一个随机延时区间内执行一个任务。
    void scheduleRandomized(int minDelayMs, int maxDelayMsExclusive, const std::function<void()> &task);

    // 根据会话状态启动或停止特殊动画刷新定时器。
    void updateSpecialAnimationTimer();

    // 根据当前状态切换底部按钮面板。
    void updateButtons();

    // 从本地文件读取历史积分。
    void applyStoredScores();

    // 把当前积分写回本地文件。
    void persistScores() const;

    // 开始一局全新的游戏。
    void startNewGame();

    // 处理真人玩家点击叫分按钮。
    void handleBetPoint(int bet);

    // 处理真人玩家点击“出牌”按钮。
    void playSelectedCards();

    // 处理真人玩家点击“不出”按钮。
    void passCurrentTurn();

    // 处理倒计时超时后的默认行为。
    void handleTurnTimeout(Player *player);

    // 处理特殊动画播放结束事件。
    void handleSpecialAnimationFinished();

    // Qt Designer 生成的界面对象。
    Ui::MainWindow *ui;

    // 主窗口背景图。
    QPixmap bkImage;

    // 牌局控制对象，管理玩家、牌堆和回合顺序。
    GameControll *game;

    // 当前这一局的运行时会话状态。
    GameSession session;

    // 新开一局时使用的初始化流程对象。
    GameRoundStarter roundStarter;

    // 底部按钮面板判定器。
    ButtonPanelDecider buttonPanelDecider;

    // 本地积分读写仓库。
    ScoreRepository scoreRepository;

    // 叫地主阶段控制器。
    std::unique_ptr<BiddingController> biddingController;

    // 出牌阶段和结算控制器。
    std::unique_ptr<PlayController> playController;

    // 场景渲染器，负责整张牌桌的绘制。
    std::unique_ptr<GameSceneRenderer> renderer;

    // 回合倒计时控制器。
    TurnTimerController *turnTimer;

    // 背景音乐和结果音效控制器。
    MusicController *musicController;

    // 用于刷新特殊动画画面的定时器。
    QTimer *specialAnimationRefreshTimer;

    // 用于结束特殊动画流程的定时器。
    QTimer *specialAnimationFinishTimer;
};

#endif // MAINWINDOW_H
