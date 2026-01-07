#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QListWidget>
#include<QFileInfoList>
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
    void initState();
    void on_actionChoose_triggered();
    void on_actionPrevious_triggered();
    void on_actionNext_triggered();
    void on_actionLeft_triggered();
    void on_actionRight_triggered();
    void on_actionZoomIn_triggered();
    void on_actionZoomOut_triggered();
    void on_actionAutoFit_triggered();
    void on_actionOriginal_triggered();
    void on_actionInfo_triggered();
    void on_listWidget_itemClicked(QListWidgetItem *item);
protected:
    void resizeEvent(QResizeEvent *event);
private:
    Ui::MainWindow *ui;

    void showImage();           // 显示图片
    QFileInfoList fileList;     // 当前目录下的图像列表
    int rotate;                 // 旋转角度
    double zoomFactor;          // 缩放角度
    int currentIdx;             // 当前文件索引
    bool isAutoFix;             // 是否自适应大小显示
};
#endif // MAINWINDOW_H
