#ifndef TURNORDER_H
#define TURNORDER_H

#include "player.h"

// 文件说明：
// TurnOrder 负责维护牌桌上的固定出牌顺序，避免把回合链关系耦合到 Player 实体内部。
class TurnOrder
{
public:
    // 构造一个空的回合顺序对象。
    TurnOrder();

    // 绑定左侧、右侧和底部玩家，建立固定循环顺序。
    void configure(Player *left, Player *right, Player *user);

    // 返回指定玩家的下一位行动玩家。
    Player *nextPlayer(Player *player) const;

    // 返回指定玩家的上一位行动玩家。
    Player *previousPlayer(Player *player) const;

private:
    // 左侧座位对应的玩家。
    Player *leftPlayer;

    // 右侧座位对应的玩家。
    Player *rightPlayer;

    // 底部座位对应的玩家。
    Player *userPlayer;
};

#endif // TURNORDER_H
