#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pushButton_1_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();

    void on_pushButton_9_clicked();

    void on_pushButton_0_clicked();

    void on_pushButton_Point_clicked();

    void on_pushButton_Clear_clicked();

    void on_pushButton_Add_clicked();

    void on_pushButton_Minus_clicked();

    void on_pushButton_Times_clicked();

    void on_pushButton_Divide_clicked();

    void on_pushButton_Calc_clicked();

private:
    Ui::Widget *ui;
    QString operandStrleft;       // 用于存储字符串形式的左操作数
    QString operatorStr;       // 用于存储操作符
};
#endif // WIDGET_H
