#ifndef STUOPER_H
#define STUOPER_H

#include<student.h>

class StuOper
{
public:
    StuOper();
    ~StuOper();
    int getStuNum();
    void quickSortByEng(int left,int right);
    void shellSortByMath();
    void exchangeSortByCpp();
    void insertSortByAll();
    QStringList toStringList();
private:
    Student *students;
    int studentNumber;
};

#endif // STUOPER_H
