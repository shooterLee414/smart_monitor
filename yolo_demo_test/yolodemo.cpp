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
    this->new_width = cvRound(mat.cols * rate);
    this->new_height = cvRound(mat.rows * rate);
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
    this->padding_width = gap_width_left;
    this->padding_height = gap_height_top;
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

std::vector<cv::Rect> YoloDemo::detectPersonBoxes(cv::Mat result)    // 传入一个转换比例后的图像就可以
{
    cv::Mat model_result;
    model_result = infer(changeToBlob(result));
    qDebug() << model_result.dims;
    for(size_t i = 0; i < 3; i++){
        qDebug() << model_result.size[i];
    }
    int personCount = 0;
    // 用 vector 这个队列去接受所有的方形框，方便后续我来画图
    std::vector<cv::Rect> boxes;
    for(int i = 0; i < model_result.size[1]; i++){
        // model_result.ptr<float>(0, i);
        // 文档参考：https://docs.ultralytics.com/zh/modes/export#faq
        const float* detection = model_result.ptr<float>(0, i);
        const float confidence = detection[4];
        const float classId = detection[5];
        if(classId == 0.0f && confidence >= 0.25f){
            ++personCount;
            boxes.push_back(mapBoxToOriginal(detection, cv::Size(mat.cols, mat.rows), cv::Size(new_width, new_height), cv::Point(padding_width, padding_height)));
            qDebug() << "person: " << "置信度：" << confidence
                     << "框坐标：" << detection[0] << detection[1] << detection[2] << detection[3];
        }
    }
    qDebug() << "通过筛选的人脸框候选数量" << personCount;
    return boxes;
}

cv::Rect YoloDemo::mapBoxToOriginal(const float *detection, cv::Size originalSize, cv::Size resizedSize, cv::Point padding)
{
    int x1 = detection[0], y1 = detection[1], x2 = detection[2], y2 = detection[3];
    int gap_left = padding.x, gap_top = padding.y;
    // 根据 padding 更新转换后的第一次坐标
    x1 = x1 - gap_left;
    x2 = x2 - gap_left;
    y1 = y1 - gap_top;
    y2 = y2 - gap_top;
    // 进行缩放
    // 先获得缩放系数
    const double scale_x = static_cast<double>(resizedSize.width) / originalSize.width;
    const double scale_y = static_cast<double>(resizedSize.height) / originalSize.height;
    // 按理来说这里的缩放系数是相同的
    // 但是前面我处理的时候进行了 cvRound
    // 所以在这里就对 width 和 height 进行单独缩放
    const cv::Point top_left(cvRound(x1 / scale_x), cvRound(y1 / scale_y));
    const cv::Point top_bottom(cvRound(x2 / scale_x), cvRound(y2 / scale_y));
    //  重新界定边界，把右边原来没有处理过的 padding 给删去
    // 同时的话也是界定一下原来图片的范围，确保后面 return 的时候可以跟他一起
    const cv::Rect image_bounds(0, 0, originalSize.width, originalSize.height);
    return cv::Rect(top_left, top_bottom) & image_bounds;
}

std::vector<cv::Rect> YoloDemo::drawDetection(const cv::Mat& result, cv::Size originalSize, cv::Size resizedSize, cv::Point padding)
{

}
