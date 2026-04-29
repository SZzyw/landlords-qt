#ifndef USERPLAYER_H
#define USERPLAYER_H

#include "player.h"

// 文件说明：
// UserPlayer 表示底部真人玩家，目前主要用于区分类型，便于后续扩展交互逻辑。
class UserPlayer : public Player
{
    Q_OBJECT

public:
    // 构造一个真人玩家对象。
    explicit UserPlayer(QObject *parent = nullptr);
};

#endif // USERPLAYER_H
