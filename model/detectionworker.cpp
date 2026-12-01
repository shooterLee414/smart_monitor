#include "detectionworker.h"

DetectionWorker::DetectionWorker(QObject *parent)
    : QObject{parent}
{}

bool DetectionWorker::loadModel(const std::string &path)
{
    model_ready = yolo.loadModel(path);
    return model_ready;
}

std::vector<cv::Rect> DetectionWorker::detectPersonBoxes(const cv::Mat &frame)
{
    if (!model_ready || frame.empty()) {
        return {};
    }
    return yolo.detectPersonBoxes(frame);
}
