#include"student.h"
#include<QInputDialog>


Student::Student(QString No, QString nm, int englishS, int mathS, int cppS)
    :stdNo(No),name(nm),englishScore(englishS),mathScore(mathS),cppSocre(cppS) {}

void Student::input(unsigned int idx)
{
    stdNo = QInputDialog::getText(nullptr,"第"+QString::number(idx)+"个学生","请输入学号：");
    name = QInputDialog::getText(nullptr,"第"+QString::number(idx)+"个学生","请输入姓名：");
    englishScore = QInputDialog::getInt(
        nullptr,"第"+QString::number(idx)+"个学生","请输入英语成绩：",0,0,100);
    mathScore = QInputDialog::getInt(
        nullptr,"第"+QString::number(idx)+"个学生","请输入数学成绩：",0,0,100);
    cppSocre  = QInputDialog::getInt(
        nullptr,"第"+QString::number(idx)+"个学生","请输入C++成绩：",0,0,100);
}

QString Student::toString()
{
    QString res;
    res = stdNo + '\t'+name+'\t'+QString::number(englishScore)+'\t'+
    QString::number(mathScore)+'\t'+QString::number(cppSocre)+'\t'+
          QString::number(getAllScore());
    return res;
}


