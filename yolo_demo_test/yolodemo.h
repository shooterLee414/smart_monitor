#ifndef YOLODEMO_H
#define YOLODEMO_H
#include <opencv2/dnn.hpp>
#include <opencv2/imgcodecs.hpp>
#include <string>

class YoloDemo
{
public:
    YoloDemo();
    bool loadModel(const std::string& model_path);
    bool loadImage(const std::string& file_name);

private:
    cv::dnn::Net net;
    cv::Mat mat;
};

#endif // YOLODEMO_H
