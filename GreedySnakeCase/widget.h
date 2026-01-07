#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include<QTimer>
#include<QQueue>
#include"rankdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
protected:
    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *);

private slots:
    void on_btnBegin_clicked();
    void on_btnReinit_clicked();
    void on_btnPause_toggled(bool checked);
    void on_btnRank_clicked();
    void setHardLevel();
    void timeout();
private:
    Ui::Widget *ui;
    void generatorFood();
    void initGame();
    void gameOver();
    enum Role{                        // 可选棋盘状态
        NOTHING,SNAKEBODY,SNAKEHEAD,WALL,FOOD
    };
    enum Direction{                   // 可选的前进方向
        UP,DOWN,LEFT,RIGHT
    };
    Role **board;                     // 用于存储整个棋盘
    QQueue<QPoint>snake;              // 用点坐标队列表示蛇身体
    int cellNumX,cellNumY;            // 棋盘x,y方向上的格子数
    int cellLengthX,cellLengthY;      // 一个格子的长度和宽度
    Direction direct,newDirect;       // 当前蛇前进的方向，即将要前进的方向
    int hardLevel=1;                  // 当前难度水平
    QTimer *timer;                    // 定时器
    int foodNum=0;                    // 吃到食物数
    QString rankFile;                 // 排行榜数据文件
    RankDialog *rankDlg;              // 排行榜窗口

};
#endif // WIDGET_H
