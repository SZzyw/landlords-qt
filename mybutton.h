#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QEnterEvent>
#include <QEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPixmap>
#include <QPoint>
#include <QPushButton>
#include <QString>

// 文件说明：
// MyButton 是项目里的图片按钮，负责普通、悬停、按下三种状态的绘制。
class MyButton : public QPushButton
{
    Q_OBJECT

public:
    // 构造一个图片按钮。
    explicit MyButton(QWidget *parent = nullptr);

    // 设置普通、悬停、按下三种状态对应的图片路径。
    void setImage(QString normal, QString hover, QString pressed);

    // 设置图片在按钮内部绘制时的偏移量。
    void setImageOffset(int x, int y);

protected:
    // 处理鼠标按下事件，并切换到按下态图片。
    void mousePressEvent(QMouseEvent *ev) override;

    // 处理鼠标释放事件，并恢复到对应状态图片。
    void mouseReleaseEvent(QMouseEvent *ev) override;

    // 鼠标进入按钮区域时切换到悬停态图片。
    void enterEvent(QEnterEvent *ev) override;

    // 鼠标离开按钮区域时恢复普通态图片。
    void leaveEvent(QEvent *ev) override;

    // 自定义绘制当前状态的按钮图片。
    void paintEvent(QPaintEvent *ev) override;

private:
    // 普通状态下使用的图片路径。
    QString normal;

    // 悬停状态下使用的图片路径。
    QString hover;

    // 按下状态下使用的图片路径。
    QString pressed;

    // 当前实际显示的图片。
    QPixmap pixmap;

    // 图片绘制时使用的额外偏移量。
    QPoint imageOffset;
};

#endif // MYBUTTON_H
