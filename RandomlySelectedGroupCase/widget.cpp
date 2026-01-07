#include "widget.h"
#include "ui_widget.h"

#include<QFile>
#include<QFileInfo>
#include<QMessageBox>
#include<QPalette>
#include<QTime>
#include<QDebug>
#include<QTimer>
#include<QDir>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
        this->setWindowTitle("实验随机分组程序");
    setAutoFillBackground(true);
    QPalette pal =this->palette();
    pal.setColor(QPalette::Window,QColor(255,255,255));
    setPalette(pal);

    groupFileName = "grouplist.txt";
    alreadyFileName="alreadyInfo.txt";
    readGroupList();
    readAlreadyList();
    showInfo();
    generateWaitingList();
    showWaiting();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_btnBegin_clicked()
{
    QTime time(QTime::currentTime());
    srand(time.msec()+time.second()*1000);
    int n =rand()%waitingList.size();
    int selectedNo=waitingList.at(n).getNo();
    QString str = "实验"
                  +QString::number(ui->cbExperimentNumber->currentIndex()+1)
                  +"第"+QString::number(ui->spinBoxNumber->value())
                  +"题：组"+QString::number(selectedNo)+"("
                  +groupList.at(selectedNo-1).getStudent1();
    if(groupList.at(selectedNo-1).getStudent2()!="0"){
        str+="\t"+groupList.at(selectedNo-1).getStudent2();
    }
    str+=")";
    ui->textBAlready->append(str);
    waitingList.removeAt(n);
    QString tmp = QString::number(ui->cbExperimentNumber->currentIndex()+1)
                  +"("+QString::number(ui->spinBoxNumber->value())
                                          +")";
    groupList[selectedNo-1].setAlreadyCount(
        groupList[selectedNo-1].getAlreadyCount()+1);
    groupList[selectedNo-1].setAlreadyDetail(
        groupList[selectedNo-1].getAlreadyDetail()+tmp);
    writeAlreadList();
    showInfo();
    generateWaitingList();
    showWaiting();
}

void Widget::reUse()
{
    ui->btnBegin->setEnabled(true);
}


void Widget::on_btnBegin_released()
{
    ui->btnBegin->setEnabled(false);
    QTimer::singleShot(1000,this,SLOT(reUse()));
}

void Widget::readGroupList()
{
    groupList.clear();
    QFile file(groupFileName);
    if(!file.exists()){
        QMessageBox::information(this,"提示","未找到分组名单文件");
        exit(0);
    }
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)){
        QMessageBox::information(this,"提示","分组名单文件打开失败");
        exit(0);
    }
    QTextStream stream(&file);
    QString student1,student2;
    for(groupNum =1;!stream.atEnd();groupNum++){
        stream>>student1>>student2;
        Group oneGroup(groupNum,student1,student2);
        groupList.append(oneGroup);
    }
    groupNum--;     // 总组数
    file.close();
}

void Widget::readAlreadyList()
{
    QFile file(alreadyFileName);
    if(!file.exists()){
        file.open(QIODevice::ReadWrite|QIODevice::Text);
        QTextStream stream2(&file);
        stream2<<0<<"\t\t";
        for(unsigned i=0;i<groupNum;i++){
            stream2<<Qt::endl<<" "<<i+1<<"\t"<<0;
        }
        file.close();
    }
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)){
        QMessageBox::information(this,"提示","文件打开失败");
        exit(0);
    }
    QTextStream stream3(&file);
    stream3>>roundNo;
    ui->label->setText("共"+QString::number(groupNum)
                       +"组，已经轮流"+QString::number(roundNo)
                       +"轮，现在处于第"+QString::number(roundNo+1)
                       +"轮");
    unsigned no,alreadyCount;
    QString alreadyDetail;
    for(int i=0;!stream3.atEnd();i++){
        stream3>>no>>alreadyCount;
        groupList[i].setAlreadyCount(alreadyCount);
        if(alreadyCount!=0){
            stream3>>alreadyDetail;
            groupList[i].setAlreadyDetail(alreadyDetail);
        }
    }
    file.close();
}

void Widget::showInfo()
{
    ui->textBAll->clear();
    ui->textBAll->setTextColor(Qt::blue);
    ui->textBAll->append("组号\t学生1\t学生2\t已汇报情况");
    ui->textBAll->append(QString(50,'-'));
    ui->textBAll->setTextColor(Qt::black);
    for(int i=0;i<groupList.size();i++){
        QString info = QString::number(groupList.at(i).getNo())
                       +":\t"+groupList.at(i).getStudent1();
        if(groupList.at(i).getStudent2()!="0")
            info+="\t"+groupList.at(i).getStudent2();
        else
            info+="\t";
        info += "\t"+groupList.at(i).getAlreadyDetail();
        ui->textBAll->append(info);
    }
}

void Widget::showWaiting()
{
    ui->textBRange->clear();
    ui->textBRange->setTextColor(Qt::blue);
    ui->textBRange->append("抽组范围");
    ui->textBRange->append(QString(8,'-'));
    ui->textBRange->setTextColor(Qt::black);
    if(waitingList.size()>0){
        for(int i=0;i<waitingList.size();i++){
            ui->textBRange->append(QString::number(waitingList.at(i).getNo()));
        }
    }else {
        roundNo = roundNo+1;
        generateWaitingList();
        showWaiting();
    }
}

void Widget::generateWaitingList()
{
    waitingList.clear();
    for(int i=0;i<groupList.size();i++){
        if(groupList[i].getAlreadyCount()<=roundNo)
            waitingList.append(groupList.at(i));
    }
}

void Widget::writeAlreadList()
{
    QFile file(alreadyFileName);
    QFileInfo fileInfo(alreadyFileName);
    QString newFileName = "alreadyInfo-"
                          +QString::number(QDate::currentDate().month())+"-"
                          +QString::number(QDate::currentDate().day())+"-"
                          +QString::number(QTime::currentTime().hour())+"-"
                          +QString::number(QTime::currentTime().minute())+"-"
                          +QString::number(QTime::currentTime().second())+"-"+".txt";
    if(!file.copy(fileInfo.absolutePath()+"\\"+newFileName))
        qDebug()<<"结果文件备份未成功";
    else
        qDebug()<<"原文件已经备份为："+newFileName;
    int i=0;
    for(;!file.open(QIODevice::WriteOnly|QIODevice::Text)&&i<5;i++)
        sleep(1);
    if(i==5){
        QMessageBox::information(this,"提示","备份文件写入失败");
        exit(0);
    }
    QTextStream stream(&file);
    stream<<roundNo<<"\t\t";
    for(unsigned i=0;i<groupNum;i++){
        stream<<Qt::endl<<" "<<i+1<<"\t"<<groupList[i].getAlreadyCount();
        if(groupList.at(i).getAlreadyCount()!=0){
            stream<<"\t"<<groupList[i].getAlreadyDetail();
        }
    }
    file.close();
}

void Widget::sleep(int i)
{
    QTime reachTime = QTime::currentTime().addSecs(i);
    while(QTime::currentTime()<reachTime);
}

