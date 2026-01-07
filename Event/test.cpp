// #include <QApplication>
// #include <QDebug>
// #include <QLabel>
// #include <QPixmap>
// #include <QImage>
// // OpenCV 头文件
// #include <opencv2/opencv.hpp>
// #include <opencv2/imgproc/imgproc.hpp>
// #include <opencv2/highgui/highgui.hpp>

// int main(int argc, char *argv[])
// {
//     QApplication a(argc, argv);

//     // ===================== 1. 验证 OpenCV 版本 =====================
//     qDebug() << "OpenCV 版本：" << CV_VERSION;

//     // ===================== 2. 读取图片（替换为你的图片路径） =====================
//     // 注意：路径用 / 或 \\，不要用 \；可先用绝对路径测试
//     std::string imgPath = "E:/MyCode/Qtcode/Case/Event/Dome6_8k.jpg"; // 替换为你的图片路径（如 D:/photo.png）
//     cv::Mat img = cv::imread(imgPath);

//     // 检查图片是否读取成功
//     if (img.empty()) {
//         qDebug() << "错误：图片读取失败！请检查路径是否正确：" << QString::fromStdString(imgPath);
//         return -1;
//     }
//     qDebug() << "图片读取成功！尺寸：" << img.cols << "x" << img.rows;

//     // ===================== 3. OpenCV 图片转 Qt 显示（Qt 界面显示） =====================
//     // OpenCV 默认 BGR 格式，Qt 是 RGB 格式，需转换
//     cv::cvtColor(img, img, cv::COLOR_BGR2RGB);
//     // Mat 转 QImage
//     QImage qImg((uchar*)img.data, img.cols, img.rows, img.step, QImage::Format_RGB888);
//     // 显示到 QLabel
//     QLabel label;
//     label.setWindowTitle("Qt + OpenCV 测试");
//     label.setPixmap(QPixmap::fromImage(qImg).scaled(600, 400, Qt::KeepAspectRatio));
//     label.show();

//     // ===================== 4. 额外：OpenCV 原生窗口显示（可选） =====================
//     cv::namedWindow("OpenCV 原生窗口", cv::WINDOW_NORMAL);
//     cv::imshow("OpenCV 原生窗口", cv::imread(imgPath)); // 原生窗口用 BGR 格式，无需转换
//     cv::resizeWindow("OpenCV 原生窗口", 600, 400);

//     return a.exec();
// }
