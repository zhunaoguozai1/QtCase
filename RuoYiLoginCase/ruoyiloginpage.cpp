#include "ruoyiloginpage.h"
#include "ui_ruoyiloginpage.h"
#include<QPainter>
#include<QDebug>
#include<QColor>
RuoYiLoginPage::RuoYiLoginPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RuoYiLoginPage)
{
    ui->setupUi(this);

    ui->lineEdit_acount->addAction(QIcon(":/icons/acount.svg"),QLineEdit::ActionPosition::LeadingPosition);
    ui->lineEdit_pwd->addAction(QIcon(":/icons/pwd.svg"),QLineEdit::ActionPosition::LeadingPosition);
    ui->lineEdit_yzm->addAction(QIcon(":/icons/yzm.svg"),QLineEdit::ActionPosition::LeadingPosition);


}

RuoYiLoginPage::~RuoYiLoginPage()
{
    delete ui;
}

void RuoYiLoginPage::paintEvent(QPaintEvent *ev)
{
    QPainter painter(this);
    painter.drawPixmap(rect(),QPixmap(":/images/loginBackground.jpg"));
}

void RuoYiLoginPage::resizeEvent(QResizeEvent *ev)
{
    int x_labelCopyright= (this->width()-ui->labelCopyright->width())/2;
    int y_labelCopyright=this->height()-ui->labelCopyright->height()-10;
    ui->labelCopyright->move(x_labelCopyright,y_labelCopyright);

    int x_widgetLogin = (this->width()-ui->widgetLogin->width())/2;
    int y_widgetLogin = (this->height()-ui->widgetLogin->height())/2;
    ui->widgetLogin->move(x_widgetLogin,y_widgetLogin);
}



void RuoYiLoginPage::on_pushButton_login_clicked()
{

    auto acount = ui->lineEdit_acount->text();
    auto pwd = ui->lineEdit_pwd->text();
    auto yzm = ui->lineEdit_yzm->text();
    if(acount.isEmpty()){
        ui->label_acountHint->setText("请输入您的账号");
        ui->label_acountHint->setStyleSheet("color: red;");
    }else{
        ui->label_acountHint->clear();
    }
    if(pwd.isEmpty()){
        ui->label_pwdHint->setText("请输入您的密码");
        ui->label_pwdHint->setStyleSheet("color: red;");
    }else{
        ui->label_pwdHint->clear();
    }
    if(yzm.isEmpty()){
        ui->label_yzmHint->setText("请输入验证码");
        ui->label_yzmHint->setStyleSheet("color: red;");
    }else{
        ui->label_yzmHint->clear();
    }
    qDebug()<<acount<<pwd<<yzm;
}

