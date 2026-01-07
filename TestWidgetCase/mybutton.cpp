#include "mybutton.h"
#include<QDebug>


MyButton::MyButton(QWidget *parent)
    :QPushButton(parent)
{
    this->setText("我是自定义按钮");
}

MyButton::~MyButton()
{
    qDebug()<<"自定义按钮的析构函数";
}
