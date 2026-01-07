#include "mywidget.h"
#include "ui_mywidget.h"

MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyWidget)
{
    ui->setupUi(this);
    ui->tableResult->setDisabled(true);
    ui->tableResult->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableResult->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

}

MyWidget::~MyWidget()
{
    delete ui;
}

void MyWidget::initial(int oper, int matrix1Row, int matrix1Col, int matrix2Row, int matrix2Col)
{
    selectedOper=oper;
    matrix1.resize(matrix1Row,matrix1Col);
    matrix2.resize(matrix2Row,matrix2Col);
    ui->tableMatrix1<<matrix1;
    ui->tableMatrix2<<matrix2;
    if(selectedOper==0){
        matrixResult =matrix1 + matrix2;
        ui->labelOper->setText("+");
        setWindowTitle(QString::number(matrix1Row)+"*"+QString::number(matrix1Col)+"矩阵的加法");
    }else if(selectedOper==1){
        matrixResult =matrix1 - matrix2;
        ui->labelOper->setText("-");
        setWindowTitle(QString::number(matrix1Row)+"*"+QString::number(matrix1Col)+"矩阵的减法");
    }else if(selectedOper==2){
        matrixResult =matrix1 * matrix2;
        ui->labelOper->setText("*");
        setWindowTitle(QString::number(matrix1Row)+"*"+QString::number(matrix1Col)+"矩阵和"
                       +QString::number(matrix2Row)+"*"+QString::number(matrix2Col)+"矩阵的乘法法");
    }else{
        ui->label_2->hide();
        ui->tableMatrix2->hide();
        matrixResult=matrix1.T();
        ui->labelOper->setText("\'");
        setWindowTitle(QString::number(matrix1Row)+"*"+QString::number(matrix1Col)+"矩阵的转置");
    }
    ui->tableResult<<matrixResult;
    this->show();
}

void MyWidget::on_tableMatrix1_cellChanged(int row, int column)
{
    matrix1.setMember(row,column,
                      ui->tableMatrix1->item(row,column)->text().toDouble());
    if(selectedOper==0){
        matrixResult=matrix1+matrix2;
    }else if (selectedOper==1) {
        matrixResult=matrix1-matrix2;
    }else if (selectedOper==2) {
        matrixResult=matrix1*matrix2;
    }else {
        matrixResult=matrix1.T();
    }
    ui->tableResult<<matrixResult;
}

void MyWidget::on_tableMatrix2_cellChanged(int row, int column)
{
    matrix2.setMember(row,column,
                      ui->tableMatrix2->item(row,column)->text().toDouble());
    if(selectedOper==0){
        matrixResult=matrix1+matrix2;
    }else if (selectedOper==1) {
        matrixResult=matrix1-matrix2;
    }else if (selectedOper==2) {
        matrixResult=matrix1*matrix2;
    }else {
        matrixResult=matrix1.T();
    }
    ui->tableResult<<matrixResult;
}

