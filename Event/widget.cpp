#include "widget.h"
#include "ui_widget.h"
#include<QLabel>
#include<QWheelEvent>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    label = new QLabel(this);
    label->resize(400,400);
    label->move(50, 50);
    label->setPixmap(QPixmap(":/images/jiyi.png").scaled(label->size()
                     ,Qt::KeepAspectRatio, Qt::SmoothTransformation));


}

Widget::~Widget()
{
    delete ui;
}

void Widget::wheelEvent(QWheelEvent *event)
{
    int newW = label->width();
    int newH = label->height();

    if(event->angleDelta().y()>0){
        newW +=5;
        newH +=5;
    } else{
        // 新增：限制最小尺寸，避免缩到负数
        newW = qMax(50, newW -5);
        newH = qMax(50, newH -5);
    }

    label->resize(newW, newH);
    // 核心修改：重新缩放图片（基于原始图，同步标签大小）
    label->setPixmap(QPixmap(":/images/jiyi.png").scaled(label->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    event->accept();
}
