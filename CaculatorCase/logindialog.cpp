#include "logindialog.h"
#include "ui_logindialog.h"
#include<QMessageBox>
LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::on_pushButton_Login_clicked()
{
    if(ui->lineEdit_User->text()=="admin"&&ui->lineEdit_Pwd->text()=="123456"){
        emit LoginIn();
        hide();
    }else {
        QMessageBox::information(this,"提示","用户名或密码错误");
    }
}

