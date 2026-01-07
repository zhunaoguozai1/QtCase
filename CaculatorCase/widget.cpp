#include "widget.h"
#include "ui_widget.h"
#include<QMessageBox>
#include<QDebug>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    operandStrleft="";     // 初始化左操作数
    operatorStr="";     // 初始化操作符
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_pushButton_1_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"1");
}


void Widget::on_pushButton_2_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"2");
}


void Widget::on_pushButton_3_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"3");
}


void Widget::on_pushButton_4_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"4");
}

void Widget::on_pushButton_5_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"5");
}


void Widget::on_pushButton_6_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"6");
}

void Widget::on_pushButton_7_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"7");
}

void Widget::on_pushButton_8_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"8");
}


void Widget::on_pushButton_9_clicked()
{
    ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"9");
}


void Widget::on_pushButton_0_clicked()
{
    if(ui->lineEdit_Input->text()!="0")
        ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+"0");
}


void Widget::on_pushButton_Point_clicked()
{
    if(ui->lineEdit_Input->text()==""){
        ui->lineEdit_Input->setText("0.");
    }else if(ui->lineEdit_Input->text().contains(".")==true);
    else{
        ui->lineEdit_Input->setText(ui->lineEdit_Input->text()+".");
    }
}


void Widget::on_pushButton_Clear_clicked()
{
    ui->lineEdit_Input->clear();
}


void Widget::on_pushButton_Add_clicked()
{
    if(ui->lineEdit_Input->text()=="")      // 没有输入数据
        return;
    else if(operandStrleft==""){               // 没有左操作数
        operandStrleft = ui->lineEdit_Input->text();
        operatorStr = "+";
        ui->lineEdit_Input->clear();    // 输入文本框清零
        ui->lineEdit_Show->setText(operandStrleft+operatorStr);
        qDebug()<<operandStrleft;
        qDebug()<<operatorStr;
    }else{
        on_pushButton_Calc_clicked();
    }
}


void Widget::on_pushButton_Minus_clicked()
{
    if(ui->lineEdit_Input->text()=="")      // 没有输入数据
        return;
    else if(operandStrleft==""){               // 没有左操作数
        operandStrleft = ui->lineEdit_Input->text();
        operatorStr = "-";
        ui->lineEdit_Input->clear();    // 输入文本框清零
        ui->lineEdit_Show->setText(operandStrleft+operatorStr);
    }else{
        on_pushButton_Calc_clicked();
    }
}


void Widget::on_pushButton_Times_clicked()
{
    if(ui->lineEdit_Input->text()=="")      // 没有输入数据
        return;
    else if(operandStrleft==""){               // 没有左操作数
        operandStrleft = ui->lineEdit_Input->text();
        operatorStr = "*";
        ui->lineEdit_Input->clear();    // 输入文本框清零
        ui->lineEdit_Show->setText(operandStrleft+operatorStr);
    }else{
        on_pushButton_Calc_clicked();
    }
}


void Widget::on_pushButton_Divide_clicked()
{
    if(ui->lineEdit_Input->text()=="")      // 没有输入数据
        return;
    else if(operandStrleft==""){               // 没有左操作数
        operandStrleft = ui->lineEdit_Input->text();
        operatorStr = "/";
        ui->lineEdit_Input->clear();    // 输入文本框清零
        ui->lineEdit_Show->setText(operandStrleft+operatorStr);
    }else{
        on_pushButton_Calc_clicked();
    }
}


void Widget::on_pushButton_Calc_clicked()
{
    if(operandStrleft!=""&&ui->lineEdit_Input->text()!=""&&operatorStr!=""){
        double res;
        double operand1 = operandStrleft.toDouble();
        double operand2 = ui->lineEdit_Input->text().toDouble();
        qDebug()<<operandStrleft;
        qDebug()<<operatorStr;
        qDebug()<<operand1;
        qDebug()<<operand2;
        if(operatorStr=="+"){
            res=operand1+operand2;
        }else if(operatorStr=="-"){
            res=operand1-operand2;
        }else if(operatorStr=="*"){
            res=operand1*operand2;
        }else if(operatorStr=="/"){
            if(operand2!=0.0){
                res=operand1/operand2;
                qDebug()<<res;
            }
            else{
                QMessageBox::warning(this,"警告","除数不能为0");
                res = 0;
            }
        }
        ui->lineEdit_Show->setText(QString::number(res));
        operandStrleft="";
        operatorStr="";
        ui->lineEdit_Input->clear();
    }

}

