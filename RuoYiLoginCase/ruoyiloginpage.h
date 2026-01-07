#ifndef RUOYILOGINPAGE_H
#define RUOYILOGINPAGE_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class RuoYiLoginPage;
}
QT_END_NAMESPACE

class RuoYiLoginPage : public QWidget
{
    Q_OBJECT

public:
    RuoYiLoginPage(QWidget *parent = nullptr);
    ~RuoYiLoginPage();
protected:
    void paintEvent(QPaintEvent *ev);
    void resizeEvent(QResizeEvent *ev);
private slots:
    void on_pushButton_login_clicked();

private:
    Ui::RuoYiLoginPage *ui;
};
#endif // RUOYILOGINPAGE_H
