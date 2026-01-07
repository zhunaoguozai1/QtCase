#include<QApplication>
#include<QWidget>
#include<QTextEdit>
#include<QLabel>
#include"stuoper.h"

int main(int argc,char *argv[])
{
    QApplication app(argc,argv);
    QWidget w;
    w.resize(540,600);
    w.setWindowTitle("学生成绩排序与展示");

    StuOper stus;

    QLabel label1("用户输入的学生信息",&w);
    label1.move(20,10);
    QTextEdit edit1(&w);
    edit1.move(20,30);
    edit1.resize(500,100);
    edit1.append("学号\t姓名\t英语\t数学\tC++\t总成绩");
    edit1.append(QString(80,'-'));
    for(int i=0;i<stus.getStuNum();i++){
        edit1.append((stus.toStringList().at(i)));
    }

    stus.shellSortByMath();
    QLabel label2("按数学成绩降序",&w);
    label2.move(20,130);
    QTextEdit edit2(&w);
    edit2.move(20,150);
    edit2.resize(500,80);
    edit2.append("学号\t姓名\t英语\t数学\tC++\t总成绩");
    edit2.append(QString(80,'-'));
    for(int i=0;i<stus.getStuNum();i++){
        edit2.append((stus.toStringList().at(i)));
    }
    stus.quickSortByEng(0,stus.getStuNum()-1);
    QLabel label3("按英语成绩降序",&w);
    label3.move(20,250);
    QTextEdit edit3(&w);
    edit3.move(20,270);
    edit3.resize(500,80);
    edit3.append("学号\t姓名\t英语\t数学\tC++\t总成绩");
    edit3.append(QString(80,'-'));
    for(int i=0;i<stus.getStuNum();i++){
        edit3.append((stus.toStringList().at(i)));
    }
    stus.exchangeSortByCpp();
    QLabel label4("按C++成绩降序",&w);
    label4.move(20,370);
    QTextEdit edit4(&w);
    edit4.move(20,390);
    edit4.resize(500,80);
    edit4.append("学号\t姓名\t英语\t数学\tC++\t总成绩");
    edit4.append(QString(80,'-'));
    for(int i=0;i<stus.getStuNum();i++){
        edit4.append((stus.toStringList().at(i)));
    }
    stus.insertSortByAll();
    QLabel label5("按总成绩降序",&w);
    label5.move(20,490);
    QTextEdit edit5(&w);
    edit5.move(20,510);
    edit5.resize(500,80);
    edit5.append("学号\t姓名\t英语\t数学\tC++\t总成绩");
    edit5.append(QString(80,'-'));
    for(int i=0;i<stus.getStuNum();i++){
        edit5.append((stus.toStringList().at(i)));
    }
    w.show();
    return app.exec();
}
