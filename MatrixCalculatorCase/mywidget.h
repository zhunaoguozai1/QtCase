#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include<matrix.h>

namespace Ui {
class MyWidget;
}

class MyWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MyWidget(QWidget *parent = nullptr);
    ~MyWidget();
    void initial(int oper,int matrix1Row,int matrix1Col,int matrix2Row,int matrix2Col);
private slots:
    void on_tableMatrix1_cellChanged(int row, int column);

    void on_tableMatrix2_cellChanged(int row, int column);

private:
    Ui::MyWidget *ui;
    Matrix matrix1,matrix2,matrixResult;
    int selectedOper = 0;
};

#endif // MYWIDGET_H
