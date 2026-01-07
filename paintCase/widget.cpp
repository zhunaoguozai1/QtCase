#include "widget.h"
#include "ui_widget.h"
#include <QPainter>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->resize(640,480);
}

Widget::~Widget()
{
    delete ui;
}
// 重写 paintEvent 事件（Qt 控件绘制的核心入口）
void Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 矩形移到窗口中心（宽高100，更容易观察方向）
    QRectF rectangle(270, 190, 100, 100); // 窗口640×480，中心(320,240)

    painter.setPen(QPen(Qt::red, 2));
    painter.setBrush(Qt::yellow);

    int startAngle = 0 * 16;    // 0度（右）
    int spanAngle = 90 * 16;    // +90度（顺时针）
    painter.drawPie(rectangle, startAngle, spanAngle);

    QWidget::paintEvent(event);
}
