#ifndef SEATSTATE_H
#define SEATSTATE_H

#include "cards.h"

// 文件说明：
// SeatState 保存某个座位在当前一局中的临时显示状态。
class SeatState
{
public:
    // 叫地主阶段显示的动作类型。
    enum BidAction {
        None,      // 当前没有显示任何动作
        CallLord,  // 叫地主
        RobLord,   // 抢地主
        NoRob      // 不叫或不抢
    };

    // 桌面上的固定座位类型。
    enum PlayerSeat {
        Left,    // 左侧机器人
        Right,   // 右侧机器人
        User,    // 底部玩家
        Unknown  // 未知或兜底座位
    };

    // 构造一个默认座位状态。
    SeatState();

    // 清空本轮出牌和“不要”的状态。
    void clearRoundAction();

    // 这个座位当前打在桌面上的牌。
    Cards playedCards;

    // 这个座位本轮是否选择了“不要”。
    bool passed;

    // 这个座位在叫地主阶段显示的动作。
    BidAction bidAction;

    // 这个座位在结算时的积分变化。
    int scoreDelta;
};

#endif // SEATSTATE_H
