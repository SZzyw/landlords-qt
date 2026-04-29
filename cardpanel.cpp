#include "cardpanel.h"

#include <QPainter>

CardPanel::CardPanel(QWidget *parent)
    : QWidget{parent}, player(nullptr), isFront(true), isSelect(false)
{
}

void CardPanel::setImage(const QPixmap &front, const QPixmap &back)
{
    this->front=front;
    this->back=back;
    setFixedSize(this->front.size());
    update();
}

QPixmap CardPanel::getImage() const
{
    return this->front;
}

void CardPanel::setIsFront(bool isFront)
{
    this->isFront=isFront;
    update();
}

bool CardPanel::getIsFront() const
{
    return this->isFront;
}

void CardPanel::setIsSelect(bool isSelect)
{
    this->isSelect=isSelect;
    update();
}

bool CardPanel::getIsSelect() const
{
    return this->isSelect;
}

void CardPanel::SetCard(const Card &card)
{
    this->card=card;
}

Card CardPanel::GetCard() const
{
    return this->card;
}

void CardPanel::setPlayer(Player *player)
{
    this->player=player;
}

Player *CardPanel::getPlayer() const
{
    return this->player;
}

//窗口重绘事件
void CardPanel::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    (void)event;
    if(this->isFront){
        painter.drawPixmap(rect(),this->front);
    }
    else{
        painter.drawPixmap(rect(),this->back);
    }
}

void CardPanel::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton){
        emit clicked(this);
    }
    QWidget::mousePressEvent(event);
}
