#include "cameraworker.h"
#include <QCoreApplication>
#include <QPermissions>
#include <opencv2/imgproc.hpp>
#include <QDebug>

CameraWorker::CameraWorker(QObject *parent)
    : QObject{parent}
{
    connect(&frame_timer, &QTimer::timeout, this, &CameraWorker::readOne);
}

CameraWorker::~CameraWorker()
{
    closeCamera();
}

void CameraWorker::openCamera(int camera_id)
{
    auto *app = QCoreApplication::instance();
    if (!app) {
        emit errorOccurred(tr("应用程序实例不存在"));
        emit opened(false);
        return;
    }

    // 申请摄像头使用权限 (macOS / iOS 等平台规范)
    app->requestPermission(QCameraPermission{}, this, [this, camera_id](const QPermission &permission) {
        if (permission.status() != Qt::PermissionStatus::Granted) {
            emit errorOccurred(tr("摄像头权限未授权"));
            emit opened(false);
            return;
        }

        // 打开摄像头设备
        if (!camera.open(camera_id, cv::CAP_AVFOUNDATION)) {
            emit errorOccurred(tr("已授权，但摄像头打开失败"));
            emit opened(false);
            return;
        }

        emit opened(true);
        // 每 50ms 采一帧 (约 20 FPS)
        frame_timer.start(50);
    });
}

void CameraWorker::closeCamera()
{
    if (frame_timer.isActive()) {
        frame_timer.stop();
    }
    if (camera.isOpened()) {
        camera.release();
    }
}

bool CameraWorker::isOpen() const
{
    return camera.isOpened();
}

void CameraWorker::readOne()
{
    cv::Mat frame;
    if (!camera.read(frame) || frame.empty()) {
        emit errorOccurred(tr("尚未读取到摄像头画面"));
        return;
    }

    // 1. 发射原始 cv::Mat，给下游 AI / YOLO 算法进行目标检测
    emit rawFrameReady(frame);

    // 2. 将 BGR 转换为 RGB，并构造 QImage 供纯界面直接显示
    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);
    QImage image(rgb.data, rgb.cols, rgb.rows, rgb.step[0], QImage::Format_RGB888);
    emit frameReady(image.copy());
}
