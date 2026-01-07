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
    void on_dial_valueChanged(int value);


    void on_dateEdit_userDateChanged(const QDate &date);

    void on_fontComboBox_currentFontChanged(const QFont &f);

private:
    Ui::Widget *ui;
};
#endif // WIDGET_H
