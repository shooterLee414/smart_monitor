#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QWidget>
#include <QDebug>
#include "yolo_demo_test/yolodemo.h"
#include <QImage>

class CameraController : public QWidget
{
    Q_OBJECT
public:
    explicit CameraController(QWidget *parent = nullptr);
    void setDetectionEnabled(bool enabled);
    void processFrame(const cv::Mat& frame);

private:
    YoloDemo yolo;
    bool model_ready = false;
    bool detection_enabled = false;

signals:
    void previewFrameReady(const QImage& image);
};

#endif // CAMERACONTROLLER_H
