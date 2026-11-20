#ifndef YOLODEMO_H
#define YOLODEMO_H
#include <opencv2/dnn.hpp>
#include <opencv2/imgcodecs.hpp>
#include <string>
#include <vector>

class YoloDemo
{
public:
    YoloDemo();
    bool loadModel(const std::string& model_path);
    // 把照片格式转为 Mat
    bool loadImage(const std::string& file_name);
    cv::Mat resizeImage(const cv::Mat mat, int* new_height, int* new_width, int* padding_height, int* padding_width);
    cv::Mat changeToBlob(const cv::Mat mat);
    cv::Mat infer(const cv::Mat& blob);
    std::vector<cv::Rect> detectPersonBoxes(cv::Mat model_result);
    // 用于将处理完之后的图像补回成原来的图像
    static cv::Rect mapBoxToOriginal(const float* detection, cv::Size originalSize, cv::Size resizedSize, cv::Point padding);
    std::vector<cv::Rect> drawDetection(const cv::Mat& result, cv::Size originalSize, cv::Size resizedSize, cv::Point padding);

private:
    cv::dnn::Net net;
    cv::Mat mat;
    int padding_width;
    int padding_height;
    int new_width;
    int new_height;
};

#endif // YOLODEMO_H
