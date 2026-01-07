#include "mywidget.h"

MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
{
    this->resize(100,100);
    myBtn =new MyButton();
    myBtn->show();

}

MyWidget::~MyWidget() {
    qDebug()<<"自定义窗口类的析构函数被调用";
}
