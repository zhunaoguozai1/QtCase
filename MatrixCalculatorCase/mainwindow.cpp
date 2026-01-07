#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    on_cbSelect_currentIndexChanged(ui->cbSelect->currentIndex());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_cbSelect_currentIndexChanged(int index)
{
    ui->spinBoxM1RowNum->disconnect();
    ui->spinBoxM1ColNum->disconnect();
    if(index==0||index==1){
        ui->groupBox_2->show();
        ui->spinBoxM2RowNum->setDisabled(true);
        ui->spinBoxM2ColNum->setDisabled(true);
        ui->spinBoxM2RowNum->setValue(ui->spinBoxM1RowNum->value());
        ui->spinBoxM2ColNum->setValue(ui->spinBoxM1ColNum->value());
        connect(ui->spinBoxM1RowNum,&QSpinBox::valueChanged,ui->spinBoxM2RowNum,&QSpinBox::setValue);
        connect(ui->spinBoxM1ColNum,&QSpinBox::valueChanged,ui->spinBoxM2ColNum,&QSpinBox::setValue);}
    else if(index==2){
        ui->spinBoxM2RowNum->setDisabled(true);
        ui->spinBoxM2RowNum->setValue(ui->spinBoxM1ColNum->value());
        ui->spinBoxM2ColNum->setEnabled(true);
        connect(ui->spinBoxM1ColNum,&QSpinBox::valueChanged,ui->spinBoxM2RowNum,&QSpinBox::setValue);

    }
    else if(index==3){
        ui->groupBox_2->hide();
    }
}


void MainWindow::on_btnBegin_clicked()
{
    MyWidget *subWgt =new MyWidget(this);
    ui->mdiArea->addSubWindow(subWgt);
    subWgt->initial(ui->cbSelect->currentIndex()
                    ,ui->spinBoxM1RowNum->value()
                    ,ui->spinBoxM1ColNum->value()
                    ,ui->spinBoxM2RowNum->value()
                    ,ui->spinBoxM2ColNum->value());
}

