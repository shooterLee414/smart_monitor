#include "widget.h"
#include "yolo_demo_test/yolodemo.h"
#include <opencv2/highgui.hpp>
#include <QDebug>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Widget w;
    // w.show();
    // 测试 Yolo26n 能否正常加载
    YoloDemo demo;
    const bool loaded = demo.loadModel("models/yolo26n.onnx");
    const bool loaded_img = demo.loadImage("Picture/bus.jpg");
    qDebug() << "YOLO26n loaded:" << loaded;
    qDebug() << "picture:" << loaded_img;
    // 测试 resize
    const cv::Mat image = cv::imread("Picture/bus.jpg");
    if(image.empty()){
        qDebug() << "读取失败";
        return 1;
    }
    cv::imshow("Original", image);
    int new_height = 0, new_width = 0, padding_height = 0, padding_width = 0;
    const cv::Mat result = demo.resizeImage(image, &new_height, &new_width, &padding_height, &padding_width);
    qDebug() << "缩放后的宽高：" << new_width << "," << new_height;
    qDebug() << "左边和顶部补边：" << padding_width << "," << padding_height;
    qDebug() << "最终的宽高：" << result.cols << "," << result.rows;
    cv::imshow("Changed", result);
    demo.recordPassPersonCount(result);
    cv::waitKey(0);
    return QApplication::exec();
}
