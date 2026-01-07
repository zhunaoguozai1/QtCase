#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QTableWidgetItem>
#include<QFileDialog>
#include<QFile>
#include<QMessageBox>
#include<QVariant>
#include<QString>
#include<QPushButton>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->table->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows); // 设置table的选中格式，选取整行
    ui->table->setEditTriggers(QAbstractItemView::NoEditTriggers);      // 设置表格item无法编辑
    // 正则表达式：限制学号输入为8位 0~9 的数字
    ui->lineEditId->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("[0-9]{8}"),this));
    setActionStat(false);  // 初始化窗口控件
    excel = new QAxObject("Excel.Application",this);
    excel->setProperty("Visible","false");      // 设置不显示EXCEL窗口
    excel->setProperty("DisplayAlerts",false);
    workBooks = excel->querySubObject("WorkBooks");

    // QPushButton *btn = new QPushButton(this);
    // btn->move(30,30);
    // connect(btn,&QPushButton::clicked,this,&MainWindow::showMaximized);
}

MainWindow::~MainWindow()
{
    delete ui;
    excel->dynamicCall("Quit()");
    delete workBooks;
    delete excel;
}

void MainWindow::on_actionOpen_triggered()
{
    xlsxName = QFileDialog::getOpenFileName(this,"请选择Excel文件",QString(),"Office Excel(*.xlsx)");
    if(xlsxName.isEmpty())
        return;

    // 从文件中获取数据
    QAxObject *workBook = workBooks->querySubObject(
        "Open(const QString&)",xlsxName);  // 打开文件
    QAxObject *sheet = workBook->querySubObject("Sheets(int)",1); // 打开第一个表
    QAxObject *dataRange = sheet->querySubObject("UsedRange");  // 获取已有数据的区域
    QVariant allData = dataRange->dynamicCall("Value"); // 获取该区域的值
    workBook->dynamicCall("Close(bool)",false);

    delete dataRange;
    delete sheet;
    delete workBook;



    // 在table中显示数据
    QList<QVariant> listData = allData.toList(); // 转换成以行为单位的列表
    for(int i=0;i<listData.size();i++){
        ui->table->insertRow(i);            // 在表格窗口部件插入一个空白行
        QList<QVariant>curRowData = listData[i].toList();   // 一行数据
        for(int j=0;j<curRowData.size();j++)
            ui->table->setItem(i,j,new QTableWidgetItem(curRowData[j].toString()));

    }

    setActionStat(true);
}


void MainWindow::on_actionNew_triggered()
{
    xlsxName = QFileDialog::getSaveFileName(this,"请给出新的Excel数据文件名称","","Office Excel(*.xlsx)");
    if(xlsxName.isEmpty())
        return;

    if(QFile::exists(xlsxName))     // 如果文件已经存在，则删除掉原来的
        // if(QFile::remove(xlsxName)==false){
        if(QFile::remove(QDir::toNativeSeparators(xlsxName))==false){
            // 删除失败
            QMessageBox::information(this,"提示","覆盖文件失败","确定");
            return;
        }
    workBooks->dynamicCall("Add");
    QAxObject *workBook = excel->querySubObject("ActiveWorkBook");  // 获取活动（新增）的工作簿
    workBook->dynamicCall("SaveAs(const QString&)",QDir::toNativeSeparators(xlsxName));     // 以指定的文件名另存
    workBook->dynamicCall("Close(bool)",false);
    delete workBook;
    setActionStat(true);
}


void MainWindow::on_actionClose_triggered()
{
    QAxObject *workBook = workBooks->querySubObject(
        "Open(const QString&)",xlsxName);  // 打开文件
    QAxObject *sheet = workBook->querySubObject("Sheets(int)",1); // 打开第一个表
    QAxObject *dataRange = sheet->querySubObject("UsedRange");  // 获取已有数据的区域
    dataRange->dynamicCall("ClearContents()");
    delete dataRange;

    if(ui->table->rowCount()>0){
        QString writeRangeStr = "A1:C"+QString::number(ui->table->rowCount());
        QAxObject *writeRange = sheet->querySubObject("Range(const QString&)",writeRangeStr);   // 要写入的单元格区域
        QList<QVariant> dataForWrite;
        for(int i=0;i<ui->table->rowCount();i++){
            // 数据进行QList格式转换到 QVariant格式
            QList<QVariant> oneRow;
            for(int j=0;j<ui->table->columnCount();j++){
                oneRow.append(QVariant(ui->table->item(i,j)->text()));
            }
            dataForWrite.append(QVariant(oneRow));
        }
        writeRange->setProperty("Value",QVariant(dataForWrite));
        delete writeRange;
    }
    workBook->dynamicCall("Close(bool)",true);
    delete sheet;
    delete workBook;

    ui->statusbar->showMessage("已更新至文件："+ QFileInfo(xlsxName).fileName(),3000);
    setActionStat(false);
}


void MainWindow::on_btnAdd_clicked()
{
    // 提取窗口填的信息
    QString name = ui->lineEditName->text();
    QString stuNo = ui->lineEditId->text();
    QString major = ui->comboBoxMajor->currentText();
    if(name.isNull()||stuNo.isNull()||major.isNull()){
        QMessageBox::information(this,"提示","请填写完整");
        return;
    }
    int rowNumberForAdd = ui->table->rowCount();
    ui->table->insertRow(rowNumberForAdd);
    ui->table->setItem(rowNumberForAdd,0,new QTableWidgetItem(stuNo));
    ui->table->setItem(rowNumberForAdd,1,new QTableWidgetItem(name));
    ui->table->setItem(rowNumberForAdd,2,new QTableWidgetItem(major));
}


void MainWindow::on_table_itemDoubleClicked(QTableWidgetItem *item)
{

    ui->table->removeRow(item->row());      // 设置双击删除表格内容
}

void MainWindow::setActionStat(bool isOpened)
{
    ui->actionClose->setEnabled(isOpened);
    ui->actionNew->setEnabled(!isOpened);
    ui->actionOpen->setEnabled(!isOpened);
    ui->btnAdd->setEnabled(isOpened);
    ui->lineEditId->setEnabled(isOpened);
    ui->lineEditName->setEnabled(isOpened);
    ui->comboBoxMajor->setEnabled(isOpened);
    ui->lineEditName->clear();
    ui->lineEditId->clear();
    if(isOpened==false)
        for(int i=ui->table->rowCount();i>=0;i--)
            ui->table->removeRow(i);
}

