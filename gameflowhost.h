#ifndef GAMEFLOWHOST_H
#define GAMEFLOWHOST_H

#include "player.h"

// 这个文件定义流程控制器依赖的宿主接口。
// 控制器通过它回调主窗口完成刷新、计时和延时调度。
class GameFlowHost
{
public:
    // 允许通过基类指针安全析构。
    virtual ~GameFlowHost() = default;

    // 同步按钮状态并刷新整张桌面。
    virtual void syncUi() = 0;

    // 为指定玩家启动回合倒计时。
    virtual void startTurnTimer(Player *player) = 0;

    // 停止当前倒计时。
    virtual void stopTurnTimer() = 0;

    // 安排机器人稍后执行一次叫分。
    virtual void scheduleRobotBidTurn() = 0;

    // 安排机器人稍后执行一次出牌。
    virtual void scheduleRobotPlayTurn() = 0;

    // 安排叫地主阶段结束后切换到出牌阶段。
    virtual void schedulePlayStart(Player *lord) = 0;

    // 安排一轮“都不要”后的短暂停顿结束。
    virtual void scheduleRoundResume() = 0;

    // 安排最后一手牌展示后的结算切换。
    virtual void scheduleGameFinish() = 0;

    // 安排特殊动画播放完毕后的流程恢复。
    virtual void scheduleSpecialAnimationFinish() = 0;
};

#endif // GAMEFLOWHOST_H
