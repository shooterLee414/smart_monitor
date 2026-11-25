#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QObject>
#include <QImage>
#include <QDebug>
#include <opencv2/core/mat.hpp>
#include "yolo_demo_test/yolodemo.h"

class CameraController : public QObject
{
    Q_OBJECT
public:
    explicit CameraController(QObject *parent = nullptr);

public slots:
    void setDetectionEnabled(bool enabled);
    void processFrame(const cv::Mat& frame);

signals:
    void previewFrameReady(const QImage& image);

private:
    YoloDemo yolo;
    bool model_ready = false;
    bool detection_enabled = false;
};

#endif // CAMERACONTROLLER_H
