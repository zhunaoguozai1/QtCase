#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QToolBar>
#include<QTextEdit>
#include<QFileDialog>
#include<QTextStream>
#include<QMessageBox>
#include<QLabel>
#include<QFontDialog>
#include<QColorDialog>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , fileName(QString())
{
    ui->setupUi(this);
    this->resize(640,480);
    ui->toolBar->addSeparator();
    QAction *minimize = ui->toolBar->addAction("最小化");
    connect(minimize,&QAction::triggered,this,[=](){
        this->showMinimized();
    });

    textEdit = new QTextEdit(this);
    this->setCentralWidget(textEdit);
    textEdit->setEnabled(false);
    this->statusBar()->addPermanentWidget(new QLabel("创建者：Ryan"));
    ui->actionNew->setStatusTip("新建一个文件");
    ui->actionText->setStatusTip("打开一个文件");
    ui->actionSave->setStatusTip("保存一个文件");
    ui->actionExit->setStatusTip("关闭程序");

    label = new QLabel("欢迎使用",this);
    ui->statusbar->addWidget(label);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionMax_triggered()
{
    this->showMaximized();
}


void MainWindow::on_actionNew_triggered()
{
    QString newFileName = QFileDialog::getSaveFileName(this,
                "创建一个新的txt文件","","*.txt");
    if(newFileName.isNull())
        return;
    QFile file(newFileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::critical(this,"错误","创建文件失败","确定");
        return;
    }
    fileName = newFileName;
    textEdit->setEnabled(true);
    textEdit->clear();
    file.close();

    QFileInfo fileInfo(fileName);
    label->setText("当前文档："+fileInfo.fileName());
}





void MainWindow::on_actionSave_triggered()
{
    if(fileName.isNull()){
        QMessageBox::critical(this,"错误","请先创建或打开文件夹","确定");
        return;
    }
    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QMessageBox::critical(this,"错误","文件保存失败","确定");
        return;
    }
    QTextStream stream(&file);
    stream<<textEdit->toHtml();
    file.close();
    QMessageBox::information(this,"提示","文件已保存","确定");
    ui->statusbar->showMessage("文件已保存",3000);
}


void MainWindow::on_actionText_triggered()
{
    QString newFileName = QFileDialog::getOpenFileName(this,
                    "选择一个txt文件","","*.txt");
    if(newFileName.isNull())
        return;
    else
        fileName = newFileName;
    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QMessageBox::critical(this,"错误","文件打开失败","确定");
        return;
    }
    QTextStream stream(&file);
    QString str = stream.readAll();
    textEdit->setEnabled(true);
    textEdit->setHtml(str);
    file.close();

    QFileInfo fileInfo(fileName);
    label->setText("当前文档："+fileInfo.fileName());

}


void MainWindow::on_btn_clearContents_clicked()
{
    if(textEdit->isEnabled())
        textEdit->clear();
    else {
        QMessageBox::information(this,"提醒","请先打开或者创建文件","确定");
    }
}


void MainWindow::on_btn_setFont_clicked()
{
    if(textEdit->isEnabled()){

        bool isOK;
        QFont font = QFontDialog::getFont(&isOK,this);
        if(isOK)
            textEdit->setCurrentFont(font);
    }
    else {
        QMessageBox::information(this,"提醒","请先打开或者创建文件","确定");
    }
}


void MainWindow::on_btn_setColor_clicked()
{
    if(textEdit->isEnabled()){


        QColor color = QColorDialog::getColor(Qt::white,this,"请选择字体颜色");
        textEdit->setTextColor(color);
    }
    else {
        QMessageBox::information(this,"提醒","请先打开或者创建文件","确定");
    }
}

