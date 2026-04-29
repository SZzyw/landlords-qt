#ifndef PLAYCONTROLLER_H
#define PLAYCONTROLLER_H

#include "cards.h"
#include "gamecontroll.h"
#include "gameflowhost.h"
#include "gamesession.h"
#include "player.h"

// 这个文件定义出牌阶段控制器。
// 它负责玩家出牌、不出、机器人行动、动画停顿和结算切换。
class PlayController
{
public:
    // 构造出牌阶段控制器。
    PlayController(GameControll *game, GameSession *session, GameFlowHost *host);

    // 处理真人玩家点击“出牌”后的实际出牌逻辑。
    bool playSelectedCards(const Cards &cards);

    // 处理真人玩家点击“不要”后的回合逻辑。
    bool passCurrentTurn();

    // 执行当前机器人的自动出牌逻辑。
    void runRobotTurn();

    // 一轮“都不要”后的短暂停顿结束时恢复流程。
    void finishRoundPause();

    // 最后一手牌展示结束后进入正式结算。
    void finishGamePause();

    // 炸弹或飞机动画播放结束后恢复流程。
    void finishSpecialAnimation();

    // 处理出牌阶段倒计时超时后的默认动作。
    void handleTurnTimeout(Player *player);

private:
    // 让指定玩家打出一组牌，并推进后续流程。
    void playCards(Player *player, const Cards &cards);

    // 让指定玩家执行一次“不出”。
    void passPlayer(Player *player);

    // 把当前行动权推进到下一名玩家。
    void advanceToNextPlayer();

    // 刷新界面并恢复当前回合的计时和机器人调度。
    void resumeCurrentTurn();

    // 根据胜者完成积分结算和结果展示。
    void finishGame(Player *winner);

    // 判断当前行动玩家是否允许打出这组牌。
    bool canCurrentPlayerPlay(const Cards &cards) const;

    // 根据牌型判断是否需要播放特殊动画。
    GameSession::SpecialAnimationType specialAnimationFor(const Cards &cards) const;

    // 牌局控制对象。
    GameControll *game;

    // 当前牌局的会话状态。
    GameSession *session;

    // 宿主回调接口，用于刷新界面和安排延时动作。
    GameFlowHost *host;
};

#endif // PLAYCONTROLLER_H
