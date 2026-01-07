#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QFileDialog>
#include<QMdiSubWindow>
#include<QLabel>
#include<QColorDialog>
#include<QInputDialog>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("绘制线段的多文档应用程序");
    setCentralWidget(ui->mdiArea);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionNew_triggered()
{
    QMdiSubWindow *subWindow=ui->mdiArea->addSubWindow(new QMdiSubWindow(this));
    subWindow->setWindowTitle("unnamed.myfig");
    subWindow->resize(300,200);
    subWindow->setWindowIcon(QIcon());
    subWindow->setWidget(new MyWidget(subWindow));
    subWindow->show();
}


void MainWindow::on_actionQuit_triggered()
{
    close();
}


void MainWindow::on_actionColor_triggered()
{
    if(ui->mdiArea->subWindowList().length()==0){
        return;
    }
    MyWidget *curSubWidget = dynamic_cast<MyWidget *>(
        ui->mdiArea->currentSubWindow()->widget());
    QColor color =QColorDialog::getColor(Qt::black,this,"选择画笔颜色");
    if(color.isValid())
        curSubWidget->setColor(color);
}


void MainWindow::on_actionWidth_triggered()
{
    if(ui->mdiArea->subWindowList().length()==0){
        return;
    }
    MyWidget *curSubWidget = dynamic_cast<MyWidget *>(
        ui->mdiArea->currentSubWindow()->widget());
    int width = QInputDialog::getInt(this,"输入框","请输入画笔宽度",1);
    if(width>0)
        curSubWidget->setWidth(width);
}


void MainWindow::on_actionSave_triggered()
{
    if(ui->mdiArea->subWindowList().length()==0)
        return;
    MyWidget *curSubWidget = dynamic_cast<MyWidget*>(
        ui->mdiArea->currentSubWindow()->widget());
    QString saveFileName=QFileDialog::getSaveFileName(this,"保存为",
ui->mdiArea->currentSubWindow()->windowTitle(),"*.myfig");
    if(saveFileName.isNull())
        return;
    if(curSubWidget->saveFile(saveFileName))
        ui->statusbar->showMessage("保存成功!",5000);
    else {
        ui->statusbar->showMessage("保存失败!",5000);
    }
    ui->mdiArea->currentSubWindow()->setWindowTitle(QFileInfo(saveFileName).fileName());
}


void MainWindow::on_actionOpen_triggered()
{
    QString openFilename=QFileDialog::getOpenFileName(this,"打开文件",QDir::currentPath(),"*.myfig");
    if(openFilename.isNull())
        return;
    QMdiSubWindow *subWindow=new QMdiSubWindow(this);
    MyWidget *curSubWidget = new MyWidget(this);
    subWindow->setWidget(curSubWidget);

    if(curSubWidget->openFile(openFilename))
        ui->statusbar->showMessage("打开成功!",5000);
    else
        ui->statusbar->showMessage("打开失败!",5000);
    subWindow->resize(300,200);
    subWindow->setWindowTitle(QFileInfo(openFilename).fileName());
    ui->mdiArea->addSubWindow(subWindow);
    subWindow->show();
}

