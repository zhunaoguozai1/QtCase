#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_buttonBox_clicked(QAbstractButton *button)
{
    if(button==ui->buttonBox->button(QDialogButtonBox::Yes)){
        if(ui->radioButton->isChecked()){
            QMessageBox::information(this,"提示","你选择了性别：男");
        } else if(ui->radioButton_2->isChecked()){
            QMessageBox::information(this,"提示","你选择了性别：女");
        }else{
            QMessageBox::information(this,"提示","未选择性别");
        }
    }
}


void MainWindow::on_actionOpenFolder_triggered()
{
    QMessageBox::information(this,"提示","单机了工具按钮");
}

