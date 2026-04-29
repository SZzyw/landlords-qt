#ifndef SEATSTATE_H
#define SEATSTATE_H

#include "cards.h"

// 这个文件定义单个座位的展示状态。
// 它保存一个座位在当前这一局中的临时界面数据。
class SeatState
{
public:
    // 叫地主阶段显示的动作类型。
    enum BidAction {
        None,     // 当前没有显示任何动作。
        CallLord, // 叫地主。
        RobLord,  // 抢地主。
        NoRob     // 不叫或不抢。
    };

    // 桌面上的固定座位类型。
    enum PlayerSeat {
        Left,    // 左侧机器人座位。
        Right,   // 右侧机器人座位。
        User,    // 底部真人玩家座位。
        Unknown  // 未知座位。
    };

    // 构造一个默认座位状态。
    SeatState();

    // 清空本轮出牌和“不出”的状态。
    void clearRoundAction();

    // 读取这个座位当前摆在桌面上的牌。
    const Cards &playedCards() const;

    // 记录这个座位本轮刚刚打出的牌。
    void setPlayedCards(const Cards &cards);

    // 判断这个座位本轮是否选择了放弃动作。
    bool hasPassed() const;

    // 记录这个座位本轮选择了不出。
    void markPassed();

    // 读取这个座位在叫地主阶段显示的动作。
    BidAction bidAction() const;

    // 设置这个座位在叫地主阶段显示的动作。
    void setBidAction(BidAction action);

    // 清空这个座位的叫地主动作显示。
    void clearBidAction();

    // 读取这个座位在结算时的积分变化。
    int scoreDelta() const;

    // 设置这个座位在结算时的积分变化。
    void setScoreDelta(int delta);

    // 清空这个座位在结算时的积分变化。
    void clearScoreDelta();

private:
    // 这个座位当前显示在桌面上的牌。
    Cards m_playedCards;

    // 这个座位本轮是否已经选择不出。
    bool m_passed;

    // 这个座位在叫地主阶段显示的动作。
    BidAction m_bidAction;

    // 这个座位在结算阶段的积分变化值。
    int m_scoreDelta;
};

#endif // SEATSTATE_H
