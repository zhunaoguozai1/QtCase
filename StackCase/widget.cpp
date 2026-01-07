#include "widget.h"
#include "ui_widget.h"
#include<qmessagebox.h>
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

void Widget::on_pushButton_clicked()
{
    stack.push(ui->spinBox->value());
    ui->listWidget->clear();
    for(int i=stack.size()-1;i>0;i--){
        ui->listWidget->addItem(QString::number(stack.at(i)));
    }
}


void Widget::on_pushButton_2_clicked()
{
    if(!stack.isEmpty()){
        int value = stack.pop();
        ui->lineEdit->setText(QString::number(value));
        ui->listWidget->clear();
        for(int i=stack.size()-1;i>0;i--){
            ui->listWidget->addItem(QString::number(stack.at(i)));
        }
    }
    else {
        QMessageBox::information(this,"提示","栈已空");
    }


}

