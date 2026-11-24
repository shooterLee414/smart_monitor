#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QObject>
#include <QImage>
#include <QThreadPool>
#include <QTimer>
#include <array>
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
    ~CameraController() override;

public slots:
    void setDetectionEnabled(bool enabled);
    void processFrame(int channel_index, const cv::Mat& frame);
    void resetDetectionFrames();

signals:
    void previewFrameReady(int channel_index, const QImage& image);
    void detectionUnavailable();

private:
    struct ChannelDetection {
        cv::Mat pending_frame;
        cv::Size detection_size;
        std::vector<cv::Rect> boxes;
    };

    void detectNextFrame();

    std::array<ChannelDetection, 4> channels;
    QTimer detection_timer;
    QThreadPool detection_pool;
    YoloDemo yolo;
    int next_channel_index = 0;
    quint64 detection_generation = 0;
    bool model_ready = false;
    bool inference_running = false;
    bool detection_enabled = false;
};

#endif // CAMERACONTROLLER_H
