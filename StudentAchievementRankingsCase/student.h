#ifndef STUDENT_H
#define STUDENT_H

#endif // STUDENT_H

#include<QString>

// 定义Student类
class Student
{
    QString stdNo;          // 学生学号
    QString name;           // 学生姓名
    int englishScore;       // 英语成绩
    int mathScore;          // 数学成绩
    int cppSocre;           // C++成绩
public:
    Student(QString No ="00000000",QString nm = "",int englishS =0,int mathS =0,int cppS=0);
    void input(unsigned idx=0);     // 输入学生信息
    QString toString();             // 学生信息转换成字符串
    QString getStdNo(){return stdNo;}
    QString getName(){return name;}
    int getEnglishScore(){return englishScore;}
    int getMathScore(){return mathScore;}
    int getCppScore(){return cppSocre;}
    int getAllScore(){return englishScore+mathScore+cppSocre;}
    void setStuNo(QString No){stdNo = No;}
    void setName(QString nm){name = nm;}
    void setEnglishScore(int englishS){englishScore=englishS;}
    void setMathScore(int mathS){mathScore=mathS;}
    void setCppScore(int cppS){cppSocre=cppS;}
};
