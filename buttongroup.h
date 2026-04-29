#ifndef BUTTONGROUP_H
#define BUTTONGROUP_H

#include "ui_buttongroup.h"

#include <QWidget>

// 文件说明：
// ButtonGroup 管理底部按钮区域，根据阶段切换“开始/叫分/出牌”等不同面板。
class ButtonGroup : public QWidget
{
    Q_OBJECT

public:
    // 底部按钮区域当前显示的页面类型。
    enum Panel {
        Start,       // 开始游戏面板
        PlayCard,    // 只能出牌面板
        PassOrPlay,  // 可以“不要”或“出牌”的面板
        CallLord,    // 叫地主/抢地主面板
        Empty        // 空白面板
    };

    // 构造按钮组控件。
    explicit ButtonGroup(QWidget *parent = nullptr);

    // 释放由 Qt Designer 生成的界面对象。
    ~ButtonGroup();

    // 切换到底部按钮区域的指定页面。
    void selectPanel(Panel type);

signals:
    // 点击“开始游戏”按钮时发出。
    void startGame();

    // 点击“出牌”按钮时发出。
    void playHand();

    // 点击“不要”按钮时发出。
    void pass();

    // 点击叫分按钮时发出。
    // bet：本次选择的分数，0 表示不叫/不抢。
    void betPoint(int bet);

private:
    // 初始化按钮图片、尺寸和信号连接。
    void initializeButtons();

    // Qt Designer 生成的界面对象指针。
    Ui::ButtonGroup *ui;
};

#endif // BUTTONGROUP_H
