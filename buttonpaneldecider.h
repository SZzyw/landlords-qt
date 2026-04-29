#ifndef BUTTONPANELDECIDER_H
#define BUTTONPANELDECIDER_H

#include "buttongroup.h"
#include "gamecontroll.h"
#include "gamesession.h"

// 文件说明：
// ButtonPanelDecider 根据当前对局状态计算底部按钮面板的内容和可见性。
class ButtonPanelDecider
{
public:
    // 构造一个按钮面板判定器。
    ButtonPanelDecider();

    // 计算当前应该显示哪个按钮面板。
    ButtonGroup::Panel resolvePanel(const GameSession &session, const GameControll &game) const;

    // 判断底部按钮面板当前是否应该显示。
    bool isVisible(const GameSession &session) const;
};

#endif // BUTTONPANELDECIDER_H
