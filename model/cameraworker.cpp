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
    // 设置记录
    capture_session.setRecorder(&recorder);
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
    // 补上录像的管不
    recorder.stop();
    camera.stop();
}

bool CameraWorker::isOpen() const
{
    return camera.isActive();
}

void CameraWorker::startRecording(const QString &path)
{
    // 先判断路径是否可行以及摄像头如何
    if(path.isEmpty() || !camera.isActive() || recorder.recorderState() != QMediaRecorder::StoppedState){
        return;
    }
    // 转换视频与编码格式
    QMediaFormat format(QMediaFormat::MPEG4);
    format.setVideoCodec(QMediaFormat::VideoCodec::H264);
    // 判断是否符合
    if(!format.isSupported(QMediaFormat::Encode)){
        QMessageBox::warning(nullptr, "警告", "当前 Qt 不满足其格式");
        return;
    }
    // 设置相关内容
    recorder.setMediaFormat(format);
    recorder.setOutputLocation(QUrl::fromLocalFile(path));
    recorder.record();
    // Test1
    QTimer::singleShot(60000, this, [this] {
        recorder.stop();
    });
}

