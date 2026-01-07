#include "widget.h"
#include<QMessageBox>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    this->resize(250,100);
    myBtn1 = new MyButton(this);
    myBtn1->move(20,20);
    myBtn1->setText("^_^");
    myBtn1->setObjectName("smilingFace");

    myBtn2 = new MyButton(this);
    myBtn2->move(150,20);
    myBtn2->setText("T.T");
    myBtn2->setObjectName("cryingFace");
    QMetaObject::connectSlotsByName(this);
}

Widget::~Widget() {}

void Widget::on_smilingFace_clicked()
{
    QMessageBox::information(this,"提示","按钮"+this->myBtn1->text()+"被单击");
}

void Widget::on_cryingFace_clicked()
{
    QMessageBox::information(this,"提示","按钮"+this->myBtn2->text()+"被单击");
}
