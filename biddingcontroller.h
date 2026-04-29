#ifndef BIDDINGCONTROLLER_H
#define BIDDINGCONTROLLER_H

#include "gamecontroll.h"
#include "gameflowhost.h"
#include "gamesession.h"
#include "player.h"

// 这个文件定义叫地主阶段控制器。
// 它负责处理“叫地主 / 抢地主”阶段的流程推进。
class BiddingController
{
public:
    // 构造叫地主阶段控制器。
    // game 提供玩家和牌堆数据。
    // session 保存当前这一局的运行状态。
    // host 用于回调界面刷新和延时调度。
    BiddingController(GameControll *game, GameSession *session, GameFlowHost *host);

    // 处理某个玩家的一次叫分或不叫操作。
    // 返回值表示这次输入是否被接受并处理。
    bool handleBid(Player *player, int bet);

    // 让当前轮到的机器人自动执行一次叫分逻辑。
    void runRobotBid();

    // 地主确认后，在过渡停顿结束时正式进入出牌阶段。
    void beginPlayingAfterBid(Player *lord);

private:
    // 把叫分回合推进到下一名玩家。
    void advanceBidTurn();

    // 为机器人计算本轮应该叫多少分。
    int chooseRobotBid(Player *player) const;

    // 准备结束叫地主阶段，并稍后开始正式出牌。
    void prepareStartPlaying(Player *lord);

    // 设置地主身份，并把三张底牌发给地主。
    void assignLord(Player *lord);

    // 当所有人都不叫时，从机器人中挑一个地主。
    Player *chooseRobotLord() const;

    // 牌局控制对象，提供玩家和牌堆数据。
    GameControll *game;

    // 当前牌局的会话状态。
    GameSession *session;

    // 回调宿主窗口，用于刷新界面和安排延时动作。
    GameFlowHost *host;
};

#endif // BIDDINGCONTROLLER_H
