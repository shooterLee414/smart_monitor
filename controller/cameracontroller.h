#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QObject>
#include <QImage>
#include <QDebug>
#include <opencv2/core/mat.hpp>
#include "yolo_demo_test/yolodemo.h"

/**
 * @brief CameraController (Controller层)
 * 职责：负责摄像头画面的业务处理与 AI 推理控制。
 * 接收原始图像帧 (cv::Mat)，在开启移动侦测时运行 YOLO 推理画框，
 * 并将最终画面打包为 QImage 发射给前台展示。
 */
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
