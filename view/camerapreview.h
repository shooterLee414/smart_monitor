#ifndef CAMERAPREVIEW_H
#define CAMERAPREVIEW_H

#include <QWidget>
#include <QImage>
#include <QLabel>
#include <opencv2/core/mat.hpp>
#include "model/cameraworker.h"
#include <QMouseEvent>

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

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updatePreview();
    QLabel* preview_label = nullptr;
    QImage latest_frame;
    CameraWorker* worker = nullptr;

protected:
    void mousePressEvent(QMouseEvent* event) override;

signals:
    void rawFrameCapture(const cv::Mat& frame);
    void doubleClicked();
};

#endif // CAMERAPREVIEW_H
