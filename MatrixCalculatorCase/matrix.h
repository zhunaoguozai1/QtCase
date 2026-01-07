#ifndef MATRIX_H
#define MATRIX_H

#include<QVector>
#include<QTableWidget>
class Matrix
{
    QVector<QVector<double>>arr;                        // 存储矩阵各元素
    int row,col;                                        // 矩阵行列数
public:
    Matrix(int row=0,int col=0,double initValue=0);     // 初始化各元素大小
    void resize(int row=0,int col=0,double value=0);    // 重置大小，并初始化各元素
    bool setMember(int i,int j,double value);           // 设置第i行第j列元素的值
    Matrix T();                                         // 返回转置
    friend Matrix operator *(const Matrix&A,const Matrix&B);    //  A*B
    friend Matrix operator +(const Matrix&A,const Matrix&B);    //  A+B
    friend Matrix operator -(const Matrix&A,const Matrix&B);    //  A-B
    friend void operator<<(QTableWidget*taboe,const Matrix&A);  //  将A输出显示到table中
};

#endif // MATRIX_H
