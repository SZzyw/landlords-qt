#ifndef CARDPANEL_H
#define CARDPANEL_H

#include "card.h"
#include "player.h"

#include <QMouseEvent>
#include <QPaintEvent>
#include <QPixmap>
#include <QWidget>

// 文件说明：
// CardPanel 是单张牌对应的界面控件，负责显示、选中和点击交互。
class CardPanel : public QWidget
{
    Q_OBJECT

public:
    // 构造一张牌的界面控件。
    explicit CardPanel(QWidget *parent = nullptr);

    // 设置这张牌的正面图片和背面图片。
    void setImage(const QPixmap &front, const QPixmap &back);

    // 读取当前牌的正面图片。
    QPixmap getImage() const;

    // 设置当前显示正面还是背面。
    void setIsFront(bool isFront);

    // 判断当前是否显示正面。
    bool getIsFront() const;

    // 设置当前是否处于选中状态。
    void setIsSelect(bool isSelect);

    // 判断当前是否处于选中状态。
    bool getIsSelect() const;

    // 记录这张控件对应的牌数据。
    void SetCard(const Card &card);

    // 读取这张控件对应的牌数据。
    Card GetCard() const;

    // 记录这张牌当前属于哪个玩家。
    void setPlayer(Player *player);

    // 读取这张牌当前属于哪个玩家。
    Player *getPlayer() const;

protected:
    // 自定义绘制牌面。
    void paintEvent(QPaintEvent *event) override;

    // 处理鼠标点击，并发出 clicked 信号。
    void mousePressEvent(QMouseEvent *event) override;

private:
    // 牌正面的图片。
    QPixmap front;

    // 牌背面的图片。
    QPixmap back;

    // 这张控件对应的牌数据。
    Card card;

    // 当前持有这张牌的玩家。
    Player *player;

    // 当前是否显示正面。
    bool isFront;

    // 当前是否已被选中。
    bool isSelect;

signals:
    // 这张牌被点击时发出。
    void clicked(CardPanel *panel);
};

#endif // CARDPANEL_H
