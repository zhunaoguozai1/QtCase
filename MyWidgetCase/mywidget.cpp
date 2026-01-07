#include "mywidget.h"
#include<QLineEdit>
#include<QMessageBox>
MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
{
    this->resize(250,140);

    edit1 = new QLineEdit(this);
    edit2 = new QLineEdit(this);
    edit1->move(10,20);
    edit2->move(10,60);

    connect(edit1,&QLineEdit::returnPressed,this,&MyWidget::EnterPressedSlot);
    connect(this,&MyWidget::specialStrSig,this,&MyWidget::specialStrSlot);
    connect(this,&MyWidget::specialStrSig,this,&MyWidget::func);
}

MyWidget::~MyWidget() {}

void MyWidget::func(QString text)
{
    QMessageBox::information(this,"彩蛋","我是普通成员函数"+text);
}

void MyWidget::EnterPressedSlot()
{
    QString text = edit1->text();
    edit2->setText("输入为："+text);
    if(text == "2020")
    {
        emit specialStrSig(text);
    }
}

void MyWidget::specialStrSlot(QString text)
{
    QMessageBox::information(this,"彩蛋","恭喜你找到了彩蛋"+text);
}

