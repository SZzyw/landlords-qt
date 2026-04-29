#ifndef BIDDINGCONTROLLER_H
#define BIDDINGCONTROLLER_H

#include "gamecontroll.h"
#include "gameflowhost.h"
#include "gamesession.h"
#include "player.h"

// 文件说明：
// BiddingController 负责“叫地主/抢地主”阶段的流程控制。
class BiddingController
{
public:
    // 构造叫分控制器。
    // game：牌局数据与玩家对象。
    // session：当前这一局的运行时状态。
    // host：用于回调主窗口做刷新和延时调度。
    BiddingController(GameControll *game, GameSession *session, GameFlowHost *host);

    // 处理某个玩家的一次叫分或不叫操作。
    // 返回值表示这次输入是否被接受并处理。
    bool handleBid(Player *player, int bet);

    // 让当前轮到的机器人自动执行一次叫分逻辑。
    void runRobotBid();

    // 在地主确认后的过渡动画结束后，正式进入出牌阶段。
    void beginPlayingAfterBid(Player *lord);

private:
    // 把叫分回合推进到下一个玩家。
    void advanceBidTurn();

    // 为机器人计算本轮应该叫多少分。
    int chooseRobotBid(Player *player) const;

    // 准备结束叫地主阶段，并安排稍后开始正式出牌。
    void prepareStartPlaying(Player *lord);

    // 设置地主身份，并把底牌发给地主。
    void assignLord(Player *lord);

    // 当所有人都不叫时，从机器人中选出一个地主。
    Player *chooseRobotLord() const;

    // 牌局控制对象，提供玩家和牌堆数据。
    GameControll *game;

    // 当前牌局的会话状态。
    GameSession *session;

    // 回调宿主窗口，用于刷新界面和安排延时动作。
    GameFlowHost *host;
};

#endif // BIDDINGCONTROLLER_H
