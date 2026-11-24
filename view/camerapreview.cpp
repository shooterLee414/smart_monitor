#include "camerapreview.h"
#include <opencv2/imgproc.hpp>
#include <QImage>
#include <QPixmap>
#include <QCoreApplication>
#include <QPermissions>
#include <QResizeEvent>
#include <QSize>

CameraPreview::CameraPreview(QWidget *parent)
    : QWidget{parent}
{
    preview_label = new QLabel("等待摄像头接入...", this);
    preview_label->setObjectName("cameraPreviewScreen");
    preview_label->setAlignment(Qt::AlignCenter);
    updatePreview();
    connect(&frame_timer, &QTimer::timeout, this, &CameraPreview::updateFrame);
}

void CameraPreview::startCamera(int camera_id)
{
    // 文档：https://docs.opencv.org/4.13.0/d8/dfe/classcv_1_1VideoCapture.html
    auto *app = QCoreApplication::instance();

    app->requestPermission(QCameraPermission{}, this,
                           [this, camera_id](const QPermission &permission) {
                               if (permission.status() != Qt::PermissionStatus::Granted) {
                                   showStatus(tr("摄像头权限未授权"));
                                   return;
                               }

                               if (!camera.open(camera_id, cv::CAP_AVFOUNDATION)) {
                                   showStatus(tr("已授权，但摄像头打开失败"));
                                   return;
                               }

                               frame_timer.start(50);
                           });
}

void CameraPreview::showFrame(const QImage &image)
{
    if (image.isNull()) {
        return;
    }

    latest_frame = image.copy();
    latest_frame.setDevicePixelRatio(1.0);
    updatePreview();
}

void CameraPreview::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    updatePreview();
}

void CameraPreview::updatePreview()
{
    const QRect area = contentsRect();
    const QSize aspect_ratio(16, 9);
    const QSize fitted_size = aspect_ratio.scaled(area.size(), Qt::KeepAspectRatio);
    QRect preview_rect(QPoint{}, fitted_size);
    preview_rect.moveCenter(area.center());
    preview_label->setGeometry(preview_rect);

    const QSize image_area = preview_label->contentsRect().size();
    if (!latest_frame.isNull() && !image_area.isEmpty()) {
        preview_label->setPixmap(QPixmap::fromImage(
            latest_frame.scaled(image_area, Qt::KeepAspectRatio)));
    }
}

void CameraPreview::showStatus(const QString& message)
{
    latest_frame = QImage();
    preview_label->setText(message);
}

void CameraPreview::updateFrame()
{
    // 里面直接处理完一套逻辑
    cv::Mat frame;
    if(!camera.read(frame) || frame.empty()){
        showStatus(tr("尚未读取到摄像头画面"));
        return;
    }
    // 转为 RGB
    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);

    // 转换成 QImage
    QImage image(rgb.data, rgb.cols, rgb.rows, rgb.step[0], QImage::Format_RGB888);
    showFrame(image);
    emit rawFrameCapture(frame);
}
