#include "widget.h"

#include <QApplication>
#include<QInputDialog>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    int number=QInputDialog::getInt(nullptr,"初始设置","有多少只猴子",1,1,100);
    int m =QInputDialog::getInt(nullptr,"初始设置","数到几的猴子退出",1,1,100);
    Widget w;
    w.show();
    w.initial(number,m);
    return a.exec();
}
