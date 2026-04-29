#include "mybutton.h"

#include <QPainter>

#include "QPushButton"

MyButton::MyButton(QWidget *parent)
    : QPushButton{parent}
{}

void MyButton::setImage(QString normal, QString hover, QString pressed)
{
    this->normal=normal;
    this->hover=hover;
    this->pressed=pressed;
    this->pixmap.load(normal);
    update();
}

void MyButton::setImageOffset(int x,int y)
{
    imageOffset = QPoint(x,y);
    update();
}

void MyButton::mousePressEvent(QMouseEvent *ev)
{
    if(ev->button()==Qt::LeftButton){
        pixmap.load(pressed);
    }
    update();
    QPushButton::mousePressEvent(ev);
}

void MyButton::mouseReleaseEvent(QMouseEvent *ev)
{
    if(ev->button()==Qt::LeftButton){
        pixmap.load(normal);
    }
    update();
    QPushButton::mouseReleaseEvent(ev);
}

void MyButton::enterEvent(QEnterEvent *ev)
{
    pixmap.load(hover);
    update();
    QPushButton::enterEvent(ev);
}

void MyButton::leaveEvent(QEvent *ev)
{
    pixmap.load(normal);
    update();
    QPushButton::leaveEvent(ev);
}

void MyButton::paintEvent(QPaintEvent *ev)
{
    QPainter p(this);
    Q_UNUSED(ev);
    p.drawPixmap(rect().translated(imageOffset),pixmap);
}
