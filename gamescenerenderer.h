#ifndef GAMESCENERENDERER_H
#define GAMESCENERENDERER_H

#include "cardpanel.h"
#include "cards.h"
#include "gamecontroll.h"
#include "gamescenewidgets.h"
#include "gamesession.h"
#include "player.h"
#include "seatstate.h"
#include "turntimercontroller.h"

#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSet>
#include <QVector>

// 文件说明：
// GameSceneRenderer 负责把当前对局状态绘制成完整的桌面界面。
class GameSceneRenderer
{
public:
    // 构造渲染器，并绑定需要操作的界面控件。
    GameSceneRenderer(const GameSceneWidgets &widgets, GameControll *game);

    // 清理渲染器创建的动态控件。
    ~GameSceneRenderer();

    // 根据对局状态和倒计时状态重新绘制整个场景。
    void render(const GameSession &session, const TurnTimerController &turnTimer);

    // 读取当前玩家在界面上选中的牌。
    Cards selectedCards() const;

    // 返回结算界面的“继续游戏”按钮。
    QPushButton *continueButton() const;

private:
    // 清理本次渲染生成的牌面控件和动作标签。
    void clearDynamicWidgets();

    // 统一显示或隐藏头像与积分 HUD。
    void setHudVisible(bool visible);

    // 计算并摆放底部按钮组的位置。
    void positionButtonGroup(bool gameActive);

    // 渲染顶部三张底牌，或在结算时渲染顶部结果图。
    void renderBottomCards(const GameSession &session);

    // 渲染胜负结果图。
    void renderGameResult(const GameSession &session);

    // 渲染结算面板中的积分变化。
    void renderScoreChanges(const GameSession &session);

    // 渲染某个机器人的手牌背面。
    void renderRobotHand(Player *player, const QPoint &pos);

    // 渲染底部玩家手牌正面。
    void renderUserHand(const GameSession &session);

    // 渲染三名玩家当前桌面上的出牌或“不要”状态。
    void renderPendingCards(const GameSession &session);

    // 渲染某个玩家的出牌区域。
    void renderPlayerAction(const GameSession &session, Player *player);

    // 渲染某个玩家的“不要”图片。
    void renderPassAction(const GameSession &session, Player *player);

    // 渲染叫地主阶段的动作图片。
    void renderBidActions(const GameSession &session);

    // 渲染某个玩家的叫地主动作图片。
    void renderBidAction(const GameSession &session,
                         Player *player,
                         SeatState::BidAction action);

    // 渲染当前显示的分数牌。
    void renderBidScore(const GameSession &session);

    // 刷新三名玩家的总积分文字。
    void updateScores();

    // 刷新三名玩家的头像图片和位置。
    void updateAvatars(const GameSession &session);

    // 刷新结算界面的“继续游戏”按钮。
    void updateContinueButton(const GameSession &session);

    // 刷新中央倒计时的显示。
    void updateTurnTimerView(const GameSession &session, const TurnTimerController &turnTimer);

    // 调整关键控件层级，避免被牌面遮挡。
    void raiseSceneWidgets(const GameSession &session);

    // 创建一张牌对应的界面控件。
    CardPanel *createCardPanel(const Card &card, Player *owner, bool front);

    // 从整张牌图中裁出指定牌面的图片。
    QPixmap pixmapForCard(const Card &card) const;

    // 根据身份和性别，为头像标签设置图片。
    void setAvatarImage(QLabel *label,
                        Player *player,
                        const QString &farmerMan,
                        const QString &farmerWoman);

    // 把玩家对象映射成桌面座位枚举。
    SeatState::PlayerSeat seatOf(const GameSession &session, Player *player) const;

    // 返回当前桌面的可用宽度。
    int tableWidth() const;

    // 返回当前桌面的可用高度。
    int tableHeight() const;

    // 主窗口传入的界面控件集合。
    GameSceneWidgets widgets;

    // 牌局控制对象，用于访问玩家和手牌数据。
    GameControll *game;

    // 整张牌图资源。
    QPixmap cardSheet;

    // 牌背图片资源。
    QPixmap cardBack;

    // 倒计时钟面图片资源。
    QPixmap clockPixmap;

    // 当前场景中动态创建的所有牌控件。
    QVector<CardPanel *> cardWidgets;

    // 当前场景中动态创建的所有动作标签。
    QVector<QLabel *> actionLabels;

    // 左侧机器人积分标签。
    QLabel *leftScoreLabel;

    // 右侧机器人积分标签。
    QLabel *rightScoreLabel;

    // 底部玩家积分标签。
    QLabel *userScoreLabel;

    // 中央倒计时标签。
    QLabel *clockLabel;

    // 结算界面的“继续游戏”按钮。
    QPushButton *gameContinueButton;

    // 当前是否允许玩家点击选中手牌。
    bool userSelectionEnabled;

    // 当前底部玩家已选中的牌，用于在重绘后恢复抬起状态。
    QSet<Card> selectedUserCards;
};

#endif // GAMESCENERNDERER_H
