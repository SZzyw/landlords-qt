#ifndef TURNTIMERCONTROLLER_H
#define TURNTIMERCONTROLLER_H

#include "player.h"

#include <QObject>
#include <QTimer>

// 文件说明：
// TurnTimerController 统一管理叫地主和出牌阶段的回合倒计时。
class TurnTimerController : public QObject
{
    Q_OBJECT

public:
    // 构造倒计时控制器。
    explicit TurnTimerController(QObject *parent = nullptr);

    // 为指定玩家启动倒计时，默认时长 30 秒。
    void start(Player *player, int seconds = 30);

    // 停止当前倒计时。
    void stop();

    // 判断当前是否存在正在运行的倒计时。
    bool isActive() const;

    // 返回当前正在计时的玩家。
    Player *player() const;

    // 返回当前剩余秒数。
    int secondsLeft() const;

signals:
    // 倒计时数字变化时发出。
    void updated();

    // 倒计时归零时发出。
    void timedOut(Player *player);

private:
    // 每秒触发一次的内部更新逻辑。
    void handleTick();

    // 实际驱动秒表的 Qt 定时器。
    QTimer *timer;

    // 当前正在计时的玩家。
    Player *currentPlayer;

    // 当前剩余秒数。
    int remainingSeconds;

    // 当前是否处于计时状态。
    bool active;
};

#endif // TURNTIMERCONTROLLER_H
