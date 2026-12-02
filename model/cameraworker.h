#ifndef CAMERAWORKER_H
#define CAMERAWORKER_H

#include <QObject>
#include <QTimer>
#include <QImage>
#include <QString>
#include <opencv2/videoio.hpp>
#include <QCameraDevice>
#include <QCamera>
#include <QVideoSink>
#include <QMediaCaptureSession>
#include <QVideoFrame>
#include <QMediaCaptureSession>
#include <QMediaRecorder>
#include <QMediaFormat>
#include <QMessageBox>
#include <QUrl>
#include <QDateTime>
#include <QFileInfo>

// https://doc.qt.io/qt-6.11/qcamera.html#cameraDevice-prop
class CameraWorker : public QObject
{
    Q_OBJECT
public:
    explicit CameraWorker(QObject *parent = nullptr);
    ~CameraWorker();
    void openCamera(const QCameraDevice& device);
    void closeCamera();
    bool isOpen() const;
    void startRecording(const QString& path, int video_type = 0);
    void finishRecordingForExit();
    bool requestEventRecording(const QString& path);

signals:
    void opened(bool ok);
    void errorOccurred(const QString& message);
    void frameReady(const QImage& image);      // 转换好的 QImage，供纯预览组件显示
    void rawFrameReady(const cv::Mat& frame); // 原始 cv::Mat，供 YOLO / AI 算法处理
    void segmentFinished();
    void recordingSaved(const QString& path, const QDateTime& started_at, const QDateTime& ended_at, qint64 size, int video_type);
    void recordingStopped();

private:
    QCamera camera;
    QVideoSink video_sink;
    QMediaCaptureSession capture_session;
    QMediaRecorder recorder;
    QTimer segment_timer;   // 用于录制视频，判断是否超时
    bool split_request = false; // 分段录制的需求
    QDateTime segment_started_at;
    bool recording_shutdown_requested = false;
    QString pending_event_path;
    int current_video_type = 0;
};

#endif // CAMERAWORKER_H
