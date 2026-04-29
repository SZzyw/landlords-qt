#ifndef GAMECONTROLL_H
#define GAMECONTROLL_H

#include "robot.h"
#include "userplayer.h"

#include <QObject>

// 文件说明：
// GameControll 负责管理三名玩家对象和当前牌堆数据。
class GameControll : public QObject
{
    Q_OBJECT

public:
    // 构造牌局控制对象，并初始化玩家环。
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

private:
    // 创建玩家对象，并建立三人首尾相接的出牌顺序。
    void initializePlayers();

    // 重新生成一副完整的扑克牌。
    void initAllCards();

    // 左侧机器人玩家对象。
    Robot *robotLeft;

    // 右侧机器人玩家对象。
    Robot *robotRight;

    // 底部真人玩家对象。
    UserPlayer *userPlayer;

    // 当前这局尚未发出的牌堆。
    Cards allCards;
};

#endif // GAMECONTROLL_H
