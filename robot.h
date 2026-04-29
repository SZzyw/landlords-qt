#ifndef ROBOT_H
#define ROBOT_H

#include "player.h"

// 这个文件定义机器人玩家类型。
// 它目前主要用于区分真人和机器人，便于后续扩展 AI 行为。
class Robot : public Player
{
    Q_OBJECT

public:
    // 构造一个机器人玩家对象。
    explicit Robot(QObject *parent = nullptr);
};

#endif // ROBOT_H
