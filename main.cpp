#include "widget.h"
#include "yolo_demo_test/yolodemo.h"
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
    return QApplication::exec();
}
