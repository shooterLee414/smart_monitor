#include "cameraworker.h"
#include <QCoreApplication>
#include <QPermissions>
#include <opencv2/imgproc.hpp>
#include <QDebug>

CameraWorker::CameraWorker(QObject *parent)
    : QObject{parent}
{
    // 开始做信号准备，录视频
    segment_timer.setSingleShot(true);
    segment_timer.setInterval(60000);
    // 满足时间流逝的需求就暂停，并且同意在此启动一个录制
    connect(&segment_timer, &QTimer::timeout, this, [this]{
        split_request = true;
        recorder.stop();
    });
    connect(&recorder, &QMediaRecorder::recorderStateChanged, this, [this](QMediaRecorder::RecorderState state){
        if(state == QMediaRecorder::RecordingState){
            segment_started_at = QDateTime::currentDateTime();
            segment_timer.start();
        }else if(state == QMediaRecorder::StoppedState){
            // 已经是停止态了
            segment_timer.stop();
            const bool finished = split_request && recorder.error() == QMediaRecorder::NoError;
            // 文件
            const QFileInfo file(recorder.actualLocation().toLocalFile());
            const qint64 duration = recorder.duration();
            const QDateTime ended_at = segment_started_at.addMSecs(duration);
            if(recorder.error() == QMediaRecorder::NoError && segment_started_at.isValid() && duration > 0 && file.isFile() && file.size() > 0){
                qDebug() << "录像可用" << file.absoluteFilePath() << segment_started_at << ended_at << file.size();
                emit recordingSaved(file.absoluteFilePath(), segment_started_at, ended_at, file.size());
            }
            segment_started_at = QDateTime();
            split_request = false;
            if(recording_shutdown_requested){
                emit recordingStopped();
                return;
            }
            if(finished){
                // 如果摄像头还开着，就路下一段
                // singleShot 把时间放到最后
                QTimer::singleShot(0, this, [this] {
                    if(isOpen()) {
                        emit segmentFinished();
                    }
                });
            }
        }
    });
    // 摄像机工作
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
    segment_timer.stop();
    split_request = false;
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
    if(path.isEmpty() || !camera.isActive() || recorder.recorderState() != QMediaRecorder::StoppedState || recording_shutdown_requested){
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
}

void CameraWorker::finishRecordingForExit()
{
    if(recording_shutdown_requested){
        return;
    }
    recording_shutdown_requested = true;
    segment_timer.stop();
    split_request = false;
    if(recorder.recorderState() == QMediaRecorder::StoppedState){
        emit recordingStopped();
        return;
    }
    recorder.stop();
}

