#include "widget.h"
#include "yolo_demo_test/yolodemo.h"
#include <opencv2/highgui.hpp>
#include <QDebug>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    std::string model_path = "models/yolo26n.onnx";
    std::string to_be_detected_image = "Picture/bus.jpg";
    YoloDemo demo;
    cv::Mat result;
    result = demo.yoloToDetectPerson(model_path, to_be_detected_image);
    if(result.empty()){
        qDebug() << "返回了空图，没有检测到";
        return 1;
    }
    imshow("Result", result);
    cv::waitKey(0);
    return QApplication::exec();
}
