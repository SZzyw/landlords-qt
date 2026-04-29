#ifndef GAMECONTROLL_H
#define GAMECONTROLL_H

#include "deck.h"
#include "robot.h"
#include "turnorder.h"
#include "userplayer.h"

#include <QObject>

// 文件说明：
// GameControll 负责管理牌桌上的玩家对象、牌堆对象和固定回合顺序。
class GameControll : public QObject
{
    Q_OBJECT

public:
    // 构造牌局控制对象，并初始化玩家关系。
    explicit GameControll(QObject *parent = nullptr);

    // 返回左侧机器人玩家。
    Robot *getRobotLeft() const;

    // 返回右侧机器人玩家。
    Robot *getRobotRight() const;

    // 返回底部真人玩家。
    UserPlayer *getUserPlayer() const;

    // 从当前牌堆中随机摸出一张牌。
    Card tackOneCard();

    // 返回当前剩余的底牌集合。
    Cards getSurplusCards();

    // 重置整副牌，并清空三名玩家的手牌。
    void resetCardData();

    // 返回指定玩家的下一位行动玩家。
    Player *nextPlayer(Player *player) const;

    // 返回指定玩家的上一位行动玩家。
    Player *previousPlayer(Player *player) const;

private:
    // 创建玩家对象，并建立固定的出牌顺序。
    void initializePlayers();

    // 左侧机器人玩家对象。
    Robot *robotLeft;

    // 右侧机器人玩家对象。
    Robot *robotRight;

    // 底部真人玩家对象。
    UserPlayer *userPlayer;

    // 当前一局正在使用的牌堆。
    Deck deck;

    // 牌桌的固定出牌顺序。
    TurnOrder turnOrder;
};

#endif // GAMECONTROLL_H
