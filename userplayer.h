#ifndef USERPLAYER_H
#define USERPLAYER_H

#include "player.h"

// 这个文件定义真人玩家类型。
// 它目前主要用于区分用户和机器人，便于扩展交互逻辑。
class UserPlayer : public Player
{
    Q_OBJECT

public:
    // 构造一个真人玩家对象。
    explicit UserPlayer(QObject *parent = nullptr);
};

#endif // USERPLAYER_H
