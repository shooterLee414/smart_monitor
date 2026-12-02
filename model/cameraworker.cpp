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
        // 一直流动的话，如果走完了，request 就为 true 就可以提出分段请求
        // split_request 就看作切段的标志
        split_request = true;
        recorder.stop();
    });
    connect(&recorder, &QMediaRecorder::recorderStateChanged, this, [this](QMediaRecorder::RecorderState state){
        // QMediaRecorder 是异步的，那么当视频真正收尾结束了，发出信号变为 StoppedState 才算是真正的结束
        // 所以的话这里只有在 StoppedState 的时候才会动停止的相关逻辑
        if(state == QMediaRecorder::RecordingState){
            // 记录时间戳并开始
            segment_started_at = QDateTime::currentDateTime();
            segment_timer.start();
        }else if(state == QMediaRecorder::StoppedState){
            // 已经是停止态了
            // 停掉分段器，并且检验到底能否验收
            segment_timer.stop();
            const bool finished = split_request && recorder.error() == QMediaRecorder::NoError;
            // 文件
            const QFileInfo file(recorder.actualLocation().toLocalFile());
            const qint64 duration = recorder.duration();
            const QDateTime ended_at = segment_started_at.addMSecs(duration);
            // 决策分流，根据不同的状态进行不同的判断
            // 先判断前面的是否正常
            if(recorder.error() == QMediaRecorder::NoError && segment_started_at.isValid() && duration > 0 && file.isFile() && file.size() > 0){
                qDebug() << "录像可用" << file.absoluteFilePath() << segment_started_at << ended_at << file.size();
                emit recordingSaved(file.absoluteFilePath(), segment_started_at, ended_at, file.size(), current_video_type);
            }
            segment_started_at = QDateTime();
            // 彻底停机
            if (recording_shutdown_requested) {
                emit recordingStopped();
                return;
            }
            // 不是正常的切断，中间有干扰
            // 那么久清空配置条件，split_request 和 pending_event_path
            if (!finished) {
                split_request = false;
                pending_event_path.clear();
                return;
            }
            // 等收尾回调结束，再决定下一段录普通还是事件录像。
            QTimer::singleShot(0, this, [this]{
                // 二次状态检查
                // 留纸条模式，split_request 就是代表我这一次只是因为切段了
                if (!split_request) {
                    return;
                }
                // 确认是切段之后把状态清楚，重置
                split_request = false;
                if (!isOpen()) {
                    pending_event_path.clear();
                    return;
                }
                // pending_event_path 为空的话，就代表没有等待处理的事件，因为已经正常处理完了并且写入了
                // 就发送 segmentfinished 通知按照流程再次开启录像
                if (pending_event_path.isEmpty()) {
                    emit segmentFinished();
                    return;
                }
                // 都走过了，用 type = 1 启动事件的录像
                // 做到可以处理异常事件，同时又把 pending_event_path 还原回去
                const QString event_path = pending_event_path;
                pending_event_path.clear();
                startRecording(event_path, 1);
            });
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
    // video_sink 发送出新的一帧到了，然后 Qt 再把这个传到匿名函数中处理
    // 最后再用信号发出去
    connect(&video_sink, &QVideoSink::videoFrameChanged, this, [this](const QVideoFrame& video_frame){
        const QImage image = video_frame.toImage();
        if(image.isNull()){
            return;
        }
        emit frameReady(image);
        // 转换图像形式，转为 Opencv/YOLO 能够处理的形式
        QImage bgr_image = image.convertToFormat(QImage::Format_BGR888);
        // bytesPerLine: 保证不花屏
        const cv::Mat bgr_frame(bgr_image.height(), bgr_image.width(), CV_8UC3, bgr_image.bits(), bgr_image.bytesPerLine());
        // 这里的 clone 还有更深的一层的道理
        // 深拷贝传出有东西的内容
        emit rawFrameReady(bgr_frame.clone());
    });
}

CameraWorker::~CameraWorker()
{
    closeCamera();
}

void CameraWorker::openCamera(const QCameraDevice& device)
{
    // 摄像头授权部分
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
    // 关闭摄像头
    segment_timer.stop();
    split_request = false;
    pending_event_path.clear();
    recorder.stop();
    camera.stop();
}

bool CameraWorker::isOpen() const
{
    return camera.isActive();
}

void CameraWorker::startRecording(const QString &path, int video_type)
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
    current_video_type = video_type;
    recorder.record();
}

void CameraWorker::finishRecordingForExit() // 退出程序用的
{
    if(recording_shutdown_requested){
        return;
    }
    recording_shutdown_requested = true;
    segment_timer.stop();
    split_request = false;
    pending_event_path.clear();
    if(recorder.recorderState() == QMediaRecorder::StoppedState){
        emit recordingStopped();
        return;
    }
    recorder.stop();
}

bool CameraWorker::requestEventRecording(const QString &path)   // 主要负责发送信息
{
    // 正常判断路径正不正常
    if (path.isEmpty() || !isOpen() || recording_shutdown_requested ||
        current_video_type == 1 || !pending_event_path.isEmpty()) {
        return false;
    }
    // 判断有没有分段请求以及视频是否在录制状态
    if (!split_request && recorder.recorderState() != QMediaRecorder::RecordingState) {
        return false;
    }
    // 写入我要存储的位置
    pending_event_path = path;
    // 由于路线问题，有可能会出现在后台收尾的时候，StoppedState 还没有发出来的时候
    // split_request 就已经是 true
    if (split_request) {
        return true;
    }
    // 马上停止，分段也同意
    segment_timer.stop();
    split_request = true;
    recorder.stop();
    return true;
}

