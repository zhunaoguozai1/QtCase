#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include"mybutton.h"

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget();
private:
    MyButton *myBtn1,*myBtn2;
public slots:
    void on_smilingFace_clicked();
    void on_cryingFace_clicked();
};
#endif // WIDGET_H
