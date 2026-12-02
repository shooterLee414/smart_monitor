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
    bool detection_enabled = false; // 检测用户是否勾选移动侦测
    QElapsedTimer detection_timer;  // 记录离上次派发检测过了多久
    std::vector<cv::Rect> last_boxes;
    int detection_interval_ms = 200;    // 间隔阈值
    DetectionWorker* detection_worker = nullptr;    // 指向后台线程
    bool detection_pending = false; // 同步处理，表示是否处理完某一帧
    quint64 detection_generation = 0;   // 记录到底是什么通道
    void requestDetection(const cv::Mat& frame, int channel_number);
    bool person_present = false;
    int empty_detection_count = 0;  // 判定锁定逻辑，只有连续 3 次没有检测到人的时候，才会判断离开，以防 YOLO 的判断漏检
    int remaining_event_shots = 0;
    int event_shot_channel = 0;
    QElapsedTimer event_shot_timer;

public slots:
    void setDetectionEnabled(bool enabled);
    void processFrame(const cv::Mat& frame, int channel_number = 0);
    void resetDetectionState();

signals:
    void previewFrameReady(const QImage& image);
    void listCamera(QList<QCameraDevice> list_camera);
    void cameraInputsChanged();
    void personEntered(int channel_number);
    void eventSnapshotReady(int channel_number, const QImage& image, int shot_index);

};

#endif // CAMERACONTROLLER_H
