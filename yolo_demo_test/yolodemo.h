#ifndef YOLODEMO_H
#define YOLODEMO_H
#include <opencv2/dnn.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/videoio.hpp>
#include <string>
#include <vector>

class YoloDemo
{
public:
    YoloDemo();
    bool loadModel(const std::string& model_path);
    // 把照片格式转为 Mat
    bool loadImage(const std::string& image_path);
    bool loadVideo(const std::string& video_path);
    cv::Mat resizeImage(const cv::Mat mat, int* new_height, int* new_width, int* padding_height, int* padding_width);
    cv::Mat changeToBlob(const cv::Mat mat);
    cv::Mat infer(const cv::Mat& blob);
    std::vector<cv::Rect> detectPersonBoxes(const cv::Mat& image);
    // 用于将处理完之后的图像补回成原来的图像
    static cv::Rect mapBoxToOriginal(const float* detection, cv::Size originalSize, cv::Size resizedSize, cv::Point padding);
    cv::Mat drawDetection(const cv::Mat& result, std::vector<cv::Rect>& boxes);
    // 将整个 yolo 处理照片的过程整理成一个简单的流程
    bool yoloToDetectPersonImage(const std::string model_path, const std::string file_path);
    bool yoloToDetectPersonVideo(const std::string model_path, const std::string video_path);

private:
    cv::dnn::Net net;
    cv::Mat original_image;
    cv::VideoCapture video;
};

#endif // YOLODEMO_H
