#ifndef GAMECONTROLL_H
#define GAMECONTROLL_H

#include "deck.h"
#include "robot.h"
#include "turnorder.h"
#include "userplayer.h"

#include <array>
#include <QObject>

// 这个文件定义整局牌面的核心数据入口。
// 它统一管理三名玩家、牌堆以及固定回合顺序。
class GameControll : public QObject
{
    Q_OBJECT

public:
    // 构造牌局控制对象，并初始化三名玩家。
    explicit GameControll(QObject *parent = nullptr);

    // 返回左侧机器人玩家。
    Robot *getRobotLeft() const;

    // 返回右侧机器人玩家。
    Robot *getRobotRight() const;

    // 返回底部真人玩家。
    UserPlayer *getUserPlayer() const;

    // 以固定顺序返回三名玩家。
    // 当前顺序为：真人、左侧机器人、右侧机器人。
    std::array<Player *, 3> players() const;

    // 从牌堆中摸出一张牌。
    Card tackOneCard();

    // 返回牌堆中当前剩余的牌。
    Cards getSurplusCards();

    // 重置牌堆和三名玩家的手牌数据。
    void resetCardData();

    // 返回指定玩家的下一位行动玩家。
    Player *nextPlayer(Player *player) const;

    // 返回指定玩家的上一位行动玩家。
    Player *previousPlayer(Player *player) const;

private:
    // 创建三名玩家并初始化回合顺序。
    void initializePlayers();

    // 左侧机器人对象。
    Robot *robotLeft;

    // 右侧机器人对象。
    Robot *robotRight;

    // 底部真人玩家对象。
    UserPlayer *userPlayer;

    // 当前这副牌的牌堆。
    Deck deck;

    // 三名玩家的固定出牌顺序。
    TurnOrder turnOrder;
};

#endif // GAMECONTROLL_H
