#ifndef BUTTONPANELDECIDER_H
#define BUTTONPANELDECIDER_H

#include "buttongroup.h"
#include "gamecontroll.h"
#include "gamesession.h"

// 这个文件定义底部按钮面板判定器。
// 它根据当前对局状态，决定底部应该显示哪一组按钮。
class ButtonPanelDecider
{
public:
    // 构造一个按钮面板判定器。
    ButtonPanelDecider();

    // 计算当前应该显示哪个按钮面板。
    ButtonGroup::Panel resolvePanel(const GameSession &session, const GameControll &game) const;

    // 判断底部按钮面板当前是否应该可见。
    bool isVisible(const GameSession &session) const;
};

#endif // BUTTONPANELDECIDER_H
