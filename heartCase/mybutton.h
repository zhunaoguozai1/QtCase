#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QObject>
#include<QPushButton>
#include<QMoveEvent>

class MyButton:public QPushButton
{
    Q_OBJECT
public:
    MyButton(QWidget *parent = nullptr);
protected:
    void mouseMoveEvent(QMouseEvent* event);
signals:
    void btnIsRunning();
};

#endif // MYBUTTON_H
