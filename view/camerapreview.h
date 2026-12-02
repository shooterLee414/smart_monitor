#ifndef CAMERAPREVIEW_H
#define CAMERAPREVIEW_H

#include <QWidget>
#include <QImage>
#include <QLabel>
#include <opencv2/core/mat.hpp>
#include "model/cameraworker.h"
#include <QMouseEvent>
#include <QMediaPlayer>
#include <QVideoSink>
#include <QVideoFrame>

class CameraPreview : public QWidget
{
    Q_OBJECT
public:
    explicit CameraPreview(QWidget *parent = nullptr);
    void startCamera(const QCameraDevice& device);
    void showFrame(const QImage& image);
    void showStatus(const QString& message);
    void stopCamera();
    void setSelected(bool selected);
    void playLocalVideo(const QUrl& source);
    void stopLocalVideo();
    QImage latestFrame() const;

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updatePreview();
    QLabel* preview_label = nullptr;
    QImage latest_frame;
    CameraWorker* worker = nullptr;
    QMediaPlayer* local_player = nullptr;

protected:
    void mousePressEvent(QMouseEvent* event) override;

signals:
    void rawFrameCapture(const cv::Mat& frame);
    void doubleClicked();
    void localVideoFrameReady(const QImage& image);
    void cameraWorkerCreated(CameraWorker* camera);
};

#endif // CAMERAPREVIEW_H
