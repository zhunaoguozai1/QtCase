#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QPushButton>

class MyButton : public QPushButton
{
public:
    MyButton(QWidget *parent=nullptr);
    ~MyButton();
};

#endif // MYBUTTON_H
