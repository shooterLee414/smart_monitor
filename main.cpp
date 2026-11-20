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
    std::string to_be_detected_video = "video/test-video.mp4";
    YoloDemo demo;
    // if(!demo.yoloToDetectPersonVideo(model_path, to_be_detected_video)){
    //     qDebug() << "视频或模型加载异常";
    //     return 0;
    // }
    if(!demo.yoloToDetectPersonImage(model_path, to_be_detected_image)){
        qDebug() << "照片加载异常";
        return 0;
    }
    cv::waitKey(0);
    return QApplication::exec();
}
