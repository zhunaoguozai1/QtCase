#include "mybutton.h"

MyButton::MyButton(QWidget*parent)
    :QPushButton(parent)
{
    setMouseTracking(true);
    this->resize(75,32);
}

void MyButton::mouseMoveEvent(QMouseEvent *event)
{
    QWidget *parent = qobject_cast<QWidget*>(this->parent());
    int x = rand()%(parent->geometry().width() - this->width());
    int y = rand()%(parent->height() - this->height());
    this->move(x,y);
    emit btnIsRunning();
}
