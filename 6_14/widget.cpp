#include "widget.h"
#include "ui_widget.h"
#include<QPixmap>
#include<QFileDialog>
#include<QImage>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
using namespace cv;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_btnOpen_clicked()
{
    QString file = QFileDialog::getOpenFileName(this,"请选择一个图像文件",QString(),"*.jpg *.bmp *.png *.jifi");
    Mat imgMat = imread(file.toStdString());
    if(!imgMat.data){
        ui->labelSrc->setText("文件打开失败");
    }
    Mat rgbMat;
    cvtColor(imgMat,rgbMat,COLOR_BGR2RGB);
    QImage image(static_cast<const uchar*>(rgbMat.data)
                 ,rgbMat.cols,rgbMat.rows,int(rgbMat.step),
                 QImage::Format_RGB888);
    ui->labelSrc->setPixmap(QPixmap::fromImage(image));

    Mat blurImgMat;
    blur(imgMat,blurImgMat,Size(9,9));
    cvtColor(imgMat,blurImgMat,COLOR_BGR2RGB);
    QImage blurImg(static_cast<const uchar*>(blurImgMat.data)
                 ,blurImgMat.cols,blurImgMat.rows,int(blurImgMat.step),
                 QImage::Format_RGB888);
    ui->labelBlur->setPixmap(QPixmap::fromImage(blurImg));

    QImage img(file);
    Mat mat(image.height(),image.width(),CV_8UC3,
            (void*)image.constBits(),image.bytesPerLine());
    cvtColor(mat,mat,COLOR_RGB2BGR);
    imshow("by OpenCV",mat);

}

