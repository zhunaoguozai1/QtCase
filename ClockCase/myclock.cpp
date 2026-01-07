              #include "myclock.h"
#include "ui_myclock.h"
#include<QPainter>
#include<QPen>
#include<QTime>

MyClock::MyClock(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyClock)
{
    ui->setupUi(this);
    this->resize(400,400);

    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[this](){
        MyClock::update();
    });
    timer->start(1000);

}

MyClock::~MyClock()
{
    delete ui;
}

void MyClock::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    // 设置光滑
    painter.setRenderHint(QPainter::RenderHint::Antialiasing);

    // 获取中心点和半径
    QPointF center(this->width()/2,this->height()/2);
    qreal radius = calculateRadius(center);

    // 迁移中心
    painter.translate(center);
    painter.scale(radius/100,radius/100);

    // 绘制表盘
    drawClockDial(painter);


    // 预设角度
    qreal secondsAngle = QTime::currentTime().second() * 6;
    qreal minuteAngle = QTime::currentTime().minute() * 6 + 0.1 * QTime::currentTime().second();
    qreal hourAngle =  QTime::currentTime().hour() * 30 + 0.5 * QTime::currentTime().minute();

    // 绘制时分秒针
    drawHand(painter,secondsAngle,Qt::red,2,90);
    drawHand(painter,minuteAngle,Qt::black,4,80);
    drawHand(painter,hourAngle,Qt::black,6,60);


    // 可选：绘制指针中心点（美化）
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);
    painter.drawEllipse(-3, -3, 6, 6);



}


qreal MyClock::calculateRadius(QPointF &center)
{
    qreal x = center.x();
    qreal y = center.y();
    return std::min(x,y)-15;
}

void MyClock::drawClockDial(QPainter &painter)
{
    // 绘制背景及边缘
    painter.setPen(QPen(Qt::black,3));
    painter.setBrush(Qt::white);
    painter.drawEllipse(-100,-100,200,200);

    // 绘制刻度
    painter.setPen(QPen(Qt::black,1));
    for(int i=0;i<60;i++){
        if(i%5==0){
            painter.drawLine(0,-92,0,-100); // Qt Y 轴向上是负，向下是正；
        }else {
            painter.drawLine(0,-96,0,-100);
        }
        painter.rotate(6);
    }

    // 绘制数组1-12
        painter.setFont(QFont("Arial",10));
        for(int i=1;i<13;i++){
            painter.save();   // 保存当前坐标系状态（旋转/平移前的干净状态，避免影响后续循环）
            painter.rotate(i * 30) ;  // 核心步骤1：旋转坐标系，对准第i个小时的刻度方向
            painter.translate(0, -85) ;  // 核心步骤2：平移坐标系到数字绘制位置
            painter.rotate(-i * 30) ;   // 核心步骤3：反向旋转坐标系，抵消之前的旋转
            // 绘制小时数字，参数解析：
            // -10, -10：绘制矩形的左上角坐标（相对于当前平移后的原点，向左/上各10px）
            // 20, 20：绘制矩形的宽/高（20x20像素，覆盖-10~10范围）
            // Qt::AlignCenter：数字在20x20矩形内水平+垂直居中
            // QString::number(i)：将int类型的i转为字符串（1→"1"，12→"12"）
            painter.drawText(-10, -10, 20, 20, Qt::AlignCenter,QString::number(i)) ;
            painter.restore() ;     // 恢复坐标系到save()时的状态（清除本次循环的旋转/平移）
        }
}

void MyClock::drawHand(QPainter &painter, qreal angle, const QColor &color, qreal width, qreal length)
{
    painter.save(); // 保存当前坐标系状态

    // 1. 关闭画笔（只填充，无轮廓）
    painter.setPen(Qt::NoPen);
    // 2. 设置指针填充颜色
    painter.setBrush(QBrush(color));
    // 3. 旋转坐标系到指针角度
    painter.rotate(angle);

    // 4. 绘制三角形指针（多边形）
    QPolygonF handPolygon;
    handPolygon << QPointF(0, -length)      // 顶点1：指针顶部（最外侧）
                << QPointF(width / 2, 0)    // 顶点2：指针右侧底部（圆心处）
                << QPointF(width / 4, 10)  // 顶点3：指针右侧窄腰（向上10单位，宽度减半）
                << QPointF(-width / 4, 10) // 顶点4：指针左侧窄腰（向上10单位，宽度减半）
                << QPointF(-width / 2, 0);  // 顶点5：指针左侧底部（圆心处）

    painter.drawPolygon(handPolygon);

    painter.restore(); // 恢复坐标系，不影响后续绘制
}





