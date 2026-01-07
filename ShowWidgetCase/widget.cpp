#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    ui->plainTextEdit->setPlainText(ui->textEdit->toPlainText());
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_dial_valueChanged(int value)
{
    ui->horizontalScrollBar->setValue(value);
    ui->horizontalSlider->setValue(value);
    ui->spinBox->setValue(value);
    ui->doubleSpinBox->setValue(value);
    ui->lineEdit->setText(QString::number(value));
}

void Widget::on_dateEdit_userDateChanged(const QDate &date)
{
        ui->dateTimeEdit->setDate(date);
}


void Widget::on_fontComboBox_currentFontChanged(const QFont &f)
{
    ui->comboBox->setFont(f);
}

