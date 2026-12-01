#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QObject>
#include <QImage>
#include <QDebug>
#include <opencv2/core/mat.hpp>
#include <QCameraDevice>
#include <QList>
#include <QElapsedTimer>
#include <vector>
#include "model/detectionworker.h"

class CameraController : public QObject
{
    Q_OBJECT
public:
    explicit CameraController(QObject *parent = nullptr);
    QList<QCameraDevice> listCamera() const;
    void setDetectionInterval(int milliseconds);
    void setDetectionWorker(DetectionWorker* worker);

private:
    bool detection_enabled = false;
    // 测试用
    QElapsedTimer detection_timer;
    std::vector<cv::Rect> last_boxes;
    int detection_interval_ms = 200;
    DetectionWorker* detection_worker = nullptr;
    bool detection_pending = false;
    quint64 detection_generation = 0;
    void requestDetection(const cv::Mat& frame, int channel_number);
    bool person_present = false;
    int empty_detection_count = 0;

public slots:
    void setDetectionEnabled(bool enabled);
    void processFrame(const cv::Mat& frame, int channel_number = 0);
    void resetDetectionState();

signals:
    void previewFrameReady(const QImage& image);
    void listCamera(QList<QCameraDevice> list_camera);
    void cameraInputsChanged();
    void personEntered(int channel_number);

};

#endif // CAMERACONTROLLER_H
