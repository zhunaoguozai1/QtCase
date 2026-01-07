#include "widget.h"
#include"logindialog.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Widget w;
    LoginDialog login(&w);
    login.show();
    QObject::connect(&login,&LoginDialog::LoginIn,&w,&Widget::show);
    return a.exec();
}
