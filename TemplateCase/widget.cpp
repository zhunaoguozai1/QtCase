#include "widget.h"
#include "ui_widget.h"
#include<QInputDialog>
#include<QMessageBox>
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

void Widget::on_spinBox_editingFinished()
{
    int number = ui->spinBox->value();
    sortedArr<int> intArr(number);

    ui->listWidget->clear();

    for(int i=0;i<number;i++){
        int inputValue = QInputDialog::getInt(nullptr,"输入","第"+QString::number(i+1)+"个整型树:",0);
        intArr.insert(inputValue);
    }

    for(int i=0;i<number;i++){
        ui->listWidget->addItem(QString::number(intArr.at(i)));
    }

}


void Widget::on_spinBox_2_editingFinished()
{
    int numberStr = ui->spinBox_2->value();
    sortedArr<QString>  strArr(numberStr);
    ui->listWidget_2->clear();
    for(int i=0;i<numberStr;i++){
        QString inputValue = QInputDialog::getText(nullptr,"输入","第"+QString::number(i+1)+"个字符串:");
        strArr.insert(inputValue);
    }
    for(int i=0;i<numberStr;i++){
        ui->listWidget_2->addItem(strArr.at(i));
    }

}

