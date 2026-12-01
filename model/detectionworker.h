#ifndef DETECTIONWORKER_H
#define DETECTIONWORKER_H

#include <QObject>
#include <string>
#include "yolo_demo_test/yolodemo.h"
#include <vector>

class DetectionWorker : public QObject
{
    Q_OBJECT
public:
    explicit DetectionWorker(QObject *parent = nullptr);
    bool loadModel(const std::string& path);
    std::vector<cv::Rect> detectPersonBoxes(const cv::Mat& frame);
private:
    YoloDemo yolo;
    bool model_ready = false;
signals:
};

#endif // DETECTIONWORKER_H
