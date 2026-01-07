#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include"line.h"
#include<QList>
namespace Ui {
class MyWidget;
}

class MyWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MyWidget(QWidget *parent = nullptr);
    void setColor(QColor color);
    void setWidth(int width);
    bool saveFile(QString filename);
    bool openFile(QString filename);
    ~MyWidget();
protected:
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *);
private:
    Ui::MyWidget *ui;
    QColor curColor;        // 用于储存当前的颜色
    int curPenWidth;        // 用于存储当前线段宽度
    QPoint curBegin,curEnd; // 用于存储起点和终点

    QList<Line> data;
};

#endif // MYWIDGET_H
