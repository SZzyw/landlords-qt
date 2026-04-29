#include "tablelayout.h"

#include <QtGlobal>

int TableLayout::userCardsY(int tableHeight)
{
    return tableHeight - UserCardsBottomOffset;
}

int TableLayout::userHandSpacing(int tableWidth, int cardCount)
{
    if (cardCount <= 1) {
        return 0;
    }

    int maxWidth = tableWidth - 150;
    int spacing = qMin(38, (maxWidth - CardWidth) / (cardCount - 1));
    return qMax(20, spacing);
}

int TableLayout::userHandX(int tableWidth, int avatarWidth, int cardCount)
{
    if (cardCount <= 0) {
        return tableWidth / 2;
    }

    int spacing = userHandSpacing(tableWidth, cardCount);
    int totalWidth = CardWidth + spacing * (cardCount - 1);
    int centeredX = (tableWidth - totalWidth) / 2;
    int minX = 8 + avatarWidth + 10;
    return qMax(centeredX, minX);
}

QPoint TableLayout::leftRobotHandOrigin()
{
    return QPoint(RobotCardsX, RobotCardsY);
}

QPoint TableLayout::rightRobotHandOrigin(int tableWidth)
{
    return QPoint(tableWidth - RobotCardsX - CardWidth, RobotCardsY);
}

QPoint TableLayout::actionPosition(SeatState::PlayerSeat seat,
                                   int tableWidth,
                                   int tableHeight,
                                   int totalWidth)
{
    switch (seat) {
    case SeatState::Left:
        return QPoint(RobotCardsX + CardWidth + 24, RobotAvatarY);
    case SeatState::Right:
        return QPoint(rightRobotHandOrigin(tableWidth).x() - totalWidth - 24, RobotAvatarY);
    case SeatState::User:
        return QPoint((tableWidth - totalWidth) / 2, userCardsY(tableHeight) - CardHeight - 18);
    case SeatState::Unknown:
        return QPoint((tableWidth - totalWidth) / 2, tableHeight / 2 - 70);
    }
    return QPoint((tableWidth - totalWidth) / 2, tableHeight / 2 - 70);
}

QPoint TableLayout::bidActionPosition(SeatState::PlayerSeat seat,
                                      int tableWidth,
                                      int tableHeight,
                                      const QSize &size)
{
    switch (seat) {
    case SeatState::Left:
        return QPoint(RobotCardsX + CardWidth + 24, 132);
    case SeatState::Right:
        return QPoint(rightRobotHandOrigin(tableWidth).x() - size.width() - 24, 132);
    case SeatState::User:
        return QPoint((tableWidth - size.width()) / 2, userCardsY(tableHeight) - size.height() - 28);
    case SeatState::Unknown:
        return QPoint((tableWidth - size.width()) / 2, (tableHeight - size.height()) / 2);
    }
    return QPoint((tableWidth - size.width()) / 2, (tableHeight - size.height()) / 2);
}

QPoint TableLayout::timerPosition(int tableWidth, int tableHeight)
{
    return QPoint((tableWidth - 70) / 2, (tableHeight - 70) / 2);
}

QPoint TableLayout::bottomCardsOrigin(int tableWidth)
{
    return QPoint((tableWidth - bottomCardsTotalWidth()) / 2, 48);
}

int TableLayout::bottomCardsTotalWidth()
{
    return CardWidth * 3 + 16 * 2;
}

int TableLayout::buttonGroupY(bool gameActive, int tableHeight, int buttonHeight)
{
    if (!gameActive) {
        return tableHeight - 112;
    }

    int selectedCardTop = userCardsY(tableHeight) - SelectOffset;
    return selectedCardTop - buttonHeight - 16;
}
