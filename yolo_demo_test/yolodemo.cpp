#include "yolodemo.h"
#include <QDebug>


YoloDemo::YoloDemo() {}

bool YoloDemo::loadModel(const std::string& model_path)
{
    try{
        // readNetFromONNX
        // 见文档：https://docs.opencv.org/4.13.0/d6/d0f/group__dnn.html
        net = cv::dnn::readNetFromONNX(model_path);
        return !net.empty();
    }catch(const cv::Exception& error){
        qDebug() << "ONNX 模型加载失败：" << error.what();
        return false;
    }
}

bool YoloDemo::loadImage(const std::string& file_name)
{
    try{
        mat = cv::imread(file_name);
        return !mat.empty();
    }catch(const cv::Exception& error){
        qDebug() << "照片加载失败：" << error.what();
        return false;
    }
}
