#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QFileDialog>
#include<QDir>
#include<QStringList>
#include<QTransform>
#include<QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QPalette pal = this->palette();
    pal.setColor(QPalette::Window,QColor(Qt::white));
    setPalette(pal);        // 主窗口设置为白色
    pal=ui->dockWidget->palette();
    pal.setColor(QPalette::Window,QColor(240,240,240));
    ui->dockWidget->widget()->setAutoFillBackground(true);
    ui->dockWidget->setPalette(pal);    // 设置可停靠窗口背景为浅灰色
    initState();
    connect(ui->actionClose,&QAction::triggered,this,&MainWindow::initState);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initState()
{
    ui->listWidget->clear();
    ui->imageArea->clear();
    ui->labelDir->clear();
    rotate=0;
    zoomFactor=1;
    currentIdx=-1;
    fileList.clear();
    isAutoFix=true;     // 图像初始默认以自适应大小显示
    ui->actionClose->setDisabled(true);
    ui->actionPrevious->setDisabled(true);
    ui->actionNext->setDisabled(true);
    ui->actionZoomIn->setDisabled(true);
    ui->actionZoomOut->setDisabled(true);
    ui->actionLeft->setDisabled(true);
    ui->actionRight->setDisabled(true);
    ui->actionInfo->setDisabled(true);
    ui->actionAutoFit->setDisabled(true);
    ui->actionOriginal->setDisabled(true);

}

void MainWindow::on_actionChoose_triggered()
{
    QString dirPath = QFileDialog::getExistingDirectory(this,"请选择目录","c:/");
    if(dirPath.isNull())
        return;
    initState();
    ui->labelDir->setText(dirPath);     // 显示目录信息
    QDir dir(dirPath);
    QStringList suffixList;
    suffixList<<"*.jpg"<<"*.bmp"<<"*.png";      // 文件名过滤
    fileList = dir.entryInfoList(suffixList,QDir::Files);
    if(fileList.length()==0){               // 目录下无指定扩展名的图像文件
        ui->imageArea->clear();
        ui->actionClose->setEnabled(true);
    }else{
        for(int idx=0;idx<fileList.size();idx++){       // 显示图像文件列表
            ui->listWidget->addItem(fileList[idx].fileName());
        }
        currentIdx=0;         // 默认当前为第一幅图像
        ui->actionClose->setEnabled(true);
        ui->actionZoomIn->setEnabled(true);
        ui->actionZoomOut->setEnabled(true);
        ui->actionLeft->setEnabled(true);
        ui->actionRight->setEnabled(true);
        ui->actionAutoFit->setEnabled(true);
        ui->actionOriginal->setEnabled(true);
        ui->actionInfo->setEnabled(true);
        showImage();
    }

}


// void MainWindow::on_actionClose_triggered()
// {

// }


void MainWindow::on_actionPrevious_triggered()
{
    currentIdx -=1;
    showImage();
}


void MainWindow::on_actionNext_triggered()
{
    currentIdx += 1;
    showImage();
}


void MainWindow::on_actionLeft_triggered()
{
    rotate = (rotate -90)%360;
    showImage();
}


void MainWindow::on_actionRight_triggered()
{
    rotate = (rotate + 90)%360;
    showImage();
}


void MainWindow::on_actionZoomIn_triggered()
{
    isAutoFix=false;
    zoomFactor=zoomFactor*1.1;
    showImage();
}


void MainWindow::on_actionZoomOut_triggered()
{
    isAutoFix=false;
    zoomFactor=zoomFactor*0.9;
    showImage();
}


void MainWindow::on_actionAutoFit_triggered()
{
    isAutoFix = true;
    showImage();
}


void MainWindow::on_actionOriginal_triggered()
{
    isAutoFix =false;
    zoomFactor = 1;
    showImage();
}


void MainWindow::on_actionInfo_triggered()
{
    QImage img = QImage(fileList.at(currentIdx).absoluteFilePath());
    QFileInfo info(fileList.at(currentIdx).absoluteFilePath());
    QString str;
    str += "分辨率:\t\t"+QString::number(img.width())+"*"+QString::number(img.height())+"\n";
    str += "位深度:\t\t"+QString::number(img.depth())+"\n";
    str += "创建日期:\t"+info.birthTime().toString()+"\n";
    QMessageBox::information(this,"关于"+info.fileName()+"的信息",str);
}


void MainWindow::on_listWidget_itemClicked(QListWidgetItem *item)
{
    isAutoFix=true;
    currentIdx = ui->listWidget->currentRow();
    showImage();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if(isAutoFix&&!fileList.isEmpty()){
        showImage();
    }
}

void MainWindow::showImage()
{
    QImage imgOrigin = QImage(fileList.at(currentIdx).absoluteFilePath());
    QTransform transform;
    transform.rotate(rotate);
    QImage imgRotate = imgOrigin.transformed(transform);        // 旋转
    if(isAutoFix){
        double z1 = (ui->scrollArea->width()/double(imgRotate.width()));
        double z2 = (ui->scrollArea->height()/double(imgRotate.height()));
        zoomFactor=z1<z2?z1:z2;
    }
    QSize curSize =imgRotate.size()*zoomFactor;
    if(isAutoFix){
        // 自适应大小，要将图片尺寸设置的比滚动区域小一些，重新计算缩放因子
        curSize.setWidth(curSize.width()-25);
        curSize.setHeight(curSize.height()-25);
        double z1 = (ui->scrollArea->width()/double(imgRotate.width()));
        double z2 = (ui->scrollArea->height()/double(imgRotate.height()));
        zoomFactor=z1<z2?z1:z2;
    }
    if(curSize.width()<20)
        curSize.setWidth(20);   // 图像太小时，重新设置尺寸
    if(curSize.height()<20)
        curSize.setHeight(20);
    //.scaled()  QImage 的缩放方法，作用是把图片调整到指定尺寸
    QImage imgScaled = imgRotate.scaled(curSize,Qt::KeepAspectRatio);    //KeepAspectRatio 保持图片的宽高比
    ui->imageArea->setPixmap(QPixmap::fromImage(imgScaled));
    ui->listWidget->setCurrentRow(currentIdx);
    if(currentIdx>=1)
        ui->actionPrevious->setEnabled(true);
    else {
        ui->actionPrevious->setDisabled(true);
    }
    if(currentIdx<fileList.size()-1)
        ui->actionNext->setEnabled(true);
    else {
        ui->actionNext->setDisabled(true);
    }
}

