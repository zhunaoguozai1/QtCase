#ifndef MYCLOCK_H
#define MYCLOCK_H

#include <QWidget>
#include<QTimer>
QT_BEGIN_NAMESPACE
namespace Ui {
class MyClock;
}
QT_END_NAMESPACE

class MyClock : public QWidget
{
    Q_OBJECT

public:
    MyClock(QWidget *parent = nullptr);
    ~MyClock();
    void paintEvent(QPaintEvent* event);

private:
    qreal calculateRadius(QPointF &center);
    void drawClockDial(QPainter &painter);
    // ========== 整合后的指针绘制函数 ==========
    // 枚举：标记指针类型（方便函数内区分）
    enum HandType { HourHand, MinuteHand, SecondHand };
    // 多边形指针绘制函数
    void drawHand(QPainter &painter, qreal angle, const QColor &color, qreal width, qreal length);
    Ui::MyClock *ui;
};
#endif // MYCLOCK_H
