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
    cv::Mat model_result;
    model_result = demo.infer(demo.changeToBlob(result));
    qDebug() << model_result.dims;
    for(size_t i = 0; i < 3; i++){
        qDebug() << model_result.size[i];
    }
    int personCount = 0;
    for(int i = 0; i < model_result.size[1]; i++){
        // model_result.ptr<float>(0, i);
        // 文档参考：https://docs.ultralytics.com/zh/modes/export#faq
        const float* detection = model_result.ptr<float>(0, i);
        const float confidence = detection[4];
        const float classId = detection[5];
        if(classId == 0.0f && confidence >= 0.25f){
            ++personCount;
            qDebug() << "person: " << "置信度：" << confidence
                     << "框坐标：" << detection[0] << detection[1] << detection[2] << detection[3];
        }
    }
    qDebug() << "通过筛选的人脸框候选数量" << personCount;
    cv::waitKey(0);
    return QApplication::exec();
}
