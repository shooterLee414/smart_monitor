#include "cameraworker.h"
#include <QCoreApplication>
#include <QPermissions>
#include <opencv2/imgproc.hpp>
#include <QDebug>

CameraWorker::CameraWorker(QObject *parent)
    : QObject{parent}
{
    capture_session.setCamera(&camera);
    capture_session.setVideoSink(&video_sink);
    //
    connect(&camera, &QCamera::activeChanged, this, &CameraWorker::opened);
    connect(&camera, &QCamera::errorOccurred, this, [this](QCamera::Error, const QString& message){
       emit errorOccurred(message);
    });
    connect(&video_sink, &QVideoSink::videoFrameChanged, this, [this](const QVideoFrame& video_frame){
        const QImage image = video_frame.toImage();
        if(image.isNull()){
            return;
        }
        emit frameReady(image);
        QImage bgr_image = image.convertToFormat(QImage::Format_BGR888);
        const cv::Mat bgr_frame(bgr_image.height(), bgr_image.width(), CV_8UC3, bgr_image.bits(), bgr_image.bytesPerLine());
        emit rawFrameReady(bgr_frame.clone());
    });
}

CameraWorker::~CameraWorker()
{
    closeCamera();
}

void CameraWorker::openCamera(const QCameraDevice& device)
{
    auto *app = QCoreApplication::instance();
    if (!app) {
        emit errorOccurred(tr("应用程序实例不存在"));
        emit opened(false);
        return;
    }

    // 申请摄像头使用权限
    app->requestPermission(QCameraPermission{}, this, [this, device](const QPermission &permission) {
        if (permission.status() != Qt::PermissionStatus::Granted) {
            emit errorOccurred(tr("摄像头权限未授权"));
            emit opened(false);
            return;
        }
        // 打开摄像头设备
        camera.setCameraDevice(device);
        camera.start();
    });
}

void CameraWorker::closeCamera()
{
    camera.stop();
}

bool CameraWorker::isOpen() const
{
    return camera.isActive();
}

