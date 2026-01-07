#include "mybutton.h"
#include<QPainter>
#include<QRectF>

MyButton::MyButton(QWidget *parent):QAbstractButton(parent) {
    this->resize(60,40);
    this->setText("-_-");
}

void MyButton::paintEvent(QPaintEvent *)
{
    QSize size =this->size();

    QPainter painter(this);
    painter.setPen(QPen(Qt::red,5));
    painter.setBrush(QBrush(Qt::yellow));
    painter.drawEllipse(2,2,size.width()-5,size.height()-5);

    painter.setFont(QFont("黑体",16));
    painter.setPen(QPen(Qt::black,5));
    QRectF rect(0,0,size.width(),size.height());
    painter.drawText(rect,Qt::AlignCenter,this->text());

    painter.end();
}
