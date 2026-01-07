#include "widget.h"
#include<QPainter>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    this->resize(300,200);
}

Widget::~Widget() {}

void Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    // 画弧线
    QRectF rectangle(10,20,50,40);
    int startAngle = 30 *16;
    int spanAngle = 50 *16;
    painter.drawArc(rectangle,startAngle,spanAngle);

    // 画扇型
    rectangle.setRect(10+50,20,50,40);
    painter.drawPie(rectangle,startAngle,spanAngle);

    // 画点
    QPen myPen;
    myPen.setWidth(10);
    painter.setPen(myPen);
    painter.drawPoint(150,40);

    // 画多个点
    QPointF pts[3]={{10,10},{30,10},{50,10}};
    painter.drawPoints(pts,3);

    // 画线段
    myPen.setWidth(1);
    painter.setPen(myPen);
    painter.drawLine(200,30,220,50);

    // 画圆角矩形
    rectangle.setRect(220,70,50,30);
    painter.drawRoundedRect(rectangle,5,5); // 5,5表示矩形的圆角度

    // 画文本
    painter.drawText(10,130,"hello Qt");

    // 画多边形,最后一个点默认连接到第一个点
    QPointF ployPts[4]={{120,120},{180,150},{130,140},{120,150}};
    painter.drawPolygon(ployPts,4);

    // 画凸多边形，如果提供的多边形不是凸的，则结果不确定
    QPointF ployPts2[4]={{180,120},{240,150},{190,140},{180,170}};
    painter.drawConvexPolygon(ployPts2,4);

    // 画折线
    QPointF ployPts3[4]={{240,120},{300,150},{150,140},{240,170}};
    painter.drawPolyline(ployPts3,4);

    // 擦除矩形内容
    painter.eraseRect(0,0,150,100);
}
