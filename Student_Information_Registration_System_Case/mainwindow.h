#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QTableWidgetItem>
#include<QAxObject>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionOpen_triggered();
    void on_actionNew_triggered();
    void on_actionClose_triggered();
    void on_btnAdd_clicked();
    void on_table_itemDoubleClicked(QTableWidgetItem *item);

private:
    Ui::MainWindow *ui;
    QString xlsxName;
    QAxObject *excel;
    QAxObject *workBooks;
    void setActionStat(bool isOpened);
};
#endif // MAINWINDOW_H
