#ifndef GAMESCENERDERER_H
#define GAMESCENERDERER_H

#include "cardpanel.h"
#include "cards.h"
#include "gamecontroll.h"
#include "gamescenewidgets.h"
#include "gamesession.h"
#include "player.h"
#include "seatstate.h"
#include "turntimercontroller.h"

#include <array>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSet>
#include <QtGlobal>
#include <QVector>

// 这个文件定义游戏场景渲染器。
// 它负责把 GameSession 里的运行状态转换成桌面上的可见界面。
class GameSceneRenderer
{
public:
    // 构造场景渲染器，并绑定它需要操作的界面控件。
    GameSceneRenderer(const GameSceneWidgets &widgets, GameControll *game);

    // 释放渲染过程中动态创建的控件。
    ~GameSceneRenderer();

    // 根据当前会话状态和倒计时状态重绘整张牌桌。
    void render(const GameSession &session, const TurnTimerController &turnTimer);

    // 返回真人玩家当前在界面上选中的牌。
    Cards selectedCards() const;

    // 返回结算界面的“继续游戏”按钮。
    QPushButton *continueButton() const;

private:
    // 清理上一帧动态创建的牌控件和动作控件。
    void clearDynamicWidgets();

    // 统一控制头像和积分 HUD 的显示与隐藏。
    void setHudVisible(bool visible);

    // 根据是否开局调整底部按钮区的位置。
    void positionButtonGroup(bool gameActive);

    // 渲染顶部的三张底牌，或在结算时渲染结果图。
    void renderBottomCards(const GameSession &session);

    // 渲染结算主图。
    void renderGameResult(const GameSession &session);

    // 渲染三名玩家的结算积分变化。
    void renderScoreChanges(const GameSession &session);

    // 渲染某个机器人的手牌背面。
    void renderRobotHand(Player *player, const QPoint &pos);

    // 渲染真人玩家的手牌和选中状态。
    void renderUserHand(const GameSession &session);

    // 渲染桌面上当前显示的出牌动作。
    void renderPendingCards(const GameSession &session);

    // 渲染中央特殊动画。
    void renderSpecialAnimation(const GameSession &session);

    // 按当前时间进度渲染炸弹动画。
    void renderBombAnimation(qint64 elapsedMs, int durationMs);

    // 按当前时间进度渲染飞机动画。
    void renderPlaneAnimation(qint64 elapsedMs, int durationMs);

    // 渲染某个玩家当前桌面上的动作内容。
    void renderPlayerAction(const GameSession &session, Player *player);

    // 渲染某个玩家的“不出”提示。
    void renderPassAction(const GameSession &session, Player *player);

    // 渲染叫地主阶段的动作提示和分数牌。
    void renderBidActions(const GameSession &session);

    // 渲染某个玩家的单个叫地主动作图片。
    void renderBidAction(const GameSession &session, Player *player, SeatState::BidAction action);

    // 渲染桌面中央显示的叫分分数牌。
    void renderBidScore(const GameSession &session);

    // 刷新三名玩家的积分文本。
    void updateScores();

    // 刷新三名玩家的头像和头像位置。
    void updateAvatars(const GameSession &session);

    // 根据是否结算决定“继续游戏”按钮是否显示。
    void updateContinueButton(const GameSession &session);

    // 刷新中央倒计时图标和数字。
    void updateTurnTimerView(const GameSession &session, const TurnTimerController &turnTimer);

    // 调整关键场景控件的层级，避免被牌面遮挡。
    void raiseSceneWidgets(const GameSession &session);

    // 创建一张牌对应的界面控件。
    CardPanel *createCardPanel(const Card &card, Player *owner, bool front);

    // 创建一个用于显示动作图片的标签控件。
    QLabel *createActionPixmapLabel(const QPixmap &pixmap,
                                    const QPoint &pos,
                                    QWidget *parent = nullptr,
                                    bool trackForCleanup = true);

    // 根据牌数据裁切出对应的牌面图片。
    QPixmap pixmapForCard(const Card &card) const;

    // 根据玩家身份和性别选择头像资源。
    QPixmap avatarPixmap(Player *player, const QString &farmerMan, const QString &farmerWoman) const;

    // 返回右侧地主头像使用的裁切图片。
    QPixmap rightLordAvatarPixmap(const QSize &targetSize) const;

    // 布局一个头像和它对应的积分标签。
    void layoutAvatar(QLabel *avatarLabel,
                      QLabel *scoreLabel,
                      const QPixmap &pixmap,
                      const QSize &avatarSize,
                      const QPoint &avatarPos,
                      bool scoreAbove) const;

    // 按桌面顺序返回三名玩家：左、右、真人。
    std::array<Player *, 3> tablePlayers() const;

    // 根据玩家对象取得其桌面座位。
    SeatState::PlayerSeat seatOf(const GameSession &session, Player *player) const;

    // 返回当前牌桌可用宽度。
    int tableWidth() const;

    // 返回当前牌桌可用高度。
    int tableHeight() const;

    // 渲染器需要直接操作的界面控件集合。
    GameSceneWidgets widgets;

    // 牌局控制对象，用于读取玩家和手牌数据。
    GameControll *game;

    // 整张牌图资源，用于裁切单张牌面。
    QPixmap cardSheet;

    // 牌背图片。
    QPixmap cardBack;

    // 倒计时闹钟图片。
    QPixmap clockPixmap;

    // 当前帧动态创建的所有牌控件。
    QVector<CardPanel *> cardWidgets;

    // 当前帧动态创建的所有动作标签。
    QVector<QLabel *> actionLabels;

    // 左侧机器人的积分标签。
    QLabel *leftScoreLabel;

    // 右侧机器人的积分标签。
    QLabel *rightScoreLabel;

    // 真人玩家的积分标签。
    QLabel *userScoreLabel;

    // 中央倒计时标签。
    QLabel *clockLabel;

    // 结算界面的继续游戏按钮。
    QPushButton *gameContinueButton;

    // 当前是否允许真人在界面上选牌。
    bool userSelectionEnabled;

    // 真人玩家当前在界面上选中的牌集合。
    QSet<Card> selectedUserCards;
};

#endif // GAMESCENERDERER_H
