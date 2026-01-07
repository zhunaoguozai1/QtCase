#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QAbstractButton>

class MyButton : public QAbstractButton
{
public:
    MyButton(QWidget *parent=nullptr);
    void paintEvent(QPaintEvent *);
};

#endif // MYBUTTON_H
