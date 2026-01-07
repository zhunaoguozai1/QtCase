#include "widget.h"
#include "ui_widget.h"
#include<QPainter>
#include<QTimer>
#include<QTime>
#include<QRandomGenerator>
#include<QKeyEvent>
#include<QInputDialog>
#include<QTextStream>
#include<QMessageBox>
#include<QFile>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    // 设置初始参数

    cellNumX = cellNumY = 40;           // 格子数
    cellLengthX = cellLengthY = 10;     // 格子大小
    rankFile = "score.txt";
    rankDlg = new RankDialog(rankFile,this);    // 排行榜窗口
    timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,&Widget::timeout);
    connect(ui->radioEasay,&QRadioButton::clicked,this,&Widget::setHardLevel);
    connect(ui->radioMid,&QRadioButton::clicked,this,&Widget::setHardLevel);
    connect(ui->radioHard,&QRadioButton::clicked,this,&Widget::setHardLevel);
    resize(150+10+cellNumX*cellLengthX,20+cellNumY*cellLengthY);    // 设置窗口大小
    setWindowFlags(windowFlags()&~Qt::WindowMaximizeButtonHint);    // 禁止最大化按钮
    setFixedSize(this->width(),this->height());                      // 禁止拖动窗口大小
    // 申请棋盘存储空间：动态二维数组 cellNumX*cellNumY;
    board = new Role*[cellNumX];
    for(int i=0;i<cellNumX;i++){
        board[i]=new Role[cellNumY];
    }
    initGame();
}

Widget::~Widget()
{
    delete ui;
    for(int i=0;i<cellNumX;i++){    // 释放棋盘空间
        delete board[i];
    }
    delete board;

}

void Widget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QBrush brush(Qt::SolidPattern);
    for(int i=0;i<cellNumX;i++)
        for(int j=0;j<cellNumY;j++){
            switch (board[i][j]) {
            case NOTHING:
                brush.setColor(QColor(255,255,200));
                break;
            case WALL:
                brush.setColor(Qt::black);
                break;
            case SNAKEBODY:
                brush.setColor(Qt::blue);
                break;
            case SNAKEHEAD:
                brush.setColor(Qt::darkBlue);
                break;
            case FOOD:
                brush.setColor(Qt::red);
                break;
            }
            painter.setBrush(brush);
            painter.drawRect(150+i*cellLengthX,10+j*cellLengthY,cellLengthX,cellLengthY);
        }
    ui->lcdNumber->display(foodNum);
}

void Widget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Down:
        newDirect=DOWN;
        break;
    case Qt::Key_Up:
        newDirect=UP;
        break;
    case Qt::Key_Left:
        newDirect=LEFT;
        break;
    case Qt::Key_Right:
        newDirect=RIGHT;
        break;
    }
}

void Widget::on_btnBegin_clicked()
{
    setHardLevel();
    timer->start(1000/hardLevel);
    ui->btnBegin->setDisabled(true);
    ui->btnPause->setEnabled(true);
    ui->btnReinit->setEnabled(true);
    ui->groupBox->setDisabled(true);
}

void Widget::on_btnReinit_clicked()
{
    timer->stop();
    initGame();
}

void Widget::on_btnPause_toggled(bool checked)
{
    if(checked){
        timer->blockSignals(true);  // 阻塞timer发出信号
        ui->btnPause->setText("继续");
        ui->groupBox->setEnabled(true);
    }else {
        timer->blockSignals(false);
        ui->btnPause->setText("暂停");
        ui->groupBox->setDisabled(true);
    }

}

void Widget::on_btnRank_clicked()
{
    if(rankDlg==nullptr)
        rankDlg = new RankDialog(rankFile,this);        // 排行榜窗口
    rankDlg->rankAndShow();
}

void Widget::setHardLevel()
{
    if(ui->radioEasay->isChecked())
        hardLevel=5;
    else if (ui->radioMid->isChecked())
        hardLevel=10;
    else if(ui->radioHard->isChecked())
        hardLevel=15;
    timer->setInterval(1000/hardLevel);
}

