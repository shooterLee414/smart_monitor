#ifndef CAMERAPREVIEW_H
#define CAMERAPREVIEW_H

#include <QWidget>
#include <QImage>
#include <QLabel>
#include <opencv2/core/mat.hpp>
#include "model/cameraworker.h"

class CameraPreview : public QWidget
{
    Q_OBJECT
public:
    explicit CameraPreview(QWidget *parent = nullptr);
    void startCamera(const QCameraDevice& device);
    void showFrame(const QImage& image);
    void showStatus(const QString& message);
    void stopCamera();

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updatePreview();
    QLabel* preview_label = nullptr;
    QImage latest_frame;
    CameraWorker* worker = nullptr;

signals:
    void rawFrameCapture(const cv::Mat& frame);
};

#endif // CAMERAPREVIEW_H
