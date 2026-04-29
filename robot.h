#ifndef ROBOT_H
#define ROBOT_H

#include "player.h"

// 文件说明：
// Robot 表示机器人玩家，目前主要用于区分类型，方便后续扩展 AI 行为。
class Robot : public Player
{
    Q_OBJECT

public:
    // 构造一个机器人玩家对象。
    explicit Robot(QObject *parent = nullptr);
};

#endif // ROBOT_H
