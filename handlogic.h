#ifndef HANDLOGIC_H
#define HANDLOGIC_H

#include "cards.h"
#include "handinfo.h"
#include "player.h"

// 这个文件定义出牌规则相关逻辑。
// 它负责牌型分析、压制判断，以及机器人选牌。
class HandLogic
{
public:
    // 分析一组牌的牌型信息。
    static HandInfo analyze(const Cards &cards);

    // 判断 candidate 是否可以压过 target。
    static bool canBeat(const Cards &candidate, const Cards &target);

    // 为机器人从手牌中选出一手合适的牌。
    static Cards chooseRobotCards(const Cards &hand,
                                  const Cards &pending,
                                  Player *currentPlayer,
                                  Player *pendingPlayer);
};

#endif // HANDLOGIC_H
