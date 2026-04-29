#ifndef GAMESCENEWIDGETS_H
#define GAMESCENEWIDGETS_H

#include "buttongroup.h"

#include <QLabel>
#include <QWidget>

// 文件说明：
// GameSceneWidgets 收集渲染器需要直接操作的界面控件。
class GameSceneWidgets
{
public:
    // 构造一个空的界面控件集合。
    GameSceneWidgets();

    // 构造一个完整的界面控件集合。
    GameSceneWidgets(QWidget *centralWidget,
                     ButtonGroup *buttonGroup,
                     QLabel *leftAvatarLabel,
                     QLabel *rightAvatarLabel,
                     QLabel *userAvatarLabel);

    // 游戏场景所在的中心区域。
    QWidget *centralWidget;

    // 底部按钮面板。
    ButtonGroup *buttonGroup;

    // 左侧机器人头像标签。
    QLabel *leftAvatarLabel;

    // 右侧机器人头像标签。
    QLabel *rightAvatarLabel;

    // 底部玩家头像标签。
    QLabel *userAvatarLabel;
};

#endif // GAMESCENEWIDGETS_H
