#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QObject>
#include <QImage>
#include <QDebug>
#include <opencv2/core/mat.hpp>
#include "yolo_demo_test/yolodemo.h"
#include <QCameraDevice>
#include <QList>
#include <QElapsedTimer>
#include <vector>

class CameraController : public QObject
{
    Q_OBJECT
public:
    explicit CameraController(QObject *parent = nullptr);
    QList<QCameraDevice> listCamera() const;
    static bool preloadDetectionModel();
    void setDetectionInterval(int milliseconds);

public slots:
    void setDetectionEnabled(bool enabled);
    void processFrame(const cv::Mat& frame);

signals:
    void previewFrameReady(const QImage& image);
    void listCamera(QList<QCameraDevice> list_camera);
    void cameraInputsChanged();

private:
    static YoloDemo yolo;
    static bool model_ready;
    bool detection_enabled = false;
    // 测试用
    QElapsedTimer detection_timer;
    std::vector<cv::Rect> last_boxes;
    int detection_interval_ms = 200;

};

#endif // CAMERACONTROLLER_H
