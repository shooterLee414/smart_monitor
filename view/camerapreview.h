#ifndef CAMERAPREVIEW_H
#define CAMERAPREVIEW_H

#include <QWidget>
#include <opencv2/videoio.hpp>
#include <QTimer>
#include <QLabel>
#include <QFrame>

class CameraPreview : public QWidget
{
    Q_OBJECT
public:
    explicit CameraPreview(QWidget *parent = nullptr);
    void startCamera(int camera_id);
    void showFrame(const QImage& image);
private:
    void updateFrame();
    cv::VideoCapture camera;
    QTimer frame_timer;
    QLabel* preview_label = nullptr;

signals:
};

#endif // CAMERAPREVIEW_H
