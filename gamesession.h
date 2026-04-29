#ifndef GAMESESSION_H
#define GAMESESSION_H

#include "player.h"
#include "seatstate.h"

#include <QString>
#include <QtGlobal>

// 这个文件定义单局游戏会话状态。
// 它集中保存一局游戏从开始到结算过程中的所有运行时数据。
class GameSession
{
public:
    // 结算界面的结果类型。
    enum GameResultOutcome {
        NoOutcome, // 还没有胜负结果。
        UserWon,   // 真人玩家获胜。
        UserLost,  // 真人玩家失败。
    };

    // 中央特殊动画的类型。
    enum SpecialAnimationType {
        NoSpecialAnimation, // 当前没有特殊动画。
        BombAnimation,      // 炸弹或王炸动画。
        PlaneAnimation,     // 飞机动画。
    };

    // 绑定左侧、右侧和底部玩家，建立座位映射。
    void setPlayers(Player *left, Player *right, Player *user);

    // 重置为一局新游戏的初始状态。
    void resetForNewGame();

    // 根据玩家对象返回其在桌面上的座位位置。
    SeatState::PlayerSeat seatOf(Player *player) const;

    // 读取某个玩家当前摆在桌面上的牌。
    Cards playedCardsFor(Player *player) const;

    // 判断某个玩家本轮是否选择了“不出”。
    bool hasPassed(Player *player) const;

    // 清空三名玩家本轮的出牌和不出状态。
    void clearRoundActions();

    // 清空某个玩家本轮的出牌和不出状态。
    void clearPlayerAction(Player *player);

    // 记录某个玩家刚刚打出的牌。
    void setPlayerPlayedCards(Player *player, const Cards &cards);

    // 记录某个玩家本轮选择了“不出”。
    void setPlayerPassed(Player *player);

    // 读取某个玩家在叫地主阶段显示的动作。
    SeatState::BidAction bidActionFor(Player *player) const;

    // 清空三名玩家的叫地主动作显示。
    void clearBidActions();

    // 清空某个玩家的叫地主动作显示。
    void clearBidAction(Player *player);

    // 设置某个玩家的叫地主动作显示。
    void setBidAction(Player *player, SeatState::BidAction action);

    // 读取某个玩家在结算时的积分变化。
    int scoreDeltaFor(Player *player) const;

    // 清空三名玩家的结算积分变化。
    void clearScoreDeltas();

    // 设置某个玩家在结算时的积分变化。
    void setScoreDelta(Player *player, int delta);

    // 判断头像和积分等 HUD 是否应该显示。
    bool isHudVisible() const;

    // 读取当前保存的三张底牌。
    const Cards &bottomCards() const;

    // 设置三张底牌。
    void setBottomCards(const Cards &cards);

    // 清空三张底牌。
    void clearBottomCards();

    // 读取当前桌面上等待被压的牌。
    const Cards &pendingCards() const;

    // 设置当前桌面上等待被压的牌。
    void setPendingCards(const Cards &cards);

    // 清空当前桌面上等待被压的牌。
    void clearPendingCards();

    // 读取当前轮到谁行动。
    Player *currentPlayer() const;

    // 设置当前轮到谁行动。
    void setCurrentPlayer(Player *player);

    // 清空当前行动玩家。
    void clearCurrentPlayer();

    // 读取上一手真正出牌的玩家。
    Player *pendingPlayer() const;

    // 设置上一手真正出牌的玩家。
    void setPendingPlayer(Player *player);

    // 清空上一手出牌玩家记录。
    void clearPendingPlayer();

    // 读取当前底分。
    int baseScore() const;

    // 设置当前底分。
    void setBaseScore(int score);

    // 判断当前游戏是否处于进行中。
    bool gameActive() const;

    // 设置游戏是否处于进行中。
    void setGameActive(bool active);

    // 判断当前是否仍处于叫地主阶段。
    bool biddingActive() const;

    // 设置当前是否仍处于叫地主阶段。
    void setBiddingActive(bool active);

    // 判断当前是否处于“地主确认后等待开打”的短暂停顿。
    bool waitingForGameStart() const;

    // 设置是否处于“等待开始出牌”的短暂停顿。
    void setWaitingForGameStart(bool waiting);

    // 判断当前是否处于一轮结束后的短暂停顿。
    bool waitingForNextRound() const;

    // 设置是否处于“等待下一轮开始”的短暂停顿。
    void setWaitingForNextRound(bool waiting);

    // 读取当前轮到谁叫分。
    Player *bidPlayer() const;

    // 设置当前轮到谁叫分。
    void setBidPlayer(Player *player);

