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
    // 把照片格式转为 Mat
    bool loadImage(const std::string& file_name);
    static cv::Mat resizeImage(const cv::Mat mat, int* new_height, int* new_width, int* padding_height, int* padding_width);
    cv::Mat changeToBlob(const cv::Mat mat);
    cv::Mat infer(const cv::Mat& blob);
    void recordPassPersonCount(cv::Mat model_result);

private:
    cv::dnn::Net net;
    cv::Mat mat;
};

#endif // YOLODEMO_H
