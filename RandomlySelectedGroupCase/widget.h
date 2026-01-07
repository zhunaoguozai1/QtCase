#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include"group.h"
#include<iostream>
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

private slots:
    void on_btnBegin_clicked();
    void reUse();
    void on_btnBegin_released();

private:
    Ui::Widget *ui;

    QString groupFileName,alreadyFileName;
    QList<Group>groupList,waitingList;
    unsigned roundNo,groupNum;

    void readGroupList();
    void readAlreadyList();
    void showInfo();
    void showWaiting();
    void generateWaitingList();
    void writeAlreadList();
    void sleep(int i);
};
#endif // WIDGET_H
