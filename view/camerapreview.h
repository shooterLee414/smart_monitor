#ifndef CAMERAPREVIEW_H
#define CAMERAPREVIEW_H

#include <QWidget>
#include <QImage>
#include <opencv2/videoio.hpp>
#include <QTimer>
#include <QLabel>

class CameraPreview : public QWidget
{
    Q_OBJECT
public:
    explicit CameraPreview(QWidget *parent = nullptr);
    void startCamera(int camera_id);
    void showFrame(const QImage& image);
protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updateFrame();
    void updatePreview();
    void showStatus(const QString& message);
    cv::VideoCapture camera;
    QTimer frame_timer;
    QLabel* preview_label = nullptr;
    QImage latest_frame;

signals:
    void rawFrameCapture(const cv::Mat& frame);
};

#endif // CAMERAPREVIEW_H
