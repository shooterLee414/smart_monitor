#include "camerapreview.h"
#include <QVBoxLayout>
#include <opencv2/imgproc.hpp>
#include <QImage>
#include <QPixmap>

CameraPreview::CameraPreview(QWidget *parent)
    : QWidget{parent}
{
    preview_label = new QLabel("等待摄像头接入...", this);
    preview_label->setAlignment(Qt::AlignCenter);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(preview_label);
    connect(&frame_timer, &QTimer::timeout, this, &CameraPreview::updateFrame);
}

void CameraPreview::startCamera(int camera_id)
{
    // 文档：https://docs.opencv.org/4.13.0/d8/dfe/classcv_1_1VideoCapture.html
    camera.open(camera_id);
    if(!camera.isOpened()){
        preview_label->setText("摄像头打开失败");
        return;
    }
    frame_timer.start(50);
}

void CameraPreview::openCamera(int camera_id)
{
    if(!camera.open(camera_id, cv::CAP_AVFOUNDATION)){
        preview_label->setText("打开摄像头失败");
        return;
    }
    frame_timer.start(50);
}

void CameraPreview::updateFrame()
{
    // 里面直接处理完一套逻辑
    cv::Mat frame;
    if(!camera.read(frame) || frame.empty()){
        preview_label->setText("尚未读取到摄像头画面");
        return;
    }
    // 转为 RGB
    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);

    // 转换成 QImage
    QImage image(rgb.data, rgb.cols, rgb.rows, rgb.step[0], QImage::Format_RGB888);
    // 复制像素信息
    QPixmap pixmap = QPixmap::fromImage(image.copy());
    preview_label->setPixmap(pixmap.scaled(preview_label->size(), Qt::KeepAspectRatio));
}
