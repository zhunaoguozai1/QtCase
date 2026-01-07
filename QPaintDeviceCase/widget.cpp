#include "widget.h"
#include "ui_widget.h"
#include<QPainter>
#include<QBitmap>
#include<QPicture>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    resize(400,300);

    // 在picture绘制，并将绘制命令保存
    QPicture picture;
    QPainter picturePainter(&picture);
    picturePainter.setPen(QPen(Qt::black,3));
    picturePainter.setBrush(Qt::yellow);
    picturePainter.drawEllipse(10,10,80,80);
    picturePainter.setPen(QPen(Qt::black,3));
    picturePainter.drawLine(25,40,40,40);
    picturePainter.drawLine(60,40,75,40);
    picturePainter.drawLine(40,70,60,70);
    picturePainter.end();
    picture.save("my.pic");

}

Widget::~Widget()
{
    delete ui;
}

void Widget::paintEvent(QPaintEvent *)
{
    QImage image(":/img/face.png");
    QPixmap pixmap = QPixmap::fromImage(image);
    QBitmap bitmap(pixmap);

    // 在窗口绘制pixmap 和bitmap，并将bitmap图像保存为文件
    QPainter painter(this);
    painter.drawPixmap(10,10,pixmap);
    painter.drawPixmap(150,10,bitmap);
    bitmap.save("bitmap.bmp");

    // 在pixmap中使用QPainter绘制蓝线
    // 然后在窗口中绘制修改后的pixmap，并将图像保存为文件
    QPainter pixmapPainter(&pixmap);
    pixmapPainter.setPen(QPen(Qt::blue,4));     // 画蓝线
    pixmapPainter.drawLine(20,20,80,20);
    painter.drawPixmap(290,10,pixmap);
    pixmap.save("pixmap.bmp");

    //在image中使用QPainter绘制绿线，通过修改像素设置红脸，蓝点
    //然后在窗口中绘制修改后的image，并将文件保存
    QPainter imagePainter(&image);
    imagePainter.setPen(QPen(Qt::green,4));     // 画绿线
    imagePainter.drawLine(20,80,80,80);

    for(int i=1;i<image.size().width();i++){
        for(int j=1;j<image.size().height();j++){

            // 将image满足条件的像素点设置为红色
            if(image.pixelColor(i,j).red()>125&&
                image.pixelColor(i,j).blue()<125&&
                image.pixelColor(i,j).green()>125){
                image.setPixelColor(i,j,QColor(Qt::red));
            }
            // image指定像素点设置为蓝色
            if(i%10<2&&j%10<2){
                image.setPixelColor(i,j,QColor(Qt::blue));
            }


        }
    }
    painter.drawImage(10,150,image);
    image.save("image.bmp");

    // 重现 my.pic 文件，
    QPicture pic;
    pic.load("my.pic");
    painter.drawPicture(150,150,pic);

}
