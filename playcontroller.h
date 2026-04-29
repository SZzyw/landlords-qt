#ifndef PLAYCONTROLLER_H
#define PLAYCONTROLLER_H

#include "cards.h"
#include "gamecontroll.h"
#include "gameflowhost.h"
#include "gamesession.h"
#include "player.h"

// 文件说明：
// PlayController 负责出牌阶段的流程控制，包括出牌、不要、机器人回合、暂停和结算。
class PlayController
{
public:
    // 构造出牌控制器。
    // game：牌局数据与玩家对象。
    // session：当前这一局的运行时状态。
    // host：用于回调主窗口做刷新和延时调度。
    PlayController(GameControll *game, GameSession *session, GameFlowHost *host);

    // 处理玩家点击“出牌”后的逻辑。
    // 返回值表示这次出牌请求是否成功。
    bool playSelectedCards(const Cards &cards);

    // 处理玩家点击“不要”后的逻辑。
    // 返回值表示这次操作是否成功。
    bool passCurrentTurn();

    // 让当前机器人自动执行一次出牌逻辑。
    void runRobotTurn();

    // 结束一轮“都不要”后的短暂停顿，恢复下一轮出牌。
    void finishRoundPause();

    // 结束最后一手牌展示后的短暂停顿，正式进入结算。
    void finishGamePause();

    // 处理出牌阶段超时后的默认行为。
    void handleTurnTimeout(Player *player);

private:
    // 真正执行一次出牌动作。
    void playCards(Player *player, const Cards &cards);

    // 处理某个玩家执行“不要”。
    void passPlayer(Player *player);

    // 把当前行动权推进到下一个玩家。
    void advanceToNextPlayer();

    // 计算胜负、更新积分并切换到结算界面。
    void finishGame(Player *winner);

    // 判断当前玩家出的牌是否合法且能否压住桌面牌。
    bool canCurrentPlayerPlay(const Cards &cards) const;

    // 牌局控制对象，提供玩家和牌堆数据。
    GameControll *game;

    // 当前牌局的会话状态。
    GameSession *session;

    // 回调宿主窗口，用于刷新界面和安排延时动作。
    GameFlowHost *host;
};

#endif // PLAYCONTROLLER_H