void Widget::timeout()
{
    QPoint delPoint;    // 蛇身上要删除的点
    QPoint snakeHead = snake.last();    // 蛇头
    int newCellX = snakeHead.x();
    int newCellY = snakeHead.y();
    // 更新当前方向，若为原来反方向，则不变
    switch (direct) {
    case UP:
        if(newDirect!=DOWN)
            direct = newDirect;
        break;
    case DOWN:
        if(newDirect!=UP)
            direct = newDirect;
        break;
    case LEFT:
        if(newDirect!=RIGHT)
            direct = newDirect;
        break;
    case RIGHT:
        if(newDirect!=LEFT)
            direct = newDirect;
        break;
    }
    switch (direct) {
    case UP:
        newCellY -= 1; // 上：Y轴减1
        break;
    case DOWN:
        newCellY += 1; // 下：Y轴加1
        break;
    case LEFT:
        newCellX -= 1; // 左：X轴减1
        break;
    case RIGHT:
        newCellX += 1; // 右：X轴加1
        break;
    }
    switch (board[newCellX][newCellY]) {
    case WALL:
    case SNAKEHEAD:
    case SNAKEBODY:
        gameOver();
        break;
    case NOTHING:
        snake.enqueue(QPoint(newCellX,newCellY));
        delPoint=snake.dequeue();
        board[snakeHead.x()][snakeHead.y()]=SNAKEBODY;
        board[newCellX][newCellY]=SNAKEHEAD;
        board[delPoint.x()][delPoint.y()]=NOTHING;
        break;
    case FOOD:
        snake.enqueue(QPoint(newCellX,newCellY));
        board[snakeHead.x()][snakeHead.y()]=SNAKEBODY;
        board[newCellX][newCellY]=SNAKEHEAD;
        foodNum++;
        generatorFood();
        break;
    }
    repaint();
}

void Widget::generatorFood()
{
    do{
        int x = 1 + QRandomGenerator::global()->bounded(cellNumX - 1);
        int y = 1 + QRandomGenerator::global()->bounded(cellNumY - 1);
        if(board[x][y]==NOTHING){
            board[x][y]=FOOD;
            break;
        }
    }while(true);
}

void Widget::initGame()
{
    foodNum = 0;    // 吃到的食物总数
    ui->lcdNumber->display(foodNum);    // 初始化LCD显示
    direct = newDirect = RIGHT;         // 蛇当前前进的方向，下一次前进的方向初始值
    ui->radioEasay->setChecked(true);   // 默认简单模式
    ui->btnBegin->setEnabled(true);     // 开始游戏设置允许点击
    ui->btnPause->setDisabled(true);    // 禁用暂停按钮
    ui->btnReinit->setDisabled(true);   // 禁用重新开始按钮
    ui->groupBox->setEnabled(true);
    // 设置棋盘空格位置
    for(int i=1;i<cellNumX-1;i++)
        for(int j =1;j<cellNumY-1;j++)
            board[i][j]=NOTHING;
    // 设置棋盘最外围
    for(int i=0;i<cellNumX;i++){
        board[i][0]=WALL;
        board[i][cellNumY-1]=WALL;
        board[0][i]=WALL;
        board[cellNumX-1][i]=WALL;
    }
    snake.clear();      // 产生初始的蛇
    snake.enqueue(QPoint(1,cellNumY/2));
    snake.enqueue(QPoint(2,cellNumY/2));
    snake.enqueue(QPoint(3,cellNumY/2));
    board[1][cellNumY/2]=SNAKEBODY;
    board[2][cellNumY/2]=SNAKEBODY;
    board[3][cellNumY/2]=SNAKEHEAD;     // 蛇头在队列尾部
    generatorFood();                    // 产生食物
    repaint();
}

void Widget::gameOver()
{
    timer->stop();
    QString playerName = QInputDialog::getText(this,"游戏结束!!!","请输入玩家姓名:");
    if(!playerName.isEmpty()){
        QFile file(rankFile);
        if(!file.exists()){
            file.open(QIODevice::ReadWrite|QIODevice::Text);
            QTextStream stream(&file);
            stream<<" "<<playerName<<" "<<foodNum;
            file.close();
        }
        else if(!file.open(QIODevice::WriteOnly|QIODevice::Append|QIODevice::Text)){
            QMessageBox::information(this,"提示","排行榜文件打开失败");
        }else {
            QTextStream stream(&file);
            stream<<" "<<playerName<<" "<<foodNum;
            file.close();
        }
    }
    initGame();
}

