#include "widget.h"
#include "ui_widget.h"
#include<QString>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->resize(550,420);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::addSalesAmount(double amount)
{
    salesTotal+=amount;
}

double Widget::getSalesTotal()
{
    return salesTotal;
}
void Widget::on_pushButton_clicked()
{   QString id = "";
    if(ui->radioButton->isChecked()){
        id = ui->radioButton->text();
    }else {
        id = ui->radioButton_2->text();
    }
    double amount = ui->doubleSpinBox->value();
    Widget::addSalesAmount(amount);
    ui->textEdit_detail->append("员工："+id+"  销售金额为："+QString::number(amount));
    ui->label_salesTotal->setText(QString::number(Widget::getSalesTotal()));

}

double Widget::salesTotal = 0;

