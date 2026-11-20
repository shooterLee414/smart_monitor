#include "yolodemo.h"
#include <opencv2/imgproc.hpp>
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

cv::Mat YoloDemo::resizeImage(const cv::Mat mat, int *new_height, int *new_width, int *padding_height, int *padding_width)
{
    // 计算缩放的比例
    // 逻辑：取宽、高中比较小的比例
    double width_rate = 640.0 / mat.cols;
    double height_rate = 640.0 / mat.rows;
    double rate = (width_rate > height_rate) ? height_rate : width_rate;
    // 写会新的宽高
    *new_width = cvRound(mat.cols * rate);
    *new_height = cvRound(mat.rows * rate);
    // 把图片换为新的宽高
    // 先复制一份，防止直接对原片进行修改
    cv::Mat copy = mat.clone();
    cv::Mat output_resize;
    cv::resize(copy, output_resize, cv::Size(*new_width, *new_height));
    // 对 resize 之后的图片进行补边
    // 先获得四个地方分别需要补充多少像素点
    int gap_width_left = (640 - output_resize.cols) / 2;
    int gap_width_right = 640 - output_resize.cols - gap_width_left;
    int gap_height_top = (640 - output_resize.rows) / 2;
    int gap_height_bottom = 640 - output_resize.rows - gap_height_top;
    *padding_height = gap_height_top;
    *padding_width = gap_width_left;
    // 文档参考：https://docs.opencv.org/4.13.0/dc/da3/tutorial_copyMakeBorder.html#autotoc_md658
    cv::Mat output_fill_border;
    int borderType = cv::BORDER_CONSTANT;
    cv::copyMakeBorder(output_resize, output_fill_border, gap_height_top, gap_height_bottom, gap_width_left, gap_width_right, borderType);
    // 最后返回
    return output_fill_border;
}

cv::Mat YoloDemo::changeToBlob(const cv::Mat mat)
{
    cv::Mat blob;
    // 由于都是在同一个模型中进行一致的转换
    // 为了降低重复参数以及提高代码可读性
    // 故将 blob 的转换进行封装
    blob = cv::dnn::blobFromImage(mat, 1.0 / 255.0, cv::Size(640, 640), cv::Scalar(), true, false, CV_32F);
    qDebug() << blob.dims;
    return blob;
}

cv::Mat YoloDemo::infer(const cv::Mat &blob)
{
    // 见文档 https://docs.opencv.org/4.13.0/db/d30/classcv_1_1dnn_1_1Net.html#a5586b0bb38700bd7294133e81eea6219
    net.setInput(blob);
    return net.forward();
}

void YoloDemo::recordPassPersonCount(cv::Mat result)    // 传入一个转换比例后的图像就可以
{
    cv::Mat model_result;
    model_result = infer(changeToBlob(result));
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
}
