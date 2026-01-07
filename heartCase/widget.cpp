#include "widget.h"
#include "ui_widget.h"
#include<QMessageBox>
// #include<mybutton.h>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setWindowTitle("I HAVE A QUESTION");
    this->setWindowIcon(QIcon(":/images/title.ico"));
    initImgLabel();

    ui->btnYes->raise();
    btn = new MyButton(this);
    btn->setText("DISLIKE");
    btn->move(240,220);
    btn->show();
    btn->raise();
    connect(btn,&MyButton::btnIsRunning,this,&Widget::initImgLabel);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::initImgLabel()
{
    ui->labelImg->setPixmap(QPixmap(":/images/heart.png"));
    ui->labelImg->resize(100,100);
    ui->labelImg->setScaledContents(true);
    ui->labelImg->move(this->width()/2-ui->labelImg->width()/2,
                       this->width()/2-ui->labelImg->height()/2);

    if(nowTimer!=0)
        killTimer(nowTimer);
    nowTimer = 0;
}

void Widget::startImageGrow()
{
    if(nowTimer!=0){
        killTimer(nowTimer);
    }
    nowTimer = startTimer(20);  // 启动一个定时器 20ms触发一次
}

void Widget::timerEvent(QTimerEvent *)
{
    int userAreaWidth = geometry().width();
    int userAreaHeight = geometry().height();
    int imgWidth = ui->labelImg->width();
    int imgHeight = ui->labelImg->height();
    int posX = ui->labelImg->pos().x();
    int posY = ui->labelImg->pos().y();
    if(posX > 0 && imgWidth + posX < userAreaWidth && posY > 0&& posY + imgHeight < userAreaHeight)
    {
        ui->labelImg->resize(imgWidth+2,imgHeight+2);
        ui->labelImg->move(ui->labelImg->x()-1,ui->labelImg->y()-1);
    }else {
        killTimer(nowTimer);
        nowTimer=0;
    }
}

void Widget::on_btnYes_clicked()
{
    startImageGrow();
    QMessageBox::information(this,"^_^比心^_^","I LIKE YOU TOO.");
}

