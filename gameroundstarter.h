#ifndef GAMEROUNDSTARTER_H
#define GAMEROUNDSTARTER_H

#include "gamecontroll.h"
#include "gamesession.h"

// 文件说明：
// GameRoundStarter 负责开始新的一局，统一处理状态重置、角色复位、发牌和底牌保存。
class GameRoundStarter
{
public:
    // 构造一个开局流程对象。
    GameRoundStarter(GameControll *game, GameSession *session);

    // 开始一局全新的游戏。
    void start();

private:
    // 把三名玩家都重置为农民身份。
    void resetRoles();

    // 给三名玩家发牌，并保存三张底牌。
    void dealCards();

    // 牌局控制对象。
    GameControll *game;

    // 当前这一局的会话状态。
    GameSession *session;
};

#endif // GAMEROUNDSTARTER_H
