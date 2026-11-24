#ifndef CAMERAWORKER_H
#define CAMERAWORKER_H

#include <QObject>
#include <QTimer>
#include <QImage>
#include <QString>
#include <opencv2/videoio.hpp>

/**
 * @brief CameraWorker (Model层)
 * 职责：纯粹的底层摄像头硬件工作者。
 * 负责申请摄像头权限、调用 OpenCV VideoCapture 采帧，并通过 QTimer 循环产出画面。
 * 不包含任何 UI 代码，产出原始帧 (cv::Mat) 与预览帧 (QImage)。
 */
class CameraWorker : public QObject
{
    Q_OBJECT
public:
    explicit CameraWorker(QObject *parent = nullptr);
    ~CameraWorker();

    void openCamera(int camera_id = 0);
    void closeCamera();
    bool isOpen() const;

signals:
    void opened(bool ok);
    void errorOccurred(const QString& message);
    void frameReady(const QImage& image);      // 转换好的 QImage，供纯预览组件显示
    void rawFrameReady(const cv::Mat& frame); // 原始 cv::Mat，供 YOLO / AI 算法处理

public slots:
    void readOne();

private:
    cv::VideoCapture camera;
    QTimer frame_timer;
};

#endif // CAMERAWORKER_H
