#include "matrix.h"

Matrix::Matrix(int row, int col, double initValue)
    :row(0),col(0)
{
    arr.resize(row);
    for(int i=0;i<row;i++){        // 初始化矩阵各元素
        arr[i].resize(col);
        for(int j=0;j<col;j++){
            arr[i][j]=initValue;
        }
    }
    this->row=row;
    this->col=col;
}
void Matrix::resize(int row, int col, double initValue)
{
    arr.resize(row);
    for(int i=0;i<row;i++){        // 初始化矩阵各元素
        arr[i].resize(col);
        for(int j=0;j<col;j++){
            arr[i][j]=initValue;
        }
    }
    this->row=row;
    this->col=col;
}

bool Matrix::setMember(int i, int j, double value)
{
    if(i>=row||j>=col||i<0||j<0)
        return false;
    else{
        arr[i][j]=value;
        return true;
    }
}

Matrix Matrix::T()
{
    Matrix res;
    for(int i=0;i<this->row;i++){
        for(int j=0;j<this->col;j++){
            res.arr[i][j]=this->arr[j][i];
        }
    }
    return res;
}
Matrix operator *(const Matrix&A,const Matrix&B){
    Matrix res(A.row,B.col,0);
    for(int i=0;i<A.row;i++){
        for (int j=0;j<B.col;j++)
            for(int k=0;k<A.col;k++)
                res.arr[i][j]+=A.arr[i][k]*B.arr[k][j];}
    return res;
}    //  A*B

Matrix operator +(const Matrix&A,const Matrix&B){
    Matrix res(A.row,A.col,0);
    for(int i=0;i<A.row;i++){
        for (int j = 0; j < A.col; j++) {
            res.arr[i][j]=A.arr[i][j]+B.arr[i][j];
        }
    }
    return res;
}    //  A+B
Matrix operator -(const Matrix&A,const Matrix&B){
    Matrix res(A.row,A.col,0);
    for(int i=0;i<A.row;i++){
        for (int j = 0; j < A.col; j++) {
            res.arr[i][j]=A.arr[i][j]-B.arr[i][j];
        }
    }
    return res;
}    //  A-B
void operator<<(QTableWidget*table,const Matrix&A){
    table->setRowCount(A.row);
    table->setColumnCount(A.col);
    for(int i=0;i<A.row;i++){
        for(int j=0;j<A.col;j++){
            table->setItem(i,j,new QTableWidgetItem(QString::number(A.arr[i][j])));
        }
    }
}  //  将A输出显示到table中
