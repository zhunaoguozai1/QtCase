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
    static void addSalesAmount(double amount); // 累加销售额
    static double getSalesTotal();             // 获取累计总额

private slots:
    void on_pushButton_clicked();

private:
    Ui::Widget *ui;
    static double salesTotal;
};

#endif // WIDGET_H
