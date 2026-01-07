#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QTextEdit>
#include<QLabel>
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
    void on_actionMax_triggered();

    void on_actionNew_triggered();

    void on_actionSave_triggered();

    void on_actionText_triggered();

    void on_btn_clearContents_clicked();

    void on_btn_setFont_clicked();

    void on_btn_setColor_clicked();

private:
    QString fileName;
    QTextEdit * textEdit;
    QLabel *label;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
