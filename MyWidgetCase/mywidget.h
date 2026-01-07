#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include<QLineEdit>
class MyWidget : public QWidget
{
    Q_OBJECT

public:
    MyWidget(QWidget *parent = nullptr);
    ~MyWidget();
    void func(QString text);
signals:
    void specialStrSig(QString);
public slots:
    void EnterPressedSlot();
    void specialStrSlot(QString);
private:
    QLineEdit *edit1;
    QLineEdit *edit2;
};
#endif // MYWIDGET_H
