#include "mywidget.h"
#include "ui_mywidget.h"
#include<QMouseEvent>
#include<QPainter>
#include<QMessageBox>
#include<QFile>
// #include<QLCDNumber>
MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyWidget)
{
    ui->setupUi(this);
    curColor=Qt::black;
    curPenWidth=1;
}

void MyWidget::setColor(QColor color)
{
    curColor=color;
}

void MyWidget::setWidth(int width)
{
    curPenWidth=width;
}

bool MyWidget::saveFile(QString filename)
{
    QFile file(filename);
    if(!file.open(QIODevice::WriteOnly|QIODevice::Text)){
        QMessageBox::information(this,"提示","文件打开失败，未保存");
        return false;
    }
    QTextStream stream(&file);
    for(int i=0;i<data.length();i++){
        stream<<data.at(i);
    }
    return true;

}

bool MyWidget::openFile(QString filename)
{
    data.clear();
    QFile file(filename);
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)){
        QMessageBox::information(this,"提示","文件打开失败，未保存");
        return false;
    }
    QTextStream stream(&file);
    while(!stream.atEnd()){
        Line line;
        stream>>line;
        data.append(line);
    }
    ui->lcdNumber->display(static_cast<int>(data.length()));
    return true;
}

MyWidget::~MyWidget()
{
    delete ui;
}

void MyWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton){
        curBegin=event->pos();
    }    update();
}

void MyWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton){
        curEnd=event->pos();
        data.append(Line(curBegin,curEnd,curColor,curPenWidth));
    }else if(event->button()==Qt::RightButton){
        if(data.count()>0)
            data.removeLast();
    }
    ui->lcdNumber->display(static_cast<int>(data.count()));
    update();
}

void MyWidget::paintEvent(QPaintEvent *)
{
    QPainter painter;
    painter.begin(this);
    QPen pen;
    for(int i=0;i<data.count();i++){
        pen.setColor(data[i].getLineColor());
        pen.setWidth(data[i].getPenWidth());
        painter.setPen(pen);
        painter.drawLine(data[i].getBegin(),data[i].getEnd());
    }
    painter.end();
}