    // 读取当前最高叫分者。
    Player *highestBidder() const;

    // 设置当前最高叫分者。
    void setHighestBidder(Player *player);

    // 读取当前最高叫分。
    int highestBid() const;

    // 设置当前最高叫分。
    void setHighestBid(int bid);

    // 读取连续“不叫 / 不抢”的次数。
    int bidPassCount() const;

    // 设置连续“不叫 / 不抢”的次数。
    void setBidPassCount(int count);

    // 把连续“不叫 / 不抢”的次数加一。
    void incrementBidPassCount();

    // 读取桌面中央当前显示的分数牌。
    int displayedBidScore() const;

    // 设置桌面中央当前显示的分数牌。
    void setDisplayedBidScore(int score);

    // 判断当前是否正在显示结算界面。
    bool showingGameResult() const;

    // 设置当前是否正在显示结算界面。
    void setShowingGameResult(bool showing);

    // 读取当前结算图片路径。
    const QString &gameResultImage() const;

    // 设置当前结算图片路径。
    void setGameResultImage(const QString &imagePath);

    // 清空当前结算图片路径。
    void clearGameResultImage();

    // 读取当前结算结果类型。
    GameResultOutcome gameResultOutcome() const;

    // 设置当前结算结果类型。
    void setGameResultOutcome(GameResultOutcome outcome);

    // 判断当前是否正在播放特殊动画。
    bool specialAnimationActive() const;

    // 读取当前正在播放的特殊动画类型。
    SpecialAnimationType specialAnimationType() const;

    // 开始播放一种特殊动画，并记录持续时长。
    void startSpecialAnimation(SpecialAnimationType type, int durationMs);

    // 清空当前特殊动画状态。
    void clearSpecialAnimation();

    // 读取特殊动画的开始时间戳。
    qint64 specialAnimationStartMs() const;

    // 读取特殊动画的总时长，单位毫秒。
    int specialAnimationDurationMs() const;

private:
    // 清空所有座位在界面上的临时展示状态。
    void clearSeatPresentationState();

    // 清空结算图片、结果和积分变化等状态。
    void clearResultState();

    // 根据玩家对象取得对应座位的可写状态。
    SeatState &seatState(Player *player);

    // 根据玩家对象取得对应座位的只读状态。
    const SeatState &seatState(Player *player) const;

    // 左侧座位对应的玩家对象。
    Player *leftPlayer = nullptr;

    // 右侧座位对应的玩家对象。
    Player *rightPlayer = nullptr;

    // 底部座位对应的真人玩家对象。
    Player *userPlayer = nullptr;

    // 左侧座位的临时展示状态。
    SeatState leftSeat;

    // 右侧座位的临时展示状态。
    SeatState rightSeat;

    // 底部座位的临时展示状态。
    SeatState userSeat;

    // 当前保存的三张底牌。
    Cards m_bottomCards;

    // 当前桌面上等待被压的一手牌。
    Cards m_pendingCards;

    // 当前轮到行动的玩家。
    Player *m_currentPlayer = nullptr;

    // 上一手真正出牌的玩家。
    Player *m_pendingPlayer = nullptr;

    // 当前底分。
    int m_baseScore = 1;

    // 当前整局游戏是否处于进行中。
    bool m_gameActive = false;

    // 当前是否仍处于叫地主阶段。
    bool m_biddingActive = false;

    // 当前是否处于叫地主结束后、正式开打前的停顿。
    bool m_waitingForGameStart = false;

    // 当前是否处于一轮结束后的短暂停顿。
    bool m_waitingForNextRound = false;

    // 当前轮到叫分的玩家。
    Player *m_bidPlayer = nullptr;

    // 当前最高叫分者。
    Player *m_highestBidder = nullptr;

    // 当前最高叫分。
    int m_highestBid = 0;

    // 连续“不叫 / 不抢”的次数。
    int m_bidPassCount = 0;

    // 桌面中央当前显示的叫分分数。
    int m_displayedBidScore = 0;

    // 当前是否正在显示结算界面。
    bool m_showingGameResult = false;

    // 当前结算图片的资源路径。
    QString m_gameResultImage;

    // 当前结算结果类型。
    GameResultOutcome m_gameResultOutcome = NoOutcome;

    // 当前特殊动画的类型。
    SpecialAnimationType m_specialAnimationType = NoSpecialAnimation;

    // 当前特殊动画开始播放的时间戳。
    qint64 m_specialAnimationStartMs = 0;

    // 当前特殊动画总时长，单位毫秒。
    int m_specialAnimationDurationMs = 0;
};

#endif // GAMESESSION_H
