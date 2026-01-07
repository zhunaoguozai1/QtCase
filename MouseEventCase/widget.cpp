#include "widget.h"
#include "ui_widget.h"
#include<QMouseEvent>
#include<QDebug>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}

bool Widget::event(QEvent *event)
{
    if(event->type()==QEvent::MouseButtonRelease){
        QMouseEvent *mEvent = static_cast<QMouseEvent *>(event);
        MyEventFunc(mEvent);
        return true;
    }
    return QWidget::event(event);
}




void Widget::mousePressEvent(QMouseEvent *event)
{
    if(event->type()==QEvent::MouseButtonPress){
        if(event->button()==Qt::LeftButton){
            qDebug()<<"leftButton Pressed,location is"<<event->pos()
                     <<"Screen coordinate is"<<event->globalPosition();
        }else if(event->button()==Qt::RightButton){
            qDebug()<<"rightButton Pressed,location is"<<event->pos()
            <<"Screen coordinate is"<<event->globalPosition();
        }
    }
    event->accept();
}

void Widget::MyEventFunc(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton)
        qDebug()<<"left Release";
    else if(event->button()==Qt::RightButton)
        qDebug()<<"right Release";
    event->accept();
}
