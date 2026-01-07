#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include"mybutton.h"
class MyWidget : public QWidget
{
    Q_OBJECT

public:
    MyWidget(QWidget *parent = nullptr);
    ~MyWidget();
private:
    MyButton *myBtn;
};
#endif // MYWIDGET_H
