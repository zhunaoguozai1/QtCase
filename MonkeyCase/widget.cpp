#include "widget.h"
#include "ui_widget.h"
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

void Widget::initial(int number, int m)
{
    this->m=m;
    ui->label->setText("共"+QString::number(number)+"只猴子，数到"+QString::number(m)+"退出");
    for(int i=1;i<= number;i++){
        monkeyList.append(QString::number(i));
    }
    currentMonkey=monkeyList.begin();
    showMonkeyList();
}


void Widget::showMonkeyList()
{
    QString str;
    QList<QString>::iterator iter;
    for(iter=monkeyList.begin();iter!=monkeyList.end();iter++){
        if(iter==currentMonkey)
            str+='*'+*iter+' ';
        else
            str+=*iter+' ';
    }
    ui->textEdit->setText(str);
    if(monkeyList.size()==1){
        QString bigBoss = *monkeyList.begin();
        QMessageBox::information(this,"提示","新大王为猴子"+bigBoss);
        this->close();
    }
}

void Widget::on_pushButton_clicked()
{
    for(int i=1;i<m;i++){
        currentMonkey++;
        if(currentMonkey==monkeyList.end())
            currentMonkey=monkeyList.begin();
    }
    ui->lineEdit->setText(*currentMonkey);
    currentMonkey=monkeyList.erase(currentMonkey);
    if(currentMonkey==monkeyList.end())
        currentMonkey=monkeyList.begin();
    showMonkeyList();
}

