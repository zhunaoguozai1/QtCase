#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    , timerNum(0)
{
    ui->setupUi(this);
    ui->label->setStyleSheet("color:blue");
}

Widget::~Widget()
{
    delete ui;
}

void Widget::timerEvent(QTimerEvent *event)
{
    static int i=0;
    if(i==0){
        ui->label->setStyleSheet("color:red");
        i=1;
    }else{
        ui->label->setStyleSheet("color:blue");
        i=0;
    }
}

void Widget::on_pushButton_clicked()
{
    // if(timerNum!=0)
    //     killTimer(timerNum);
    timerNum=startTimer(500);
    ui->label->setStyleSheet("color:blue");
}


void Widget::on_pushButton_2_clicked()
{
    if(timerNum!=0){
        killTimer(timerNum);
        timerNum=0;
    }
    ui->label->setStyleSheet("color:blue");
}


