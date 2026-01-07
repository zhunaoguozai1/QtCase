#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include<mybutton.h>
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
    int nowTimer = 0;

private slots:
    void on_btnYes_clicked();

private:
    Ui::Widget *ui;
    MyButton* btn;
    void initImgLabel();
    void startImageGrow();
    void timerEvent(QTimerEvent*);
};
#endif // WIDGET_H
