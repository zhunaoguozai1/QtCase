#include "stuoper.h"
#include<QInputDialog>
#include<QMessageBox>


StuOper::StuOper()
{
    studentNumber = QInputDialog::getInt(nullptr,"提示","请输入学生人数：",1,1);
    students = new Student[studentNumber];
    for(int i=0;i<studentNumber;i++){
        students[i].input(i+1);
    }
}

StuOper::~StuOper()
{
    delete [] students;
}

int StuOper::getStuNum()
{
    return studentNumber;
}

// 快速排序的「挖坑填数法」（赋值移动版）
void StuOper::quickSortByEng(int left, int right)
{
    if(left<right){
        int i =left,j=right;
        Student temp = students[left];  // 挖坑 left所在位置
        while(i<j){
            // 从右向左寻找第一个大于temp英语成绩的学生
            while(i<j&&students[j].getEnglishScore()<=temp.getEnglishScore())
                j--;
            if(i<j)
                students[i++]=students[j]; // 将找到结果的填入坑位
            // 从左往右寻找第一个小于temp英语成绩的学生
            while(i<j&&students[i].getEnglishScore()>temp.getEnglishScore())
                i++;
            if(i<j)
                students[j--]=students[i]; // 将找到结果的填入坑位
        }
        students[i]=temp;   // 将temp填入坑中
        quickSortByEng(left,i-1);   // 递归调用左子树排序
        quickSortByEng(i+1,right);  // 递归调用右子树排序
    }
}

void StuOper::shellSortByMath()
{
    Student temp;
    int iPos;
    int d = studentNumber;  // 增量的初值
    do{
        d = d/3+1;
        for(int i =d;i<studentNumber;i++){
            temp=students[i];
            iPos = i-d;
            while(iPos>=0&&students[iPos].getMathScore()<temp.getMathScore()){
                // 实现增量为d的插入排序
                students[iPos+d]=students[iPos];
                iPos -= d;
            }
            students[iPos+d]=temp;
        }
    }while (d>1);
}

void StuOper::exchangeSortByCpp()
{
    Student temp;
    for(int i=0;i<studentNumber-1;i++){     // 共排序studentNumber-1轮
        for(int j=i+1;j<studentNumber;j++){
            // 从剩下未排序的成绩寻找最大值，找到则与当前最大值交换，开始假定i的成绩为最大值
            if(students[i].getCppScore()<students[j].getCppScore()){
                temp = students[j];
                students[j] = students[i];
                students[i]=temp;
            }
        }
    }
}

void StuOper::insertSortByAll()
{
    for(int i =1;i<studentNumber;i++){
        Student temp = students[i];
        int j=i-1;
        while(j>=0&&temp.getAllScore()>students[j].getAllScore()){
            students[j+1]=students[j];
            j--;
        }
        students[j+1]=temp;
    }
}

QStringList StuOper::toStringList()
{
    QStringList strList;
    for(int i=0;i<studentNumber;i++){
        strList.append((students[i].toString()));
    }
    return strList;
}

