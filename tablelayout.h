#ifndef TABLELAYOUT_H
#define TABLELAYOUT_H

#include "seatstate.h"

#include <QPoint>
#include <QSize>

// 文件说明：
// TableLayout 只负责桌面布局坐标和尺寸计算，不参与业务逻辑。
class TableLayout
{
public:
    // 单张牌的标准宽度。
    static constexpr int CardWidth = 80;

    // 单张牌的标准高度。
    static constexpr int CardHeight = 105;

    // 玩家选中手牌时向上抬起的偏移量。
    static constexpr int SelectOffset = 24;

    // 左右机器人手牌区域距离边界的水平偏移量。
    static constexpr int RobotCardsX = 112;

    // 左右机器人手牌区域的顶部起始位置。
    static constexpr int RobotCardsY = 52;

    // 左右机器人头像区域的基准纵坐标。
    static constexpr int RobotAvatarY = 180;

    // 底部玩家手牌区域距离窗口底部的偏移量。
    static constexpr int UserCardsBottomOffset = 145;

    // 根据桌面高度计算底部玩家手牌的纵坐标。
    static int userCardsY(int tableHeight);

    // 根据桌面宽度和手牌数量计算底部玩家手牌间距。
    static int userHandSpacing(int tableWidth, int cardCount);

    // 根据桌面宽度、头像宽度和手牌数量计算底部玩家手牌起点。
    static int userHandX(int tableWidth, int avatarWidth, int cardCount);

    // 返回左侧机器人手牌区域的起点。
    static QPoint leftRobotHandOrigin();

    // 根据桌面宽度返回右侧机器人手牌区域的起点。
    static QPoint rightRobotHandOrigin(int tableWidth);

    // 计算某个座位的出牌动作区域起点。
    static QPoint actionPosition(SeatState::PlayerSeat seat,
                                 int tableWidth,
                                 int tableHeight,
                                 int totalWidth);

    // 计算某个座位的叫地主动作图片位置。
    static QPoint bidActionPosition(SeatState::PlayerSeat seat,
                                    int tableWidth,
                                    int tableHeight,
                                    const QSize &size);

    // 计算中央倒计时的位置。
    static QPoint timerPosition(int tableWidth, int tableHeight);

    // 计算顶部三张底牌区域的起点。
    static QPoint bottomCardsOrigin(int tableWidth);

    // 返回顶部三张底牌区域的总宽度。
    static int bottomCardsTotalWidth();

    // 根据游戏状态计算底部按钮组的纵坐标。
    static int buttonGroupY(bool gameActive, int tableHeight, int buttonHeight);
};

#endif // TABLELAYOUT_H
